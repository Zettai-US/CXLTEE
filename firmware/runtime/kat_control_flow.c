/* Complete TEST enrollment, actual phase union, modeled GPU. Never deployment. */
#include "control_state.h"
#include "td_gpu_bootstrap.h"
#include "rv64_fixture.h"
#include "plat_loopback.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
extern cc_session_t *rv_host_requester(void);
static cxltee_control_state_t saved;
static cc_session_t saved_q;
static td_gpu_peer_t peer;
static lb_ctx_t loop;
static cc_platform_t backend_platform;
#if defined(TD_RUNTIME_RM_TEST) && defined(TD_RUNTIME_GPU_BACKEND_TEST)
static td_gpu_peer_t peer_checkpoint;
static lb_ctx_t loop_checkpoint;
void runtime_control_gpu_checkpoint(int restore_state)
{
    if (restore_state) {
        peer = peer_checkpoint;
        loop = loop_checkpoint;
    } else {
        peer_checkpoint = peer;
        loop_checkpoint = loop;
    }
}
#endif
static uint32_t random_state;
static unsigned calls,assertions;
static int handoff_fault;
static cxltee_control_state_t *bootstrap_control;
static uint8_t bootstrap_record[TD_GPU_RECORD_CAPACITY];
static size_t bootstrap_record_len;
static unsigned bootstrap_fault,bootstrap_sends;
typedef void (*trace_fn)(const uint8_t*,size_t,const uint8_t*,size_t,int);
static trace_fn trace;
static uint8_t captured_master[32],captured_keys[13*32],captured_public[97];
static uint32_t captured_ids[13];
void runtime_control_trace(trace_fn callback){trace=callback;}
void runtime_control_material(uint8_t master[32],uint32_t ids[13],uint8_t keys[13*32],uint8_t public_key[97])
{
    memcpy(master,captured_master,32);memcpy(ids,captured_ids,sizeof captured_ids);
    memcpy(keys,captured_keys,sizeof captured_keys);memcpy(public_key,captured_public,97);
}
#define CHECK(x) do {++assertions;assert(x);}while(0)
static int zero(const void *p,size_t n){const uint8_t *b=p;uint8_t v=0;while(n--)v|=*b++;return !v;}
static cc_status_t random_bytes(void *ctx,uint8_t *p,size_t n)
{(void)ctx;for(size_t i=0;i<n;++i){random_state=1664525*random_state+1013904223;p[i]=(uint8_t)(random_state>>24);}return CC_OK;}
static cc_status_t forbidden_io(void *ctx,const uint8_t *p,size_t n,uint8_t *out,size_t *m)
{(void)ctx;(void)p;(void)n;(void)out;(void)m;CHECK(0);return CC_ERR_INTERNAL;}
static cc_status_t forbidden_install(void *ctx,unsigned slot,const uint8_t *p,size_t n)
{(void)ctx;(void)slot;(void)p;(void)n;CHECK(0);return CC_ERR_INTERNAL;}
static const cc_platform_t platform={.send_recv=forbidden_io,.random=random_bytes,.key_install=forbidden_install};
cc_status_t runtime_control_gpu_backend(void *ctx,const uint8_t *p,size_t n,uint8_t *out,size_t *m)
{
    (void)ctx;cc_spdm_transport_type_t kind=(cc_spdm_transport_type_t)p[0];cc_nv_spdm_view_t view;
    CHECK(cc_nv_spdm_parse(p,n,kind,&view)==CC_OK);
    size_t bytes=*m-12;cc_status_t s=backend_platform.send_recv(backend_platform.ctx,view.payload,view.length,out+12,&bytes);
    if(s!=CC_OK)return s;
    CHECK(cc_nv_spdm_header(kind,bytes,out)==CC_OK);*m=bytes+12;return CC_OK;
}
static cc_status_t backend(void *ctx,const uint8_t *p,size_t n,uint8_t *out,size_t *m)
{
#if defined(TD_RUNTIME_RM_TEST) && defined(TD_RUNTIME_GPU_BACKEND_TEST)
    extern cc_status_t runtime_gpu_backend_test(void *,const uint8_t *,size_t,uint8_t *,size_t *);
    return runtime_gpu_backend_test(ctx,p,n,out,m);
#else
    return runtime_control_gpu_backend(ctx,p,n,out,m);
#endif
}
static cc_status_t courier(void *ctx,const uint8_t *p,size_t n,uint8_t *out,size_t *m)
{
    (void)ctx;++calls;cc_status_t status=td_gpu_peer_handle(&peer,p,n,out,m);
    if(handoff_fault==1 && *m)out[*m-1]^=1;
    if(handoff_fault==2)return CC_ERR_INTERNAL;
    if(trace)trace(p,n,out,*m,status);
    return status;
}
static void restore(void)
{
    *rv_fixture_control()=saved;*rv_host_requester()=saved_q;
    rv_fixture_set_clock(UINT64_C(1792992600),10);random_state=0x31415926;
    memset(&peer,0,sizeof peer);calls=0;
}
static void failed(cxltee_control_state_t *c)
{
    CHECK(c->phase==CXLTEE_CONTROL_FAILED);
    CHECK(zero(&c->storage,sizeof c->storage) && zero(&c->admission,sizeof c->admission) && zero(&c->responder,sizeof c->responder));
    CHECK(cxltee_control_poll(c)==CC_ERR_STATE);
}
static cc_status_t bootstrap_receive(void *ctx,uint8_t *out,size_t *n)
{
    (void)ctx;CHECK(*n>=bootstrap_record_len);
    memcpy(out,bootstrap_record,bootstrap_record_len);*n=bootstrap_record_len;
    if(bootstrap_fault==1)out[*n-1]^=1;
    return CC_OK;
}
static cc_status_t bootstrap_send(void *ctx,const uint8_t *in,size_t n)
{
    (void)ctx;bootstrap_sends++;
    if(bootstrap_fault==2)return CC_ERR_INTERNAL;
    uint8_t plain[32];size_t m=sizeof plain;
    CHECK(cc_spdm_record_decode(&bootstrap_control->responder.records,in,n,plain,&m)==CC_OK);
    CHECK(m==32 && !memcmp(plain,"CTGR",4) && plain[5]==0x85);
    return CC_OK;
}
static void test_bootstrap(cxltee_control_state_t *c)
{
    static cxltee_control_state_t checkpoint;
    static cc_session_t requester;
    static td_gpu_peer_t peer_copy;
    checkpoint=*c;requester=*rv_host_requester();peer_copy=peer;bootstrap_control=c;
    for(unsigned fault=0;fault<3;fault++){
        *c=checkpoint;*rv_host_requester()=requester;peer=peer_copy;
        bootstrap_fault=fault;bootstrap_sends=0;
        uint8_t header[32]={'C','T','G','R',1,5};
        uint64_t transaction=peer.transaction+1;
        for(unsigned i=0;i<8;i++)header[8+i]=(uint8_t)(transaction>>(8*i));
        bootstrap_record_len=sizeof bootstrap_record;
        CHECK(cc_spdm_record_encode(&c->responder.records,header,sizeof header,NULL,0,
                                     bootstrap_record,&bootstrap_record_len)==CC_OK);
        td_rm_client_t rm={0};uint8_t rx[TD_GPU_RECORD_CAPACITY],tx[TD_GPU_RECORD_CAPACITY];
        td_gpu_bootstrap_io_t io={bootstrap_receive,bootstrap_send,forbidden_io,NULL,1};
        cc_status_t status=td_gpu_bootstrap_run(&peer,&rm,&io,rx,tx);
        CHECK(zero(rx,sizeof rx) && zero(tx,sizeof tx));
        if(fault)CHECK(status!=CC_OK && zero(&rm,sizeof rm));
        else CHECK(status==CC_OK && rm.phase==TD_RM_READY && zero(&peer,sizeof peer) && bootstrap_sends==1);
    }
    *c=checkpoint;*rv_host_requester()=requester;peer=peer_copy;
}
static void test_handoff(cxltee_control_state_t *c)
{
    static cxltee_control_state_t checkpoint;
    static cc_session_t requester;
    static td_gpu_peer_t peer_copy;
    checkpoint=*c;requester=*rv_host_requester();peer_copy=peer;
    trace_fn saved_trace=trace;trace=NULL;
    for(int fault=0;fault<3;fault++){
        *c=checkpoint;*rv_host_requester()=requester;peer=peer_copy;handoff_fault=fault;
        cc_status_t status=td_gpu_relay_handoff(&c->storage.gpu.relay);
        if(fault){CHECK(status!=CC_OK && c->storage.gpu.relay.phase==TD_GPU_FAILED);}
        else {
            CHECK(status==CC_OK && peer.phase==TD_GPU_HANDED_OFF);
            cc_session_t after_ack=*rv_host_requester();
            CHECK(td_gpu_peer_release(&peer)==CC_OK && zero(&peer,sizeof peer));
            CHECK(!memcmp(&after_ack,rv_host_requester(),sizeof after_ack));
            CHECK(td_gpu_peer_release(&peer)!=CC_OK);
            CHECK(td_gpu_relay_handoff(&c->storage.gpu.relay)!=CC_OK);
        }
    }
    *c=checkpoint;*rv_host_requester()=requester;peer=peer_copy;handoff_fault=0;
    CHECK(td_gpu_peer_release(&peer)!=CC_OK); /* Cannot guess final RPC. */
    *c=checkpoint;*rv_host_requester()=requester;peer=peer_copy;trace=saved_trace;
}
int runtime_control_test_run(void)
{
    assertions=0;saved=*rv_fixture_control();saved_q=*rv_host_requester();
    cxltee_control_state_t *c=rv_fixture_control();
    CHECK(c->phase==CXLTEE_CONTROL_ENROLLMENT && c->storage.enroll.context.phase==TD_ENROLL_ADMITTED);
    for(unsigned phase=TD_ENROLL_READY;phase<TD_ENROLL_ADMITTED;++phase){
        restore();c->storage.enroll.context.phase=phase;
        CHECK(cxltee_control_enter_gpu(c,&platform,courier,NULL)!=CC_OK && !calls);failed(c);
    }
    restore();rv_fixture_set_clock(UINT64_C(1792992601),210);
    CHECK(cxltee_control_enter_gpu(c,&platform,courier,NULL)==CC_ERR_AUTH && !calls);failed(c);
    restore();c->responder.secrets.export_master_secret[0]^=1;
    CHECK(cxltee_control_enter_gpu(c,&platform,courier,NULL)==CC_ERR_AUTH && !calls);failed(c);
    restore();
    CHECK(cxltee_control_enter_gpu(c,(void*)c,courier,NULL)==CC_ERR_UNSUPPORTED);
    CHECK(!memcmp(c,&saved,sizeof saved) && !calls);
    CHECK(td_gpu_peer_init(&peer,rv_host_requester(),backend,NULL)==CC_OK);
    memset(c->storage.enroll.proof_bytes,0x5a,sizeof c->storage.enroll.proof_bytes);
    memset(&c->storage.enroll.proof,0x5a,sizeof c->storage.enroll.proof);
    CHECK(cxltee_control_enter_gpu(c,&platform,courier,NULL)==CC_OK && !calls);
    CHECK(c->phase==CXLTEE_CONTROL_GPU && cxltee_control_poll(c)==CC_OK);
    CHECK(zero((uint8_t*)&c->storage+sizeof c->storage.gpu,sizeof c->storage-sizeof c->storage.gpu));
    CHECK(zero(c->storage.gpu.evidence,sizeof c->storage.gpu.evidence));
    static const uint8_t chain[512]={1,2,3},measurement[8]={0x11,0x60,0,0,0,0,0,0};
    lb_init(&loop,&backend_platform,chain,sizeof chain,measurement,sizeof measurement);
    loop.hash=CC_HASH_SHA384;loop.hash_len=48;
#ifdef TD_RUNTIME_MAINTENANCE_TEST
    loop.maintenance_period=2;
#endif
    cc_session_t *gpu=&c->storage.gpu.requester;
    CHECK(cc_session_open(gpu,0x11,CC_SPDM_HASH_SHA_384,0)==CC_OK);
    CHECK(cc_session_authenticate_peer_p384(gpu,loop.identity_pub,loop.identity_pub_len)==CC_OK);
    uint8_t nonce[32];size_t evidence_len=sizeof c->storage.gpu.evidence;
    CHECK(cc_session_attest(gpu,0,nonce,c->storage.gpu.evidence,&evidence_len)==CC_OK);
    /* The loopback report is a TEST model, not production GPU measurement evidence. */
    CHECK(cc_session_rm_start(gpu)==CC_OK && gpu->rm.active);
    memcpy(captured_master,gpu->secrets.export_master_secret,32);
    memcpy(captured_public,loop.identity_pub,97);
    for(unsigned i=0;i<13;++i){
        CHECK(gpu->rm.globals[i].generation==0);
        captured_ids[i]=gpu->rm.globals[i].id;
        memcpy(captured_keys+32*i,gpu->rm.globals[i].key,32);
    }
    CHECK(cxltee_control_poll(c)==CC_OK && calls>5);
    test_handoff(c);
    test_bootstrap(c);
#ifdef TD_RUNTIME_MAINTENANCE_TEST
    CHECK(cxltee_control_start_rm(c)==CC_OK);
    CHECK(td_gpu_relay_handoff(&c->storage.gpu.relay)==CC_OK);
    CHECK(td_gpu_peer_release(&peer)==CC_OK);
    extern int runtime_maintenance_test(cxltee_control_state_t *,cc_session_t *,lb_ctx_t *);
    CHECK(runtime_maintenance_test(c,rv_host_requester(),&loop)>0);
#endif
#ifdef TD_RUNTIME_RM_TEST
    extern int runtime_rm_service_test(cxltee_control_state_t *,cc_session_t *);
    CHECK(runtime_rm_service_test(c,rv_host_requester())>0);
#endif
    rv_fixture_set_clock(UINT64_C(1792992601),210);
    CHECK(cxltee_control_poll(c)==CC_ERR_AUTH);failed(c);
    td_gpu_peer_close(&peer);cxltee_control_close(c);CHECK(zero(c,sizeof(*c)));
    restore();printf("Runtime control phase union: %u assertions PASS (TEST identities, modeled GPU)\n",assertions);
    return (int)assertions;
}
