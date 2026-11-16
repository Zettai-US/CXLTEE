#include <stddef.h>
#include <stdint.h>

#include "admission.h"
#include "boot_progress.h"
#include "cc_responder.h"
#include "control_state.h"
#include "cc_session.h"
#include "cxltee_runtime_handoff.h"
#include "device_identity.h"
#include "gpu_profile.h"
#include "native_rm_binding.h"
#include "native_rm_reservation.h"
#include "producer_key.h"
#include "gv_settings.h"
#include "gv_verify.h"
#include "gv_x509.h"
#include "platform.h"
#include "td_profile.h"
#include "td_boot_ready.h"
#include "sb_attestation_transport.h"
#include "sb_cc_platform.h"
#include "sb_trust_mmio.h"
#include "spdm_chain.h"
#include "teardown.h"

#define RUNTIME_MAX_POLLS UINT32_C(1000000)
#define RUNTIME_SPDM_VERSION 0x11u
#define RUNTIME_GPU_SLOT 0u
#define RUNTIME_TD_MAX_EXCHANGES 64u
#define RUNTIME_ENROLL_MAX_EXCHANGES 64u

static volatile uint64_t runtime_canary = UINT64_C(0x43584c5452554e31);
static volatile uint64_t runtime_seen_security_version;

static cxltee_gpu_profile_t gpu_profile;
static gv_trust_anchor_t gpu_trust_anchor;
static sb_attestation_transport_t attestation_transport;
static sb_cc_platform_ctx_t platform_context;
static cc_platform_t cc_platform;
static cxltee_control_state_t control;
#define cc_session control.storage.gpu.requester
#define td_responder control.responder
#define evidence control.storage.gpu.evidence
static cxltee_device_identity_t device_identity;
static cxltee_spdm_chain_t parsed_chain;
static gv_ec_pubkey_t boot_gpu_leaf;
static int control_initialized;
static int signer_open;
static cxltee_teardown_t runtime_teardown;
static int runtime_teardown_initialized;
static cxltee_native_io_t native_io;
static int native_data_active;
static int runtime_handle_teardown(void);
static uint32_t runtime_public_phase;

static void runtime_progress(uint32_t phase)
{
    runtime_public_phase = phase;
    *(volatile uint32_t *)(uintptr_t)(CXLTEE_TRUST_BASE + UINT64_C(0x30)) =
        UINT32_C(0xb0000000) | phase;
    __asm__ volatile("fence iorw, iorw" ::: "memory");
}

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

static uint32_t teardown_read32(void *unused, uintptr_t address)
{
    (void)unused;
    return admission_read32(NULL, address);
}

static void __attribute__((noreturn)) teardown_write32(
    void *unused, uintptr_t address, uint32_t value)
{
    (void)unused;
    cxltee_teardown_ack_and_park(address, value);
}

static void teardown_revoke(void *unused)
{
    (void)unused;
    cxltee_runtime_revoke(&admission_io);
}

static void teardown_close_control(void *unused)
{
    (void)unused;
    native_data_active = 0;
    cxltee_runtime_clock_close();
    cxltee_control_close(&control);
    control_initialized = 0;
}

static void teardown_close_signer(void *unused)
{
    (void)unused;
    if (signer_open) {
        (void)sb_cc_platform_close_device_signer(&platform_context);
        signer_open = 0;
    }
}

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

static int runtime_teardown_cancel(void *unused)
{
    (void)unused;
    return cxltee_teardown_poll(&runtime_teardown) != CXLTEE_TEARDOWN_NONE;
}

