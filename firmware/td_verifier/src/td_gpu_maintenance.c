#include "td_gpu_maintenance.h"
#include "cc_channel_binding.h"
#include <string.h>

#define SERVER_MAGIC UINT32_C(0x474d5331)
#define CLIENT_MAGIC UINT32_C(0x474d4331)
#define HEADER 32u
#define REQUEST (HEADER+TD_GPU_MAINT_INPUT_MAX)
_Static_assert(REQUEST<=CC_RESPONDER_BUF_LEN,"maintenance request exceeds responder scratch");
_Static_assert(TD_GPU_MAINT_REQUEST_BYTES!=TD_RM_REQUEST_RECORD_BYTES &&
               TD_GPU_MAINT_REQUEST_BYTES!=TD_RM_NATIVE_REQUEST_RECORD_BYTES &&
               TD_GPU_MAINT_REQUEST_BYTES!=TD_RM_RESERVE_REQUEST_RECORD_BYTES,
               "maintenance wire selector collides with RM");
enum { READY=1,BUSY,RESULT,FAILED };
enum { EXECUTE=1,READ,FINISH };
extern const uint8_t td_intel_root_der[];
extern const size_t td_intel_root_der_len;
static void wipe(void *p,size_t n){volatile uint8_t *b=p;while(n--)*b++=0;}
static int zero(const void *p,size_t n){const uint8_t *b=p;while(n--)if(*b++)return 0;return 1;}
static uint64_t get(const uint8_t *p,unsigned n)
{uint64_t v=0;for(unsigned i=0;i<n;++i)v|=(uint64_t)p[i]<<(8*i);return v;}
static void put(uint8_t *p,uint64_t v,unsigned n)
{for(unsigned i=0;i<n;++i)p[i]=(uint8_t)(v>>(8*i));}
static int overlap(const void *a,size_t n,const void *b,size_t m)
{uintptr_t x=(uintptr_t)a,y=(uintptr_t)b;return a && b && n && m && (x<=y?y-x<n:x-y<m);}
static size_t chunk(size_t n){return n<TD_GPU_FRAGMENT_MAX?n:TD_GPU_FRAGMENT_MAX;}
static void header(uint8_t *p,unsigned op,unsigned kind,uint64_t txn,size_t total,size_t offset,size_t bytes)
{
    memset(p,0,HEADER);memcpy(p,"CTGM",4);p[4]=1;p[5]=(uint8_t)op;p[6]=(uint8_t)kind;
    put(p+8,txn,8);put(p+16,total,4);put(p+20,offset,4);put(p+24,bytes,4);
}
static int valid(const uint8_t *p,size_t n)
{return n>=HEADER && !memcmp(p,"CTGM",4) && p[4]==1 && !p[7] && zero(p+28,4);}
static int input_valid(unsigned kind,size_t n)
{
    return (kind==TD_GPU_MAINT_HEARTBEAT && !n) ||
        (kind==TD_GPU_MAINT_AUTHORIZE && !n) ||
        (kind==TD_GPU_MAINT_MEASUREMENT && n==32) ||
        (kind==TD_GPU_MAINT_KEY_UPDATE && n==4) ||
        (kind==TD_GPU_MAINT_APPLICATION && n && n<=TD_GPU_MAINT_INPUT_MAX);
}

