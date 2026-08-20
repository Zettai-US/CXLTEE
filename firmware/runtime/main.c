#include <stddef.h>
#include <stdint.h>

#include "admission.h"
#include "cc_responder.h"
#include "cc_session.h"
#include "cxltee_runtime_handoff.h"
#include "device_identity.h"
#include "gpu_profile.h"
#include "gv_settings.h"
#include "gv_verify.h"
#include "gv_x509.h"
#include "platform.h"
#include "producer_key.h"
#include "sb_attestation_transport.h"
#include "sb_cc_platform.h"
#include "sb_trust_mmio.h"
#include "spdm_chain.h"

#define RUNTIME_MAX_POLLS UINT32_C(1000000)
#define RUNTIME_EVIDENCE_CAPACITY 8192u
#define RUNTIME_SPDM_VERSION 0x11u
#define RUNTIME_GPU_SLOT 0u
#define RUNTIME_TD_MAX_EXCHANGES 64u

static volatile uint64_t runtime_canary = UINT64_C(0x43584c5452554e31);
static volatile uint64_t runtime_seen_security_version;

static cxltee_gpu_profile_t gpu_profile;
static gv_trust_anchor_t gpu_trust_anchor;
static sb_attestation_transport_t attestation_transport;
static sb_cc_platform_ctx_t platform_context;
static cc_platform_t cc_platform;
static cc_session_t cc_session;
static cc_responder_t td_responder;
static cxltee_device_identity_t device_identity;
static uint8_t evidence[RUNTIME_EVIDENCE_CAPACITY];
static uint8_t td_response[CC_RESPONDER_BUF_LEN];
static uint8_t attestation_nonce[CC_ATTEST_NONCE_LEN];
static int session_initialized;
static int responder_initialized;
static int signer_open;

static void io_fence(void *unused)
{
    (void)unused;
    __asm__ volatile("fence iorw, iorw" ::: "memory");
}

static uint32_t admission_read32(void *unused, uintptr_t address)
{
    uint32_t value;
    (void)unused;
    value = *(volatile uint32_t *)address;
    __asm__ volatile("fence iorw, iorw" ::: "memory");
    return value;
}

static void admission_write32(void *unused, uintptr_t address, uint32_t value)
{
    (void)unused;
    *(volatile uint32_t *)address = value;
    __asm__ volatile("fence iorw, iorw" ::: "memory");
}

static const cxltee_runtime_admission_io_t admission_io = {
    admission_read32, admission_write32, io_fence, NULL, RUNTIME_MAX_POLLS
};

static void secure_zero(void *memory, size_t length)
{
    volatile uint8_t *bytes = memory;
    while (length-- != 0u)
        *bytes++ = 0u;
}

static int measurement_is_nonzero(const uint8_t measurement[CXLTEE_SHA384_SIZE])
{
    uint8_t combined = 0u;
    for (size_t byte = 0u; byte < CXLTEE_SHA384_SIZE; ++byte)
        combined |= measurement[byte];
    return combined != 0u;
}

static void __attribute__((noreturn)) runtime_fail(void)
{
    cxltee_runtime_revoke(&admission_io);
    if (responder_initialized)
        cc_responder_close(&td_responder);
    if (session_initialized)
        cc_session_close(&cc_session);
    if (signer_open)
        (void)sb_cc_platform_close_device_signer(&platform_context);
    secure_zero(evidence, sizeof evidence);
    secure_zero(td_response, sizeof td_response);
    secure_zero(attestation_nonce, sizeof attestation_nonce);
    cxltee_runtime_force_fail();
    for (;;)
        __asm__ volatile("wfi");
}

