#ifndef CXLTEE_SB_ATTESTATION_TRANSPORT_H
#define CXLTEE_SB_ATTESTATION_TRANSPORT_H

#include <stdint.h>

#define SB_ATTEST_MAX_MESSAGE          3840u

/* Rocket view: reads are H2D, writes are D2H. */
#define SB_ATTEST_RX_LEN               0x0f00u
#define SB_ATTEST_RX_PENDING           0x0f08u
#define SB_ATTEST_RX_CONSUME           0x0f10u
#define SB_ATTEST_TX_LEN               0x0f18u
#define SB_ATTEST_TX_SUBMIT            0x0f20u
#define SB_ATTEST_STATUS               0x0ff0u

#define SB_ATTEST_STATUS_H2D_PENDING   (UINT64_C(1) << 0)
#define SB_ATTEST_STATUS_D2H_PENDING   (UINT64_C(1) << 1)
#define SB_ATTEST_STATUS_ERROR         (UINT64_C(1) << 2)

typedef uint64_t (*sb_attestation_read64_fn)(void *ctx, uint32_t offset);
typedef void (*sb_attestation_write64_fn)(void *ctx, uint32_t offset,
                                          uint64_t value);
typedef void (*sb_attestation_relax_fn)(void *ctx);

typedef struct {
    sb_attestation_read64_fn read64;
    sb_attestation_write64_fn write64;
    sb_attestation_relax_fn relax;
    void *ctx;
    uint32_t max_polls;
} sb_attestation_transport_t;

typedef enum {
    SB_ATTEST_OK = 0,
    SB_ATTEST_ARGUMENT = -1,
    SB_ATTEST_BUSY = -2,
    SB_ATTEST_TIMEOUT = -3,
    SB_ATTEST_HW_ERROR = -4,
    SB_ATTEST_RESPONSE_SIZE = -5
} sb_attestation_result_t;

/* Configure direct volatile-MMIO access for the Rocket deployment. */
void sb_attestation_transport_init_mmio(sb_attestation_transport_t *transport,
                                        uintptr_t base,
                                        uint32_t max_polls);

/*
 * Publish one opaque request and wait for one opaque response. The courier is
 * untrusted: authentication, ordering, and transcript binding remain SPDM's
 * responsibility. On every failure, the caller's response capacity is wiped
 * and *response_len becomes zero.
 */
sb_attestation_result_t sb_attestation_send_recv(
    const sb_attestation_transport_t *transport,
    const uint8_t *request,
    uint32_t request_len,
    uint8_t *response,
    uint32_t *response_len);

#endif
