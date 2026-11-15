#include "td_enroll.h"
#include "td_der.h"
#include "cc_channel_binding.h"
#include <string.h>
#ifdef TD_ENROLL_TEST_ROOT
#include "td_enroll_test.h"
#endif

extern const uint8_t td_intel_root_der[];
extern const size_t td_intel_root_der_len;
#define MAGIC UINT32_C(0x54444531)
#define HEADER 16u
static const uint32_t limits[TD_ENROLL_FIELDS]={TD_QUOTE_MAX_BYTES,TD_X509_MAX_CRL_BYTES,
    TD_X509_MAX_CRL_BYTES,TD_COLLATERAL_MAX_JSON,TD_COLLATERAL_MAX_JSON,
    TD_X509_MAX_CERT_BYTES,TD_X509_MAX_CERT_BYTES};
static void wipe(void *p,size_t n)
{ volatile uint8_t *b=p;while(n--) *b++=0; }
static int zero(const void *p,size_t n)
{ const uint8_t *b=p;uint8_t v=0;while(n--)v|=*b++;return !v; }
static td_der_t span(const void *p,size_t n)
{ return (td_der_t){p,p?n:0}; }
static int overlap(td_der_t a,td_der_t b)
{ return a.data && b.data && td_der_overlap(a,b.data,b.len); }
static uint64_t get(const uint8_t *p,unsigned n)
{ uint64_t v=0;for(unsigned i=0;i<n;++i)v|=(uint64_t)p[i]<<(8*i);return v; }
static void put(uint8_t *p,uint64_t v,unsigned n)
{ for(unsigned i=0;i<n;++i)p[i]=(uint8_t)(v>>(8*i)); }
static td_der_t production_root(void)
{ return (td_der_t){td_intel_root_der,td_intel_root_der_len}; }

/* All writable objects must be disjoint before acquiring their ownership. */
static int init_alias(td_enroll_t *e,cc_responder_t *r,const td_admission_policy_t *p,
    const td_admission_services_t *s,const uint8_t *identity,uint8_t *arena,size_t cap,td_proof_workspace_t *work)
{
    const td_der_t writable[]={span(e,sizeof(*e)),span(r,sizeof(*r)),span(arena,cap),span(work,sizeof(*work))};
    for(unsigned i=0;i<4;++i)for(unsigned j=0;j<i;++j)if(overlap(writable[i],writable[j]))return 1;
    /* Reject aliases with short known inputs before reading responder fields;
     * in particular, a root-certificate address is not a full responder. */
    const td_der_t fixed[]={span(p,sizeof(*p)),span(s,sizeof(*s)),span(identity,48),production_root()};
    for(unsigned i=0;i<4;++i)for(unsigned j=0;j<4;++j)if(overlap(writable[i],fixed[j]))return 1;
    const td_der_t borrowed[]={span(r?r->plat:NULL,sizeof(cc_platform_t)),
        span(r?r->cert_chain:NULL,r?r->cert_chain_len:0)};
    for(unsigned i=0;i<4;++i)for(unsigned j=0;j<2;++j)if(overlap(writable[i],borrowed[j]))return 1;
    return 0;
}

td_enroll_status_t td_enroll_init(td_enroll_t *e,cc_responder_t *r,const td_admission_policy_t *p,
    const td_admission_services_t *s,const uint8_t identity[48],uint8_t *arena,size_t cap,td_proof_workspace_t *work)
{
    if (!e || !r || !p || !s || !identity || !arena || !work) return TD_ENROLL_ERR_NULL;
    if (init_alias(e,r,p,s,identity,arena,cap,work)) return TD_ENROLL_ERR_ALIAS;
    if (!zero(e,sizeof(*e))) return TD_ENROLL_ERR_STATE;
    if (!cap || cap>TD_ENROLL_MAX_BYTES) return TD_ENROLL_ERR_SIZE;
    uint8_t binding[48];
    cc_status_t transport=cc_responder_td_binding(r,binding);
    if (transport!=CC_OK) { wipe(binding,sizeof binding);return TD_ENROLL_ERR_TRANSPORT; }
    td_admission_status_t admission=td_admission_init(&e->admission,p,s,identity);
    if (admission!=TD_ADMISSION_OK) { wipe(binding,sizeof binding);wipe(e,sizeof(*e));return TD_ENROLL_ERR_CONFIG; }
    e->responder=r;e->arena=arena;e->capacity=cap;e->workspace=work;
    memcpy(e->binding,binding,48);wipe(binding,sizeof binding);
    wipe(arena,cap);wipe(work,sizeof(*work));e->magic=MAGIC;e->phase=TD_ENROLL_READY;
    return TD_ENROLL_OK;
}