static cc_status_t runtime_native_bind(void *ctx, cc_session_t *gpu,
    uint64_t cookie, uint64_t generation, uint64_t td_session,
    const uint8_t rm_keyout[32])
{
    if (ctx != &native_io || native_data_active || !generation ||
        generation > UINT32_MAX || !runtime_handle_teardown() ||
        !cxltee_runtime_waiting_for_native_rm(&admission_io))
        return CC_ERR_STATE;
    runtime_progress(CXLTEE_RUNTIME_NATIVE_BIND);
    cc_status_t status = cxltee_native_bind_rm_h2d(
        gpu, &native_io, cookie, generation, td_session, rm_keyout);
    if (status == CC_OK &&
        cxltee_runtime_activate_native(&admission_io, generation)) {
        native_data_active = 1;
        runtime_progress(CXLTEE_RUNTIME_NATIVE_BOUND);
        return CC_OK;
    }
    /* A failed bind has not yet set rm_service.native_bound, so its ordinary
     * close callback cannot be relied on to revoke a partly installed slot. */
    (void)cxltee_native_revoke(&native_io);
    cxltee_runtime_revoke(&admission_io);
    return status == CC_OK ? CC_ERR_STATE : status;
}

static void runtime_native_revoke(void *ctx)
{
    if (ctx == &native_io) {
        native_data_active = 0;
        (void)cxltee_native_revoke(&native_io);
        cxltee_runtime_revoke(&admission_io);
    }
}

static int runtime_native_state_valid(void)
{
    if (control.storage.gpu.rm_service.boot_only)
        return !native_data_active && cxltee_runtime_waiting_for_gpu(&admission_io);
    return native_data_active ? cxltee_runtime_native_active(&admission_io) :
        cxltee_runtime_waiting_for_native_rm(&admission_io);
}

static cc_status_t runtime_native_reserve(void *ctx,
    const td_rm_native_reservation_t *descriptor,uint64_t generation,
    uint64_t session)
{
    if(ctx!=&native_io || !native_data_active || !runtime_handle_teardown() ||
       !cxltee_runtime_native_active(&admission_io))
        return CC_ERR_STATE;
    runtime_progress(CXLTEE_RUNTIME_NATIVE_RESERVE);
    cc_status_t status=cxltee_native_reserve_rm(&td_responder,&native_io,descriptor,
                                               generation,session);
    if(status==CC_OK)runtime_progress(CXLTEE_RUNTIME_NATIVE_QUEUED);
    return status;
}

static cc_status_t runtime_native_result(void *ctx,uint64_t reservation,
    uint8_t *ready,uint8_t *success,uint8_t *error)
{
    if(ctx!=&native_io || !native_data_active || !runtime_handle_teardown() ||
       !cxltee_runtime_native_active(&admission_io))
        return CC_ERR_STATE;
    runtime_progress(CXLTEE_RUNTIME_NATIVE_QUERY);
    cc_status_t status=cxltee_native_result_rm(&native_io,reservation,ready,success,error);
    if(status==CC_OK)runtime_progress(*ready?CXLTEE_RUNTIME_NATIVE_RESULT:
                                           CXLTEE_RUNTIME_NATIVE_PENDING);
    return status;
}

static cc_status_t runtime_native_ack(void *ctx,uint64_t reservation)
{
    if(ctx!=&native_io || !native_data_active || !runtime_handle_teardown() ||
       !cxltee_runtime_native_active(&admission_io))
        return CC_ERR_STATE;
    runtime_progress(CXLTEE_RUNTIME_NATIVE_ACK);
    cc_status_t status=cxltee_native_ack_rm(&native_io,reservation);
    if(status==CC_OK)runtime_progress(CXLTEE_RUNTIME_NATIVE_ACKED);
    return status;
}

static int runtime_handle_teardown(void)
{
    cxltee_teardown_poll_result_t result;

    if (!runtime_teardown_initialized)
        return 1;
    result = cxltee_teardown_poll(&runtime_teardown);
    if (result == CXLTEE_TEARDOWN_REQUESTED) {
        (void)cxltee_teardown_quiesce_and_ack(
            &runtime_teardown, cxltee_teardown_epoch(&runtime_teardown));
        for (;;)
            __asm__ volatile("wfi");
    }
    return result == CXLTEE_TEARDOWN_NONE;
}

