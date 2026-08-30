/* cc_gsp_msgq.c — GSP message-queue ring (see cc_gsp_msgq.h).
 *
 * Every value read from the shared headers is peer-controlled. The ring lives
 * in memory the GSP can also write, so a header field is exactly as trustworthy
 * as a network packet, and is validated on every use rather than at attach time
 * only (the peer can rewrite it between calls).
 */
#include "cc_gsp_msgq.h"

static void cc_memcpy(uint8_t *d, const uint8_t *s, size_t n)
{
    for (size_t i = 0; i < n; i++) d[i] = s[i];
}
static void cc_memzero(uint8_t *p, size_t n)
{
    for (size_t i = 0; i < n; i++) p[i] = 0;
}
/* The headers are shared memory: read through volatile so the compiler cannot
 * cache a value the peer may have changed. */
static uint32_t ld32(const uint8_t *p)
{
    const volatile uint8_t *v = p;
    return (uint32_t)v[0] | ((uint32_t)v[1] << 8) |
           ((uint32_t)v[2] << 16) | ((uint32_t)v[3] << 24);
}
static void st32(uint8_t *p, uint32_t x)
{
    volatile uint8_t *v = p;
    v[0]=(uint8_t)x; v[1]=(uint8_t)(x>>8); v[2]=(uint8_t)(x>>16); v[3]=(uint8_t)(x>>24);
}

/* TX header field offsets, in the order msgqTxHeader declares them. */
#define TXH_VERSION    0u
#define TXH_SIZE       4u
#define TXH_MSG_SIZE   8u
#define TXH_MSG_COUNT 12u
#define TXH_WRITE_PTR 16u
#define TXH_FLAGS     20u
#define TXH_RX_OFF    24u
#define TXH_ENTRY_OFF 28u

static int is_pow2(uint32_t v) { return v && ((v & (v - 1u)) == 0u); }

/* The geometry check both paths share: everything must land inside `len` with
 * no overflow, and the entry array must not overlap either header. */
static cc_status_t geometry_ok(size_t len, uint32_t msg_size, uint32_t msg_count,
                               uint32_t rx_off, uint32_t entry_off)
{
    if (!is_pow2(msg_size) || msg_size < CC_MSGQ_MIN_MSG_SIZE) return CC_ERR_UNSUPPORTED;
    if (msg_count < 2u) return CC_ERR_UNSUPPORTED;   /* one slot is always kept free */

    /* Overflow-safe: compute in 64-bit before comparing against len. */
    uint64_t entries = (uint64_t)msg_size * (uint64_t)msg_count;
    uint64_t end     = (uint64_t)entry_off + entries;
    if (end > (uint64_t)len) return CC_ERR_SIZE;
    if (len % CC_MSGQ_ENTRY_ALIGN != 0u) return CC_ERR_SIZE;
    if ((uint64_t)(len - entry_off) / msg_size != msg_count) return CC_ERR_SIZE;
    if ((uint64_t)rx_off + CC_MSGQ_RX_HDR_LEN > (uint64_t)len) return CC_ERR_SIZE;
    if (entry_off < CC_MSGQ_TX_HDR_LEN) return CC_ERR_SIZE;          /* would clobber TX hdr */
    if (rx_off < CC_MSGQ_TX_HDR_LEN) return CC_ERR_SIZE;
    if ((rx_off % CC_MSGQ_HDR_ALIGN) != 0u ||
        (entry_off % CC_MSGQ_ENTRY_ALIGN) != 0u) return CC_ERR_SIZE;
    if (rx_off >= entry_off && rx_off < entry_off + entries) return CC_ERR_SIZE; /* overlaps entries */
    return CC_OK;
}

cc_status_t cc_msgq_init_producer(cc_msgq_t *q, uint8_t *base, size_t len,
                                  uint32_t msg_size, uint32_t msg_count)
{
    if (q == NULL || base == NULL) return CC_ERR_NULL;

    uint32_t rx_off    = (CC_MSGQ_TX_HDR_LEN + CC_MSGQ_HDR_ALIGN - 1u) &
                         ~(CC_MSGQ_HDR_ALIGN - 1u);
    uint32_t entry_off = CC_MSGQ_TX_HDR_LEN + CC_MSGQ_RX_HDR_LEN;
    /* The GSP aligns entries to a page, independently of message size. */
    entry_off = (entry_off + CC_MSGQ_ENTRY_ALIGN - 1u) &
                ~(CC_MSGQ_ENTRY_ALIGN - 1u);

    cc_status_t st = geometry_ok(len, msg_size, msg_count, rx_off, entry_off);
    if (st != CC_OK) return st;

    cc_memzero(base, entry_off);
    st32(base + TXH_VERSION,   CC_MSGQ_VERSION);
    st32(base + TXH_SIZE,      (uint32_t)len);
    st32(base + TXH_MSG_SIZE,  msg_size);
    st32(base + TXH_MSG_COUNT, msg_count);
    st32(base + TXH_WRITE_PTR, 0);
    st32(base + TXH_FLAGS,     CC_MSGQ_FLAGS_SWAP_RX);
    st32(base + TXH_RX_OFF,    rx_off);
    st32(base + TXH_ENTRY_OFF, entry_off);
    st32(base + rx_off, 0);                    /* readPtr */

    q->base = base; q->len = len;
    q->msg_size = msg_size; q->msg_count = msg_count;
    q->rx_hdr_off = rx_off; q->entry_off = entry_off;
    q->producer = 1;
    return CC_OK;
}

