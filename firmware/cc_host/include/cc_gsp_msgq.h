/* cc_gsp_msgq.h — the GSP message-queue ring: how RPCs actually cross to the GPU.
 *
 * `cc_gsp_rpc` seals an RPC; this is the shared-memory ring that carries it.
 * Together they close the gap that used to sit behind `send_recv`: the ring is
 * the real transport structure the GSP expects, not an abstraction over one.
 *
 * The ring is a pair of single-producer/single-consumer queues in memory both
 * sides can see (host sysmem today, our CXL HDM in the target design). Each
 * direction has a TX header written only by its producer, an RX header written
 * only by its consumer, and a fixed-size entry array:
 *
 *   msgqTxHeader { version, size, msgSize, msgCount, writePtr, flags,
 *                  rxHdrOff, entryOff }        <- producer writes writePtr
 *   msgqRxHeader { readPtr }                   <- consumer writes readPtr
 *   entries[msgCount][msgSize]
 *
 * Occupancy is the modulo-`msgCount` distance from `readPtr` to `writePtr`,
 * so a full queue is `msgCount - 1` (one slot is kept free to keep full and
 * empty distinguishable).
 *
 * Why this belongs in firmware rather than the platform: the pointer arithmetic
 * is where a wrong bound silently reads or writes outside the ring, and the
 * ring lives in memory the *peer* can also write. Every field read from the
 * shared headers is therefore treated as hostile and validated before use —
 * which is exactly the kind of check that gets skipped when a ring is written
 * inline in a driver.
 *
 * Contract source: NVIDIA open-gpu-kernel-modules `msgq_priv.h` (read-only
 * reference); reimplemented, no code copied.
 *
 * Freestanding: no allocation, no globals.
 */
#ifndef CC_GSP_MSGQ_H
#define CC_GSP_MSGQ_H

#include <stddef.h>
#include <stdint.h>
#include "cc_status.h"

#define CC_MSGQ_VERSION      0u
#define CC_MSGQ_TX_HDR_LEN   32u   /* 8 x uint32 */
#define CC_MSGQ_RX_HDR_LEN    4u   /* 1 x uint32 */
#define CC_MSGQ_MIN_MSG_SIZE 16u   /* spec floor; must also be a power of two */
#define CC_MSGQ_HDR_ALIGN    16u   /* NVIDIA MSGQ header alignment */
#define CC_MSGQ_ENTRY_ALIGN 4096u   /* NVIDIA GSP queue entry alignment */
#define CC_MSGQ_FLAGS_SWAP_RX 1u   /* each peer owns its receive pointer */

/* One direction of the ring. `base` points at memory shared with the peer;
 * `len` bounds every access made through it. */
typedef struct {
    uint8_t *base;        /* start of this direction's backing store */
    size_t   len;         /* bytes we are allowed to touch */
    uint32_t msg_size;    /* bytes per entry (power of two, >= 16) */
    uint32_t msg_count;   /* entries in the ring */
    uint32_t rx_hdr_off;  /* offset of the RX header within `base` */
    uint32_t entry_off;   /* offset of entry[0] within `base` */
    int      producer;    /* 1 = we write entries here, 0 = we read them */
} cc_msgq_t;

/* Initialise a ring we own (producer): writes the TX header the peer will read.
 * Fails if the geometry does not fit in `len`, rather than trusting the caller. */
cc_status_t cc_msgq_init_producer(cc_msgq_t *q, uint8_t *base, size_t len,
                                  uint32_t msg_size, uint32_t msg_count);

/* Attach to a ring the PEER owns (consumer): parses and validates the TX header
 * the peer wrote. Every field is untrusted — a hostile or buggy peer must not be
 * able to steer our pointer arithmetic outside `len`. */
cc_status_t cc_msgq_attach_consumer(cc_msgq_t *q, uint8_t *base, size_t len);

/* Slots currently readable / writable. */
uint32_t cc_msgq_occupancy(const cc_msgq_t *q);
uint32_t cc_msgq_space(const cc_msgq_t *q);

/* Push one message (producer). Returns CC_ERR_SIZE if it does not fit in a
 * slot, CC_ERR_STATE if the ring is full — a full ring is back-pressure, not a
 * failure, and the caller decides whether to retry. */
cc_status_t cc_msgq_push(cc_msgq_t *q, const uint8_t *msg, size_t msg_len);

/* Pop one message (consumer). Returns CC_ERR_STATE if empty. `*msg_len` is the
 * buffer capacity on entry, bytes copied on return (always msg_size). */
cc_status_t cc_msgq_pop(cc_msgq_t *q, uint8_t *msg, size_t *msg_len);

#endif /* CC_GSP_MSGQ_H */