static int runtime_teardown_setup(void)
{
    cxltee_teardown_init(&runtime_teardown, teardown_read32,
                         teardown_write32, NULL);
    cxltee_teardown_set_close_callbacks(
        &runtime_teardown, teardown_revoke, teardown_close_control,
        NULL, teardown_close_signer, NULL);
    runtime_teardown_initialized = 1;

#define REGISTER_TEARDOWN_BUFFER(object) \
    cxltee_teardown_add_buffer(&runtime_teardown, &(object), sizeof(object))
    return REGISTER_TEARDOWN_BUFFER(gpu_profile) &&
           REGISTER_TEARDOWN_BUFFER(gpu_trust_anchor) &&
           REGISTER_TEARDOWN_BUFFER(attestation_transport) &&
           REGISTER_TEARDOWN_BUFFER(platform_context) &&
           REGISTER_TEARDOWN_BUFFER(cc_platform) &&
           REGISTER_TEARDOWN_BUFFER(control) &&
           REGISTER_TEARDOWN_BUFFER(native_io) &&
           REGISTER_TEARDOWN_BUFFER(device_identity) &&
           REGISTER_TEARDOWN_BUFFER(parsed_chain) &&
           REGISTER_TEARDOWN_BUFFER(boot_gpu_leaf) &&
           REGISTER_TEARDOWN_BUFFER(control_initialized) &&
           REGISTER_TEARDOWN_BUFFER(signer_open);
#undef REGISTER_TEARDOWN_BUFFER
}

static void __attribute__((noreturn)) runtime_fail(void)
{
    (void)runtime_handle_teardown();
    *(volatile uint32_t *)(uintptr_t)(CXLTEE_TRUST_BASE + UINT64_C(0x30)) =
        UINT32_C(0xbf000000) | runtime_public_phase;
    __asm__ volatile("fence iorw, iorw" ::: "memory");
    cxltee_runtime_revoke(&admission_io);
    cxltee_runtime_clock_close();
    cxltee_control_close(&control);
    if (signer_open)
        (void)sb_cc_platform_close_device_signer(&platform_context);
    secure_zero(&parsed_chain, sizeof parsed_chain);
    secure_zero(&boot_gpu_leaf, sizeof boot_gpu_leaf);
    cxltee_scrub_retired_stack(__stack_bottom);
    cxltee_runtime_force_fail();
    for (;;)
        __asm__ volatile("wfi");
}

static void runtime_safe_point(void)
{
    if (!runtime_handle_teardown())
        runtime_fail();
    if (control_initialized) {
        cc_status_t status = cxltee_control_poll(&control);
        cxltee_scrub_retired_stack(__stack_bottom);
        if (status != CC_OK)
            runtime_fail();
    }
}

static int runtime_td_random(void *ctx, uint8_t *out, size_t length)
{
    const cc_platform_t *platform = ctx;
    return platform->random(platform->ctx, out, length) == CC_OK;
}

static int runtime_td_clock(void *unused, uint64_t *lo,uint64_t *hi,uint64_t *ticks)
{
    (void)unused;
    return cxltee_runtime_clock_window(lo,hi,ticks);
}

static int runtime_counter(void *unused,uint64_t *ticks)
{
    (void)unused;
    /* Stage1 enables S-mode read-only cycle access. No WFI/suspend is allowed
     * while admitted. The signed deployment must match this fitted clock. */
    __asm__ volatile("rdcycle %0" : "=r"(*ticks) :: "memory");
    return runtime_handle_teardown();
}

/* Borrow only the time most recently sampled by complete TD admission. */
static void runtime_gpu_time(int upper)
{
    runtime_safe_point();
    uint64_t now = upper ? control.admission.last_unix_upper : control.admission.last_unix;
    if (upper) {
        /* Validate the GPU chain through the complete remaining TD lease.
         * Admission never renews this lease in the RM service loop. */
        uint64_t hz=cxltee_td_deployment.clock.minimum_hz;
        if (!hz) runtime_fail();
        uint64_t lease=control.admission.policy.lease_ticks;
        uint64_t remaining=lease/hz+(lease%hz!=0);
        if (now>UINT64_MAX-remaining) runtime_fail();
        now+=remaining;
    }
    uint64_t days = now / UINT64_C(86400) + UINT64_C(719528);
    /* Deferred measurement verification runs after boot-control handoff.
     * Polling above still validates the admitted TD lease in either phase;
     * the boot-only service has not granted native/data authorization. */
    if ((control.phase != CXLTEE_CONTROL_GPU &&
         !(control.phase == CXLTEE_CONTROL_RM && control.storage.gpu.rm_service.boot_only)) ||
        !now || days > UINT32_MAX)
        runtime_fail();
    gpu_profile.validation_days = (uint32_t)days;
    gpu_profile.validation_seconds = (uint32_t)(now % UINT64_C(86400));
}

