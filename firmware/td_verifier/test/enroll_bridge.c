/* Hosted-only access to known TEST transport/state. Never firmware. */
#include "td_enroll.h"
#include "td_spdm_fixture.h"
#include <string.h>
extern const uint8_t td_intel_root_der[];

size_t td_wire_test_context_size(void) { return sizeof(td_enroll_t); }
size_t td_wire_test_responder_size(void) { return sizeof(cc_responder_t); }
unsigned td_wire_test_phase(const td_enroll_t *e) { return e->phase; }
unsigned td_wire_test_admission(const td_enroll_t *e) { return e->admission.state; }
uint64_t td_wire_test_deadline(const td_enroll_t *e) { return e->admission.valid_until; }
unsigned td_wire_test_responder_state(void) { return td_test_responder()->state; }
const void *td_wire_test_root(void) { return td_intel_root_der; }
const void *td_wire_test_platform(void) { return td_test_responder()->plat; }
const void *td_wire_test_chain(void) { return td_test_responder()->cert_chain; }
void td_wire_test_tx_overflow(void) { td_test_responder()->records.tx.sequence_number=UINT64_MAX; }
void td_wire_test_rx_overflow(void) { td_test_responder()->records.rx.sequence_number=UINT64_MAX; }
int td_wire_test_erased(const td_enroll_t *e)
{
    const uint8_t *p=(const uint8_t *)&e->admission;uint8_t v=0;
    for(size_t i=0;i<sizeof(e->admission);++i)v|=p[i];
    for(size_t i=0;i<sizeof(e->signature);++i)v|=e->signature[i];
    const cc_responder_t *r=td_test_responder();p=(const uint8_t *)&r->secrets;
    for(size_t i=0;i<sizeof(r->secrets);++i)v|=p[i];
    p=(const uint8_t *)&r->records;
    for(size_t i=0;i<sizeof(r->records);++i)v|=p[i];
    for(size_t i=0;i<sizeof(r->scratch);++i)v|=r->scratch[i];
    return !v;
}
cc_status_t td_wire_test_seal(const uint8_t *plain,size_t n,uint8_t *out,size_t *out_len)
{ return cc_spdm_record_encode(&td_test_requester()->records,plain,n,NULL,0,out,out_len); }
cc_status_t td_wire_test_open(const uint8_t *record,size_t n,uint8_t *out,size_t *out_len)
{ return cc_spdm_record_decode(&td_test_requester()->records,record,n,out,out_len); }
