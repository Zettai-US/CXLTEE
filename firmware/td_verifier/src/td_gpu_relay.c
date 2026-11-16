#include "td_gpu_relay.h"
#include "cc_channel_binding.h"
#include "td_der.h"
#include <string.h>

extern const uint8_t td_intel_root_der[];
extern const size_t td_intel_root_der_len;
#define RELAY_MAGIC UINT32_C(0x54475231)
#define PEER_MAGIC UINT32_C(0x54475031)
#define HEADER 32u
_Static_assert(TD_GPU_PAYLOAD_MAX<=CC_NV_SPDM_MAX_PAYLOAD,"GPU payload exceeds descriptor storage");
_Static_assert(CC_RESPONDER_BUF_LEN>=HEADER+TD_GPU_FRAGMENT_MAX,"Responder scratch too small");
_Static_assert(CC_SESSION_BUF_LEN>=HEADER+TD_GPU_FRAGMENT_MAX,"Requester scratch too small");
enum { PUSH=1,EXECUTE,PULL,FINISH,HANDOFF,BOOT_HANDOFF };
static void wipe(void *p,size_t n){volatile uint8_t *b=p;while(n--)*b++=0;}
static int zero(const void *p,size_t n){const uint8_t *b=p;uint8_t v=0;while(n--)v|=*b++;return !v;}
static td_der_t span(const void *p,size_t n){return (td_der_t){p,p?n:0};}
static td_der_t root(void){return span(td_intel_root_der,td_intel_root_der_len);}
static int overlaps(td_der_t a,td_der_t b){return a.data && b.data && td_der_overlap(a,b.data,b.len);}
static uint64_t get(const uint8_t *p,unsigned n){uint64_t x=0;for(unsigned i=0;i<n;++i)x|=(uint64_t)p[i]<<(8*i);return x;}
static void put(uint8_t *p,uint64_t x,unsigned n){for(unsigned i=0;i<n;++i)p[i]=(uint8_t)(x>>(8*i));}
static size_t fragment(size_t n){return n<TD_GPU_FRAGMENT_MAX?n:TD_GPU_FRAGMENT_MAX;}
static void header(uint8_t *p,unsigned op,uint64_t txn,uint32_t total,uint32_t offset,uint32_t kind)
{
    memset(p,0,HEADER);memcpy(p,"CTGR",4);p[4]=1;p[5]=(uint8_t)op;
    put(p+8,txn,8);put(p+16,total,4);put(p+20,offset,4);put(p+24,kind,4);
}
static int valid_header(const uint8_t *p,size_t n)
{ return n>=HEADER && n<=HEADER+TD_GPU_FRAGMENT_MAX && !memcmp(p,"CTGR",4) && p[4]==1 &&
    !get(p+6,2) && !get(p+28,4) && get(p+24,4)<=CC_SPDM_TRANSPORT_APPLICATION; }