static void runtime_wait_td_ready(const uint8_t identity[48],
                                  const td_admission_policy_t *policy)
{
    uint8_t ready[TD_BOOT_READY_BYTES], digest[48];
    uint32_t length = sizeof ready;
    if (!control_initialized || control.phase != CXLTEE_CONTROL_HANDSHAKE ||
        native_data_active || td_admission_policy_digest(policy, digest) != TD_ADMISSION_OK)
        runtime_fail();
    /* No data channel is admitted here. Wait for the VM/driver to exist before
     * starting any signed-time RTT. Teardown remains live during this idle
     * state. READY carries public bindings and grants no authority. */
    runtime_progress(CXLTEE_RUNTIME_WAIT_TD);
    for (;;) {
        runtime_safe_point();
        uint64_t status = attestation_transport.read64(attestation_transport.ctx,
                                                     SB_ATTEST_STATUS);
        if (status & (SB_ATTEST_STATUS_ERROR | SB_ATTEST_STATUS_D2H_PENDING))
            runtime_fail();
        if (status & SB_ATTEST_STATUS_H2D_PENDING)
            break;
    }
    if (sb_attestation_receive(&attestation_transport, ready, &length) != SB_ATTEST_OK ||
        !td_boot_ready_matches(ready, length, identity, digest))
        runtime_fail();
    secure_zero(ready, sizeof ready);
    secure_zero(digest, sizeof digest);
    runtime_progress(CXLTEE_RUNTIME_TD_READY);
}

/* Only public certificate-backed identity is cached. This runs during the
 * pre-GSP signed-time/FPGA-identity exchange. Actual current GPU evidence is
 * still fully validated before K1/native/channel authorization. */
static void runtime_verify_boot_gpu_identity(uint64_t unix_seconds)
{
    const uint8_t *certs[2 + CXLTEE_GPU_PROFILE_MAX_ISSUERS];
    size_t lengths[2 + CXLTEE_GPU_PROFILE_MAX_ISSUERS];
    uint64_t days = unix_seconds / UINT64_C(86400) + UINT64_C(719528);
    if (!unix_seconds || days > UINT32_MAX || gpu_profile.boot_cert_count != 2)
        runtime_fail();
    size_t count = 0;
    for (size_t i = 0; i < gpu_profile.boot_cert_count; ++i) {
        certs[count] = gpu_profile.boot_certs[i];
        lengths[count++] = gpu_profile.boot_cert_lens[i];
    }
    for (size_t i = 0; i < gpu_profile.issuer_count; ++i) {
        certs[count] = gpu_profile.issuers[i];
        lengths[count++] = gpu_profile.issuer_lens[i];
    }
    runtime_progress(CXLTEE_RUNTIME_GPU_BOOT_CERT_VERIFY);
    if (gv_x509_verify_chain(certs, lengths, count, &gpu_trust_anchor,
            (uint32_t)days, (uint32_t)(unix_seconds % UINT64_C(86400)),
            &boot_gpu_leaf) != GV_OK || boot_gpu_leaf.qlen != 97)
        runtime_fail();
    runtime_safe_point();
    cxltee_scrub_retired_stack(__stack_bottom);
}

