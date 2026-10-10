/* Exercises the production lifecycle, not a duplicate model. No device calls. */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "uvm_cxlcc_buffer_provider.h"

typedef struct {
    unsigned id;
    int owned, cpu, gpu;
    NvU8 bytes[8192];
} fake_buffer;
typedef struct {
    fake_buffer buffers[2];
    unsigned step, fail_on, events[64], count;
    int overflow;
} fake_backend;

static void event(fake_backend *b, unsigned value)
{
    assert(b->count < 64);
    b->events[b->count++] = value;
}

static NV_STATUS forward(fake_backend *b, unsigned value)
{
    event(b, value);
    return ++b->step == b->fail_on ? NV_ERR_NO_MEMORY : NV_OK;
}

static NV_STATUS acquire(void *ctx, const cxlcc_buffer_span_t *span, void **cookie)
{
    fake_backend *b = ctx;
    unsigned id = (unsigned)span->backing_id - 1;
    NV_STATUS status;
    assert(id < 2 && span->capacity <= sizeof(b->buffers[id].bytes));
    status = forward(b, 10 + id);
    if (status != NV_OK) return status;
    assert(!b->buffers[id].owned);
    b->buffers[id].owned = 1;
    b->buffers[id].id = id;
    *cookie = &b->buffers[id];
    return NV_OK;
}

static NV_STATUS map_cpu(void *ctx, void *cookie, void **address)
{
    fake_backend *b = ctx;
    fake_buffer *m = cookie;
    NV_STATUS status = forward(b, 20 + m->id);
    if (status != NV_OK) return status;
    assert(m->owned && !m->cpu);
    m->cpu = 1;
    *address = m->bytes;
    return NV_OK;
}

static NV_STATUS map_gpu(void *ctx, void *cookie, cxlcc_gpu_va_t *address)
{
    fake_backend *b = ctx;
    fake_buffer *m = cookie;
    NV_STATUS status = forward(b, 30 + m->id);
    if (status != NV_OK) return status;
    assert(m->cpu && !m->gpu);
    m->gpu = 1;
    address->value = b->overflow ? ~(NvU64)0 - 15 : 0x100000u * (m->id + 1);
    address->is_unprotected = NV_TRUE;
    return NV_OK;
}

static NV_STATUS write_bytes(void *ctx, void *cookie, cxlcc_buffer_offset_t offset,
                             const NvU8 *bytes, NvU64 length)
{
    fake_backend *b = ctx;
    fake_buffer *m = cookie;
    NV_STATUS status = forward(b, 40 + m->id);
    if (status != NV_OK) return status;
    assert(m->owned && m->cpu && m->gpu);
    assert(offset.value <= sizeof(m->bytes) && length <= sizeof(m->bytes) - offset.value);
    memcpy(m->bytes + offset.value, bytes, (size_t)length);
    return NV_OK;
}

static NV_STATUS sync_gpu(void *ctx, void *cookie)
{
    fake_buffer *m = cookie;
    assert(m->gpu);
    return forward(ctx, 50 + m->id);
}

static void unmap_gpu(void *ctx, void *cookie)
{
    fake_buffer *m = cookie;
    assert(m->owned && m->gpu);
    event(ctx, 60 + m->id);
    m->gpu = 0;
}

static void unmap_cpu(void *ctx, void *cookie)
{
    fake_buffer *m = cookie;
    assert(m->owned && m->cpu && !m->gpu);
    event(ctx, 70 + m->id);
    m->cpu = 0;
}

static void release(void *ctx, void *cookie)
{
    fake_buffer *m = cookie;
    assert(m->owned && !m->cpu && !m->gpu);
    event(ctx, 80 + m->id);
    m->owned = 0;
}

static const cxlcc_buffer_ops_t ops = {
    CXLCC_BUFFER_SYSMEM, acquire, map_cpu, map_gpu, write_bytes, sync_gpu,
    unmap_gpu, unmap_cpu, release
};

static cxlcc_buffer_desc_t descriptor(NvU64 generation)
{
    cxlcc_buffer_desc_t d = {0};
    d.backend = CXLCC_BUFFER_SYSMEM;
    d.owner = 7;
    d.generation = generation;
    d.spans[0] = (cxlcc_buffer_span_t){1, 4096, {0}, 4096};
    d.spans[1] = (cxlcc_buffer_span_t){2, 4096, {0}, 16};
    return d;
}

static const unsigned cleanup[] = {61, 71, 60, 70, 81, 80};
static void assert_suffix(fake_backend *b, const unsigned *values, unsigned length)
{
    assert(b->count >= length);
    assert(memcmp(b->events + b->count - length, values, length * sizeof(*values)) == 0);
}

