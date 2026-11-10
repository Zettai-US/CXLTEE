#include "cc_channel_binding.h"
#include "td_spdm_fixture.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

static cc_session_t saved_requester;
static cc_responder_t saved_responder;
static const uint8_t zeros[48]={0};

int main(void)
{
    uint8_t a[48],b[48],old[48],exporter[48],th2[48];uint32_t session_id;
    cc_session_t *q=td_test_requester();cc_responder_t *r=td_test_responder();
    assert(cc_session_td_binding(NULL,a)==CC_ERR_NULL && !memcmp(a,zeros,48));
    assert(cc_responder_td_binding(NULL,a)==CC_ERR_NULL && !memcmp(a,zeros,48));
    assert(cc_session_td_binding(q,NULL)==CC_ERR_NULL);
    assert(cc_responder_td_binding(r,NULL)==CC_ERR_NULL);
    assert(cc_session_td_binding(q,a)==CC_ERR_STATE && !memcmp(a,zeros,48));
    assert(cc_responder_td_binding(r,a)==CC_ERR_STATE && !memcmp(a,zeros,48));
    assert(td_test_open(0,0)==CC_OK);
    assert(cc_session_td_binding(q,a)==CC_ERR_STATE && !memcmp(a,zeros,48));
    assert(cc_responder_td_binding(r,b)==CC_OK); /* Not TD authorization. */
    assert(td_test_authenticate()==CC_OK);
    assert(cc_session_td_binding(q,a)==CC_OK && !memcmp(a,b,48));
    memcpy(old,a,48);saved_requester=*q;saved_responder=*r;
    assert(cc_session_td_binding(q,a)==CC_OK && !memcmp(q,&saved_requester,sizeof *q));
    assert(cc_responder_td_binding(r,b)==CC_OK && !memcmp(r,&saved_responder,sizeof *r));
    assert(td_test_export_inputs(exporter,th2,&session_id)==CC_OK);
    assert(memcmp(a,exporter,48) && memcmp(a,th2,48));

    /* Actual record encoding/decoding advances counters, not the binding.
     * A replay fails authentication without advancing the expected counter. */
    uint8_t record[128],plain[128];size_t n=sizeof record,m=sizeof plain;
    const uint8_t message[]={1,2,3,4,5};
    assert(cc_spdm_record_encode(&q->records,message,sizeof message,NULL,0,record,&n)==CC_OK);
    assert(cc_spdm_record_decode(&r->records,record,n,plain,&m)==CC_OK);
    assert(m==sizeof message && !memcmp(plain,message,m));
    m=sizeof plain;
    assert(cc_spdm_record_decode(&r->records,record,n,plain,&m)==CC_ERR_AUTH);
    assert(cc_session_td_binding(q,a)==CC_OK && cc_responder_td_binding(r,b)==CC_OK);
    assert(!memcmp(a,old,48) && !memcmp(a,b,48));
    saved_requester=*q;saved_responder=*r;
    for (unsigned i=0;i<sizeof(*q);i+=127) {
        assert(cc_session_td_binding(q,(uint8_t *)q+i)==CC_ERR_UNSUPPORTED);
        assert(!memcmp(q,&saved_requester,sizeof *q));
    }
    for (unsigned i=0;i<sizeof(*r);i+=127) {
        assert(cc_responder_td_binding(r,(uint8_t *)r+i)==CC_ERR_UNSUPPORTED);
        assert(!memcmp(r,&saved_responder,sizeof *r));
    }
    assert(cc_session_td_binding(q,(uint8_t *)(void *)q->plat)==CC_ERR_UNSUPPORTED);
    assert(cc_responder_td_binding(r,(uint8_t *)(void *)r->plat)==CC_ERR_UNSUPPORTED);
    assert(cc_responder_td_binding(r,(uint8_t *)(void *)r->cert_chain)==CC_ERR_UNSUPPORTED);

    for (int state=CC_SESSION_RESET;state<=CC_SESSION_FAILED;++state) {
        if (state==CC_SESSION_ESTABLISHED) continue;
        q->state=(cc_session_state_t)state;r->state=(cc_responder_state_t)state;
        assert(cc_session_td_binding(q,a)==CC_ERR_STATE && !memcmp(a,zeros,48));
        assert(cc_responder_td_binding(r,b)==CC_ERR_STATE && !memcmp(b,zeros,48));
        *q=saved_requester;*r=saved_responder;
    }
    q->peer_authenticated=0;assert(cc_session_td_binding(q,a)==CC_ERR_STATE);*q=saved_requester;
#define Q_BAD(field,value) do { q->field=value;memset(a,0xa5,48); \
    assert(cc_session_td_binding(q,a)!=CC_OK && !memcmp(a,zeros,48));*q=saved_requester; } while(0)
#define R_BAD(field,value) do { r->field=value;memset(b,0xa5,48); \
    assert(cc_responder_td_binding(r,b)!=CC_OK && !memcmp(b,zeros,48));*r=saved_responder; } while(0)
    Q_BAD(conn.version,0x12);Q_BAD(conn.base_hash_algo,CC_SPDM_HASH_SHA_256);
    Q_BAD(conn.base_asym_algo,0);Q_BAD(conn.dhe_group,0);Q_BAD(conn.aead_suite,0);Q_BAD(conn.key_schedule,0);
    Q_BAD(hash,CC_HASH_SHA256);Q_BAD(hash_len,32);Q_BAD(spdm_version,0x1200);
    Q_BAD(secrets.hash,CC_HASH_SHA256);Q_BAD(secrets.version,0x1200);
    Q_BAD(transcript.hash,CC_HASH_SHA256);Q_BAD(transcript.started,0);Q_BAD(records.session_id,0);
    R_BAD(version,0x12);R_BAD(hash,CC_HASH_SHA256);R_BAD(hash_len,32);R_BAD(spdm_version,0x1200);
    R_BAD(secrets.hash,CC_HASH_SHA256);R_BAD(secrets.version,0x1200);
    R_BAD(transcript.hash,CC_HASH_SHA256);R_BAD(transcript.started,0);R_BAD(records.session_id,0);
    memset(q->secrets.export_master_secret,0,48);memset(r->secrets.export_master_secret,0,48);
    assert(cc_session_td_binding(q,a)==CC_ERR_WEAK_KEY && !memcmp(a,zeros,48));
    assert(cc_responder_td_binding(r,b)==CC_ERR_WEAK_KEY && !memcmp(b,zeros,48));
    *q=saved_requester;*r=saved_responder;
    assert(td_test_open(1,0)==CC_OK);
    assert(q->session_id==session_id); /* Existing engines reuse numeric IDs. */
    assert(cc_session_td_binding(q,a)==CC_OK && cc_responder_td_binding(r,b)==CC_OK);
    assert(!memcmp(a,b,48) && memcmp(a,old,48));
    assert(td_test_key_installs()==0);
    td_test_close();assert(cc_session_td_binding(q,a)==CC_ERR_STATE);
    assert(cc_responder_td_binding(r,b)==CC_ERR_STATE);
    assert(td_test_open(1,1)!=CC_OK);
    assert(cc_session_td_binding(q,a)==CC_ERR_STATE && !memcmp(a,zeros,48));
    assert(td_test_key_installs()==0);td_test_close();
    puts("TD channel binding: hosted requester/responder handshake, identity gate, profile/alias/state/fresh-session/record replay PASS");
    puts("TEST identities/entropy only; no device/TD attestation or key installation.");
}