static int disjoint(const td_der_t *objects,size_t count)
{
    for(size_t i=0;i<count;++i){
        if(overlaps(objects[i],root()))return 0;
        for(size_t j=0;j<i;++j)if(overlaps(objects[i],objects[j]))return 0;
    }
    return 1;
}
static int touches(td_der_t a,const td_der_t *objects,size_t count)
{ for(size_t i=0;i<count;++i)if(overlaps(a,objects[i]))return 1;return 0; }
static cc_status_t relay_fail(td_gpu_relay_t *r,cc_status_t status)
{
    td_admission_close(r->admission);cc_responder_close(r->responder);r->responder->state=CC_RSP_FAILED;
    wipe(r->tx,TD_GPU_RECORD_CAPACITY);wipe(r->rx,TD_GPU_RECORD_CAPACITY);wipe(r->binding,48);
    r->transaction=0;r->phase=TD_GPU_FAILED;return status;
}
static cc_status_t peer_fail(td_gpu_peer_t *p,cc_status_t status)
{
    cc_session_close(p->session);p->session->state=CC_SESSION_FAILED;
    wipe(p->request,sizeof p->request);wipe(p->response,sizeof p->response);wipe(p->binding,48);
    p->transaction=0;p->total=p->received=p->response_total=p->sent=p->kind=0;p->phase=TD_GPU_FAILED;
    return status;
}
void td_gpu_relay_close(td_gpu_relay_t *r)
{ if(r){if(r->magic==RELAY_MAGIC)relay_fail(r,CC_ERR_STATE);wipe(r,sizeof(*r));} }
void td_gpu_peer_close(td_gpu_peer_t *p)
{ if(p){if(p->magic==PEER_MAGIC)peer_fail(p,CC_ERR_STATE);wipe(p,sizeof(*p));} }
static cc_status_t relay_check(td_gpu_relay_t *r)
{
    uint8_t binding[48];cc_status_t s=cc_responder_td_binding(r->responder,binding);
    int same=s==CC_OK && !memcmp(binding,r->binding,48);wipe(binding,sizeof binding);
    if(!same || td_control_check(r->admission,r->responder)!=TD_ADMISSION_OK)return CC_ERR_AUTH;
    return CC_OK;
}
static cc_status_t peer_check(td_gpu_peer_t *p)
{
    uint8_t binding[48];cc_status_t s=cc_session_td_binding(p->session,binding);
    int same=s==CC_OK && !memcmp(binding,p->binding,48);wipe(binding,sizeof binding);
    return same?CC_OK:CC_ERR_AUTH;
}
cc_status_t td_gpu_relay_init(td_gpu_relay_t *r,td_admission_t *a,cc_responder_t *s,
    cc_plat_send_recv_fn courier,void *ctx,uint8_t *tx,uint8_t *rx)
{
    if(!r || !a || !s || !courier || !tx || !rx)return CC_ERR_NULL;
    const td_der_t owned[]={span(r,sizeof(*r)),span(a,sizeof(*a)),span(s,sizeof(*s)),
        span(tx,TD_GPU_RECORD_CAPACITY),span(rx,TD_GPU_RECORD_CAPACITY)};
    if(!disjoint(owned,5))return CC_ERR_UNSUPPORTED;
    if(touches(span(s->plat,sizeof(*s->plat)),owned,5) || touches(span(s->cert_chain,s->cert_chain_len),owned,5))return CC_ERR_UNSUPPORTED;
    if(!zero(r,sizeof(*r)))return CC_ERR_STATE;
    r->admission=a;r->responder=s;r->courier=courier;r->courier_ctx=ctx;r->tx=tx;r->rx=rx;r->magic=RELAY_MAGIC;
    wipe(tx,TD_GPU_RECORD_CAPACITY);wipe(rx,TD_GPU_RECORD_CAPACITY);
    cc_status_t status=cc_responder_td_binding(s,r->binding);
    if(status!=CC_OK || relay_check(r)!=CC_OK)return relay_fail(r,CC_ERR_AUTH);
    r->phase=TD_GPU_READY;return CC_OK;
}
cc_status_t td_gpu_peer_init(td_gpu_peer_t *p,cc_session_t *s,cc_plat_send_recv_fn backend,void *ctx)
{
    if(!p || !s || !backend)return CC_ERR_NULL;
    const td_der_t owned[]={span(p,sizeof(*p)),span(s,sizeof(*s))};
    if(!disjoint(owned,2))return CC_ERR_UNSUPPORTED;
    if(touches(span(s->plat,sizeof(*s->plat)),owned,2))return CC_ERR_UNSUPPORTED;
    if(!zero(p,sizeof(*p)))return CC_ERR_STATE;
    p->session=s;p->backend=backend;p->backend_ctx=ctx;p->magic=PEER_MAGIC;
    if(cc_session_td_binding(s,p->binding)!=CC_OK)return peer_fail(p,CC_ERR_AUTH);
    p->phase=TD_GPU_READY;return CC_OK;
}

