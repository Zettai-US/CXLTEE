#ifndef CXLTEE_SB_ATTESTATION_TRANSPORT_H
#define CXLTEE_SB_ATTESTATION_TRANSPORT_H

#include <stdint.h>

#define SB_ATTEST_FRAME_BYTES          3840u
#define SB_ATTEST_MAX_MESSAGE          8192u

/* Rocket view: reads are H2D, writes are D2H. */
#define SB_ATTEST_RX_LEN               0x0f00u
#define SB_ATTEST_RX_PENDING           0x0f08u
#define SB_ATTEST_RX_CONSUME           0x0f10u
#define SB_ATTEST_TX_LEN               0x0f18u
#define SB_ATTEST_TX_SUBMIT            0x0f20u
#define SB_ATTEST_RX_OFFSET            0x0f28u
#define SB_ATTEST_RX_TOTAL             0x0f30u
#define SB_ATTEST_RX_FLAGS             0x0f38u
#define SB_ATTEST_TX_OFFSET            0x0f40u
#define SB_ATTEST_TX_TOTAL             0x0f48u
#define SB_ATTEST_TX_FLAGS             0x0f50u
#define SB_ATTEST_STATUS               0x0ff0u

#define SB_ATTEST_STATUS_H2D_PENDING   (UINT64_C(1) << 0)
#define SB_ATTEST_STATUS_D2H_PENDING   (UINT64_C(1) << 1)
#define SB_ATTEST_STATUS_ERROR         (UINT64_C(1) << 2)
#define SB_ATTEST_FRAME_FIRST          (UINT64_C(1) << 0)
#define SB_ATTEST_FRAME_LAST           (UINT64_C(1) << 1)

typedef uint64_t (*sb_attestation_read64_fn)(void *ctx, uint32_t offset);
typedef void (*sb_attestation_write64_fn)(void *ctx, uint32_t offset,
                                          uint64_t value);
typedef void (*sb_attestation_relax_fn)(void *ctx);
typedef int (*sb_attestation_cancel_fn)(void *ctx);
typedef int (*sb_attestation_counter_fn)(void *ctx, uint64_t *ticks);

typedef struct {
    sb_attestation_read64_fn read64;
    sb_attestation_write64_fn write64;
    sb_attestation_relax_fn relax;
    void *ctx;
    uint32_t max_polls;
    sb_attestation_cancel_fn cancel;
    void *cancel_ctx;
    sb_attestation_counter_fn counter;
    void *counter_ctx;
    uint64_t timeout_ticks;
} sb_attestation_transport_t;

typedef enum {
    SB_ATTEST_OK = 0,
    SB_ATTEST_ARGUMENT = -1,
    SB_ATTEST_BUSY = -2,
    SB_ATTEST_TIMEOUT = -3,
    SB_ATTEST_HW_ERROR = -4,
    SB_ATTEST_RESPONSE_SIZE = -5,
    SB_ATTEST_CANCELLED = -6
} sb_attestation_result_t;

/* Configure direct volatile-MMIO access for the Rocket deployment. */
void sb_attestation_transport_init_mmio(sb_attestation_transport_t *transport,
                                        uintptr_t base,
                                        uint32_t max_polls);
void sb_attestation_transport_set_cancel(
    sb_attestation_transport_t *transport,
    sb_attestation_cancel_fn cancel,
    void *cancel_ctx);

/* Optional independent hardware-counter bound for one complete logical
 * exchange, including all frames and copies. Legacy callers retain their
 * poll bound. Counter failure/rollback is terminal for this operation. */
int sb_attestation_transport_set_deadline(sb_attestation_transport_t *transport,
    sb_attestation_counter_fn counter, void *ctx, uint64_t timeout_ticks);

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

/* Responder-side primitives deliberately split receive from send: protocol
 * logic must inspect the request before it can construct its response. */
sb_attestation_result_t sb_attestation_receive(
    const sb_attestation_transport_t *transport,
    uint8_t *request,
    uint32_t *request_len);

sb_attestation_result_t sb_attestation_send(
    const sb_attestation_transport_t *transport,
    const uint8_t *response,
    uint32_t response_len);

/* Compatibility convenience for callers with an already-computed response. */
sb_attestation_result_t sb_attestation_recv_send(
    const sb_attestation_transport_t *transport,
    uint8_t *request,
    uint32_t *request_len,
    const uint8_t *response,
    uint32_t response_len);

#endif