static cc_status_t server_fail(td_gpu_maintenance_server_t *s,cc_status_t status)
{
    wipe(s->result,s->capacity);s->result_length=s->next_offset=0;
    td_rm_server_close(s->rm);td_gpu_relay_close(s->relay);
    s->phase=FAILED;return status;
}
void td_gpu_maintenance_server_close(td_gpu_maintenance_server_t *s)
{if(s){if(s->magic==SERVER_MAGIC)server_fail(s,CC_ERR_STATE);wipe(s,sizeof(*s));}}
int td_gpu_maintenance_idle(const td_gpu_maintenance_server_t *s)
{return s && s->magic==SERVER_MAGIC && s->phase==READY;}
static int server_alias(td_gpu_maintenance_server_t *s,const void *p,size_t n)
{
    td_rm_server_t *rm=s->rm;
    return overlap(p,n,s,sizeof(*s)) || overlap(p,n,rm,sizeof(*rm)) ||
        overlap(p,n,s->relay,sizeof(*s->relay)) || overlap(p,n,rm->gpu,sizeof(*rm->gpu)) ||
        overlap(p,n,rm->responder,sizeof(*rm->responder)) ||
        overlap(p,n,rm->admission,sizeof(*rm->admission)) || overlap(p,n,s->result,s->capacity) ||
        overlap(p,n,rm->responder->plat,sizeof(*rm->responder->plat)) ||
        overlap(p,n,rm->responder->cert_chain,rm->responder->cert_chain_len) ||
        overlap(p,n,rm->gpu->plat,sizeof(*rm->gpu->plat)) ||
        overlap(p,n,rm->responder->plat->ctx,1) || overlap(p,n,rm->gpu->plat->ctx,1) ||
        overlap(p,n,td_intel_root_der,td_intel_root_der_len);
}
static cc_status_t nested(void *ctx,uint8_t *p,size_t n,uint8_t *out,size_t *m)
{
    td_gpu_maintenance_server_t *s=ctx;
    if(s->magic!=SERVER_MAGIC || s->phase!=BUSY)return CC_ERR_STATE;
    if(s->nested_transaction!=s->relay->transaction){
        s->nested_mask=0;s->nested_transaction=s->relay->transaction;
    }
    return td_rm_server_nested_update(s->rm,p,n,out,m,&s->nested_mask);
}
cc_status_t td_gpu_maintenance_server_init(td_gpu_maintenance_server_t *s,
    td_rm_server_t *rm,td_gpu_relay_t *relay,uint8_t *result,size_t capacity)
{
    if(!s || !rm || !relay || !result)return CC_ERR_NULL;
    if(!zero(s,sizeof(*s)) || rm->phase!=TD_RM_READY || relay->phase!=TD_GPU_HANDED_OFF)
        return CC_ERR_STATE;
    if(capacity<CC_SESSION_BUF_LEN+CC_ATTEST_REQ_LEN || capacity>TD_GPU_MAINT_RESULT_MAX)
        return CC_ERR_SIZE;
    if(rm->responder!=relay->responder || rm->admission!=relay->admission ||
       rm->gpu->spdm_transport!=td_gpu_relay_exchange || rm->gpu->spdm_transport_ctx!=relay)
        return CC_ERR_STATE;
    td_gpu_maintenance_server_t view={.rm=rm,.relay=relay};
    if(server_alias(&view,s,sizeof(*s)) || server_alias(&view,result,capacity) ||
       overlap(result,capacity,s,sizeof(*s)) ||
       overlap(result,capacity,relay->tx,TD_GPU_RECORD_CAPACITY) ||
       overlap(result,capacity,relay->rx,TD_GPU_RECORD_CAPACITY))return CC_ERR_UNSUPPORTED;
    s->rm=rm;s->relay=relay;s->result=result;s->capacity=capacity;s->magic=SERVER_MAGIC;
    wipe(result,capacity);
    cc_status_t status=td_gpu_relay_set_nested(relay,nested,s);
    if(status!=CC_OK)return server_fail(s,status);
    s->phase=READY;return CC_OK;
}
cc_status_t td_gpu_maintenance_server_init_boot(td_gpu_maintenance_server_t *s,
    td_rm_server_t *rm,td_gpu_relay_t *relay,uint8_t *result,size_t capacity,
    td_gpu_authorize_fn authorize)
{
    if(!rm || !authorize)return CC_ERR_NULL;
    if(!rm->boot_only)return CC_ERR_STATE;
    cc_status_t status=td_gpu_maintenance_server_init(s,rm,relay,result,capacity);
    if(status==CC_OK)s->authorize=authorize;
    return status;
}
static cc_status_t execute(td_gpu_maintenance_server_t *s,const uint8_t *input,size_t n)
{
    if(s->rm->boot_only != (s->kind==TD_GPU_MAINT_AUTHORIZE))return CC_ERR_AUTH;
    if(s->kind==TD_GPU_MAINT_AUTHORIZE && !s->authorize)return CC_ERR_AUTH;
    s->phase=BUSY;s->nested_mask=0;s->nested_transaction=0;
    cc_status_t status=td_gpu_relay_resume(s->relay);
    if(status!=CC_OK)return status;
    size_t length=s->capacity;
    switch(s->kind){
    case TD_GPU_MAINT_AUTHORIZE: {
        uint8_t nonce[32]={0};
        /* The FPGA creates the challenge. The TD only asks to proceed after
         * GSP is ready; it cannot choose evidence, nonce or approval. */
        status=cc_session_attest(s->rm->gpu,0,nonce,s->result,&length);
        if(status==CC_OK)status=s->authorize(s->result,length,nonce);
        wipe(nonce,sizeof nonce);wipe(s->result,s->capacity);
        if(status==CC_OK && s->rm->boot_only)status=CC_ERR_AUTH;
        if(status==CC_OK){memcpy(s->result,TD_GPU_AUTH_RECEIPT,TD_GPU_AUTH_RECEIPT_BYTES);length=TD_GPU_AUTH_RECEIPT_BYTES;}
        break;
    }
    case TD_GPU_MAINT_HEARTBEAT:status=cc_session_heartbeat(s->rm->gpu);length=0;break;
    case TD_GPU_MAINT_KEY_UPDATE:
        /* Input is RM's four-byte diagnostic trigger ID; it never chooses
         * keys or controls the key-update algorithm. Always update both. */
        status=cc_session_key_update(s->rm->gpu,1);length=0;break;
    case TD_GPU_MAINT_MEASUREMENT:
        status=cc_session_attest_nonce(s->rm->gpu,0,input,s->result,&length);break;
    case TD_GPU_MAINT_APPLICATION:
        status=cc_session_exchange(s->rm->gpu,input,n,s->result,&length);break;
    default:return CC_ERR_UNSUPPORTED;
    }
    if(status==CC_OK)status=td_rm_server_poll(s->rm);
    if(status==CC_OK)status=td_gpu_relay_handoff(s->relay);
    if(status!=CC_OK)return status;
    if(length>s->capacity)return CC_ERR_SIZE;
    s->result_length=length;s->next_offset=0;s->phase=RESULT;return CC_OK;
}
cc_status_t td_gpu_maintenance_handle(td_gpu_maintenance_server_t *s,
    const uint8_t *in,size_t n,uint8_t *out,size_t *m)
{
    if(!s || !in || !out || !m)return CC_ERR_NULL;
    if(s->magic!=SERVER_MAGIC || s->phase==FAILED)return CC_ERR_STATE;
    if(server_alias(s,in,n) || server_alias(s,out,TD_GPU_RECORD_CAPACITY) ||
       server_alias(s,m,sizeof(*m)) || overlap(in,n,out,TD_GPU_RECORD_CAPACITY) ||
       overlap(in,n,m,sizeof(*m)) || overlap(out,TD_GPU_RECORD_CAPACITY,m,sizeof(*m)))return CC_ERR_UNSUPPORTED;
    size_t capacity=*m;*m=0;
    cc_status_t status=CC_ERR_SIZE;
    uint8_t input[TD_GPU_MAINT_INPUT_MAX]={0};
    if(n!=TD_GPU_MAINT_REQUEST_BYTES || capacity<TD_GPU_RECORD_CAPACITY)goto bad;
    status=td_rm_server_poll(s->rm);if(status!=CC_OK)goto bad;
    uint8_t *p=s->rm->responder->scratch;size_t length=CC_RESPONDER_BUF_LEN;
    status=cc_spdm_record_decode(&s->rm->responder->records,in,n,p,&length);
    if(status!=CC_OK)goto bad;
    status=CC_ERR_AUTH;
    if(length!=REQUEST || !valid(p,length) || s->transaction==UINT64_MAX ||
       get(p+8,8)!=s->transaction+1)goto bad;
    unsigned op=p[5],kind=p[6];size_t total=get(p+16,4),offset=get(p+20,4),bytes=get(p+24,4);
    if(bytes>TD_GPU_MAINT_INPUT_MAX || !zero(p+HEADER+bytes,TD_GPU_MAINT_INPUT_MAX-bytes))goto bad;
    ++s->transaction;
    if(op==EXECUTE){
        if(s->phase!=READY || offset || total!=bytes || !input_valid(kind,bytes))goto bad;
        memcpy(input,p+HEADER,bytes);wipe(p,CC_RESPONDER_BUF_LEN);s->kind=kind;
        status=execute(s,input,bytes);wipe(input,sizeof input);
        if(status!=CC_OK)goto bad;
    }else if(op==READ || op==FINISH){
        if(s->phase!=RESULT || bytes || kind!=s->kind || total!=s->result_length || offset!=s->next_offset)goto bad;
        if((op==READ && offset>=total) || (op==FINISH && offset!=total))goto bad;
    }else goto bad;
    offset=s->next_offset;bytes=op==FINISH?0:chunk(s->result_length-offset);
    header(p,op|0x80,s->kind,s->transaction,s->result_length,offset,bytes);
    if(bytes)memcpy(p+HEADER,s->result+offset,bytes);
    status=td_rm_server_poll(s->rm);if(status!=CC_OK)goto bad;
    size_t produced=capacity;
    status=cc_spdm_record_encode(&s->rm->responder->records,p,HEADER+bytes,NULL,0,out,&produced);
    wipe(p,CC_RESPONDER_BUF_LEN);if(status!=CC_OK)goto bad;
    s->next_offset+=bytes;
    if(op==FINISH){wipe(s->result,s->capacity);s->result_length=s->next_offset=0;s->kind=0;s->phase=READY;}
    *m=produced;return CC_OK;
bad:
    wipe(input,sizeof input);wipe(out,capacity<TD_GPU_RECORD_CAPACITY?capacity:TD_GPU_RECORD_CAPACITY);
    return server_fail(s,status);
}