/* Check every fixed output span before reading the capacity. */
static int relay_alias(td_gpu_relay_t *r,const uint8_t *in,size_t n,uint8_t *out,size_t *m,cc_spdm_transport_type_t *kind)
{
    const td_der_t io[]={span(in,n),span(out,TD_GPU_PAYLOAD_MAX),span(m,sizeof(*m)),span(kind,sizeof(*kind))};
    if(!disjoint(io,4) || touches(span(r,sizeof(*r)),io,4) || overlaps(span(r,sizeof(*r)),root()))return 1;
    if(r->magic!=RELAY_MAGIC)return 0;
    cc_responder_t *s=r->responder;
    const td_der_t owned[]={span(r->admission,sizeof(*r->admission)),span(s,sizeof(*s)),
        span(r->tx,TD_GPU_RECORD_CAPACITY),span(r->rx,TD_GPU_RECORD_CAPACITY)};
    for(unsigned i=0;i<4;++i)if(touches(io[i],owned,4))return 1;
    const td_der_t borrowed[]={span(s->plat,sizeof(*s->plat)),span(s->cert_chain,s->cert_chain_len)};
    for(unsigned i=1;i<4;++i)if(touches(io[i],borrowed,2))return 1;
    return 0;
}
static cc_status_t cycle(td_gpu_relay_t *r,unsigned op,uint32_t kind,uint32_t total,uint32_t offset,
    const uint8_t *data,size_t bytes,size_t *plain_len)
{
    if(relay_check(r)!=CC_OK)return CC_ERR_AUTH;
    uint8_t *p=r->responder->scratch;header(p,op,r->transaction,total,offset,kind);
    if(bytes)memcpy(p+HEADER,data,bytes);
    size_t sent=TD_GPU_RECORD_CAPACITY,received=TD_GPU_RECORD_CAPACITY;
    cc_status_t s=cc_spdm_record_encode(&r->responder->records,p,HEADER+bytes,NULL,0,r->tx,&sent);
    wipe(p,CC_RESPONDER_BUF_LEN);
    if(s!=CC_OK)return s;
    for(;;){
        received=TD_GPU_RECORD_CAPACITY;
        s=r->courier(r->courier_ctx,r->tx,sent,r->rx,&received);
        if(s!=CC_OK)return s;
        if(relay_check(r)!=CC_OK)return CC_ERR_AUTH;
        if(!received || received>TD_GPU_RECORD_CAPACITY)return CC_ERR_SIZE;
        *plain_len=CC_RESPONDER_BUF_LEN;
        s=cc_spdm_record_decode(&r->responder->records,r->rx,received,p,plain_len);
        wipe(r->tx,TD_GPU_RECORD_CAPACITY);wipe(r->rx,TD_GPU_RECORD_CAPACITY);
        if(s!=CC_OK)return s;
        if(valid_header(p,*plain_len) && p[5]==(op|0x80) &&
           get(p+8,8)==r->transaction && get(p+24,4)==kind)return CC_OK;
        /* Authenticate once, then dispatch. No ciphertext-length guessing and
         * no second decode under a copied record counter. */
        if(op!=EXECUTE || !r->nested || r->nested_calls>=2)return CC_ERR_AUTH;
        ++r->nested_calls;sent=TD_GPU_RECORD_CAPACITY;
        s=r->nested(r->nested_ctx,p,*plain_len,r->tx,&sent);
        wipe(p,CC_RESPONDER_BUF_LEN);
        if(s!=CC_OK)return s;
        if(!sent || sent>TD_GPU_RECORD_CAPACITY)return CC_ERR_SIZE;
        if(relay_check(r)!=CC_OK)return CC_ERR_AUTH;
    }
}
cc_status_t td_gpu_relay_set_nested(td_gpu_relay_t *r,td_gpu_nested_fn fn,void *ctx)
{
    if(!r || !fn)return CC_ERR_NULL;
    if(r->magic!=RELAY_MAGIC || r->phase!=TD_GPU_HANDED_OFF || r->nested)return CC_ERR_STATE;
    const td_der_t owned[]={span(r,sizeof(*r)),span(r->responder,sizeof(*r->responder)),
        span(r->admission,sizeof(*r->admission)),span(r->tx,TD_GPU_RECORD_CAPACITY),
        span(r->rx,TD_GPU_RECORD_CAPACITY),span(r->responder->plat,sizeof(*r->responder->plat)),
        span(r->responder->cert_chain,r->responder->cert_chain_len),root()};
    if(touches(span(ctx,1),owned,8))return CC_ERR_UNSUPPORTED;
    if(relay_check(r)!=CC_OK)return relay_fail(r,CC_ERR_AUTH);
    r->nested=fn;r->nested_ctx=ctx;return CC_OK;
}
cc_status_t td_gpu_relay_resume(td_gpu_relay_t *r)
{
    if(!r)return CC_ERR_NULL;
    if(r->magic!=RELAY_MAGIC || r->phase!=TD_GPU_HANDED_OFF)return CC_ERR_STATE;
    if(relay_check(r)!=CC_OK)return relay_fail(r,CC_ERR_AUTH);
    r->transaction=0;r->nested_calls=0;r->phase=TD_GPU_READY;return CC_OK;
}
static cc_status_t relay_handoff(td_gpu_relay_t *r,unsigned op)
{
    if(!r)return CC_ERR_NULL;
    if(r->magic!=RELAY_MAGIC || r->phase==TD_GPU_FAILED)return CC_ERR_STATE;
    if(r->phase!=TD_GPU_READY || r->transaction==UINT64_MAX)return relay_fail(r,CC_ERR_STATE);
    r->phase=TD_GPU_BUSY;++r->transaction;
    size_t reply=0;
    cc_status_t status=cycle(r,op,0,0,0,NULL,0,&reply);
    uint8_t *p=r->responder->scratch;
    if(status==CC_OK && (reply!=HEADER || get(p+16,4) || get(p+20,4)))status=CC_ERR_AUTH;
    wipe(p,CC_RESPONDER_BUF_LEN);
    if(status!=CC_OK)return relay_fail(r,status);
    r->phase=TD_GPU_HANDED_OFF;return CC_OK;
}
cc_status_t td_gpu_relay_handoff(td_gpu_relay_t *r){return relay_handoff(r,HANDOFF);}
cc_status_t td_gpu_relay_handoff_boot(td_gpu_relay_t *r){return relay_handoff(r,BOOT_HANDOFF);}