int main(void)
{
    NvU8 cipher[4096], tag[16];
    unsigned i, cases = 0;
    for (i = 0; i < sizeof(cipher); ++i) cipher[i] = (NvU8)(i * 7 + 3);
    for (i = 0; i < sizeof(tag); ++i) tag[i] = (NvU8)(0xd0 + i);

    /* Missing checks would permit premature exposure, release, or stale reuse. */
    {
        cxlcc_buffer_scope_t s = {7, 0, NULL};
        cxlcc_buffer_provider_t p = {0}, other = {0};
        cxlcc_buffer_view_t v, stale;
        cxlcc_buffer_desc_t d = descriptor(1);
        cxlcc_gpu_va_t addresses[2];
        fake_backend b = {0};
        assert(cxlcc_buffer_open(&p, &s, &d, &ops, &b, &v) == NV_OK);
        assert(p.state == CXLCC_BUFFER_MAPPED && s.generation == 1);
        assert(cxlcc_buffer_open(&other, &s, &d, &ops, &b, &stale) != NV_OK);
        assert(b.step == 6);
        assert(cxlcc_buffer_complete(&p, &v) == NV_ERR_INVALID_STATE);
        assert(cxlcc_buffer_submit(&p, &v, addresses) == NV_ERR_INVALID_STATE);
        assert(cxlcc_buffer_reserve(&p, &v) == NV_OK);
        assert(cxlcc_buffer_reserve(&p, &v) == NV_ERR_INVALID_STATE);
        assert(cxlcc_buffer_release(&p, &v) == NV_ERR_INVALID_STATE);
        assert(cxlcc_buffer_produce(&p, &v, cipher, tag) == NV_OK);
        assert(p.state == CXLCC_BUFFER_READY && b.step == 10);
        assert(memcmp(b.buffers[0].bytes, cipher, 4096) == 0);
        assert(memcmp(b.buffers[1].bytes, tag, 16) == 0);
        assert(cxlcc_buffer_produce(&p, &v, cipher, tag) == NV_ERR_INVALID_STATE);
        assert(cxlcc_buffer_submit(&p, &v, addresses) == NV_OK);
        assert(addresses[0].value == 0x100000 && addresses[1].value == 0x200000);
        assert(addresses[0].is_unprotected && addresses[1].is_unprotected);
        assert(cxlcc_buffer_submit(&p, &v, addresses) == NV_ERR_INVALID_STATE);
        assert(cxlcc_buffer_release(&p, &v) == NV_ERR_INVALID_STATE);
        stale = v; stale.generation++;
        assert(cxlcc_buffer_complete(&p, &stale) == NV_ERR_INVALID_STATE);
        stale = v; stale.owner++;
        assert(cxlcc_buffer_complete(&p, &stale) == NV_ERR_INVALID_STATE);
        assert(cxlcc_buffer_complete(&p, &v) == NV_OK);
        assert(cxlcc_buffer_release(&p, &v) == NV_OK);
        assert_suffix(&b, cleanup, 6);
        assert(!p.cookies[0] && !p.cookies[1] && !p.cpu[0] && !p.cpu[1]);
        assert(!p.gpu[0].value && !p.gpu[1].value && !s.active);
        assert(cxlcc_buffer_release(&p, &v) == NV_OK && b.count == 16);
        assert(cxlcc_buffer_abort(&p, &v) == NV_ERR_INVALID_STATE);
        stale = v; d.generation = 2;
        assert(cxlcc_buffer_open(&p, &s, &d, &ops, &b, &v) == NV_OK);
        assert(cxlcc_buffer_release(&p, &stale) == NV_ERR_INVALID_STATE);
        assert(cxlcc_buffer_abort(&p, &stale) == NV_ERR_INVALID_STATE);
        assert(cxlcc_buffer_release(&p, &v) == NV_OK);
        cases++;
    }

    /* Descriptor rejection must happen before any backend activity. */
    for (i = 0; i < 17; ++i) {
        cxlcc_buffer_scope_t s = {7, 0, NULL};
        cxlcc_buffer_provider_t p = {0};
        cxlcc_buffer_view_t v = {0};
        cxlcc_buffer_desc_t d = descriptor(1);
        cxlcc_buffer_ops_t broken = ops;
        fake_backend b = {0};
        switch (i) {
            case 0: d.spans[0].length = 0; break;
            case 1: d.spans[0].length = 4095; break;
            case 2: d.spans[1].length = 15; break;
            case 3: d.spans[1].offset.value = 1; break;
            case 4: d.spans[0].capacity = 4095; break;
            case 5: d.spans[0].offset.value = 4096; break;
            case 6: d.spans[0].offset.value = ~(NvU64)4095;
                    d.spans[0].capacity = ~(NvU64)0; break;
            case 7: d.spans[1].backing_id = 1; break;
            case 8: d.owner++; break;
            case 9: d.generation = 0; break;
            case 10: d.generation = 2; break;
            case 11: d.backend = 99; break;
            case 12: broken.backend = 99; break;
            case 13: broken.sync_gpu = NULL; break;
            case 14: s.generation = ~(NvU64)0; d.generation = 0; break;
            case 15: d.spans[0].backing_id = 0; break;
            case 16: s.owner = d.owner = 0; break;
        }
        assert(cxlcc_buffer_open(&p, &s, &d, &broken, &b, &v) != NV_OK);
        assert(b.count == 0 && !s.active && p.state == CXLCC_BUFFER_EMPTY);
        cases++;
    }

    /* Exact reverse-order unwind of successfully acquired resources. */
    for (i = 1; i <= 10; ++i) {
        cxlcc_buffer_scope_t s = {7, 0, NULL};
        cxlcc_buffer_provider_t p = {0};
        cxlcc_buffer_view_t v;
        cxlcc_buffer_desc_t d = descriptor(1);
        fake_backend b = {.fail_on = i};
        const unsigned tail2[] = {80};
        const unsigned tail3[] = {81, 80};
        const unsigned tail4[] = {70, 81, 80};
        const unsigned tail5[] = {60, 70, 81, 80};
        const unsigned tail6[] = {71, 60, 70, 81, 80};
        if (i <= 6)
            assert(cxlcc_buffer_open(&p, &s, &d, &ops, &b, &v) == NV_ERR_NO_MEMORY);
        else {
            assert(cxlcc_buffer_open(&p, &s, &d, &ops, &b, &v) == NV_OK);
            assert(cxlcc_buffer_produce(&p, &v, cipher, tag) == NV_ERR_NO_MEMORY);
        }
        assert(p.state == CXLCC_BUFFER_RELEASED && !s.active);
        assert(!b.buffers[0].owned && !b.buffers[1].owned);
        if (i == 1) assert(b.count == 1);
        if (i == 2) assert_suffix(&b, tail2, 1);
        if (i == 3) assert_suffix(&b, tail3, 2);
        if (i == 4) assert_suffix(&b, tail4, 3);
        if (i == 5) assert_suffix(&b, tail5, 4);
        if (i == 6) assert_suffix(&b, tail6, 5);
        if (i >= 7) assert_suffix(&b, cleanup, 6);
        cases++;
    }

    /* Post-reservation write/sync faults retain both backing/mapping sets. */
    for (i = 7; i <= 10; ++i) {
        cxlcc_buffer_scope_t s = {7, 0, NULL};
        cxlcc_buffer_provider_t p = {0};
        cxlcc_buffer_view_t v;
        cxlcc_buffer_desc_t d = descriptor(1);
        fake_backend b = {.fail_on = i};
        assert(cxlcc_buffer_open(&p, &s, &d, &ops, &b, &v) == NV_OK);
        assert(cxlcc_buffer_reserve(&p, &v) == NV_OK);
        assert(cxlcc_buffer_produce(&p, &v, cipher, tag) == NV_ERR_NO_MEMORY);
        assert(p.state == CXLCC_BUFFER_QUARANTINED && b.count == i);
        assert(cxlcc_buffer_release(&p, &v) == NV_ERR_INVALID_STATE);
        assert(cxlcc_buffer_abort(&p, &v) == NV_OK);
        assert(b.count == i && b.buffers[0].gpu && b.buffers[1].gpu);
        cases++;
    }

    /* Lost native reservation, READY timeout, and uncertain submission. */
    for (i = 0; i < 3; ++i) {
        cxlcc_buffer_scope_t s = {7, 0, NULL};
        cxlcc_buffer_provider_t p = {0}, other = {0};
        cxlcc_buffer_view_t v, ignored;
        cxlcc_buffer_desc_t d = descriptor(1);
        cxlcc_gpu_va_t addresses[2];
        fake_backend b = {0};
        assert(cxlcc_buffer_open(&p, &s, &d, &ops, &b, &v) == NV_OK);
        assert(cxlcc_buffer_reserve(&p, &v) == NV_OK);
        if (i) assert(cxlcc_buffer_produce(&p, &v, cipher, tag) == NV_OK);
        if (i == 2) assert(cxlcc_buffer_submit(&p, &v, addresses) == NV_OK);
        assert(cxlcc_buffer_abort(&p, &v) == NV_OK);
        assert(p.state == CXLCC_BUFFER_QUARANTINED && s.active == &p);
        assert(cxlcc_buffer_release(&p, &v) == NV_ERR_INVALID_STATE);
        assert(cxlcc_buffer_complete(&p, &v) == NV_ERR_INVALID_STATE);
        d.generation = 2;
        assert(cxlcc_buffer_open(&other, &s, &d, &ops, &b, &ignored) != NV_OK);
        assert(b.count == (i ? 10u : 6u));
        cases++;
    }

    /* Backend GPU-VA overflow must unwind the already-owned mapping. */
    {
        cxlcc_buffer_scope_t s = {7, 0, NULL};
        cxlcc_buffer_provider_t p = {0};
        cxlcc_buffer_view_t v;
        cxlcc_buffer_desc_t d = descriptor(1);
        fake_backend b = {.overflow = 1};
        const unsigned tail[] = {60, 70, 81, 80};
        assert(cxlcc_buffer_open(&p, &s, &d, &ops, &b, &v) != NV_OK);
        assert_suffix(&b, tail, 4);
        assert(!s.active && !b.buffers[0].owned && !b.buffers[1].owned);
        cases++;
    }
    printf("PASS: %u provider lifecycle/failure cases (synthetic backend, no GPU)\n", cases);
    return 0;
}