static void erase_proof(td_enroll_t *e)
{
    wipe(e->arena,e->capacity);wipe(e->workspace,sizeof(*e->workspace));
    wipe(e->lengths,sizeof e->lengths);wipe(e->signature,sizeof e->signature);e->received=e->total=0;
}
static td_enroll_status_t fail(td_enroll_t *e,td_enroll_status_t reason)
{
    erase_proof(e);td_admission_close(&e->admission);cc_responder_close(e->responder);
    e->responder->state=CC_RSP_FAILED;wipe(e->binding,sizeof e->binding);
    e->generation=0;e->phase=TD_ENROLL_FAILED;return reason;
}
void td_enroll_close(td_enroll_t *e)
{
    if (!e) return;
    if (e->magic==MAGIC) {
        erase_proof(e);td_admission_close(&e->admission);cc_responder_close(e->responder);
    }
    wipe(e,sizeof(*e));
}

td_enroll_status_t td_enroll_poll(td_enroll_t *e)
{
    if (!e) return TD_ENROLL_ERR_NULL;
    if (e->magic!=MAGIC || e->phase==TD_ENROLL_FAILED) return TD_ENROLL_ERR_STATE;
    if (e->phase<TD_ENROLL_READY || e->phase>TD_ENROLL_ADMITTED) return fail(e,TD_ENROLL_ERR_STATE);
    uint8_t binding[48];
    cc_status_t transport=cc_responder_td_binding(e->responder,binding);
    int same=transport==CC_OK && !memcmp(binding,e->binding,48);wipe(binding,sizeof binding);
    if (!same) return fail(e,TD_ENROLL_ERR_TRANSPORT);
    td_admission_status_t s=TD_ADMISSION_OK;
    if (e->phase==TD_ENROLL_CHALLENGED || e->phase==TD_ENROLL_UPLOADING)
        s=td_control_check_pending(&e->admission,e->responder);
    else if (e->phase==TD_ENROLL_ADMITTED) s=td_control_check(&e->admission,e->responder);
    return s==TD_ADMISSION_OK?TD_ENROLL_OK:fail(e,TD_ENROLL_ERR_ADMISSION);
}

td_enroll_status_t td_enroll_take_admission(td_enroll_t *e,td_admission_t *out)
{
    if(!e || !out)return TD_ENROLL_ERR_NULL;
    td_der_t dest=span(out,sizeof(*out)),state=span(e,sizeof(*e)),root=production_root();
    if(overlap(dest,state) || overlap(dest,root) || overlap(state,root))return TD_ENROLL_ERR_ALIAS;
    if(e->magic==MAGIC){
        cc_responder_t *r=e->responder;
        const td_der_t protected[]={span(r,sizeof(*r)),span(e->arena,e->capacity),
            span(e->workspace,sizeof(*e->workspace)),span(r->plat,sizeof(*r->plat)),span(r->cert_chain,r->cert_chain_len)};
        for(unsigned i=0;i<5;++i)if(overlap(dest,protected[i]))return TD_ENROLL_ERR_ALIAS;
    }
    wipe(out,sizeof(*out));
    if(e->magic!=MAGIC || e->phase==TD_ENROLL_FAILED)return TD_ENROLL_ERR_STATE;
    if(e->phase!=TD_ENROLL_ADMITTED)return fail(e,TD_ENROLL_ERR_STATE);
    td_enroll_status_t status=td_enroll_poll(e);
    if(status!=TD_ENROLL_OK)return status;
    memcpy(out,&e->admission,sizeof(*out));erase_proof(e);wipe(e,sizeof(*e));
    return TD_ENROLL_OK;
}

