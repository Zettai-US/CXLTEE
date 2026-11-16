/* TEST ONLY: MMIO device model, not a physical FPGA. */
#include "transport.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
enum {
    BAD_LENGTH = 1,
    ZERO_LENGTH,
    BAD_OFFSET,
    BAD_TOTAL,
    BAD_FLAGS,
    CHANGED_METADATA,
    LINK_GONE,
    IO_ERROR,
    TIMEOUT,
    CANCEL,
    BACKWARD_CLOCK
};
static struct {
    ctmb_u8 source[CTMB_MAX_MESSAGE], received[CTMB_MAX_MESSAGE], frame[CTMB_FRAME];
    ctmb_u64 now, fields[4], ready_at, frame_delay, relax_step;
    size_t length, offset;
    unsigned reads, writes, consumes, submits, metadata_reads, pending;
    unsigned fail_read, fail_write_after;
    int receiving, fault;
} model;
static unsigned assertions;
#define CHECK(c)                                                                                   \
    do {                                                                                           \
        ++assertions;                                                                              \
        assert(c);                                                                                 \
    } while (0)
static ctmb_u64 clock_ns(void *ctx) {
    (void)ctx;
    model.now += 10;
    return model.fault == BACKWARD_CLOCK && model.reads ? 0 : model.now;
}
static void relax(void *ctx) {
    (void)ctx;
    model.now += model.relax_step ? model.relax_step : 1000;
}
static int cancel(void *ctx) {
    (void)ctx;
    return model.fault == CANCEL;
}
static size_t frame_size(void) {
    size_t n = model.length - model.offset;
    return n > CTMB_FRAME ? CTMB_FRAME : n;
}
static int read64(void *ctx, ctmb_u32 address, ctmb_u64 *value) {
    (void)ctx;
    ++model.reads;
    CHECK(address < 4096 && !(address & 7));
    if (model.fault == IO_ERROR || model.reads == model.fail_read)
        return -1;
    if (address == CTMB_STATUS) {
        if (model.fault == LINK_GONE) {
            *value = ~(ctmb_u64)0;
            return 0;
        }
        if (model.fault == TIMEOUT) {
            *value = model.receiving ? 0 : 1;
            return 0;
        }
        if (model.receiving) {
            *value = model.offset < model.length && model.now >= model.ready_at ? 2 : 0;
        } else {
            *value = model.pending ? 1 : 0;
            if (model.pending)
                --model.pending;
        }
        return 0;
    }
    CHECK(model.receiving);
    if (address < CTMB_FRAME) {
        *value = 0;
        for (unsigned i = 0; i < 8 && address + i < frame_size(); ++i)
            *value |= (ctmb_u64)model.source[model.offset + address + i] << (8 * i);
        return 0;
    }
    ++model.metadata_reads;
    switch (address) {
    case CTMB_RESP_LEN:
        *value = model.fault == BAD_LENGTH ? 3841 : model.fault == ZERO_LENGTH ? 0 : frame_size();
        break;
    case CTMB_RESP_OFFSET:
        *value = model.offset + (model.fault == BAD_OFFSET ? 8 : 0);
        break;
    case CTMB_RESP_TOTAL:
        *value = model.fault == BAD_TOTAL ? 8193 : model.length;
        break;
    case CTMB_RESP_FLAGS:
        *value =
            (model.offset == 0 ? 1 : 0) | (model.offset + frame_size() == model.length ? 2 : 0);
        if (model.fault == BAD_FLAGS)
            *value |= 4;
        break;
    default:
        CHECK(0);
        return -1;
    }
    if (model.fault == CHANGED_METADATA && model.metadata_reads == 5)
        ++*value;
    return 0;
}
static int write64(void *ctx, ctmb_u32 address, ctmb_u64 value) {
    (void)ctx;
    ++model.writes;
    CHECK(address < 4096 && !(address & 7));
    if (model.fault == IO_ERROR)
        return -1;
    if (address < CTMB_FRAME) {
        CHECK(!model.receiving);
        for (unsigned i = 0; i < 8; ++i)
            model.frame[address + i] = (ctmb_u8)(value >> (8 * i));
        return model.writes == model.fail_write_after ? -1 : 0;
    }
    switch (address) {
    case CTMB_REQ_LEN:
        model.fields[0] = value;
        break;
    case CTMB_REQ_OFFSET:
        model.fields[1] = value;
        break;
    case CTMB_REQ_TOTAL:
        model.fields[2] = value;
        break;
    case CTMB_REQ_FLAGS:
        model.fields[3] = value;
        break;
    case CTMB_REQ_SUBMIT:
        CHECK(value == 1 && model.fields[0] == frame_size() && model.fields[1] == model.offset &&
              model.fields[2] == model.length);
        CHECK(model.fields[3] == ((model.offset == 0 ? 1u : 0u) |
                                  (model.offset + frame_size() == model.length ? 2u : 0u)));
        memcpy(model.received + model.offset, model.frame, frame_size());
        model.offset += frame_size();
        ++model.submits;
        model.pending = 2;
        break;
    case CTMB_RESP_CONSUME:
        CHECK(value == 1 && model.receiving);
        model.offset += frame_size();
        ++model.consumes;
        model.ready_at = model.now + model.frame_delay;
        break;
    default:
        CHECK(0);
        return -1;
    }
    return model.writes == model.fail_write_after ? -1 : 0;
}
static struct ctmb_transport reset(size_t length, int receiving) {
    memset(&model, 0, sizeof model);
    model.length = length;
    model.receiving = receiving;
    for (size_t i = 0; i < length; ++i)
        model.source[i] = (ctmb_u8)(i * 7 + 3);
    return (struct ctmb_transport){read64, write64, clock_ns, relax, cancel, NULL, 1000000, 0};
}
static int zero(const ctmb_u8 *p, size_t n) {
    while (n--)
        if (*p++)
            return 0;
    return 1;
}
int main(void) {
    const size_t lengths[] = {1, 7, 8, 9, 3839, 3840, 3841, 7680, 8192};
    ctmb_u8 output[8192];
    for (unsigned i = 0; i < sizeof lengths / sizeof lengths[0]; ++i) {
        size_t n = lengths[i];
        struct ctmb_transport t = reset(n, 0);
        CHECK(ctmb_send(&t, model.source, n) == 0 && !t.poisoned);
        CHECK(!memcmp(model.source, model.received, n) && model.submits == (n + 3839) / 3840);
        t = reset(n, 1);
        size_t capacity = sizeof output;
        CHECK(ctmb_receive(&t, output, &capacity) == 0 && !t.poisoned);
        CHECK(capacity == n && !memcmp(output, model.source, n) &&
              zero(output + n, sizeof output - n));
        CHECK(model.consumes == (n + 3839) / 3840);
    }
    for (int fault = BAD_LENGTH; fault <= BACKWARD_CLOCK; ++fault) {
        struct ctmb_transport t = reset(8192, 1);
        model.fault = fault;
        size_t capacity = sizeof output;
        memset(output, 0xa5, sizeof output);
        CHECK(ctmb_receive(&t, output, &capacity) != 0 && !capacity && t.poisoned);
        CHECK(zero(output, sizeof output) && !model.consumes);
        unsigned activity = model.reads + model.writes;
        capacity = sizeof output;
        CHECK(ctmb_receive(&t, output, &capacity) == CTMB_POISONED && !capacity);
        CHECK(ctmb_send(&t, model.source, 8192) == CTMB_POISONED);
        CHECK(activity == model.reads + model.writes);
    }
    for (int fault = LINK_GONE; fault <= BACKWARD_CLOCK; ++fault) {
        struct ctmb_transport t = reset(8192, 0);
        model.fault = fault;
        CHECK(ctmb_send(&t, model.source, 8192) != 0 && t.poisoned && !model.submits);
    }
    const unsigned write_failures[] = {1, 480, 485};
    for (unsigned i = 0; i < sizeof write_failures / sizeof write_failures[0]; ++i) {
        struct ctmb_transport t = reset(3840, 0);
        model.fail_write_after = write_failures[i];
        CHECK(ctmb_send(&t, model.source, 3840) == CTMB_IO && t.poisoned);
        CHECK(model.writes == write_failures[i]);
        if (write_failures[i] == 485)
            CHECK(model.submits == 1); /* ambiguous submit is never retried */
    }
    const unsigned read_failures[] = {10, 485, 500};
    for (unsigned i = 0; i < sizeof read_failures / sizeof read_failures[0]; ++i) {
        struct ctmb_transport t = reset(8192, 1);
        model.fail_read = read_failures[i];
        size_t capacity = sizeof output;
        memset(output, 0xa5, sizeof output);
        CHECK(ctmb_receive(&t, output, &capacity) == CTMB_IO && t.poisoned);
        CHECK(!capacity && zero(output, sizeof output));
    }
    struct ctmb_transport t = reset(8192, 1);
    size_t capacity = 8191;
    CHECK(ctmb_receive(&t, output, &capacity) == CTMB_CAPACITY && !capacity && !model.consumes);
    t = reset(1, 0);
    CHECK(ctmb_send(&t, model.source, 0) == CTMB_ARGUMENT && !t.poisoned);
    CHECK(ctmb_send(&t, model.source, 8193) == CTMB_ARGUMENT && !t.poisoned && !model.writes);
    /* Slow firmware verification is a finite receive wait, not a refreshed
     * deadline per fragment or a change to any signed clock/lease policy. */
    t = reset(1, 1); t.timeout_ns = CTMB_MAX_TIMEOUT_NS;
    model.ready_at = 20000000000ULL; model.relax_step = 1000000000ULL;
    capacity = sizeof output;
    CHECK(ctmb_receive(&t, output, &capacity) == CTMB_OK && capacity == 1 && model.consumes == 1);
    t = reset(8192, 1); t.timeout_ns = CTMB_MAX_TIMEOUT_NS;
    model.ready_at = model.frame_delay = 20000000000ULL; model.relax_step = 1000000000ULL;
    capacity = sizeof output;
    CHECK(ctmb_receive(&t, output, &capacity) == CTMB_TIMEOUT && !capacity && t.poisoned);
    CHECK(model.consumes == 1 && zero(output, sizeof output));
    t = reset(1, 1); t.timeout_ns = CTMB_MAX_TIMEOUT_NS + 1; capacity = sizeof output;
    CHECK(ctmb_receive(&t, output, &capacity) == CTMB_ARGUMENT && !model.reads && !model.writes);
    t = reset(1, 0); t.timeout_ns = 0;
    CHECK(ctmb_send(&t, model.source, 1) == CTMB_ARGUMENT && !model.reads && !model.writes);
    printf("Mailbox transport: %u checks PASS (MMIO model, no physical FPGA)\n", assertions);
    return 0;
}
