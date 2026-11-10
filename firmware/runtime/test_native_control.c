/* PUBLIC synthetic key/nonce tests. Hosted MMIO model, no device access. */
#include "native_control.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

typedef struct {
    uint32_t words[128], status;
    unsigned writes, fences, installs, reservations, acknowledgments, revokes;
    int cancelled, stuck, reject, reject_install;
    uint64_t result_id;
} model_t;
static uint32_t rd(void *ctx, uintptr_t a)
{
    model_t *m = ctx;
    assert(a >= CXLTEE_NATIVE_BASE && a < CXLTEE_NATIVE_BASE + 512u);
    unsigned w = (unsigned)((a - CXLTEE_NATIVE_BASE) / 4u);
    if (w == 1) return m->status;
    if (w == 68) return (uint32_t)m->result_id;
    if (w == 69) return (uint32_t)(m->result_id >> 32);
    if (w == 70) return 4u;
    return 0;
}
static void wr(void *ctx, uintptr_t a, uint32_t v)
{
    model_t *m = ctx;
    assert(a >= CXLTEE_NATIVE_BASE && a < CXLTEE_NATIVE_BASE + 512u && !(a & 3u));
    unsigned w = (unsigned)((a - CXLTEE_NATIVE_BASE) / 4u);
    m->words[w] = v;
    ++m->writes;
    if (w != 0) return;
    if (v == 4) {
        ++m->installs;
        m->status = m->reject_install ? CXLTEE_NATIVE_RESULT_VALID :
                    (m->stuck ? CXLTEE_NATIVE_BUSY_BIT : CXLTEE_NATIVE_INSTALLED);
    }
    if (v == 1) { ++m->reservations; m->status = 3u; }
    if (v == 8) { ++m->acknowledgments; if (!m->stuck) m->status &= ~14u; }
    if (v == 2) { ++m->revokes; m->status &= ~1u; }
    if (m->reject) m->status |= CXLTEE_NATIVE_COMMAND_ERROR_BIT;
}
static void fence(void *ctx) { ++((model_t *)ctx)->fences; }
static int cancel(void *ctx) { return ((model_t *)ctx)->cancelled; }
static cxltee_native_io_t io(model_t *m)
{
    return (cxltee_native_io_t){{rd, wr, fence, m, 4u}, cancel};
}
static cxltee_native_reservation_t reservation(void)
{
    cxltee_native_reservation_t r = {0};
    r.generation = UINT64_C(0x100000009);
    r.session = UINT64_C(0x20000002a);
    r.reservation = UINT64_C(0x300000001);
    r.input_address = 0x10000u;
    r.cipher_address = 0x20000u;
    r.tag_address = 0x21000u;
    r.length = 4096u;
    for (unsigned i=0; i<32; ++i) r.k1[i] = (uint8_t)(0x80u+i);
    for (unsigned i=0; i<12; ++i) r.nonce[i] = (uint8_t)(0xc0u+i);
    for (unsigned i=0; i<128; ++i) r.header[i] = (uint8_t)i;
    return r;
}
int main(void)
{
    model_t m = {0};
    cxltee_native_io_t i = io(&m);
    cxltee_native_reservation_t r = reservation();
    uint8_t key[32];
    for (unsigned b=0; b<32; ++b) key[b]=(uint8_t)b;
    assert(cxltee_native_install(&i,r.generation,r.session,key)==CXLTEE_NATIVE_OK);
    assert(m.installs==1 && m.words[2]==9 && m.words[3]==1);
    assert(m.words[6]==42 && m.words[7]==2);
    assert(m.words[28]==0x00010203u && m.words[35]==0x1c1d1e1fu);
    unsigned installed_writes=m.writes;
    assert(cxltee_native_install(&i,r.generation+1,r.session,key)==CXLTEE_NATIVE_BUSY);
    assert(m.writes==installed_writes && m.installs==1);
    assert(cxltee_native_reserve(&i,&r)==CXLTEE_NATIVE_QUEUED);
    assert(m.reservations==1 && m.words[4]==1 && m.words[5]==3);
    assert(m.words[16]==0xc0c1c2c3u && m.words[18]==0xc8c9cacbu);
    assert(m.words[20]==0x80818283u && m.words[36]==0x00010203u && m.words[67]==0x7c7d7e7fu);
    unsigned before=m.writes;
    assert(cxltee_native_reserve(&i,&r)==CXLTEE_NATIVE_BUSY && m.writes==before);
    m.status=1;
    r.tag_address=r.cipher_address;
    assert(cxltee_native_reserve(&i,&r)==CXLTEE_NATIVE_INVALID && m.writes==before);
    r=reservation();r.cipher_address=UINT64_C(1)<<52;
    assert(cxltee_native_reserve(&i,&r)==CXLTEE_NATIVE_INVALID && m.writes==before);
    r=reservation();r.length=4095;
    assert(cxltee_native_reserve(&i,&r)==CXLTEE_NATIVE_INVALID && m.writes==before);
    r=reservation();r.cipher_address=r.input_address;
    assert(cxltee_native_reserve(&i,&r)==CXLTEE_NATIVE_INVALID && m.writes==before);
    r=reservation();r.tag_address=UINT64_C(0x400000000);
    assert(cxltee_native_reserve(&i,&r)==CXLTEE_NATIVE_INVALID && m.writes==before);
    r=reservation();
    cxltee_native_result_t result={0};
    m.status=5;m.result_id=r.reservation;
    assert(cxltee_native_wait_result(&i,r.reservation,&result)==CXLTEE_NATIVE_OK);
    assert(!result.success && result.error==4 && result.reservation==r.reservation);
    assert(m.acknowledgments==0);
    assert(cxltee_native_ack_result(&i,r.reservation+1)==CXLTEE_NATIVE_RESULT_MISMATCH && m.acknowledgments==0);
    assert(cxltee_native_ack_result(&i,r.reservation)==CXLTEE_NATIVE_OK && m.acknowledgments==1);
    m.status=3;
    assert(cxltee_native_wait_result(&i,r.reservation,&result)==CXLTEE_NATIVE_TIMEOUT);
    assert(m.acknowledgments==1 && m.reservations==1);
    m.cancelled=1;
    before=m.writes;
    assert(cxltee_native_reserve(&i,&r)==CXLTEE_NATIVE_CANCELLED && m.writes==before);
    assert(cxltee_native_wait_result(&i,r.reservation,&result)==CXLTEE_NATIVE_CANCELLED);
    assert(cxltee_native_revoke(&i)==CXLTEE_NATIVE_OK && m.revokes==1);
    m.cancelled=0;m.status=17;
    before=m.writes;
    assert(cxltee_native_install(&i,r.generation,r.session,key)==CXLTEE_NATIVE_QUARANTINED && m.writes==before);
    m.status=0;m.stuck=1;
    assert(cxltee_native_install(&i,r.generation,r.session,key)==CXLTEE_NATIVE_TIMEOUT);
    assert(m.installs==2 && m.reservations==1);
    assert(cxltee_native_install(NULL,r.generation,r.session,key)==CXLTEE_NATIVE_INVALID);
    m.stuck=0;m.status=1;m.reject=1;
    assert(cxltee_native_reserve(&i,&r)==CXLTEE_NATIVE_COMMAND_ERROR);
    assert(m.reservations==2); /* no retry after an uncertain command */
    m.reject=0;
    m.status=CXLTEE_NATIVE_INSTALLED | CXLTEE_NATIVE_RESULT_VALID |
             CXLTEE_NATIVE_RESULT_SUCCESS | CXLTEE_NATIVE_QUARANTINE_BIT;
    m.result_id=r.reservation;
    assert(cxltee_native_wait_result(&i,r.reservation,&result)==CXLTEE_NATIVE_OK);
    assert(result.success); /* retained result can be examined in quarantine */
    m.cancelled=1;
    assert(cxltee_native_ack_result(&i,r.reservation)==CXLTEE_NATIVE_OK);
    m.cancelled=0;m.status=0;
    before=m.writes;
    assert(cxltee_native_reserve(&i,&r)==CXLTEE_NATIVE_NOT_INSTALLED && m.writes==before);
    assert(cxltee_native_wait_result(&i,0,&result)==CXLTEE_NATIVE_INVALID);
    i.mmio.max_polls=0;
    assert(cxltee_native_revoke(&i)==CXLTEE_NATIVE_INVALID && m.writes==before);
    i.mmio.max_polls=4;m.reject_install=1;
    assert(cxltee_native_install(&i,r.generation,r.session,key)==CXLTEE_NATIVE_RESULT_PENDING);
    assert(m.fences>0);
    puts("PASS native firmware checked CSR sequencing, opaque nonce order, scope64, invalid ranges/overlap, result ownership, cancellation and timeout without retry");
    return 0;
}