static void runtime_td_enroll(const uint8_t identity[48])
{
    td_admission_policy_t td_policy;
    td_admission_services_t services = {runtime_td_random, NULL, &cc_platform, runtime_td_clock};
    uint64_t wall, upper, ticks;
    if (!cxltee_td_policy_load(&td_policy))
        runtime_fail();
    runtime_wait_td_ready(identity, &td_policy);
    if (!sb_attestation_transport_set_deadline(&attestation_transport,
            runtime_counter, NULL, cxltee_td_deployment.clock.max_roundtrip_ticks))
        runtime_fail();
    /* The independent counter now bounds each whole exchange. A short loop
     * count must not accidentally replace the signed deployment's time bound. */
    attestation_transport.max_polls = UINT32_MAX;
    if (!cxltee_runtime_clock_start(&cc_platform,identity,runtime_counter,NULL) ||
        !cxltee_runtime_clock_window(&wall,&upper,&ticks))
        runtime_fail();
    runtime_progress(CXLTEE_RUNTIME_CLOCK_READY);
    runtime_verify_boot_gpu_identity(wall);
    for (uint32_t exchange = 0; exchange < RUNTIME_TD_MAX_EXCHANGES &&
         td_responder.state != CC_RSP_ESTABLISHED; ++exchange) {
        uint32_t input_len = sizeof control.storage.enroll.input;
        size_t output_len = sizeof control.storage.enroll.output;
        runtime_safe_point();
        if (sb_attestation_receive(&attestation_transport,
                control.storage.enroll.input, &input_len) != SB_ATTEST_OK)
            runtime_fail();
        cc_status_t status = cc_responder_handle(&td_responder,
            control.storage.enroll.input, input_len,
            control.storage.enroll.output, &output_len);
        secure_zero(control.storage.enroll.input, sizeof control.storage.enroll.input);
        cxltee_scrub_retired_stack(__stack_bottom);
        if (status != CC_OK || !output_len ||
            sb_attestation_send(&attestation_transport, control.storage.enroll.output,
                                (uint32_t)output_len) != SB_ATTEST_OK)
            runtime_fail();
        secure_zero(control.storage.enroll.output, sizeof control.storage.enroll.output);
    }
    runtime_safe_point();
    if (cxltee_control_begin_enrollment(&control, &td_policy, &services, identity) != CC_OK)
        runtime_fail();
    secure_zero(&td_policy, sizeof td_policy);
    for (uint32_t exchange = 0; exchange < RUNTIME_ENROLL_MAX_EXCHANGES &&
         control.storage.enroll.context.phase != TD_ENROLL_ADMITTED; ++exchange) {
        uint32_t input_len = sizeof control.storage.enroll.input;
        size_t output_len = sizeof control.storage.enroll.output;
        runtime_safe_point();
        if (sb_attestation_receive(&attestation_transport,
                control.storage.enroll.input, &input_len) != SB_ATTEST_OK)
            runtime_fail();
        td_enroll_status_t status = td_enroll_handle(&control.storage.enroll.context,
            control.storage.enroll.input, input_len, control.storage.enroll.output, &output_len);
        secure_zero(control.storage.enroll.input, sizeof control.storage.enroll.input);
        cxltee_scrub_retired_stack(__stack_bottom);
        runtime_safe_point();
        if (status != TD_ENROLL_OK || !output_len ||
            sb_attestation_send(&attestation_transport, control.storage.enroll.output,
                                (uint32_t)output_len) != SB_ATTEST_OK)
            runtime_fail();
        secure_zero(control.storage.enroll.output, sizeof control.storage.enroll.output);
    }
    runtime_safe_point();
    /* Only after COMMIT ACK delivery do these buffers change ownership. */
    if (cxltee_control_enter_gpu(&control, &cc_platform,
                                 cc_platform.send_recv, cc_platform.ctx) != CC_OK)
        runtime_fail();
    runtime_progress(CXLTEE_RUNTIME_TD_ADMITTED);
    cxltee_scrub_retired_stack(__stack_bottom);
}

