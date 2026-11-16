/* SPDX-License-Identifier: MIT */
#ifndef CXLTEE_MAILBOX_TRANSPORT_H
#define CXLTEE_MAILBOX_TRANSPORT_H
#ifdef __KERNEL__
#include <linux/types.h>
typedef u64 ctmb_u64;
typedef u32 ctmb_u32;
typedef u8 ctmb_u8;
#else
#include <stddef.h>
#include <stdint.h>
typedef uint64_t ctmb_u64;
typedef uint32_t ctmb_u32;
typedef uint8_t ctmb_u8;
#endif

#define CTMB_FRAME 3840u
#define CTMB_MAX_MESSAGE 8192u
#define CTMB_PAGE_SIZE 4096u
#define CTMB_BAR_OFFSET 0x2000u
#define CTMB_MAX_TIMEOUT_MS 30000u
#define CTMB_MAX_TIMEOUT_NS (30000000000ULL)
#define CTMB_REQ_LEN 0xf00u
#define CTMB_REQ_SUBMIT 0xf08u
#define CTMB_RESP_LEN 0xf10u
#define CTMB_RESP_PENDING 0xf18u
#define CTMB_RESP_CONSUME 0xf20u
#define CTMB_REQ_OFFSET 0xf28u
#define CTMB_REQ_TOTAL 0xf30u
#define CTMB_REQ_FLAGS 0xf38u
#define CTMB_RESP_OFFSET 0xf40u
#define CTMB_RESP_TOTAL 0xf48u
#define CTMB_RESP_FLAGS 0xf50u
#define CTMB_STATUS 0xff0u
enum {
    CTMB_OK = 0,
    CTMB_ARGUMENT = -1,
    CTMB_IO = -2,
    CTMB_TIMEOUT = -3,
    CTMB_CANCELLED = -4,
    CTMB_PROTOCOL = -5,
    CTMB_CAPACITY = -6,
    CTMB_POISONED = -7
};

/* Private, exclusively owned state. MMIO callbacks access only a mapped 4 KiB
 * PF1 user-BAR page. They must flush posted writes before returning; clocks
 * are monotonic. Buffers are disjoint from this object and callback state.
 * An operational error poisons the transport until device reinitialization;
 * callers must close their cryptographic session and quarantine in-flight DMA.
 * Transport completion is not authentication, acceptance or a drain receipt. */
struct ctmb_transport {
    int (*read64)(void *, ctmb_u32, ctmb_u64 *);
    int (*write64)(void *, ctmb_u32, ctmb_u64);
    ctmb_u64 (*now_ns)(void *);
    void (*relax)(void *);
    int (*cancelled)(void *);
    void *ctx;
    ctmb_u64 timeout_ns;
    int poisoned;
};
int ctmb_send(struct ctmb_transport *, const ctmb_u8 *, size_t);
int ctmb_receive(struct ctmb_transport *, ctmb_u8 *, size_t *);
#endif
