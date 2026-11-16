#include "td_rm_service.h"
#include "cc_channel_binding.h"
#include "td_der.h"
#include <string.h>
#define SERVER_MAGIC UINT32_C(0x524d5331)
#define CLIENT_MAGIC UINT32_C(0x524d4331)
#define HEADER 64u
#define REPLY 128u
#define RESERVE 240u
extern const uint8_t td_intel_root_der[];
extern const size_t td_intel_root_der_len;
_Static_assert(CC_RESPONDER_BUF_LEN>=REPLY,"RM responder scratch too small");
_Static_assert(CC_SESSION_BUF_LEN>=REPLY,"RM requester scratch too small");
_Static_assert(CC_RESPONDER_BUF_LEN>=RESERVE,"RM native request scratch too small");
_Static_assert(CC_SESSION_BUF_LEN>=RESERVE,"RM native client scratch too small");
static void wipe(void *p,size_t n){volatile uint8_t *b=p;while(n--)*b++=0;}
static int zero(const void *p,size_t n){const uint8_t *b=p;uint8_t v=0;while(n--)v|=*b++;return !v;}
static td_der_t span(const void *p,size_t n){return (td_der_t){p,p?n:0};}
static int overlaps(td_der_t a,td_der_t b){return a.data && b.data && td_der_overlap(a,b.data,b.len);}
static int touches(td_der_t a,const td_der_t *objects,size_t n)
{for(size_t i=0;i<n;++i)if(overlaps(a,objects[i]))return 1;return 0;}
static int disjoint(const td_der_t *a,size_t n)
{
    td_der_t root=span(td_intel_root_der,td_intel_root_der_len);
    for(size_t i=0;i<n;++i){if(overlaps(a[i],root))return 0;for(size_t j=0;j<i;++j)if(overlaps(a[i],a[j]))return 0;}
    return 1;
}
static uint64_t get(const uint8_t *p,unsigned n){uint64_t v=0;for(unsigned i=0;i<n;++i)v|=(uint64_t)p[i]<<(8*i);return v;}
static void put(uint8_t *p,uint64_t v,unsigned n){for(unsigned i=0;i<n;++i)p[i]=(uint8_t)(v>>(8*i));}
static int canonical(const td_rm_request_t *q)
{
    switch(q->op){
    case TD_RM_GLOBAL_GET:case TD_RM_GLOBAL_UPDATE:return !q->cookie && !q->next_generation;
    case TD_RM_CHANNEL_ALLOC:return !q->id && q->cookie && !q->generation && q->next_generation;
    case TD_RM_CHANNEL_GET:case TD_RM_CHANNEL_RETIRE:return !q->id && q->cookie && q->generation && !q->next_generation;
    case TD_RM_CHANNEL_ROTATE:return !q->id && q->cookie && q->generation && q->next_generation;
    case TD_RM_INFO:return !q->id && !q->cookie && !q->generation && !q->next_generation;
    case TD_RM_NATIVE_BIND:return !q->id && q->cookie && q->generation && !q->next_generation;
    case TD_RM_NATIVE_RESERVE:return !q->id && q->cookie && q->generation && !q->next_generation;
    case TD_RM_NATIVE_RESULT:case TD_RM_NATIVE_ACK_RESULT:
        return !q->id && q->cookie && q->generation && q->next_generation;
    default:return 0;
    }
}
static void header(uint8_t *p,const td_rm_request_t *q,uint64_t txn)
{
    memset(p,0,HEADER);memcpy(p,"CTRM",4);p[4]=1;p[5]=(uint8_t)q->op;
    put(p+8,txn,8);put(p+16,q->id,4);put(p+24,q->cookie,8);
    put(p+32,q->generation,8);put(p+40,q->next_generation,8);
}
static int valid(const uint8_t *p)
{return !memcmp(p,"CTRM",4) && p[4]==1 && zero(p+6,2) && zero(p+20,4) && zero(p+48,16);}
static cc_status_t server_fail(td_rm_server_t *s,cc_status_t status)
{
    if(s->native_bound && s->native_revoke)s->native_revoke(s->native_ctx);
    s->native_bound=0;
    s->native_pending=0;s->native_result_ready=0;s->native_pending_id=0;
    s->native_cookie=0;s->native_generation=0;s->native_id_floor=0;
    wipe(s->native_nonce,sizeof s->native_nonce);
    td_admission_close(s->admission);cc_responder_close(s->responder);s->responder->state=CC_RSP_FAILED;
    cc_session_close(s->gpu);s->gpu->state=CC_SESSION_FAILED;
    wipe(s->td_binding,48);wipe(s->gpu_binding,48);s->transaction=0;s->phase=TD_RM_FAILED;return status;
}
static cc_status_t client_fail(td_rm_client_t *c,cc_status_t status)
{
    cc_session_close(c->session);c->session->state=CC_SESSION_FAILED;
    wipe(c->binding,48);c->transaction=0;c->phase=TD_RM_FAILED;return status;
}
void td_rm_server_close(td_rm_server_t *s)
{if(s){if(s->magic==SERVER_MAGIC)server_fail(s,CC_ERR_STATE);wipe(s,sizeof(*s));}}
void td_rm_client_close(td_rm_client_t *c)
{if(c){if(c->magic==CLIENT_MAGIC)client_fail(c,CC_ERR_STATE);wipe(c,sizeof(*c));}}
static cc_status_t server_check(td_rm_server_t *s)
{
    uint8_t binding[48];
    cc_status_t st=cc_responder_td_binding(s->responder,binding);
    int ok=st==CC_OK && !memcmp(binding,s->td_binding,48);
    st=cc_session_td_binding(s->gpu,binding);
    ok=ok && st==CC_OK && !memcmp(binding,s->gpu_binding,48);
    wipe(binding,sizeof binding);
    if(!ok || s->gpu->custody!=CC_CUSTODY_FIRMWARE || !s->gpu->rm.active ||
       !s->gpu->firmware_keys_attempted || s->gpu->fabric_kdf_seeded || s->gpu->fabric_kdf_generation)
        return CC_ERR_AUTH;
    return td_control_check(s->admission,s->responder)==TD_ADMISSION_OK?CC_OK:CC_ERR_AUTH;
}
static cc_status_t client_check(td_rm_client_t *c)
{
    uint8_t binding[48];cc_status_t st=cc_session_td_binding(c->session,binding);
    int ok=st==CC_OK && !memcmp(binding,c->binding,48);wipe(binding,sizeof binding);return ok?CC_OK:CC_ERR_AUTH;
}
/* Borrowed platforms can be shared with each other, but cannot overlap any
 * owned/writable object. Opaque context extent remains the caller's contract. */