static cc_status_t runtime_authorize_gpu_report(const uint8_t *report,
    size_t report_len,const uint8_t nonce[32])
{
    gv_golden_set_t goldens;
    gv_evidence_t gpu_evidence;
    gv_policy_t policy;
    gv_claims_t claims;
    const char *failed_stage = NULL;
    if (!control.storage.gpu.rm_service.boot_only ||
        !cxltee_runtime_waiting_for_gpu(&admission_io))
        runtime_fail();
    runtime_progress(CXLTEE_RUNTIME_GPU_REPORT_VERIFY);
    runtime_gpu_time(0);
    runtime_progress(CXLTEE_RUNTIME_GPU_REPORT_TIME_READY);
    goldens.g = gpu_profile.goldens;
    goldens.n = gpu_profile.golden_count;
    gpu_evidence.report = report;
    gpu_evidence.report_len = report_len;
    gpu_evidence.certs = parsed_chain.certs;
    gpu_evidence.cert_lens = parsed_chain.cert_lens;
    gpu_evidence.n_certs = parsed_chain.n_certs;
    policy.settings = &GV_SETTINGS_BLACKWELL;
    policy.device_root = &gpu_trust_anchor;
    policy.goldens = &goldens;
    policy.nonce = nonce;
    policy.val_days = gpu_profile.validation_days;
    policy.val_seconds = gpu_profile.validation_seconds;

    if (gv_verify(&gpu_evidence, &policy, &claims, &failed_stage) != GV_OK)
        runtime_fail();

    /* GPU certificates must cover the UTC window AND the admitted TD lease. */
    runtime_progress(CXLTEE_RUNTIME_GPU_REPORT_CURRENT_VERIFIED);
    runtime_gpu_time(1);
    runtime_progress(CXLTEE_RUNTIME_GPU_REPORT_LEASE_VERIFY);
    policy.val_days = gpu_profile.validation_days;
    policy.val_seconds = gpu_profile.validation_seconds;
    if (gv_verify(&gpu_evidence, &policy, &claims, &failed_stage) != GV_OK)
        runtime_fail();

    /* Only the fresh verified report may grant hardware authorization.
     * Boot control keys alone never authorize the data plane. */
    runtime_progress(CXLTEE_RUNTIME_GPU_VERIFIED);
    runtime_safe_point();
    if (!cxltee_runtime_authorize_gpu(&admission_io, cc_session.session_id))
        runtime_fail();
    /* K1 is independent of GPU K2. Keep the native control path locked until
     * the authenticated TD ingress key is installed in its write-only vault. */
    if (cxltee_install_producer_key(&td_responder, &cc_platform,
                                    SB_CC_SLOT_PRODUCER_ACTIVE) != CC_OK)
        runtime_fail();
    cxltee_scrub_retired_stack(__stack_bottom);
    if (!cxltee_runtime_waiting_for_native_rm(&admission_io))
        runtime_fail();

    if (td_rm_server_complete_boot(&control.storage.gpu.rm_service) != CC_OK)
        runtime_fail();
    native_io = cxltee_native_riscv_io(NULL, RUNTIME_MAX_POLLS,
                                      runtime_teardown_cancel);
    if (td_rm_server_enable_native(&control.storage.gpu.rm_service,
                                   runtime_native_bind, runtime_native_revoke,
                                   &native_io) != CC_OK)
        runtime_fail();
    if (td_rm_server_enable_native_reservation(
            &control.storage.gpu.rm_service,runtime_native_reserve,
            runtime_native_result,runtime_native_ack) != CC_OK)
        runtime_fail();
    runtime_progress(CXLTEE_RUNTIME_RM_READY);
    return CC_OK;
}

/* Bind the live handshake to the certificate-backed deployment pin without
 * repeating expensive X.509 work inside GSP's bounded boot window. */
static cc_status_t runtime_verify_gpu_chain(void *unused,
    const uint8_t *spdm_chain, size_t spdm_chain_len, uint8_t public_key[97])
{
    (void)unused;
    gv_ec_pubkey_t session_leaf;
    runtime_gpu_time(0);
    runtime_progress(CXLTEE_RUNTIME_GPU_CERT_PARSE);
    if (!cxltee_spdm_chain_parse_nvidia_sha384(spdm_chain, spdm_chain_len,
                                               &parsed_chain) ||
        !cxltee_spdm_chain_add_issuers(&parsed_chain, gpu_profile.issuers,
                                      gpu_profile.issuer_lens,
                                      gpu_profile.issuer_count))
        return CC_ERR_VERIFY;
    /* The peer must use the previously root/time-validated deployment key.
     * The fresh chain is retained for the complete report verification after
     * GSP RPC starts; no data permission is granted by this comparison. */
    if (gv_x509_leaf_pubkey(parsed_chain.certs[0], parsed_chain.cert_lens[0],
                           &session_leaf) != GV_OK || session_leaf.qlen != 97 ||
        boot_gpu_leaf.qlen != 97)
        return CC_ERR_VERIFY;
    uint8_t difference = 0;
    for (size_t i = 0; i < 97; ++i)
        difference |= session_leaf.q[i] ^ boot_gpu_leaf.q[i];
    if (difference) return CC_ERR_VERIFY;
    for (size_t i = 0; i < 97; ++i) public_key[i] = session_leaf.q[i];
    runtime_progress(CXLTEE_RUNTIME_GPU_PEER_AUTH);
    return CC_OK;
}