static int handle_alias(td_der_t root,td_enroll_t *e,const uint8_t *record,size_t n,uint8_t *out,size_t *out_len)
{
    td_der_t state=span(e,sizeof(*e)),length=span(out_len,sizeof(*out_len)),input=span(record,n);
    /* Never dereference the writable length before fixed-span guards. */
    if (overlap(length,state) || overlap(length,input) || overlap(length,root) ||
        overlap(length,span(out,TD_ENROLL_REPLY_CAPACITY))) return 1;
    if (overlap(state,input) || overlap(state,root)) return 1;
    if (e->magic!=MAGIC) return overlap(span(out,TD_ENROLL_REPLY_CAPACITY),length) ||
        overlap(span(out,TD_ENROLL_REPLY_CAPACITY),state) || overlap(span(out,TD_ENROLL_REPLY_CAPACITY),input) ||
        overlap(span(out,TD_ENROLL_REPLY_CAPACITY),root);
    cc_responder_t *r=e->responder;
    const td_der_t owned[]={state,span(r,sizeof(*r)),span(e->arena,e->capacity),span(e->workspace,sizeof(*e->workspace))};
    const td_der_t borrowed[]={span(r->plat,sizeof(*r->plat)),span(r->cert_chain,r->cert_chain_len),root};
    for(unsigned i=0;i<4;++i) {
        if(overlap(owned[i],length) || overlap(owned[i],input) || overlap(owned[i],root))return 1;
    }
    for(unsigned i=0;i<3;++i)if(overlap(borrowed[i],length))return 1;
    /* The declared response object must be disjoint even at zero capacity. */
    td_der_t output=span(out,TD_ENROLL_REPLY_CAPACITY);
    if(overlap(output,input) || overlap(output,length))return 1;
    for(unsigned i=0;i<4;++i)if(overlap(output,owned[i]))return 1;
    for(unsigned i=0;i<3;++i)if(overlap(output,borrowed[i]))return 1;
    return 0;
}

static td_enroll_status_t application(td_der_t root,int test_root,td_enroll_t *e,size_t n,size_t *reply)
{
    uint8_t *p=e->responder->scratch;
    if (n<HEADER || memcmp(p,"CTDE",4) || p[4]!=1 || get(p+6,2)) return TD_ENROLL_ERR_FORMAT;
    uint8_t op=p[5];uint64_t generation=get(p+8,8);
    *reply=HEADER;
    if (op==TD_ENROLL_BEGIN) {
        if (e->phase!=TD_ENROLL_READY || generation) return TD_ENROLL_ERR_ORDER;
        if (n!=HEADER+97) return TD_ENROLL_ERR_SIZE;
        td_admission_challenge_t challenge;
        td_admission_status_t s=td_control_begin(&e->admission,e->responder,p+HEADER,&challenge);
        if (s!=TD_ADMISSION_OK) { wipe(&challenge,sizeof challenge);return TD_ENROLL_ERR_ADMISSION; }
        e->generation=challenge.generation;e->phase=TD_ENROLL_CHALLENGED;
        memcpy(p+HEADER,challenge.nonce,32);memcpy(p+HEADER+32,challenge.policy_digest,48);
        memcpy(p+HEADER+80,challenge.fpga_identity,48);memcpy(p+HEADER+128,challenge.reportdata,64);
        *reply=HEADER+192;wipe(&challenge,sizeof challenge);
    } else {
        if (!generation || generation!=e->generation) return TD_ENROLL_ERR_ORDER;
        switch(op) {
#ifdef CXLTEE_OPERATOR_LAB_PROFILE
        case TD_ENROLL_LAB_COMMIT: {
            if(e->phase!=TD_ENROLL_CHALLENGED)return TD_ENROLL_ERR_ORDER;
            if(n!=HEADER+TD_LAB_COMMIT_BYTES)return TD_ENROLL_ERR_SIZE;
            td_admission_status_t s=td_control_finish_lab(&e->admission,
                                                        e->responder,p+HEADER);
            erase_proof(e);
            if(s!=TD_ADMISSION_OK)return TD_ENROLL_ERR_ADMISSION;
            e->phase=TD_ENROLL_ADMITTED;break;
        }
#endif
        case TD_ENROLL_PREPARE: {
            if (e->phase!=TD_ENROLL_CHALLENGED) return TD_ENROLL_ERR_ORDER;
            if (n!=HEADER+28+96) return TD_ENROLL_ERR_SIZE;
            uint64_t total=0;
            for(unsigned i=0;i<TD_ENROLL_FIELDS;++i) {
                uint32_t len=(uint32_t)get(p+HEADER+4*i,4);
                if(!len || len>limits[i])return TD_ENROLL_ERR_SIZE;
                total+=len;
            }
            if(total>e->capacity)return TD_ENROLL_ERR_SIZE;
            for(unsigned i=0;i<TD_ENROLL_FIELDS;++i)e->lengths[i]=(uint32_t)get(p+HEADER+4*i,4);
            memcpy(e->signature,p+HEADER+28,96);e->total=(uint32_t)total;e->phase=TD_ENROLL_UPLOADING;
            break;
        }
        case TD_ENROLL_DATA: {
            if(e->phase!=TD_ENROLL_UPLOADING)return TD_ENROLL_ERR_ORDER;
            if(n<=HEADER+4 || n>HEADER+4+TD_ENROLL_DATA_MAX)return TD_ENROLL_ERR_SIZE;
            uint32_t offset=(uint32_t)get(p+HEADER,4);size_t bytes=n-HEADER-4;
            if(offset!=e->received)return TD_ENROLL_ERR_ORDER;
            if(bytes>e->total-e->received)return TD_ENROLL_ERR_SIZE;
            memcpy(e->arena+e->received,p+HEADER+4,bytes);e->received+=(uint32_t)bytes;
            put(p+HEADER,e->received,4);*reply=HEADER+4;break;
        }
        case TD_ENROLL_COMMIT: {
            if(e->phase!=TD_ENROLL_UPLOADING || e->received!=e->total)return TD_ENROLL_ERR_ORDER;
            if(n!=HEADER)return TD_ENROLL_ERR_SIZE;
            td_der_t parts[TD_ENROLL_FIELDS];size_t offset=0;
            for(unsigned i=0;i<TD_ENROLL_FIELDS;++i){parts[i]=span(e->arena+offset,e->lengths[i]);offset+=e->lengths[i];}
            td_proof_input_t in={parts[0],parts[1],parts[2],parts[3],parts[4],parts[5],parts[6]};
            td_admission_status_t s;
#ifdef TD_ENROLL_TEST_ROOT
            if(test_root)s=td_control_test_finish(root,&e->admission,e->responder,&in,e->workspace,e->signature);
            else
#else
            (void)root;(void)test_root;
#endif
            s=td_control_finish(&e->admission,e->responder,&in,e->workspace,e->signature);
            erase_proof(e);
            if(s!=TD_ADMISSION_OK)return TD_ENROLL_ERR_ADMISSION;
            e->phase=TD_ENROLL_ADMITTED;break;
        }
        case TD_ENROLL_CHECK:
            if(e->phase!=TD_ENROLL_ADMITTED)return TD_ENROLL_ERR_ORDER;
            if(n!=HEADER)return TD_ENROLL_ERR_SIZE;
            /* poll already rechecked the current lease and channel. */
            break;
        default:return TD_ENROLL_ERR_FORMAT;
        }
    }
    p[5]=(uint8_t)(op|0x80);put(p+8,e->generation,8);return TD_ENROLL_OK;
}