cc_status_t cc_msgq_attach_consumer(cc_msgq_t *q, uint8_t *base, size_t len)
{
    if (q == NULL || base == NULL) return CC_ERR_NULL;
    if (len < CC_MSGQ_TX_HDR_LEN) return CC_ERR_SIZE;

    /* Everything below is peer-written. Validate before believing any of it. */
    if (ld32(base + TXH_VERSION) != CC_MSGQ_VERSION) return CC_ERR_UNSUPPORTED;
    uint32_t msg_size  = ld32(base + TXH_MSG_SIZE);
    uint32_t msg_count = ld32(base + TXH_MSG_COUNT);
    uint32_t rx_off    = ld32(base + TXH_RX_OFF);
    uint32_t entry_off = ld32(base + TXH_ENTRY_OFF);

    if (ld32(base + TXH_SIZE) != (uint32_t)len) return CC_ERR_SIZE;
    cc_status_t st = geometry_ok(len, msg_size, msg_count, rx_off, entry_off);
    if (st != CC_OK) return st;

    q->base = base; q->len = len;
    q->msg_size = msg_size; q->msg_count = msg_count;
    q->rx_hdr_off = rx_off; q->entry_off = entry_off;
    q->producer = 0;
    return CC_OK;
}

/* Pointers are free-running uint32 counters; the difference is the occupancy
 * and wraps correctly in modular arithmetic. A peer that reports a difference
 * larger than the ring is lying, so clamp rather than trust it. */
uint32_t cc_msgq_occupancy(const cc_msgq_t *q)
{
    if (q == NULL || q->base == NULL) return 0;
    uint32_t w = ld32(q->base + TXH_WRITE_PTR);
    uint32_t r = ld32(q->base + q->rx_hdr_off);
    if (w >= q->msg_count || r >= q->msg_count) return 0;
    return (w >= r) ? (w - r) : (w + q->msg_count - r);
}

uint32_t cc_msgq_space(const cc_msgq_t *q)
{
    if (q == NULL || q->base == NULL) return 0;
    uint32_t w = ld32(q->base + TXH_WRITE_PTR);
    uint32_t r = ld32(q->base + q->rx_hdr_off);
    if (w >= q->msg_count || r >= q->msg_count) return 0;
    return (q->msg_count - 1u) - cc_msgq_occupancy(q);
}

cc_status_t cc_msgq_push(cc_msgq_t *q, const uint8_t *msg, size_t msg_len)
{
    if (q == NULL || msg == NULL) return CC_ERR_NULL;
    if (!q->producer) return CC_ERR_STATE;
    if (msg_len == 0 || msg_len > q->msg_size) return CC_ERR_SIZE;
    if (cc_msgq_space(q) == 0) return CC_ERR_STATE;      /* full: back-pressure */

    uint32_t w = ld32(q->base + TXH_WRITE_PTR);
    if (w >= q->msg_count) return CC_ERR_STATE;
    uint32_t slot = w;
    uint8_t *e = q->base + q->entry_off + (size_t)slot * q->msg_size;

    cc_memcpy(e, msg, msg_len);
    if (msg_len < q->msg_size) cc_memzero(e + msg_len, q->msg_size - msg_len);

    /* The entry must be visible before the pointer that advertises it, or the
     * peer can read a slot we have not finished writing. */
    __atomic_thread_fence(__ATOMIC_RELEASE);
    st32(q->base + TXH_WRITE_PTR,
         (w + 1u == q->msg_count) ? 0u : w + 1u);
    return CC_OK;
}

cc_status_t cc_msgq_pop(cc_msgq_t *q, uint8_t *msg, size_t *msg_len)
{
    if (q == NULL || msg == NULL || msg_len == NULL) return CC_ERR_NULL;
    if (q->producer) return CC_ERR_STATE;
    if (*msg_len < q->msg_size) { *msg_len = q->msg_size; return CC_ERR_SIZE; }
    if (cc_msgq_occupancy(q) == 0) return CC_ERR_STATE;   /* empty */

    uint32_t r = ld32(q->base + q->rx_hdr_off);
    if (r >= q->msg_count) return CC_ERR_STATE;
    uint32_t slot = r;
    const uint8_t *e = q->base + q->entry_off + (size_t)slot * q->msg_size;

    /* Read the entry only after observing the producer's pointer. */
    __atomic_thread_fence(__ATOMIC_ACQUIRE);
    cc_memcpy(msg, e, q->msg_size);
    *msg_len = q->msg_size;

    __atomic_thread_fence(__ATOMIC_RELEASE);
    st32(q->base + q->rx_hdr_off,
         (r + 1u == q->msg_count) ? 0u : r + 1u);
    return CC_OK;
}