static int server_borrowed(cc_responder_t *r,cc_session_t *g,const td_der_t *a,size_t n)
{
    return touches(span(r->plat,sizeof(*r->plat)),a,n) || touches(span(r->cert_chain,r->cert_chain_len),a,n) ||
        touches(span(g->plat,sizeof(*g->plat)),a,n) ||
        (r->plat && touches(span(r->plat->ctx,1),a,n)) || (g->plat && touches(span(g->plat->ctx,1),a,n)) ||
        touches(span(g->spdm_transport_ctx,1),a,n);
}
static cc_status_t server_init(td_rm_server_t *s,td_admission_t *a,cc_responder_t *r,cc_session_t *g,int boot)
{
    if(!s || !a || !r || !g)return CC_ERR_NULL;
    const td_der_t owned[]={span(s,sizeof(*s)),span(a,sizeof(*a)),span(r,sizeof(*r)),span(g,sizeof(*g))};
    if(!disjoint(owned,4) || server_borrowed(r,g,owned,4) || touches(span(a->services.ctx,1),owned,4))return CC_ERR_UNSUPPORTED;
    if(!zero(s,sizeof(*s)))return CC_ERR_STATE;
    s->admission=a;s->responder=r;s->gpu=g;s->magic=SERVER_MAGIC;s->boot_only=boot!=0;
    if(cc_responder_td_binding(r,s->td_binding)!=CC_OK || cc_session_td_binding(g,s->gpu_binding)!=CC_OK || server_check(s)!=CC_OK)
        return server_fail(s,CC_ERR_AUTH);
    s->phase=TD_RM_READY;return CC_OK;
}
cc_status_t td_rm_server_init(td_rm_server_t *s,td_admission_t *a,cc_responder_t *r,cc_session_t *g)
{return server_init(s,a,r,g,0);}
cc_status_t td_rm_server_init_boot(td_rm_server_t *s,td_admission_t *a,cc_responder_t *r,cc_session_t *g)
{return server_init(s,a,r,g,1);}
cc_status_t td_rm_server_complete_boot(td_rm_server_t *s)
{
    if(!s)return CC_ERR_NULL;
    if(s->magic!=SERVER_MAGIC || s->phase!=TD_RM_READY || !s->boot_only)return CC_ERR_STATE;
    cc_status_t status=server_check(s);
    if(status!=CC_OK)return server_fail(s,status);
    s->boot_only=0;return CC_OK;
}
cc_status_t td_rm_server_enable_native(td_rm_server_t *s,td_rm_native_bind_fn bind,
    td_rm_native_revoke_fn revoke,void *ctx)
{
    if(!s || !bind || !revoke)return CC_ERR_NULL;
    if(s->magic!=SERVER_MAGIC || s->phase!=TD_RM_READY || s->boot_only || s->native_bind || s->native_revoke)
        return CC_ERR_STATE;
    const td_der_t owned[]={span(s,sizeof(*s)),span(s->admission,sizeof(*s->admission)),
        span(s->responder,sizeof(*s->responder)),span(s->gpu,sizeof(*s->gpu))};
    if(touches(span(ctx,1),owned,4))return CC_ERR_UNSUPPORTED;
    cc_status_t status=server_check(s);
    if(status!=CC_OK)return server_fail(s,status);
    s->native_bind=bind;s->native_revoke=revoke;s->native_ctx=ctx;
    return CC_OK;
}
cc_status_t td_rm_server_enable_native_reservation(td_rm_server_t *s,
    td_rm_native_reserve_fn reserve,td_rm_native_result_fn result,
    td_rm_native_ack_fn ack)
{
    if(!s || !reserve || !result || !ack)return CC_ERR_NULL;
    if(s->magic!=SERVER_MAGIC || s->phase!=TD_RM_READY || s->boot_only || !s->native_bind ||
       !s->native_revoke || s->native_reserve || s->native_result || s->native_ack)
        return CC_ERR_STATE;
    cc_status_t status=server_check(s);
    if(status!=CC_OK)return server_fail(s,status);
    s->native_reserve=reserve;s->native_result=result;s->native_ack=ack;
    return CC_OK;
}
cc_status_t td_rm_client_init(td_rm_client_t *c,cc_session_t *s,cc_plat_send_recv_fn courier,void *ctx)
{
    if(!c || !s || !courier)return CC_ERR_NULL;
    const td_der_t owned[]={span(c,sizeof(*c)),span(s,sizeof(*s))};
    if(!disjoint(owned,2) || touches(span(s->plat,sizeof(*s->plat)),owned,2) || touches(span(ctx,1),owned,2) ||
       touches(span(s->spdm_transport_ctx,1),owned,2) ||
       (s->plat && touches(span(s->plat->ctx,1),owned,2)))return CC_ERR_UNSUPPORTED;
    if(!zero(c,sizeof(*c)))return CC_ERR_STATE;
    c->session=s;c->courier=courier;c->courier_ctx=ctx;c->magic=CLIENT_MAGIC;
    if(cc_session_td_binding(s,c->binding)!=CC_OK)return client_fail(c,CC_ERR_AUTH);
    c->phase=TD_RM_READY;return CC_OK;
}
cc_status_t td_rm_server_poll(td_rm_server_t *s)
{
    if(!s)return CC_ERR_NULL;
    if(s->magic!=SERVER_MAGIC || s->phase==TD_RM_FAILED)return CC_ERR_STATE;
    cc_status_t status=s->phase==TD_RM_READY?server_check(s):CC_ERR_STATE;
    return status==CC_OK?CC_OK:server_fail(s,status);
}
static cc_status_t dispatch(td_rm_server_t *s,uint8_t *p,size_t plaintext_len)
{
    td_rm_request_t q={p[5],(uint32_t)get(p+16,4),get(p+24,8),get(p+32,8),get(p+40,8)};
    if(!valid(p) || !canonical(&q))return CC_ERR_AUTH;
    if(s->boot_only && q.op!=TD_RM_GLOBAL_GET && q.op!=TD_RM_GLOBAL_UPDATE &&
       q.op!=TD_RM_INFO)return CC_ERR_AUTH;
    if(plaintext_len!=(q.op==TD_RM_NATIVE_BIND?96u:
        q.op==TD_RM_NATIVE_RESERVE?RESERVE:HEADER))return CC_ERR_SIZE;
    if(s->transaction==UINT64_MAX || get(p+8,8)!=s->transaction+1)return CC_ERR_STATE;
    uint8_t reported_key[32]={0};
    if(q.op==TD_RM_NATIVE_BIND)memcpy(reported_key,p+HEADER,32);
    td_rm_native_reservation_t native={0};
    if(q.op==TD_RM_NATIVE_RESERVE){
        native.reservation=get(p+64,8);native.input_address=get(p+72,8);
        native.cipher_address=get(p+80,8);native.tag_address=get(p+88,8);
        native.length=(uint32_t)get(p+96,4);
        memcpy(native.nonce,p+100,12);memcpy(native.header,p+112,128);
    }
    ++s->transaction;memset(p+HEADER,0,plaintext_len-HEADER);
    cc_status_t status=CC_ERR_UNSUPPORTED;
    union {cc_rm_global_material_t global;cc_rm_channel_material_t channel;} material;
    memset(&material,0,sizeof material);
    switch(q.op){
    case TD_RM_GLOBAL_GET:
        status=cc_session_rm_global(s->gpu,q.id,&material.global);
        if(status==CC_OK && material.global.generation!=q.generation)status=CC_ERR_STATE;
        break;
    case TD_RM_GLOBAL_UPDATE:status=cc_session_rm_update_global(s->gpu,q.id,q.generation,&material.global);break;
    case TD_RM_CHANNEL_ALLOC:status=cc_session_rm_allocate_channel(s->gpu,q.cookie,q.next_generation,&material.channel);break;
    case TD_RM_CHANNEL_GET:status=cc_session_rm_channel(s->gpu,q.cookie,q.generation,&material.channel);break;
    case TD_RM_CHANNEL_ROTATE:status=cc_session_rm_rotate_channel(s->gpu,q.cookie,q.generation,q.next_generation,&material.channel);break;
    case TD_RM_CHANNEL_RETIRE:status=cc_session_rm_retire_channel(s->gpu,q.cookie,q.generation);break;
    case TD_RM_INFO:
        put(p+16,cc_session_rm_channel_capacity(s->gpu),4);put(p+24,s->gpu->rm.last_cookie,8);
        put(p+32,s->gpu->rm.ratchet.generation,8);status=CC_OK;break;
    case TD_RM_NATIVE_BIND:
        status=s->native_bound?CC_ERR_STATE:
            s->native_bind?s->native_bind(s->native_ctx,s->gpu,q.cookie,
            q.generation,s->responder->session_id,reported_key):CC_ERR_STATE;
        if(status==CC_OK){s->native_bound=1;s->native_cookie=q.cookie;
            s->native_generation=q.generation;}
        break;
    case TD_RM_NATIVE_RESERVE:
        if(!s->native_bound || !s->native_reserve || s->native_pending ||
           q.cookie!=s->native_cookie || q.generation!=s->native_generation ||
           !native.reservation || native.reservation<=s->native_id_floor)
            {status=CC_ERR_STATE;break;}
        status=s->native_reserve(s->native_ctx,&native,q.generation,
                                 s->responder->session_id);
        if(status==CC_OK){
            s->native_id_floor=native.reservation;
            s->native_pending_id=native.reservation;s->native_pending=1;
            s->native_result_ready=0;memcpy(s->native_nonce,native.nonce,12);
            put(p+64,native.reservation,8);p[72]=TD_RM_NATIVE_QUEUED;
            memcpy(p+74,native.nonce,12);
        }
        break;
    case TD_RM_NATIVE_RESULT:
        if(!s->native_bound || !s->native_result || !s->native_pending ||
           q.cookie!=s->native_cookie || q.generation!=s->native_generation ||
           q.next_generation!=s->native_pending_id)
            {status=CC_ERR_STATE;break;}
        if(s->native_result_ready){
            put(p+64,s->native_pending_id,8);p[72]=TD_RM_NATIVE_SUCCESS;
            status=CC_OK;break;
        }
        {
            uint8_t ready=0,success=0,error=0;
            status=s->native_result(s->native_ctx,s->native_pending_id,
                                    &ready,&success,&error);
            if(status!=CC_OK)break;
            if(ready && (!success || error)){status=CC_ERR_AUTH;break;}
            if(ready)s->native_result_ready=1;
            put(p+64,s->native_pending_id,8);
            p[72]=ready?TD_RM_NATIVE_SUCCESS:TD_RM_NATIVE_PENDING;
        }
        break;
    case TD_RM_NATIVE_ACK_RESULT:
        if(!s->native_bound || !s->native_ack || !s->native_pending ||
           !s->native_result_ready || q.cookie!=s->native_cookie ||
           q.generation!=s->native_generation ||
           q.next_generation!=s->native_pending_id)
            {status=CC_ERR_STATE;break;}
        status=s->native_ack(s->native_ctx,s->native_pending_id);
        if(status==CC_OK){
            put(p+64,s->native_pending_id,8);p[72]=TD_RM_NATIVE_ACKED;
            s->native_pending=0;s->native_result_ready=0;s->native_pending_id=0;
            wipe(s->native_nonce,sizeof s->native_nonce);
        }
        break;
    }
    if(status==CC_OK){
        if(q.op<=TD_RM_GLOBAL_UPDATE){put(p+32,material.global.generation,8);memcpy(p+HEADER,material.global.key,32);}
        else if(q.op<=TD_RM_CHANNEL_ROTATE){put(p+32,material.channel.generation,8);memcpy(p+HEADER,material.channel.h2d,32);memcpy(p+HEADER+32,material.channel.d2h,32);}
        p[5]|=0x80;
    }
    wipe(reported_key,sizeof reported_key);wipe(&material,sizeof material);
    wipe(&native,sizeof native);return status;
}
cc_status_t td_rm_server_handle(td_rm_server_t *s,const uint8_t *in,size_t n,uint8_t *out,size_t *m)
{
    if(!s || !in || !out || !m)return CC_ERR_NULL;
    const td_der_t io[]={span(in,n),span(out,TD_RM_REPLY_RECORD_BYTES),span(m,sizeof(*m))};
    if(!disjoint(io,3) || touches(span(s,sizeof(*s)),io,3))return CC_ERR_UNSUPPORTED;
    if(s->magic==SERVER_MAGIC){
        const td_der_t owned[]={span(s->admission,sizeof(*s->admission)),span(s->responder,sizeof(*s->responder)),span(s->gpu,sizeof(*s->gpu))};
        for(unsigned i=0;i<3;++i)if(touches(io[i],owned,3))return CC_ERR_UNSUPPORTED;
        if(server_borrowed(s->responder,s->gpu,io,3) || touches(span(s->admission->services.ctx,1),io,3))return CC_ERR_UNSUPPORTED;
    }
    size_t capacity=*m,clear=capacity<TD_RM_REPLY_RECORD_BYTES?capacity:TD_RM_REPLY_RECORD_BYTES;
    *m=0;wipe(out,clear);
    if(s->magic!=SERVER_MAGIC || s->phase==TD_RM_FAILED)return CC_ERR_STATE;
    cc_status_t st=CC_ERR_SIZE;
    if(s->phase!=TD_RM_READY){st=CC_ERR_STATE;goto bad;}
    if((n!=TD_RM_REQUEST_RECORD_BYTES && n!=TD_RM_NATIVE_REQUEST_RECORD_BYTES &&
        n!=TD_RM_RESERVE_REQUEST_RECORD_BYTES) ||
       capacity<TD_RM_REPLY_RECORD_BYTES)goto bad;
    st=server_check(s);if(st!=CC_OK)goto bad;
    s->phase=TD_RM_BUSY;
    uint8_t *p=s->responder->scratch;size_t len=CC_RESPONDER_BUF_LEN;
    st=cc_spdm_record_decode(&s->responder->records,in,n,p,&len);if(st!=CC_OK)goto bad;
    if(len!=HEADER && len!=96u && len!=RESERVE){st=CC_ERR_SIZE;goto bad;}
    st=dispatch(s,p,len);if(st!=CC_OK)goto bad;
    st=server_check(s);if(st!=CC_OK)goto bad;
    len=TD_RM_REPLY_RECORD_BYTES;
    st=cc_spdm_record_encode(&s->responder->records,p,REPLY,NULL,0,out,&len);
    wipe(p,CC_RESPONDER_BUF_LEN);if(st!=CC_OK)goto bad;
    st=server_check(s);if(st!=CC_OK)goto bad;
    if(len!=TD_RM_REPLY_RECORD_BYTES){st=CC_ERR_SIZE;goto bad;}
    *m=len;s->phase=TD_RM_READY;return CC_OK;
bad:
    wipe(out,clear);return server_fail(s,st);
}
cc_status_t td_rm_server_nested_update(td_rm_server_t *s,uint8_t *p,size_t n,
    uint8_t *out,size_t *m,unsigned *used_mask)
{
    if(!s || !p || !out || !m || !used_mask)return CC_ERR_NULL;
    if(s->magic!=SERVER_MAGIC || s->phase!=TD_RM_READY)return CC_ERR_STATE;
    if(p!=s->responder->scratch)return CC_ERR_UNSUPPORTED;
    const td_der_t io[]={span(out,TD_RM_REPLY_RECORD_BYTES),span(m,sizeof(*m)),span(used_mask,sizeof(*used_mask))};
    const td_der_t owned[]={span(s,sizeof(*s)),span(s->admission,sizeof(*s->admission)),
        span(s->responder,sizeof(*s->responder)),span(s->gpu,sizeof(*s->gpu))};
    if(!disjoint(io,3))return CC_ERR_UNSUPPORTED;
    for(unsigned i=0;i<3;++i)if(touches(io[i],owned,4))return CC_ERR_UNSUPPORTED;
    if(server_borrowed(s->responder,s->gpu,io,3) || touches(span(s->admission->services.ctx,1),io,3))
        return CC_ERR_UNSUPPORTED;
    size_t capacity=*m;*m=0;
    cc_status_t st=CC_ERR_AUTH;
    unsigned id=n==HEADER?(unsigned)get(p+16,4):2;
    if(capacity<TD_RM_REPLY_RECORD_BYTES || n!=HEADER || !valid(p) ||
       p[5]!=TD_RM_GLOBAL_UPDATE || id>1 || (*used_mask & (1u<<id)))goto bad;
    st=server_check(s);if(st!=CC_OK)goto bad;
    s->phase=TD_RM_BUSY;
    st=dispatch(s,p,n);if(st!=CC_OK)goto bad;
    st=server_check(s);if(st!=CC_OK)goto bad;
    size_t produced=capacity;
    st=cc_spdm_record_encode(&s->responder->records,p,REPLY,NULL,0,out,&produced);
    wipe(p,CC_RESPONDER_BUF_LEN);
    if(st!=CC_OK)goto bad;
    if(produced!=TD_RM_REPLY_RECORD_BYTES){st=CC_ERR_SIZE;goto bad;}
    *used_mask|=1u<<id;*m=produced;s->phase=TD_RM_READY;return CC_OK;
bad:
    wipe(out,capacity<TD_RM_REPLY_RECORD_BYTES?capacity:TD_RM_REPLY_RECORD_BYTES);
    return server_fail(s,st);
}
static int reply_valid(const uint8_t *p,const td_rm_request_t *q,uint64_t txn)
{
    if(!valid(p) || p[5]!=(q->op|0x80) || get(p+8,8)!=txn || get(p+40,8)!=q->next_generation)return 0;
    if(q->op==TD_RM_INFO)return get(p+16,4)<=CC_RM_MAX_CHANNELS && zero(p+HEADER,64);
    uint64_t generation=q->generation;
    if(q->op==TD_RM_GLOBAL_UPDATE){if(generation==UINT64_MAX)return 0;++generation;}
    if(q->op==TD_RM_CHANNEL_ALLOC || q->op==TD_RM_CHANNEL_ROTATE)generation=q->next_generation;
    if(get(p+16,4)!=q->id || get(p+24,8)!=q->cookie || get(p+32,8)!=generation)return 0;
    return q->op<=TD_RM_GLOBAL_UPDATE?zero(p+HEADER+32,32):
        (q->op==TD_RM_CHANNEL_RETIRE || q->op==TD_RM_NATIVE_BIND)?zero(p+HEADER,64):1;
}
cc_status_t td_rm_client_call(td_rm_client_t *c,const td_rm_request_t *q,td_rm_reply_t *out)
{
    if(!c || !q || !out)return CC_ERR_NULL;
    const td_der_t io[]={span(c,sizeof(*c)),span(q,sizeof(*q)),span(out,sizeof(*out))};
    if(!disjoint(io,3))return CC_ERR_UNSUPPORTED;
    if(c->magic==CLIENT_MAGIC && (touches(span(c->session,sizeof(*c->session)),io,3) ||
       touches(span(c->session->plat,sizeof(*c->session->plat)),io,3) || touches(span(c->courier_ctx,1),io,3) ||
       touches(span(c->session->spdm_transport_ctx,1),io,3) ||
       (c->session->plat && touches(span(c->session->plat->ctx,1),io,3))))return CC_ERR_UNSUPPORTED;
    wipe(out,sizeof(*out));
    if(c->magic!=CLIENT_MAGIC || c->phase==TD_RM_FAILED)return CC_ERR_STATE;
    cc_status_t st=CC_ERR_STATE;
    if(c->phase!=TD_RM_READY || !canonical(q) || q->op==TD_RM_NATIVE_BIND ||
       c->transaction==UINT64_MAX)goto fail;
    st=client_check(c);if(st!=CC_OK)goto fail;
    c->phase=TD_RM_BUSY;++c->transaction;
    uint8_t tx[TD_RM_REQUEST_RECORD_BYTES],rx[TD_RM_REPLY_RECORD_BYTES];
    size_t n=sizeof tx,m=sizeof rx;uint8_t *p=c->session->msgbuf;
    header(p,q,c->transaction);
    st=cc_spdm_record_encode(&c->session->records,p,HEADER,NULL,0,tx,&n);wipe(p,CC_SESSION_BUF_LEN);
    if(st==CC_OK)st=c->courier(c->courier_ctx,tx,n,rx,&m);
    if(st==CC_OK)st=client_check(c);
    if(st==CC_OK && m!=sizeof rx)st=CC_ERR_SIZE;
    if(st==CC_OK){n=CC_SESSION_BUF_LEN;st=cc_spdm_record_decode(&c->session->records,rx,m,p,&n);}
    wipe(tx,sizeof tx);wipe(rx,sizeof rx);
    if(st!=CC_OK)goto fail;
    if(n!=REPLY || !reply_valid(p,q,c->transaction)){st=CC_ERR_AUTH;goto fail;}
    st=client_check(c);if(st!=CC_OK)goto fail;
    out->id=(uint32_t)get(p+16,4);out->cookie=get(p+24,8);out->generation=get(p+32,8);memcpy(out->keys,p+HEADER,64);
    wipe(p,CC_SESSION_BUF_LEN);c->phase=TD_RM_READY;return CC_OK;
fail:
    wipe(out,sizeof(*out));return client_fail(c,st);
}
cc_status_t td_rm_client_bind_native(td_rm_client_t *c,uint64_t cookie,
    uint64_t generation,const uint8_t rm_keyout[32])
{
    if(!c || !rm_keyout)return CC_ERR_NULL;
    td_rm_request_t q={TD_RM_NATIVE_BIND,0,cookie,generation,0};
    if(!canonical(&q))return CC_ERR_STATE;
    if(c->magic==CLIENT_MAGIC){
        const td_der_t key=span(rm_keyout,32);
        const td_der_t protected[]={span(c,sizeof(*c)),span(c->session,sizeof(*c->session))};
        if(touches(key,protected,2) ||
           touches(key,(td_der_t[]){span(c->session->plat,sizeof(*c->session->plat)),
                                     span(c->session->spdm_transport_ctx,1),
                                     span(c->courier_ctx,1)},3))return CC_ERR_UNSUPPORTED;
    }
    if(c->magic!=CLIENT_MAGIC || c->phase==TD_RM_FAILED)return CC_ERR_STATE;
    cc_status_t st=CC_ERR_STATE;
    if(c->phase!=TD_RM_READY || c->transaction==UINT64_MAX)goto fail;
    st=client_check(c);if(st!=CC_OK)goto fail;
    c->phase=TD_RM_BUSY;++c->transaction;
    uint8_t tx[TD_RM_NATIVE_REQUEST_RECORD_BYTES],rx[TD_RM_REPLY_RECORD_BYTES];
    size_t n=sizeof tx,m=sizeof rx;uint8_t *p=c->session->msgbuf;
    header(p,&q,c->transaction);memcpy(p+HEADER,rm_keyout,32);
    st=cc_spdm_record_encode(&c->session->records,p,96u,NULL,0,tx,&n);wipe(p,CC_SESSION_BUF_LEN);
    if(st==CC_OK && n!=sizeof tx)st=CC_ERR_SIZE;
    if(st==CC_OK)st=c->courier(c->courier_ctx,tx,n,rx,&m);
    if(st==CC_OK)st=client_check(c);
    if(st==CC_OK && m!=sizeof rx)st=CC_ERR_SIZE;
    if(st==CC_OK){n=CC_SESSION_BUF_LEN;st=cc_spdm_record_decode(&c->session->records,rx,m,p,&n);}
    wipe(tx,sizeof tx);wipe(rx,sizeof rx);
    if(st!=CC_OK)goto fail;
    if(n!=REPLY || !reply_valid(p,&q,c->transaction)){st=CC_ERR_AUTH;goto fail;}
    st=client_check(c);if(st!=CC_OK)goto fail;
    wipe(p,CC_SESSION_BUF_LEN);c->phase=TD_RM_READY;return CC_OK;
fail:
    if(c->magic==CLIENT_MAGIC)wipe(c->session->msgbuf,CC_SESSION_BUF_LEN);
    return client_fail(c,st);
}