cc_status_t td_gpu_peer_release(td_gpu_peer_t *p)
{
    if(!p)return CC_ERR_NULL;
    if(p->magic!=PEER_MAGIC || p->phase==TD_GPU_FAILED)return CC_ERR_STATE;
    if(p->phase!=TD_GPU_HANDED_OFF || peer_check(p)!=CC_OK)return peer_fail(p,CC_ERR_AUTH);
    wipe(p,sizeof(*p));return CC_OK;
}

cc_status_t td_gpu_relay_exchange(void *context,cc_spdm_transport_type_t kind,const uint8_t *in,size_t n,
    uint8_t *out,size_t *m,cc_spdm_transport_type_t *response_kind)
{
    td_gpu_relay_t *r=context;
    if(!r || !out || !m || !response_kind)return CC_ERR_NULL;
    if(relay_alias(r,in,n,out,m,response_kind))return CC_ERR_UNSUPPORTED;
    size_t capacity=*m,clear=capacity<TD_GPU_PAYLOAD_MAX?capacity:TD_GPU_PAYLOAD_MAX;
    *m=0;*response_kind=(cc_spdm_transport_type_t)UINT32_MAX;wipe(out,clear);
    if(r->magic!=RELAY_MAGIC || r->phase==TD_GPU_FAILED)return CC_ERR_STATE;
    if(r->phase!=TD_GPU_READY)return relay_fail(r,CC_ERR_STATE);
    cc_status_t s=CC_ERR_SIZE;size_t reply=0;
    if(!in){s=CC_ERR_NULL;goto bad;}
    if(!n || n>TD_GPU_PAYLOAD_MAX || !capacity)goto bad;
    if((unsigned)kind>CC_SPDM_TRANSPORT_APPLICATION){s=CC_ERR_UNSUPPORTED;goto bad;}
    if(r->transaction==UINT64_MAX){s=CC_ERR_IV_OVERFLOW;goto bad;}
    ++r->transaction;r->phase=TD_GPU_BUSY;
    uint8_t *p=r->responder->scratch;
    for(size_t offset=0;offset<n;){
        size_t bytes=fragment(n-offset);
        s=cycle(r,PUSH,kind,(uint32_t)n,(uint32_t)offset,in+offset,bytes,&reply);if(s!=CC_OK)goto bad;
        offset+=bytes;
        if(reply!=HEADER || get(p+16,4)!=n || get(p+20,4)!=offset){s=CC_ERR_AUTH;goto bad;}
    }
    r->nested_calls=0; /* NVIDIA resets the RPC budget per actual GPU transport. */
    s=cycle(r,EXECUTE,kind,(uint32_t)n,(uint32_t)n,NULL,0,&reply);if(s!=CC_OK)goto bad;
    uint32_t total=(uint32_t)get(p+16,4);size_t offset=0;
    if(!total || total>TD_GPU_PAYLOAD_MAX || total>capacity){s=CC_ERR_SIZE;goto bad;}
    for(;;){
        size_t bytes=fragment(total-offset);
        if(get(p+16,4)!=total || get(p+20,4)!=offset || reply!=HEADER+bytes){s=CC_ERR_AUTH;goto bad;}
        memcpy(out+offset,p+HEADER,bytes);offset+=bytes;
        if(offset==total)break;
        s=cycle(r,PULL,kind,total,(uint32_t)offset,NULL,0,&reply);if(s!=CC_OK)goto bad;
    }
    s=cycle(r,FINISH,kind,total,total,NULL,0,&reply);if(s!=CC_OK)goto bad;
    if(reply!=HEADER || get(p+16,4)!=total || get(p+20,4)!=total){s=CC_ERR_AUTH;goto bad;}
    s=relay_check(r);if(s!=CC_OK)goto bad;
    wipe(p,CC_RESPONDER_BUF_LEN);r->phase=TD_GPU_READY;*m=total;*response_kind=kind;return CC_OK;
bad:
    wipe(out,clear);return relay_fail(r,s);
}

