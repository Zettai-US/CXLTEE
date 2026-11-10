#include "sb_sdm_root_verify.h"

#include "sb_sdm_rng.h"
#include "sb_spdm_cert_chain.h"
#include "sb_spdm_measurement_auth.h"

#include <stddef.h>
#include <stdint.h>

typedef struct {
    sb_sdm_spdm_transport_t *transport;
} requester_adapter_t;

static void secure_clear(void *memory, size_t length)
{
    volatile uint8_t *bytes = (volatile uint8_t *)memory;
    while (length-- != 0u)
        *bytes++ = 0u;
}

static int requester_send_recv(void *ctx,
                               const uint8_t *request,
                               size_t request_length,
                               uint8_t *response,
                               size_t *response_length)
{
    requester_adapter_t *adapter = (requester_adapter_t *)ctx;
    return sb_sdm_spdm_send_recv(adapter->transport, request, request_length,
                                 response, response_length) == SB_SDM_SPDM_OK
               ? 0
               : -1;
}

static int requester_random(void *ctx, uint8_t *output, size_t output_length)
{
    requester_adapter_t *adapter = (requester_adapter_t *)ctx;
    size_t produced = 0u;

    if (adapter->transport == NULL || adapter->transport->mailbox == NULL ||
        sb_sdm_rng_read(adapter->transport->mailbox, output, output_length,
                        &produced) != 0 || produced != output_length) {
        secure_clear(output, output_length);
        return -1;
    }
    return 0;
}

static sb_sdm_root_status_t clear_and_return(
    sb_spdm_requester_workspace_t *workspace,
    uint8_t leaf_public_key[SB_SPDM_CERT_P384_PUBLIC_KEY_SIZE],
    sb_sdm_root_evidence_t *evidence,
    sb_sdm_root_status_t status)
{
    if (workspace != NULL)
        secure_clear(workspace, sizeof *workspace);
    if (leaf_public_key != NULL)
        secure_clear(leaf_public_key, SB_SPDM_CERT_P384_PUBLIC_KEY_SIZE);
    if (evidence != NULL && status != SB_SDM_ROOT_OK)
        secure_clear(evidence, sizeof *evidence);
    return status;
}

int __attribute__((weak)) sb_sdm_root_load_profile(
    sb_sdm_root_profile_t *profile)
{
    if (profile != NULL)
        secure_clear(profile, sizeof *profile);
    return -1;
}

sb_sdm_root_status_t sb_sdm_root_verify_profile(
    sb_sdm_spdm_transport_t *transport,
    const sb_sdm_root_profile_t *profile,
    sb_spdm_requester_workspace_t *workspace,
    sb_sdm_root_evidence_t *evidence)
{
    requester_adapter_t adapter;
    sb_spdm_requester_platform_t platform;
    sb_spdm_requester_status_t acquire_status;
    sb_spdm_cert_status_t certificate_status;
    sb_spdm_measurement_auth_status_t signature_status;
    sb_spdm_measurement_view_t measurement_view;
    sb_sdm_authenticated_measurements_t authenticated;
    sb_sdm_root_status_t bind_status;
    uint8_t leaf_public_key[SB_SPDM_CERT_P384_PUBLIC_KEY_SIZE];

    if (evidence != NULL)
        secure_clear(evidence, sizeof *evidence);
    if (transport == NULL || transport->mailbox == NULL || profile == NULL ||
        workspace == NULL || evidence == NULL)
        return SB_SDM_ROOT_ARGUMENT;
    if (profile->root_der == NULL || profile->root_der_length == 0u)
        return SB_SDM_ROOT_PROVISIONING;

    secure_clear(workspace, sizeof *workspace);
    secure_clear(leaf_public_key, sizeof leaf_public_key);
    secure_clear(&measurement_view, sizeof measurement_view);
    secure_clear(&authenticated, sizeof authenticated);

    adapter.transport = transport;
    platform.send_recv = requester_send_recv;
    platform.random = requester_random;
    platform.ctx = &adapter;
    acquire_status = sb_spdm_requester_acquire(&platform, workspace);
    if (acquire_status != SB_SPDM_REQUESTER_OK) {
        sb_sdm_root_status_t mapped =
            acquire_status == SB_SPDM_REQUESTER_TRANSPORT
                ? SB_SDM_ROOT_TRANSPORT
                : (acquire_status == SB_SPDM_REQUESTER_ARGUMENT
                       ? SB_SDM_ROOT_ARGUMENT
                       : SB_SDM_ROOT_FORMAT);
        return clear_and_return(workspace, leaf_public_key, evidence, mapped);
    }

    certificate_status = sb_spdm_cert_chain_verify_sdm(
        workspace->certificate_chain, workspace->certificate_chain_length,
        profile->root_der, profile->root_der_length,
        profile->validation_days, profile->validation_seconds,
        leaf_public_key);
    if (certificate_status != SB_SPDM_CERT_OK) {
        return clear_and_return(workspace, leaf_public_key, evidence,
                                SB_SDM_ROOT_CERTIFICATE);
    }

    signature_status = sb_spdm_measurement_authenticate(
        workspace->vca, workspace->vca_length,
        workspace->measurement_request, workspace->measurement_request_length,
        workspace->measurement_response,
        workspace->measurement_response_length, leaf_public_key,
        &measurement_view);
    if (signature_status != SB_SPDM_MEAS_AUTH_OK) {
        return clear_and_return(workspace, leaf_public_key, evidence,
                                SB_SDM_ROOT_SIGNATURE);
    }

    authenticated.certificate_chain_valid = 1;
    authenticated.lifecycle_valid = 1;
    authenticated.measurement_signature_valid = 1;
    /* The signed transcript contains the nonce generated after negotiation. */
    authenticated.fresh_nonce_valid = 1;
    authenticated.record = measurement_view.record;
    authenticated.record_length = measurement_view.record_length;
    authenticated.policy = &profile->measurement_policy;
    bind_status = sb_sdm_root_bind_measurements(&authenticated, evidence);
    if (bind_status != SB_SDM_ROOT_OK)
        return clear_and_return(workspace, leaf_public_key, evidence,
                                bind_status);

    return clear_and_return(workspace, leaf_public_key, evidence,
                            SB_SDM_ROOT_OK);
}

sb_sdm_root_status_t __attribute__((noinline)) sb_sdm_root_verify(
    sb_sdm_spdm_transport_t *transport,
    sb_sdm_root_evidence_t *evidence)
{
    static sb_spdm_requester_workspace_t workspace;
    sb_sdm_root_profile_t profile;
    sb_sdm_root_status_t status;

    if (evidence == NULL || transport == NULL)
        return SB_SDM_ROOT_ARGUMENT;
    secure_clear(evidence, sizeof *evidence);
    secure_clear(&profile, sizeof profile);
    if (sb_sdm_root_load_profile(&profile) != 0) {
        secure_clear(&profile, sizeof profile);
        return SB_SDM_ROOT_PROVISIONING;
    }
    status = sb_sdm_root_verify_profile(transport, &profile, &workspace,
                                        evidence);
    secure_clear(&profile, sizeof profile);
    return status;
}
