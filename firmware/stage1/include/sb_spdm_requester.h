#ifndef CXLTEE_SB_SPDM_REQUESTER_H
#define CXLTEE_SB_SPDM_REQUESTER_H

#include <stddef.h>
#include <stdint.h>

#define SB_SPDM_REQUESTER_VCA_MAX          512u
#define SB_SPDM_REQUESTER_CERT_MAX        8192u
#define SB_SPDM_REQUESTER_RESPONSE_MAX    4092u
#define SB_SPDM_REQUESTER_CERT_CHUNK      3000u
#define SB_SPDM_REQUESTER_NONCE_SIZE      32u
#define SB_SPDM_REQUESTER_DIGEST_SIZE     48u
#define SB_SPDM_REQUESTER_MEAS_REQUEST_SIZE 37u

typedef int (*sb_spdm_requester_send_recv_fn)(
    void *ctx, const uint8_t *request, size_t request_length,
    uint8_t *response, size_t *response_length);

typedef int (*sb_spdm_requester_random_fn)(
    void *ctx, uint8_t *output, size_t output_length);

typedef struct {
    sb_spdm_requester_send_recv_fn send_recv;
    sb_spdm_requester_random_fn random;
    void *ctx;
} sb_spdm_requester_platform_t;

typedef enum {
    SB_SPDM_REQUESTER_OK = 0,
    SB_SPDM_REQUESTER_ARGUMENT,
    SB_SPDM_REQUESTER_TRANSPORT,
    SB_SPDM_REQUESTER_ENTROPY,
    SB_SPDM_REQUESTER_VERSION,
    SB_SPDM_REQUESTER_CAPABILITIES,
    SB_SPDM_REQUESTER_ALGORITHMS,
    SB_SPDM_REQUESTER_DIGESTS,
    SB_SPDM_REQUESTER_CERTIFICATE,
    SB_SPDM_REQUESTER_MEASUREMENTS,
    SB_SPDM_REQUESTER_CAPACITY
} sb_spdm_requester_status_t;

/*
 * Caller-owned memory.  Keeping the large peer-controlled messages out of the
 * Rocket stack makes the maximum memory cost explicit and link-map visible.
 */
typedef struct {
    uint8_t vca[SB_SPDM_REQUESTER_VCA_MAX];
    size_t vca_length;
    uint8_t certificate_chain[SB_SPDM_REQUESTER_CERT_MAX];
    size_t certificate_chain_length;
    uint8_t measurement_request[SB_SPDM_REQUESTER_MEAS_REQUEST_SIZE];
    size_t measurement_request_length;
    uint8_t measurement_response[SB_SPDM_REQUESTER_RESPONSE_MAX];
    size_t measurement_response_length;
    uint8_t response[SB_SPDM_REQUESTER_RESPONSE_MAX];
} sb_spdm_requester_workspace_t;

/*
 * Acquire the exact SPDM 1.2 evidence needed by the SDM root gate:
 * VCA transcript, slot-0 certificate chain, and a fresh signed all-
 * measurements transaction.  This function validates negotiation, framing,
 * chunk continuity, and the DIGESTS-to-certificate binding.  X.509 and the
 * measurement signature are intentionally verified by the next composition
 * layer, after this untrusted-byte acquisition succeeds.
 */
sb_spdm_requester_status_t sb_spdm_requester_acquire(
    const sb_spdm_requester_platform_t *platform,
    sb_spdm_requester_workspace_t *workspace);

#endif