static int peer_alias(td_gpu_peer_t *p,const uint8_t *in,size_t n,uint8_t *out,size_t *m)
{
    const td_der_t io[]={span(in,n),span(out,TD_GPU_RECORD_CAPACITY),span(m,sizeof(*m))};
    if(!disjoint(io,3) || touches(span(p,sizeof(*p)),io,3) || overlaps(span(p,sizeof(*p)),root()))return 1;
    if(p->magic!=PEER_MAGIC)return 0;
    if(touches(span(p->session,sizeof(*p->session)),io,3))return 1;
    td_der_t platform=span(p->session->plat,sizeof(*p->session->plat));
    return overlaps(platform,io[1]) || overlaps(platform,io[2]);
}
static cc_status_t dispatch(td_gpu_peer_t *p,size_t n,size_t *reply)
{
    uint8_t *q=p->session->msgbuf;
    if(!valid_header(q,n))return CC_ERR_AUTH;
    unsigned op=q[5];uint64_t txn=get(q+8,8);
    uint32_t total=(uint32_t)get(q+16,4),offset=(uint32_t)get(q+20,4),kind=(uint32_t)get(q+24,4);
    if(op==HANDOFF || op==BOOT_HANDOFF){
        if(p->phase!=TD_GPU_READY || n!=HEADER || total || offset || kind ||
           p->transaction==UINT64_MAX || txn!=p->transaction+1)return CC_ERR_STATE;
        p->transaction=txn;p->phase=TD_GPU_HANDED_OFF;p->boot_handoff=op==BOOT_HANDOFF;
        wipe(p->request,sizeof p->request);wipe(p->response,sizeof p->response);
        header(q,op|0x80,txn,0,0,0);*reply=HEADER;return CC_OK;
    }
    if(op==PUSH){
        if(p->phase==TD_GPU_READY){
            if(p->transaction==UINT64_MAX || !txn || txn!=p->transaction+1)return CC_ERR_STATE;
            if(!total || total>TD_GPU_PAYLOAD_MAX || offset)return CC_ERR_SIZE;
            p->transaction=txn;p->total=total;p->kind=kind;p->received=0;p->phase=TD_GPU_UPLOADING;
        }
        if(p->phase!=TD_GPU_UPLOADING || txn!=p->transaction || kind!=p->kind || total!=p->total || offset!=p->received)return CC_ERR_STATE;
        size_t bytes=n-HEADER;
        if(!bytes || bytes>total-p->received)return CC_ERR_SIZE;
        memcpy(p->request+CC_NV_SPDM_HEADER_BYTES+p->received,q+HEADER,bytes);p->received+=(uint32_t)bytes;
        header(q,op|0x80,txn,total,p->received,kind);*reply=HEADER;return CC_OK;
    }
    if(n!=HEADER || txn!=p->transaction || kind!=p->kind)return CC_ERR_STATE;
    if(op==EXECUTE){
        if(p->phase!=TD_GPU_UPLOADING || p->received!=p->total || total!=p->total || offset!=total)return CC_ERR_STATE;
        cc_status_t s=cc_nv_spdm_header((cc_spdm_transport_type_t)kind,total,p->request);if(s!=CC_OK)return s;
        p->phase=TD_GPU_BUSY;size_t length=sizeof p->response;
        s=p->backend(p->backend_ctx,p->request,CC_NV_SPDM_HEADER_BYTES+total,p->response,&length);
        wipe(p->request,sizeof p->request);
        if(s!=CC_OK)return s;
        if(peer_check(p)!=CC_OK)return CC_ERR_AUTH;
        cc_nv_spdm_view_t view;s=cc_nv_spdm_parse(p->response,length,(cc_spdm_transport_type_t)kind,&view);
        if(s!=CC_OK)return s;
        if(view.length>TD_GPU_PAYLOAD_MAX)return CC_ERR_SIZE;
        p->response_total=(uint32_t)view.length;p->sent=0;p->phase=TD_GPU_RESPONDING;
    }else if(op==PULL || op==FINISH){
        if(p->phase!=TD_GPU_RESPONDING || total!=p->response_total || offset!=p->sent)return CC_ERR_STATE;
        if(op==FINISH){
            if(p->sent!=p->response_total)return CC_ERR_STATE;
            wipe(p->request,sizeof p->request);wipe(p->response,sizeof p->response);
            header(q,op|0x80,txn,total,total,kind);*reply=HEADER;
            p->total=p->received=p->response_total=p->sent=p->kind=0;p->phase=TD_GPU_READY;return CC_OK;
        }
        if(p->sent==p->response_total)return CC_ERR_STATE;
    }else return CC_ERR_UNSUPPORTED;
    size_t bytes=fragment(p->response_total-p->sent);
    header(q,op|0x80,txn,p->response_total,p->sent,kind);
    memcpy(q+HEADER,p->response+CC_NV_SPDM_HEADER_BYTES+p->sent,bytes);p->sent+=(uint32_t)bytes;
    *reply=HEADER+bytes;return CC_OK;
}
cc_status_t td_gpu_peer_handle(td_gpu_peer_t *p,const uint8_t *in,size_t n,uint8_t *out,size_t *m)
{
    if(!p || !out || !m)return CC_ERR_NULL;
    if(peer_alias(p,in,n,out,m))return CC_ERR_UNSUPPORTED;
    size_t capacity=*m,clear=capacity<TD_GPU_RECORD_CAPACITY?capacity:TD_GPU_RECORD_CAPACITY;
    *m=0;wipe(out,clear);
    if(p->magic!=PEER_MAGIC || p->phase==TD_GPU_FAILED)return CC_ERR_STATE;
    if(p->phase!=TD_GPU_READY && p->phase!=TD_GPU_UPLOADING && p->phase!=TD_GPU_RESPONDING)return peer_fail(p,CC_ERR_STATE);
    if(!in)return peer_fail(p,CC_ERR_NULL);
    if(!n || n>TD_GPU_RECORD_CAPACITY || capacity<TD_GPU_RECORD_CAPACITY)return peer_fail(p,CC_ERR_SIZE);
    if(peer_check(p)!=CC_OK)return peer_fail(p,CC_ERR_AUTH);
    size_t plain=sizeof p->session->msgbuf,reply;
    cc_status_t s=cc_spdm_record_decode(&p->session->records,in,n,p->session->msgbuf,&plain);
    if(s==CC_OK)s=dispatch(p,plain,&reply);
    if(s==CC_OK)s=peer_check(p);
    size_t produced=capacity;
    if(s==CC_OK)s=cc_spdm_record_encode(&p->session->records,p->session->msgbuf,reply,NULL,0,out,&produced);
    wipe(p->session->msgbuf,sizeof p->session->msgbuf);wipe(p->session->rspbuf,sizeof p->session->rspbuf);
    if(s!=CC_OK){wipe(out,clear);return peer_fail(p,s);}
    *m=produced;return CC_OK;
}
