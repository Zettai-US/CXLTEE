#include "sb_sdm_root_verify.h"

#include "sb_sdm_rng.h"
#include "sb_spdm_cert_chain.h"
#include "sb_spdm_measurement_auth.h"

#include <stdint.h>
#include <stdio.h>
#include <string.h>

typedef enum {
    FAIL_NONE = 0,
    FAIL_ACQUIRE,
    FAIL_CERTIFICATE,
    FAIL_SIGNATURE,
    FAIL_BIND
} fail_at_t;

static fail_at_t fail_at;
static unsigned calls;
static unsigned tests_run;
static unsigned tests_failed;

static void expect(int condition, const char *label)
{
    ++tests_run;
    if (!condition) {
        ++tests_failed;
        fprintf(stderr, "FAIL: %s\n", label);
    } else {
        printf("PASS: %s\n", label);
    }
}

static int zero_bytes(const void *memory, size_t length)
{
    const uint8_t *bytes = memory;
    uint8_t value = 0;
    for (size_t i = 0; i < length; ++i)
        value |= bytes[i];
    return value == 0u;
}

sb_spdm_requester_status_t sb_spdm_requester_acquire(
    const sb_spdm_requester_platform_t *platform,
    sb_spdm_requester_workspace_t *workspace)
{
    (void)platform;
    ++calls;
    if (fail_at == FAIL_ACQUIRE)
        return SB_SPDM_REQUESTER_TRANSPORT;
    workspace->vca_length = 4;
    workspace->certificate_chain_length = 8;
    workspace->measurement_request_length = 37;
    workspace->measurement_response_length = 16;
    workspace->measurement_response[8] = 0x5a;
    return SB_SPDM_REQUESTER_OK;
}

sb_spdm_cert_status_t sb_spdm_cert_chain_verify_sdm(
    const uint8_t *chain, size_t chain_length,
    const uint8_t *root_der, size_t root_der_length,
    uint32_t validation_days, uint32_t validation_seconds,
    uint8_t leaf_public_key[SB_SPDM_CERT_P384_PUBLIC_KEY_SIZE])
{
    (void)chain; (void)chain_length; (void)root_der; (void)root_der_length;
    (void)validation_days; (void)validation_seconds;
    ++calls;
    if (fail_at == FAIL_CERTIFICATE)
        return SB_SPDM_CERT_CHAIN;
    memset(leaf_public_key, 0x11, SB_SPDM_CERT_P384_PUBLIC_KEY_SIZE);
    leaf_public_key[0] = 4;
    return SB_SPDM_CERT_OK;
}

sb_spdm_measurement_auth_status_t sb_spdm_measurement_authenticate(
    const uint8_t *vca, size_t vca_length,
    const uint8_t *request, size_t request_length,
    const uint8_t *response, size_t response_length,
    const uint8_t public_key[SB_SPDM_P384_PUBLIC_KEY_SIZE],
    sb_spdm_measurement_view_t *view)
{
    (void)vca; (void)vca_length; (void)request; (void)request_length;
    (void)response_length; (void)public_key;
    ++calls;
    if (fail_at == FAIL_SIGNATURE)
        return SB_SPDM_MEAS_AUTH_SIGNATURE;
    view->record = response + 8;
    view->record_length = 1;
    return SB_SPDM_MEAS_AUTH_OK;
}

sb_sdm_root_status_t sb_sdm_root_bind_measurements(
    const sb_sdm_authenticated_measurements_t *authenticated,
    sb_sdm_root_evidence_t *evidence)
{
    ++calls;
    if (fail_at == FAIL_BIND)
        return SB_SDM_ROOT_POLICY;
    if (!authenticated->certificate_chain_valid ||
        !authenticated->lifecycle_valid ||
        !authenticated->measurement_signature_valid ||
        !authenticated->fresh_nonce_valid || authenticated->record[0] != 0x5a)
        return SB_SDM_ROOT_UNVERIFIED;
    memset(evidence, 0x22, sizeof *evidence);
    evidence->policy = 7;
    return SB_SDM_ROOT_OK;
}

sb_sdm_spdm_status_t sb_sdm_spdm_send_recv(
    sb_sdm_spdm_transport_t *transport,
    const uint8_t *request, size_t request_length,
    uint8_t *response, size_t *response_length)
{
    (void)transport; (void)request; (void)request_length;
    (void)response; (void)response_length;
    return SB_SDM_SPDM_OK;
}

int sb_sdm_rng_read(void *ctx, uint8_t *output, size_t requested,
                    size_t *produced)
{
    (void)ctx;
    memset(output, 0x33, requested);
    *produced = requested;
    return 0;
}

static sb_sdm_root_status_t run(fail_at_t fault,
                                sb_sdm_root_evidence_t *evidence)
{
    static const uint8_t root_der[] = {0x30, 0x00};
    static const sb_sdm_measurement_policy_t policy = {
        {0}, {0xff, 0, 0, 0, 0, 0, 0, 0}
    };
    sb_sdm_root_profile_t profile = {
        root_der, sizeof root_der, policy, 739768u, 0u
    };
    sb_spdm_requester_workspace_t workspace;
    sb_sdm_spdm_transport_t transport;
    sb_sdm_mailbox_t mailbox;
    memset(&transport, 0, sizeof transport);
    memset(&mailbox, 0, sizeof mailbox);
    transport.mailbox = &mailbox;
    fail_at = fault;
    calls = 0;
    return sb_sdm_root_verify_profile(&transport, &profile, &workspace,
                                      evidence);
}

int main(void)
{
    sb_sdm_root_evidence_t evidence;
    sb_sdm_root_profile_t profile;

    memset(&evidence, 0xa5, sizeof evidence);
    expect(run(FAIL_NONE, &evidence) == SB_SDM_ROOT_OK && calls == 4 &&
               evidence.policy == 7,
           "acquire-chain-signature-policy composition succeeds");
    memset(&evidence, 0xa5, sizeof evidence);
    expect(run(FAIL_ACQUIRE, &evidence) == SB_SDM_ROOT_TRANSPORT &&
               zero_bytes(&evidence, sizeof evidence),
           "transport failure clears root evidence");
    memset(&evidence, 0xa5, sizeof evidence);
    expect(run(FAIL_CERTIFICATE, &evidence) == SB_SDM_ROOT_CERTIFICATE &&
               calls == 2 && zero_bytes(&evidence, sizeof evidence),
           "certificate failure stops before signature verification");
    memset(&evidence, 0xa5, sizeof evidence);
    expect(run(FAIL_SIGNATURE, &evidence) == SB_SDM_ROOT_SIGNATURE &&
               calls == 3 && zero_bytes(&evidence, sizeof evidence),
           "measurement signature failure stops before policy binding");
    memset(&evidence, 0xa5, sizeof evidence);
    expect(run(FAIL_BIND, &evidence) == SB_SDM_ROOT_POLICY && calls == 4 &&
               zero_bytes(&evidence, sizeof evidence),
           "policy failure clears root evidence");

    memset(&profile, 0xa5, sizeof profile);
    expect(sb_sdm_root_load_profile(&profile) != 0 &&
               zero_bytes(&profile, sizeof profile),
           "default image has no implicit SDM root trust anchor");

    if (tests_failed != 0) {
        fprintf(stderr, "%u/%u tests failed\n", tests_failed, tests_run);
        return 1;
    }
    printf("ALL sb_sdm_root_verify TESTS PASSED (%u checks)\n", tests_run);
    return 0;
}