static cc_status_t client_fail(td_gpu_maintenance_client_t *c,cc_status_t status)
{
    td_gpu_peer_close(c->peer);td_rm_client_close(c->rm);
    wipe(c->tx,TD_GPU_RECORD_CAPACITY);wipe(c->rx,TD_GPU_RECORD_CAPACITY);
    wipe(c->binding,sizeof c->binding);c->phase=FAILED;return status;
}
void td_gpu_maintenance_client_close(td_gpu_maintenance_client_t *c)
{if(c){if(c->magic==CLIENT_MAGIC)client_fail(c,CC_ERR_STATE);wipe(c,sizeof(*c));}}
static cc_status_t client_check(td_gpu_maintenance_client_t *c)
{
    uint8_t binding[48];cc_status_t status=cc_session_td_binding(c->rm->session,binding);
    int same=status==CC_OK && !memcmp(binding,c->binding,48);wipe(binding,sizeof binding);
    return same && c->rm->phase==TD_RM_READY?CC_OK:CC_ERR_AUTH;
}
static int client_alias(td_gpu_maintenance_client_t *c,const void *p,size_t n)
{
    return overlap(p,n,c,sizeof(*c)) || overlap(p,n,c->rm,sizeof(*c->rm)) ||
        overlap(p,n,c->rm->session,sizeof(*c->rm->session)) || overlap(p,n,c->peer,sizeof(*c->peer)) ||
        overlap(p,n,c->io,sizeof(*c->io)) || overlap(p,n,c->tx,TD_GPU_RECORD_CAPACITY) ||
        overlap(p,n,c->rx,TD_GPU_RECORD_CAPACITY) ||
        overlap(p,n,c->rm->session->plat,sizeof(*c->rm->session->plat)) ||
        overlap(p,n,c->rm->session->plat->ctx,1) || overlap(p,n,c->rm->session->spdm_transport_ctx,1) ||
        overlap(p,n,c->io->ctx,1) || overlap(p,n,c->gpu_context,1) ||
        overlap(p,n,td_intel_root_der,td_intel_root_der_len);
}
cc_status_t td_gpu_maintenance_client_init(td_gpu_maintenance_client_t *c,
    td_rm_client_t *rm,td_gpu_peer_t *peer,const td_gpu_bootstrap_io_t *io,
    cc_plat_send_recv_fn backend,void *ctx,uint8_t *tx,uint8_t *rx)
{
    if(!c || !rm || !peer || !io || !backend || !tx || !rx)return CC_ERR_NULL;
    if(!zero(c,sizeof(*c)) || !zero(peer,sizeof(*peer)) || rm->phase!=TD_RM_READY ||
       !io->send || !io->receive || !io->max_records)return CC_ERR_STATE;
    td_gpu_maintenance_client_t view={.rm=rm,.peer=peer,.io=io};
    if(client_alias(&view,c,sizeof(*c)) || client_alias(&view,tx,TD_GPU_RECORD_CAPACITY) ||
       client_alias(&view,rx,TD_GPU_RECORD_CAPACITY) || overlap(tx,TD_GPU_RECORD_CAPACITY,rx,TD_GPU_RECORD_CAPACITY) ||
       overlap(c,sizeof(*c),tx,TD_GPU_RECORD_CAPACITY) || overlap(c,sizeof(*c),rx,TD_GPU_RECORD_CAPACITY))return CC_ERR_UNSUPPORTED;
    c->rm=rm;c->peer=peer;c->io=io;c->gpu_backend=backend;c->gpu_context=ctx;c->tx=tx;c->rx=rx;c->magic=CLIENT_MAGIC;
    if(cc_session_td_binding(rm->session,c->binding)!=CC_OK)return client_fail(c,CC_ERR_AUTH);
    c->phase=READY;return CC_OK;
}
static cc_status_t client_roundtrip(td_gpu_maintenance_client_t *c,unsigned op,unsigned kind,
    const uint8_t *in,size_t bytes,size_t total,size_t offset,size_t *plain)
{
    if(c->transaction==UINT64_MAX)return CC_ERR_IV_OVERFLOW;
    cc_status_t status=client_check(c);if(status!=CC_OK)return status;
    cc_session_t *session=c->rm->session;uint8_t *p=session->msgbuf;
    memset(p,0,REQUEST);header(p,op,kind,++c->transaction,total,offset,bytes);
    if(bytes)memcpy(p+HEADER,in,bytes);
    size_t sent=TD_GPU_RECORD_CAPACITY;
    status=cc_spdm_record_encode(&session->records,p,REQUEST,NULL,0,c->tx,&sent);
    wipe(p,CC_SESSION_BUF_LEN);if(status!=CC_OK)return status;
    status=c->io->send(c->io->ctx,c->tx,sent);wipe(c->tx,TD_GPU_RECORD_CAPACITY);
    if(status!=CC_OK)return status;
    if(op==EXECUTE){
        uint32_t records;
        for(records=0;records<c->io->max_records;++records){
            size_t received=TD_GPU_RECORD_CAPACITY;sent=TD_GPU_RECORD_CAPACITY;
            status=c->io->receive(c->io->ctx,c->rx,&received);
            if(status==CC_OK && received>TD_GPU_RECORD_CAPACITY)status=CC_ERR_SIZE;
            if(status==CC_OK)status=td_gpu_peer_handle(c->peer,c->rx,received,c->tx,&sent);
            wipe(c->rx,TD_GPU_RECORD_CAPACITY);
            if(status==CC_OK)status=c->io->send(c->io->ctx,c->tx,sent);
            wipe(c->tx,TD_GPU_RECORD_CAPACITY);if(status!=CC_OK)return status;
            if(c->peer->phase==TD_GPU_HANDED_OFF){
                if(c->peer->boot_handoff)return CC_ERR_AUTH;
                status=td_gpu_peer_release(c->peer);break;
            }
        }
        if(status!=CC_OK)return status;
        if(records==c->io->max_records)return CC_ERR_STATE;
    }
    size_t received=TD_GPU_RECORD_CAPACITY;
    status=c->io->receive(c->io->ctx,c->rx,&received);
    if(status==CC_OK && (!received || received>TD_GPU_RECORD_CAPACITY))status=CC_ERR_SIZE;
    if(status==CC_OK)status=client_check(c);
    *plain=CC_SESSION_BUF_LEN;
    if(status==CC_OK)status=cc_spdm_record_decode(&session->records,c->rx,received,p,plain);
    wipe(c->rx,TD_GPU_RECORD_CAPACITY);if(status!=CC_OK)return status;
    if(!valid(p,*plain) || p[5]!=(op|0x80) || p[6]!=kind || get(p+8,8)!=c->transaction)
        return CC_ERR_AUTH;
    return CC_OK;
}
cc_status_t td_gpu_maintenance_call(td_gpu_maintenance_client_t *c,uint32_t kind,
    const uint8_t *in,size_t n,uint8_t *out,size_t *m)
{
    if(!c || !m || (!in && n))return CC_ERR_NULL;
    if(c->magic!=CLIENT_MAGIC || c->phase==FAILED)return CC_ERR_STATE;
    if(client_alias(c,m,sizeof(*m)))return CC_ERR_UNSUPPORTED;
    size_t capacity=*m;
    if((!out && capacity) || capacity>TD_GPU_MAINT_RESULT_MAX)return CC_ERR_SIZE;
    if(client_alias(c,in,n) || client_alias(c,out,capacity) || overlap(in,n,out,capacity) ||
       overlap(in,n,m,sizeof(*m)) || overlap(out,capacity,m,sizeof(*m)))return CC_ERR_UNSUPPORTED;
    if(c->phase!=READY || !input_valid(kind,n))return CC_ERR_STATE;
    *m=0;c->phase=BUSY;wipe(out,capacity);
    cc_status_t status=client_check(c);
    if(status==CC_OK)status=td_gpu_peer_init(c->peer,c->rm->session,c->gpu_backend,c->gpu_context);
    size_t plain=0;
    if(status==CC_OK)status=client_roundtrip(c,EXECUTE,kind,in,n,n,0,&plain);
    if(status!=CC_OK)goto bad;
    uint8_t *p=c->rm->session->msgbuf;
    size_t total=get(p+16,4),offset=0;
    if(total>capacity){status=CC_ERR_SIZE;goto bad;}
    for(;;){
        size_t bytes=chunk(total-offset);
        if(get(p+16,4)!=total || get(p+20,4)!=offset || get(p+24,4)!=bytes || plain!=HEADER+bytes){status=CC_ERR_AUTH;goto bad;}
        if(bytes)memcpy(out+offset,p+HEADER,bytes);
        offset+=bytes;wipe(p,CC_SESSION_BUF_LEN);
        if(offset==total)break;
        status=client_roundtrip(c,READ,kind,NULL,0,total,offset,&plain);
        if(status!=CC_OK)goto bad;
    }
    status=client_roundtrip(c,FINISH,kind,NULL,0,total,total,&plain);
    if(status!=CC_OK)goto bad;
    if(plain!=HEADER || get(p+16,4)!=total || get(p+20,4)!=total || get(p+24,4)){status=CC_ERR_AUTH;goto bad;}
    wipe(p,CC_SESSION_BUF_LEN);status=client_check(c);if(status!=CC_OK)goto bad;
    *m=total;c->phase=READY;return CC_OK;
bad:
    wipe(out,capacity);return client_fail(c,status);
}