void __attribute__((noreturn)) runtime_main(
    const cxltee_runtime_handoff_t *handoff)
{
    runtime_progress(CXLTEE_RUNTIME_ENTER);
    if (!runtime_teardown_setup())
        runtime_fail();
    runtime_safe_point();
    if (handoff == NULL || handoff->magic != CXLTEE_HANDOFF_MAGIC ||
        handoff->version != CXLTEE_HANDOFF_VERSION ||
        handoff->security_version == 0u ||
        !measurement_is_nonzero(handoff->runtime_measurement) ||
        runtime_canary != UINT64_C(0x43584c5452554e31))
        runtime_fail();

    /* A runtime signed for one authority profile must not run under the other. */
    uint32_t root_state = admission_read32(NULL, CXLTEE_TRUST_BASE + SB_TRUST_STATUS);
    if (((root_state & SB_TRUST_STATUS_MANAGED_DEPLOYMENT) != 0u) !=
        (CXLTEE_MANAGED_DEPLOYMENT != 0))
        runtime_fail();

    runtime_seen_security_version = handoff->security_version;
    __asm__ volatile("fence rw, rw" ::: "memory");

    /* No deployment root or no independently audited RIM means no GPU trust.
     * The checked-in profile intentionally fails here before any session. */
    runtime_progress(CXLTEE_RUNTIME_GPU_POLICY);
    runtime_safe_point();
    if (!cxltee_gpu_profile_load(&gpu_profile) ||
        !cxltee_gpu_profile_validate(&gpu_profile) ||
        gv_x509_build_ta(gpu_profile.root_der, gpu_profile.root_der_len,
                         &gpu_trust_anchor) != GV_OK)
        runtime_fail();

    sb_attestation_transport_init_mmio(&attestation_transport,
                                       (uintptr_t)CXLTEE_ATTESTATION_BASE,
                                       RUNTIME_MAX_POLLS);
    sb_attestation_transport_set_cancel(
        &attestation_transport, runtime_teardown_cancel, NULL);
    platform_context.attestation = &attestation_transport;
    sb_cc_platform_set_sdm_rng_mmio(&platform_context,
                                    (uintptr_t)CXLTEE_SDM_MAILBOX_BASE,
                                    RUNTIME_MAX_POLLS);
    sb_sdm_mailbox_set_cancel(&platform_context.sdm_rng,
                              runtime_teardown_cancel, NULL);
    sb_cc_platform_set_trust_mmio(&platform_context,
                                  (uintptr_t)CXLTEE_TRUST_BASE,
                                  RUNTIME_MAX_POLLS);
    runtime_safe_point();
    runtime_progress(CXLTEE_RUNTIME_IDENTITY_OPEN);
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
    runtime_progress(CXLTEE_RUNTIME_IDENTITY_OPENED);
    runtime_safe_point();
    if (sb_cc_platform_bind(&cc_platform, &platform_context) != CC_OK ||
        cxltee_control_init(&control, &cc_platform,
                            device_identity.spdm_cert_chain,
                            device_identity.spdm_cert_chain_len) != CC_OK)
        runtime_fail();
    control_initialized = 1;
    runtime_td_enroll(handoff->runtime_measurement);

    runtime_safe_point();
    runtime_progress(CXLTEE_RUNTIME_GPU_SESSION);
    /* Complete the ephemeral handshake inside the responder's boot window.
     * FINISH alone grants no application traffic or RM key release. Bind its
     * retained signed transcript to the prevalidated deployment key below,
     * before deriving or delivering even boot-control keys. */
    if (cc_session_open(&cc_session, RUNTIME_SPDM_VERSION,
                         CC_SPDM_HASH_SHA_384, RUNTIME_GPU_SLOT) != CC_OK)
        runtime_fail();
    runtime_progress(CXLTEE_RUNTIME_GPU_KEYED);
    uint8_t session_leaf[97];
    if (runtime_verify_gpu_chain(NULL, cc_session.cert_chain,
            cc_session.cert_chain_len, session_leaf) != CC_OK ||
        cc_session_authenticate_peer_p384(&cc_session, session_leaf,
                                          sizeof session_leaf) != CC_OK)
        runtime_fail();
    secure_zero(session_leaf, sizeof session_leaf);
    /* GSP needs its control keys to finish booting before its RPC transport
     * can serve measurements. Keep every data gate closed during this phase. */
    runtime_progress(CXLTEE_RUNTIME_RM_KEYS);
    cc_status_t derive_status = cc_session_rm_start(&cc_session);
    cxltee_scrub_retired_stack(__stack_bottom);
    if (derive_status != CC_OK || !cxltee_runtime_waiting_for_gpu(&admission_io))
        runtime_fail();
    runtime_safe_point();
    secure_zero(evidence, sizeof evidence);
    if (cxltee_control_start_rm_boot(&control) != CC_OK)
        runtime_fail();
    if (td_gpu_relay_handoff_boot(&control.storage.gpu.relay) != CC_OK)
        runtime_fail();
    if (td_gpu_maintenance_server_init_boot(&control.storage.gpu.maintenance,
            &control.storage.gpu.rm_service, &control.storage.gpu.relay,
            evidence, sizeof evidence, runtime_authorize_gpu_report) != CC_OK)
        runtime_fail();
    cxltee_scrub_retired_stack(__stack_bottom);
    runtime_progress(CXLTEE_RUNTIME_GPU_BOOT_KEYS);
    for (;;) {
        runtime_safe_point();
        if (!runtime_native_state_valid())
            runtime_fail();
        /* safe_point checked the authenticated TD deadline before renewal.
         * A stalled/busy control path cannot extend the hardware lease. */
        if (native_data_active && !cxltee_runtime_refresh_native(&admission_io))
            runtime_fail();
        uint64_t mailbox = attestation_transport.read64(attestation_transport.ctx,
                                                        SB_ATTEST_STATUS);
        if ((mailbox & SB_ATTEST_STATUS_ERROR) != 0)
            runtime_fail();
        if ((mailbox & SB_ATTEST_STATUS_H2D_PENDING) == 0) {
            __asm__ volatile("nop");
            continue;
        }
        uint32_t input_len = TD_RM_RESERVE_REQUEST_RECORD_BYTES;
        size_t output_len = sizeof control.storage.gpu.tx;
        if (sb_attestation_receive(&attestation_transport, control.storage.gpu.rx,
                                   &input_len) != SB_ATTEST_OK)
            runtime_fail();
        runtime_safe_point();
        cc_status_t status;
        if (input_len == TD_GPU_MAINT_REQUEST_BYTES) {
            if (control.storage.gpu.rm_service.boot_only)
                runtime_progress(CXLTEE_RUNTIME_GPU_ATTEST);
            status = td_gpu_maintenance_handle(&control.storage.gpu.maintenance,
                control.storage.gpu.rx, input_len, control.storage.gpu.tx, &output_len);
        } else {
            if (!td_gpu_maintenance_idle(&control.storage.gpu.maintenance))
                runtime_fail();
            status = td_rm_server_handle(&control.storage.gpu.rm_service,
                control.storage.gpu.rx, input_len, control.storage.gpu.tx, &output_len);
        }
        secure_zero(control.storage.gpu.rx, sizeof control.storage.gpu.rx);
        cxltee_scrub_retired_stack(__stack_bottom);
        runtime_safe_point();
        if (status != CC_OK || !output_len ||
            !runtime_native_state_valid() ||
            sb_attestation_send(&attestation_transport, control.storage.gpu.tx,
                                (uint32_t)output_len) != SB_ATTEST_OK)
            runtime_fail();
        secure_zero(control.storage.gpu.tx, sizeof control.storage.gpu.tx);
    }
}