void __attribute__((noreturn)) runtime_main(
    const cxltee_runtime_handoff_t *handoff)
{
    cxltee_spdm_chain_t parsed_chain;
    gv_golden_set_t goldens;
    gv_evidence_t gpu_evidence;
    gv_policy_t policy;
    gv_claims_t claims;
    gv_ec_pubkey_t session_leaf;
    const uint8_t *spdm_chain;
    const char *failed_stage = NULL;
    size_t spdm_chain_len;
    size_t evidence_len = sizeof evidence;
    uint32_t fabric_kdf_generation;
    uint32_t status;

    if (handoff == NULL || handoff->magic != CXLTEE_HANDOFF_MAGIC ||
        handoff->version != CXLTEE_HANDOFF_VERSION ||
        handoff->security_version == 0u ||
        !measurement_is_nonzero(handoff->runtime_measurement) ||
        runtime_canary != UINT64_C(0x43584c5452554e31))
        runtime_fail();

    runtime_seen_security_version = handoff->security_version;
    __asm__ volatile("fence rw, rw" ::: "memory");

    /* No deployment root or no independently audited RIM means no GPU trust.
     * The checked-in profile intentionally fails here before any session. */
    if (!cxltee_gpu_profile_load(&gpu_profile) ||
        !cxltee_gpu_profile_validate(&gpu_profile) ||
        gv_x509_build_ta(gpu_profile.root_der, gpu_profile.root_der_len,
                         &gpu_trust_anchor) != GV_OK)
        runtime_fail();

    sb_attestation_transport_init_mmio(&attestation_transport,
                                       (uintptr_t)CXLTEE_ATTESTATION_BASE,
                                       RUNTIME_MAX_POLLS);
    platform_context.attestation = &attestation_transport;
    sb_cc_platform_set_sdm_rng_mmio(&platform_context,
                                    (uintptr_t)CXLTEE_SDM_MAILBOX_BASE,
                                    RUNTIME_MAX_POLLS);
    sb_cc_platform_set_trust_mmio(&platform_context,
                                  (uintptr_t)CXLTEE_TRUST_BASE,
                                  RUNTIME_MAX_POLLS);
    if (!cxltee_device_identity_load(&device_identity) ||
        !cxltee_device_identity_validate(&device_identity) ||
        sb_cc_platform_open_device_signer(
            &platform_context,
            device_identity.wrapped_key_object,
            device_identity.wrapped_key_object_len,
            device_identity.key_uid,
            device_identity.first_context_id,
            device_identity.leaf_public_key,
            device_identity.leaf_public_key_len) != CC_OK)
        runtime_fail();
    signer_open = 1;
    if (sb_cc_platform_bind(&cc_platform, &platform_context) != CC_OK ||
        cc_responder_init(&td_responder, &cc_platform,
                          RUNTIME_SPDM_VERSION, CC_SPDM_HASH_SHA_384,
                          device_identity.spdm_cert_chain,
                          device_identity.spdm_cert_chain_len) != CC_OK)
        runtime_fail();
    responder_initialized = 1;
    if (cc_session_init(&cc_session, &cc_platform) != CC_OK)
        runtime_fail();
    session_initialized = 1;

    if (cc_session_open(&cc_session, RUNTIME_SPDM_VERSION,
                        CC_SPDM_HASH_SHA_256, RUNTIME_GPU_SLOT) != CC_OK ||
        cc_session_cert_chain(&cc_session, &spdm_chain,
                              &spdm_chain_len) != CC_OK ||
        !cxltee_spdm_chain_parse_sha256(spdm_chain, spdm_chain_len,
                                        gpu_profile.root_der,
                                        gpu_profile.root_der_len,
                                        &parsed_chain) ||
        gv_x509_verify_chain(parsed_chain.certs, parsed_chain.cert_lens,
                             parsed_chain.n_certs, &gpu_trust_anchor,
                             gpu_profile.validation_days,
                             gpu_profile.validation_seconds,
                             &session_leaf) != GV_OK ||
        cc_session_authenticate_peer_p384(&cc_session, session_leaf.q,
                                           session_leaf.qlen) != CC_OK ||
        cc_session_attest(&cc_session, RUNTIME_GPU_SLOT, attestation_nonce,
                          evidence, &evidence_len) != CC_OK)
        runtime_fail();

    goldens.g = gpu_profile.goldens;
    goldens.n = gpu_profile.golden_count;
    gpu_evidence.report = evidence;
    gpu_evidence.report_len = evidence_len;
    gpu_evidence.certs = parsed_chain.certs;
    gpu_evidence.cert_lens = parsed_chain.cert_lens;
    gpu_evidence.n_certs = parsed_chain.n_certs;
    policy.settings = &GV_SETTINGS_BLACKWELL;
    policy.device_root = &gpu_trust_anchor;
    policy.goldens = &goldens;
    policy.nonce = attestation_nonce;
    policy.val_days = gpu_profile.validation_days;
    policy.val_seconds = gpu_profile.validation_seconds;

    if (gv_verify(&gpu_evidence, &policy, &claims, &failed_stage) != GV_OK)
        runtime_fail();

    /* This call is intentionally after GPU_TRUSTED and before key derivation:
     * it binds the policy FSM to the exact SPDM session that produced the
     * verified report. */
    if (!cxltee_runtime_authorize_gpu(&admission_io, cc_session.session_id) ||
        cc_session_cc_keys(&cc_session, NULL,
                           SB_CC_SLOT_H2D_ACTIVE,
                           SB_CC_SLOT_D2H_ACTIVE) != CC_OK)
        runtime_fail();
    fabric_kdf_generation = cc_session.fabric_kdf_generation;
    cc_session_close(&cc_session);
    session_initialized = 0;

    /* The same BAR mailbox is now handed from the untrusted GPU courier to
     * the TD courier. SPDM authenticates the byte stream; the courier can
     * delay or corrupt it, but cannot establish the responder session. */
    for (uint32_t exchange = 0u;
         exchange < RUNTIME_TD_MAX_EXCHANGES &&
         cc_responder_state(&td_responder) != CC_RSP_ESTABLISHED;
         ++exchange) {
        uint32_t request_len = sizeof evidence;
        size_t response_len = sizeof td_response;
        cc_status_t responder_status;

        if (sb_attestation_receive(&attestation_transport,
                                   evidence, &request_len) != SB_ATTEST_OK)
            runtime_fail();
        responder_status = cc_responder_handle(
            &td_responder, evidence, request_len,
            td_response, &response_len);
        secure_zero(evidence, sizeof evidence);
        if (response_len == 0u ||
            sb_attestation_send(&attestation_transport,
                                td_response,
                                (uint32_t)response_len) != SB_ATTEST_OK)
            runtime_fail();
        secure_zero(td_response, sizeof td_response);
        if (responder_status != CC_OK)
            runtime_fail();
    }
    if (cc_responder_state(&td_responder) != CC_RSP_ESTABLISHED ||
        cxltee_install_producer_key(&td_responder, &cc_platform,
                                    SB_CC_SLOT_PRODUCER_ACTIVE) != CC_OK ||
        !cxltee_runtime_activate_data_plane(
            &admission_io, fabric_kdf_generation,
            0u, 0u, UINT64_C(0)))
        runtime_fail();

    secure_zero(evidence, sizeof evidence);
    secure_zero(td_response, sizeof td_response);
    secure_zero(attestation_nonce, sizeof attestation_nonce);
    for (;;) {
        status = admission_read32(NULL,
                                  CXLTEE_TRUST_BASE + SB_TRUST_STATUS);
        if ((status & (SB_TRUST_STATUS_EVIDENCE_ERROR |
                       SB_TRUST_STATUS_ROOT_LOST)) != 0u ||
            (status & SB_TRUST_STATUS_ATTESTATION_AUTHORIZED) == 0u ||
            admission_read32(NULL, CXLTEE_BOOT_STATE_ADDR) != CXLTEE_BOOT_RUN ||
            (admission_read32(NULL, CXLTEE_SESSION_STATUS_ADDR) &
             CXLTEE_SESSION_STATUS_CRYPTO_READY) == 0u)
            runtime_fail();
        __asm__ volatile("nop");
    }
}