static td_enroll_status_t handle(td_der_t root,int test_root,td_enroll_t *e,const uint8_t *record,
    size_t n,uint8_t *out,size_t *out_len)
{
    if(!e || !out || !out_len)return TD_ENROLL_ERR_NULL;
    if(handle_alias(root,e,record,n,out,out_len))return TD_ENROLL_ERR_ALIAS;
    size_t capacity=*out_len;*out_len=0;
    size_t clear=capacity<TD_ENROLL_REPLY_CAPACITY?capacity:TD_ENROLL_REPLY_CAPACITY;
    wipe(out,clear);
    if(e->magic!=MAGIC || e->phase==TD_ENROLL_FAILED)return TD_ENROLL_ERR_STATE;
    td_enroll_status_t s=td_enroll_poll(e);if(s!=TD_ENROLL_OK)return s;
    if(!record)return fail(e,TD_ENROLL_ERR_NULL);
    if(capacity<TD_ENROLL_REPLY_CAPACITY || !n || n>CC_RESPONDER_BUF_LEN)return fail(e,TD_ENROLL_ERR_SIZE);
    size_t plain=sizeof e->responder->scratch;
    cc_status_t transport=cc_spdm_record_decode(&e->responder->records,record,n,e->responder->scratch,&plain);
    if(transport!=CC_OK)return fail(e,TD_ENROLL_ERR_TRANSPORT);
    size_t reply;
    s=application(root,test_root,e,plain,&reply);
    if(s!=TD_ENROLL_OK)return fail(e,s);
    size_t produced=capacity;
    transport=cc_spdm_record_encode(&e->responder->records,e->responder->scratch,reply,NULL,0,out,&produced);
    wipe(e->responder->scratch,sizeof e->responder->scratch);
    if(transport!=CC_OK){wipe(out,clear);return fail(e,TD_ENROLL_ERR_TRANSPORT);}
    *out_len=produced;return TD_ENROLL_OK;
}

td_enroll_status_t td_enroll_handle(td_enroll_t *e,const uint8_t *record,size_t n,uint8_t *out,size_t *out_len)
{ return handle(production_root(),0,e,record,n,out,out_len); }
#ifdef TD_ENROLL_TEST_ROOT
td_enroll_status_t td_enroll_test_handle(td_der_t root,td_enroll_t *e,const uint8_t *record,size_t n,uint8_t *out,size_t *out_len)
{ return handle(root,1,e,record,n,out,out_len); }
#endif
