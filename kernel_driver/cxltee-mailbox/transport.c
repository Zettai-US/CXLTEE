/* SPDX-License-Identifier: MIT */
#include "transport.h"

static void clear(void *p, size_t n) {
    volatile ctmb_u8 *b = p;
    while (n--)
        *b++ = 0;
}
static int valid(const struct ctmb_transport *t) {
    return t && t->read64 && t->write64 && t->now_ns && t->relax && t->timeout_ns &&
           t->timeout_ns <= CTMB_MAX_TIMEOUT_NS;
}
static int fail(struct ctmb_transport *t, int error) {
    t->poisoned = 1;
    return error;
}
static int deadline(struct ctmb_transport *t, ctmb_u64 start) {
    ctmb_u64 now = t->now_ns(t->ctx);
    if (t->cancelled && t->cancelled(t->ctx))
        return CTMB_CANCELLED;
    if (now < start)
        return CTMB_IO;
    return now - start >= t->timeout_ns ? CTMB_TIMEOUT : CTMB_OK;
}
static int read_reg(struct ctmb_transport *t, ctmb_u64 start, ctmb_u32 offset, ctmb_u64 *v) {
    int status = deadline(t, start);
    if (status)
        return status;
    return t->read64(t->ctx, offset, v) ? CTMB_IO : CTMB_OK;
}
static int write_reg(struct ctmb_transport *t, ctmb_u64 start, ctmb_u32 offset, ctmb_u64 v) {
    int status = deadline(t, start);
    if (status)
        return status;
    return t->write64(t->ctx, offset, v) ? CTMB_IO : CTMB_OK;
}
static int status_reg(struct ctmb_transport *t, ctmb_u64 start, ctmb_u64 *v) {
    int status = read_reg(t, start, CTMB_STATUS, v);
    if (status)
        return status;
    /* Includes all-ones reads after link/device removal. */
    return (*v & ~3ULL) || *v == 3 ? CTMB_IO : CTMB_OK;
}
static int wait_status(struct ctmb_transport *t, ctmb_u64 start, ctmb_u64 mask, ctmb_u64 value) {
    for (;;) {
        ctmb_u64 status;
        int error = status_reg(t, start, &status);
        if (error)
            return error;
        if ((status & mask) == value)
            return CTMB_OK;
        t->relax(t->ctx);
    }
}
int ctmb_send(struct ctmb_transport *t, const ctmb_u8 *input, size_t length) {
    if (!valid(t) || !input || !length || length > CTMB_MAX_MESSAGE)
        return CTMB_ARGUMENT;
    if (t->poisoned)
        return CTMB_POISONED;
    ctmb_u64 start = t->now_ns(t->ctx);
    int error;
    for (size_t offset = 0; offset < length;) {
        size_t bytes = length - offset;
        if (bytes > CTMB_FRAME)
            bytes = CTMB_FRAME;
        error = wait_status(t, start, 3, 0);
        if (error)
            return fail(t, error);
        for (size_t i = 0; i < bytes; i += 8) {
            ctmb_u64 word = 0;
            for (unsigned j = 0; j < 8 && i + j < bytes; ++j)
                word |= (ctmb_u64)input[offset + i + j] << (8 * j);
            error = write_reg(t, start, (ctmb_u32)i, word);
            if (error)
                return fail(t, error);
        }
        ctmb_u64 flags = (offset == 0 ? 1 : 0) | (offset + bytes == length ? 2 : 0);
        error = write_reg(t, start, CTMB_REQ_LEN, bytes);
        if (!error)
            error = write_reg(t, start, CTMB_REQ_OFFSET, offset);
        if (!error)
            error = write_reg(t, start, CTMB_REQ_TOTAL, length);
        if (!error)
            error = write_reg(t, start, CTMB_REQ_FLAGS, flags);
        if (!error)
            error = write_reg(t, start, CTMB_REQ_SUBMIT, 1);
        if (!error)
            error = wait_status(t, start, 1, 0);
        if (error)
            return fail(t, error);
        offset += bytes;
    }
    return CTMB_OK;
}
static int metadata(struct ctmb_transport *t, ctmb_u64 start, ctmb_u64 fields[4]) {
    static const ctmb_u32 registers[] = {CTMB_RESP_LEN, CTMB_RESP_OFFSET, CTMB_RESP_TOTAL,
                                         CTMB_RESP_FLAGS};
    for (unsigned i = 0; i < 4; ++i) {
        int error = read_reg(t, start, registers[i], &fields[i]);
        if (error)
            return error;
    }
    return CTMB_OK;
}
int ctmb_receive(struct ctmb_transport *t, ctmb_u8 *output, size_t *length) {
    if (!valid(t) || !output || !length || !*length || *length > CTMB_MAX_MESSAGE)
        return CTMB_ARGUMENT;
    size_t capacity = *length;
    *length = 0;
    clear(output, capacity);
    if (t->poisoned)
        return CTMB_POISONED;
    ctmb_u64 start = t->now_ns(t->ctx), total = 0;
    size_t offset = 0;
    int error;
    for (;;) {
        ctmb_u64 fields[4], check[4], status;
        error = wait_status(t, start, 3, 2);
        if (error)
            goto bad;
        error = metadata(t, start, fields);
        if (error)
            goto bad;
        ctmb_u64 bytes = fields[0], frame_offset = fields[1], frame_total = fields[2],
                 flags = fields[3];
        error = CTMB_PROTOCOL;
        if (!bytes || bytes > CTMB_FRAME || !frame_total || frame_total > CTMB_MAX_MESSAGE ||
            frame_offset != offset || frame_offset + bytes > frame_total || flags > 3 ||
            flags != ((offset == 0 ? 1u : 0u) | (frame_offset + bytes == frame_total ? 2u : 0u)))
            goto bad;
        if (!offset)
            total = frame_total;
        if (frame_total != total)
            goto bad;
        if (total > capacity) {
            error = CTMB_CAPACITY;
            goto bad;
        }
        for (size_t i = 0; i < (size_t)bytes; i += 8) {
            ctmb_u64 word;
            error = read_reg(t, start, (ctmb_u32)i, &word);
            if (error)
                goto bad;
            for (unsigned j = 0; j < 8 && i + j < bytes; ++j)
                output[offset + i + j] = (ctmb_u8)(word >> (8 * j));
        }
        /* A reset/revoke may have removed the pending frame while it was read. */
        error = metadata(t, start, check);
        if (error)
            goto bad;
        for (unsigned i = 0; i < 4; ++i)
            if (check[i] != fields[i]) {
                error = CTMB_PROTOCOL;
                goto bad;
            }
        error = status_reg(t, start, &status);
        if (error)
            goto bad;
        if (status != 2) {
            error = CTMB_PROTOCOL;
            goto bad;
        }
        error = write_reg(t, start, CTMB_RESP_CONSUME, 1);
        if (error)
            goto bad;
        offset += (size_t)bytes;
        if (offset == (size_t)total) {
            *length = offset;
            return CTMB_OK;
        }
    }
bad:
    clear(output, capacity);
    return fail(t, error);
}