static cc_status_t native_client_call(td_rm_client_t *c,uint8_t op,
    uint64_t cookie,uint64_t generation,uint64_t reservation,
    const td_rm_native_reservation_t *d,td_rm_native_reply_t *out)
{
    if(!c || !out || (op==TD_RM_NATIVE_RESERVE && !d))return CC_ERR_NULL;
    td_rm_request_t q={op,0,cookie,generation,
        op==TD_RM_NATIVE_RESERVE?0:reservation};
    const td_der_t io[]={span(c,sizeof(*c)),span(out,sizeof(*out)),
        span(d,d?sizeof(*d):0)};
    if(!disjoint(io,3))return CC_ERR_UNSUPPORTED;
    if(c->magic==CLIENT_MAGIC){
        const td_der_t protected[]={span(c->session,sizeof(*c->session)),
            span(c->session->plat,sizeof(*c->session->plat)),
            span(c->session->spdm_transport_ctx,1),span(c->courier_ctx,1)};
        if(touches(io[1],protected,4) || touches(io[2],protected,4))
            return CC_ERR_UNSUPPORTED;
    }
    wipe(out,sizeof(*out));
    if(c->magic!=CLIENT_MAGIC || c->phase==TD_RM_FAILED)return CC_ERR_STATE;
    cc_status_t st=CC_ERR_STATE;
    if(c->phase!=TD_RM_READY || !canonical(&q) ||
       (op==TD_RM_NATIVE_RESERVE && d->reservation!=reservation) ||
       c->transaction==UINT64_MAX)goto fail;
    st=client_check(c);if(st!=CC_OK)goto fail;
    c->phase=TD_RM_BUSY;++c->transaction;
    uint8_t tx[TD_RM_RESERVE_REQUEST_RECORD_BYTES],rx[TD_RM_REPLY_RECORD_BYTES];
    size_t n=op==TD_RM_NATIVE_RESERVE?sizeof tx:TD_RM_REQUEST_RECORD_BYTES;
    size_t expected=n,m=sizeof rx;uint8_t *p=c->session->msgbuf;
    size_t plain=op==TD_RM_NATIVE_RESERVE?RESERVE:HEADER;
    header(p,&q,c->transaction);
    if(op==TD_RM_NATIVE_RESERVE){
        put(p+64,d->reservation,8);put(p+72,d->input_address,8);
        put(p+80,d->cipher_address,8);put(p+88,d->tag_address,8);
        put(p+96,d->length,4);memcpy(p+100,d->nonce,12);
        memcpy(p+112,d->header,128);
    }
    st=cc_spdm_record_encode(&c->session->records,p,plain,NULL,0,tx,&n);
    wipe(p,CC_SESSION_BUF_LEN);
    if(st==CC_OK && n!=expected)st=CC_ERR_SIZE;
    if(st==CC_OK)st=c->courier(c->courier_ctx,tx,n,rx,&m);
    if(st==CC_OK)st=client_check(c);
    if(st==CC_OK && m!=sizeof rx)st=CC_ERR_SIZE;
    if(st==CC_OK){n=CC_SESSION_BUF_LEN;
        st=cc_spdm_record_decode(&c->session->records,rx,m,p,&n);}
    wipe(tx,sizeof tx);wipe(rx,sizeof rx);
    if(st!=CC_OK)goto fail;
    if(n!=REPLY || !valid(p) || p[5]!=(op|0x80) ||
       get(p+8,8)!=c->transaction || get(p+16,4)!=0 ||
       get(p+24,8)!=cookie || get(p+32,8)!=generation ||
       get(p+40,8)!=q.next_generation || get(p+64,8)!=reservation ||
       p[73]!=0 || !zero(p+86,42))
        {st=CC_ERR_AUTH;goto fail;}
    uint8_t expected_status=op==TD_RM_NATIVE_RESERVE?TD_RM_NATIVE_QUEUED:
        op==TD_RM_NATIVE_ACK_RESULT?TD_RM_NATIVE_ACKED:0;
    if((expected_status && p[72]!=expected_status) ||
       (op==TD_RM_NATIVE_RESULT && p[72]!=TD_RM_NATIVE_PENDING &&
        p[72]!=TD_RM_NATIVE_SUCCESS) ||
       (op==TD_RM_NATIVE_RESERVE && memcmp(p+74,d->nonce,12)) ||
       (op!=TD_RM_NATIVE_RESERVE && !zero(p+74,12)))
        {st=CC_ERR_AUTH;goto fail;}
    st=client_check(c);if(st!=CC_OK)goto fail;
    out->reservation=reservation;out->status=p[72];out->error=p[73];
    if(op==TD_RM_NATIVE_RESERVE)memcpy(out->nonce,p+74,12);
    wipe(p,CC_SESSION_BUF_LEN);c->phase=TD_RM_READY;return CC_OK;
fail:
    wipe(out,sizeof(*out));
    if(c->magic==CLIENT_MAGIC)wipe(c->session->msgbuf,CC_SESSION_BUF_LEN);
    return client_fail(c,st);
}

cc_status_t td_rm_client_reserve_native(td_rm_client_t *c,uint64_t cookie,
    uint64_t generation,const td_rm_native_reservation_t *d,
    td_rm_native_reply_t *out)
{
    return native_client_call(c,TD_RM_NATIVE_RESERVE,cookie,generation,
                              d?d->reservation:0,d,out);
}
cc_status_t td_rm_client_native_result(td_rm_client_t *c,uint64_t cookie,
    uint64_t generation,uint64_t reservation,td_rm_native_reply_t *out)
{
    return native_client_call(c,TD_RM_NATIVE_RESULT,cookie,generation,
                              reservation,NULL,out);
}
cc_status_t td_rm_client_native_ack_result(td_rm_client_t *c,uint64_t cookie,
    uint64_t generation,uint64_t reservation,td_rm_native_reply_t *out)
{
    return native_client_call(c,TD_RM_NATIVE_ACK_RESULT,cookie,generation,
                              reservation,NULL,out);
}
