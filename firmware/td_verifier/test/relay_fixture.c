#include "td_gpu_relay.h"
#include "rv64_fixture.h"
#include "plat_loopback.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

extern cc_session_t *rv_host_requester(void);
extern const uint8_t td_intel_root_der[];
static td_enroll_t saved_e;
static cc_responder_t saved_r;
static cc_session_t saved_q;
static td_admission_t admission;
static td_gpu_relay_t relay;
static td_gpu_peer_t peer;
static uint8_t tx[TD_GPU_RECORD_CAPACITY],rx[TD_GPU_RECORD_CAPACITY];
static uint8_t input[TD_GPU_PAYLOAD_MAX],output[TD_GPU_PAYLOAD_MAX];
static unsigned assertions,backend_calls,courier_calls,fail_at;
static int fault,gpu_backend,gpu_application;
static lb_ctx_t loop;
static cc_platform_t gpu_platform;
static cc_plat_send_recv_fn gpu_raw;
#define CHECK(x) do { ++assertions; assert(x); } while(0)
static int zero(const void *p,size_t n)
{ const uint8_t *b=p;uint8_t v=0;while(n--)v|=*b++;return !v; }
static void put(uint8_t *p,uint64_t x,unsigned n)
{ for(unsigned i=0;i<n;++i)p[i]=(uint8_t)(x>>(8*i)); }
static uint32_t get32(const uint8_t *p)
{ return (uint32_t)p[0]|(uint32_t)p[1]<<8|(uint32_t)p[2]<<16|(uint32_t)p[3]<<24; }

static cc_status_t backend(void *ctx,const uint8_t *in,size_t n,uint8_t *out,size_t *m)
{
    CHECK(ctx==&peer);++backend_calls;
    cc_spdm_transport_type_t kind=(cc_spdm_transport_type_t)get32(in);
    cc_nv_spdm_view_t view;CHECK(cc_nv_spdm_parse(in,n,kind,&view)==CC_OK);
    if(fault==1)return CC_ERR_INTERNAL;
    size_t bytes=view.length;
    if(gpu_backend){
        cc_spdm_transport_type_t expected=loop.established?(gpu_application?CC_SPDM_TRANSPORT_APPLICATION:CC_SPDM_TRANSPORT_SECURED):
            (loop.handshaking?CC_SPDM_TRANSPORT_SECURED:CC_SPDM_TRANSPORT_NORMAL);
        CHECK(kind==expected);
        bytes=*m-12;cc_status_t s=gpu_raw(&loop,view.payload,view.length,out+12,&bytes);
        if(s!=CC_OK)return s;
    }else for(size_t i=0;i<bytes;++i)out[12+i]=(uint8_t)(view.payload[bytes-1-i]^0xa7);
    CHECK(cc_nv_spdm_header(kind,bytes,out)==CC_OK);*m=bytes+12;
    if(fault==2)out[8]^=1;
    if(fault==3)out[0]=(uint8_t)((kind+1)%3);
    if(fault==4)*m=0;
    if(fault==5)*m=CC_NV_SPDM_MAX_FRAME+1;
    if(fault==6)rv_host_requester()->secrets.export_master_secret[0]^=1;
    if(fault==7)rv_fixture_set_clock(UINT64_C(1792992601),210);
    if(fault==8){
        memset(out+12,0,CC_NV_SPDM_MAX_PAYLOAD);
        CHECK(cc_nv_spdm_header(kind,CC_NV_SPDM_MAX_PAYLOAD,out)==CC_OK);*m=CC_NV_SPDM_MAX_FRAME;
    }
    if(fault==9){put(out+4,0,4);*m=12;}
    if(fault==10)--*m;
    if(fault==11)rv_host_requester()->records.tx.sequence_number=UINT64_MAX;
    if(fault==12)rv_host_requester()->peer_authenticated=0;
    return CC_OK;
}
static cc_status_t courier(void *ctx,const uint8_t *in,size_t n,uint8_t *out,size_t *m)
{
    CHECK(ctx==&relay);++courier_calls;
    if(fail_at==courier_calls && fault==20)return CC_ERR_INTERNAL;
    cc_spdm_record_ctx_t before=rv_host_requester()->records;
    cc_status_t s=td_gpu_peer_handle(&peer,in,n,out,m);
    if(fail_at==courier_calls){
        if(fault==21 && s==CC_OK)out[*m-1]^=1;
        if(fault==22)return CC_ERR_INTERNAL;
        if(fault==23)rv_fixture_set_clock(UINT64_C(1792992601),210);
        if(fault==24 && s==CC_OK)--*m;
        if(fault==25)rv_fixture_responder()->secrets.export_master_secret[0]^=1;
        if(fault==26)*m=0;
        if(fault==27)*m=TD_GPU_RECORD_CAPACITY+1;
        if(fault==28)rv_fixture_expire_after(2);
        if(fault>=30 && fault<=37 && s==CC_OK){
            /* Forge semantic faults as a TEST authenticated peer, not a courier capability. */
            uint8_t plain[TD_GPU_RECORD_CAPACITY];size_t len=sizeof plain;
            cc_spdm_record_ctx_t receiver=rv_fixture_responder()->records;
            CHECK(cc_spdm_record_decode(&receiver,out,*m,plain,&len)==CC_OK);
            const unsigned offsets[]={0,4,5,8,16,20,24,28};plain[offsets[fault-30]]^=1;
            *m=TD_GPU_RECORD_CAPACITY;
            CHECK(cc_spdm_record_encode(&before,plain,len,NULL,0,out,m)==CC_OK);
        }
    }
    return s;
}
/* Only TEST snapshots of already authenticated synthetic contexts. */
static void restore(void)
{
    memset(&relay,0,sizeof relay);memset(&peer,0,sizeof peer);
    *rv_fixture_enrollment()=saved_e;*rv_fixture_responder()=saved_r;*rv_host_requester()=saved_q;
    memset(saved_e.arena,0,saved_e.capacity);memset(saved_e.workspace,0,sizeof(*saved_e.workspace));
    rv_fixture_set_clock(UINT64_C(1792992600),10);
    backend_calls=courier_calls=fail_at=0;fault=gpu_backend=gpu_application=0;
}
static void open_pair(void)
{
    restore();
    CHECK(td_enroll_take_admission(rv_fixture_enrollment(),&admission)==TD_ENROLL_OK);
    CHECK(zero(rv_fixture_enrollment(),sizeof saved_e) && rv_fixture_clean_proof());
    CHECK(!memcmp(rv_fixture_responder(),&saved_r,sizeof saved_r));
    CHECK(td_gpu_peer_init(&peer,rv_host_requester(),backend,&peer)==CC_OK);
    CHECK(td_gpu_relay_init(&relay,&admission,rv_fixture_responder(),courier,&relay,tx,rx)==CC_OK);
}
static void failed_output(size_t n,size_t cap)
{
    CHECK(!n && zero(output,cap));
    CHECK(relay.phase==TD_GPU_FAILED && rv_fixture_responder()->state==CC_RSP_FAILED);
    CHECK(zero(&admission,sizeof admission) && zero(tx,sizeof tx) && zero(rx,sizeof rx));
    CHECK(zero(&rv_fixture_responder()->secrets,sizeof saved_r.secrets));
}
static cc_status_t transfer(size_t bytes,size_t *n)
{
    cc_spdm_transport_type_t type;
    return td_gpu_relay_exchange(&relay,CC_SPDM_TRANSPORT_APPLICATION,input,bytes,output,n,&type);
}
static void handoff_tests(void)
{
    restore();td_enroll_t *e=rv_fixture_enrollment();
    void *aliases[]={e,e->responder,e->arena,e->workspace,(void*)e->responder->plat,
                    (void*)e->responder->cert_chain,(void*)td_intel_root_der};
    for(size_t i=0;i<sizeof aliases/sizeof aliases[0];++i){
        CHECK(td_enroll_take_admission(e,aliases[i])==TD_ENROLL_ERR_ALIAS);
        CHECK(!memcmp(e,&saved_e,sizeof saved_e));
    }
    for(unsigned phase=1;phase<=3;++phase){
        restore();e->phase=phase;memset(&admission,0x5a,sizeof admission);
        CHECK(td_enroll_take_admission(e,&admission)==TD_ENROLL_ERR_STATE);
        CHECK(zero(&admission,sizeof admission) && rv_fixture_erased());
    }
    restore();rv_fixture_set_clock(UINT64_C(1792992601),210);
    CHECK(td_enroll_take_admission(e,&admission)==TD_ENROLL_ERR_ADMISSION && rv_fixture_erased());
    restore();e->responder->secrets.export_master_secret[0]^=1;
    CHECK(td_enroll_take_admission(e,&admission)==TD_ENROLL_ERR_TRANSPORT && rv_fixture_erased());
    restore();CHECK(td_enroll_take_admission(e,NULL)==TD_ENROLL_ERR_NULL);
    CHECK(!memcmp(e,&saved_e,sizeof saved_e));
}
static void direct_header(uint8_t *p,unsigned op,uint64_t txn,unsigned total,unsigned offset,unsigned kind)
{
    memset(p,0,32);memcpy(p,"CTGR",4);p[4]=1;p[5]=(uint8_t)op;
    put(p+8,txn,8);put(p+16,total,4);put(p+20,offset,4);put(p+24,kind,4);
}
static cc_status_t direct_send(const uint8_t *plain,size_t n)
{
    uint8_t sealed[TD_GPU_RECORD_CAPACITY],reply[TD_GPU_RECORD_CAPACITY];size_t a=sizeof sealed,b=sizeof reply;
    CHECK(cc_spdm_record_encode(&rv_fixture_responder()->records,plain,n,NULL,0,sealed,&a)==CC_OK);
    return td_gpu_peer_handle(&peer,sealed,a,reply,&b);
}
static void peer_protocol_tests(void)
{
    uint8_t p[33];
    for(unsigned field=0;field<9;++field){
        open_pair();direct_header(p,1,1,1,0,0);p[32]=9;
        switch(field){
        case 0:p[0]^=1;break;case 1:p[4]=2;break;case 2:p[6]=1;break;
        case 3:p[28]=1;break;case 4:p[5]=2;break;case 5:put(p+8,0,8);break;
        case 6:put(p+16,TD_GPU_PAYLOAD_MAX+1,4);break;case 7:put(p+20,1,4);break;
        case 8:put(p+24,3,4);break;
        }
        CHECK(direct_send(p,sizeof p)!=CC_OK && !backend_calls && peer.phase==TD_GPU_FAILED);
        CHECK(rv_host_requester()->state==CC_SESSION_FAILED);
        CHECK(zero(peer.request,sizeof peer.request) && zero(peer.response,sizeof peer.response));
    }
    open_pair();direct_header(p,1,1,2,0,0);p[32]=9;CHECK(direct_send(p,33)==CC_OK);
    direct_header(p,2,1,2,2,0);CHECK(direct_send(p,32)!=CC_OK && !backend_calls);
    open_pair();direct_header(p,1,1,1,0,0);p[32]=9;CHECK(direct_send(p,33)==CC_OK);
    direct_header(p,2,1,1,1,0);CHECK(direct_send(p,32)==CC_OK && backend_calls==1);
    CHECK(direct_send(p,32)!=CC_OK && backend_calls==1);
    for(unsigned change=0;change<7;++change){
        open_pair();direct_header(p,1,1,3,0,0);p[32]=9;CHECK(direct_send(p,33)==CC_OK);
        direct_header(p,1,1,3,1,0);p[32]=8;size_t len=33;
        switch(change){
        case 0:put(p+20,0,4);break;case 1:put(p+20,2,4);break;case 2:put(p+16,4,4);break;
        case 3:put(p+24,1,4);break;case 4:put(p+8,2,8);break;case 5:len=32;break;case 6:p[5]=4;len=32;break;
        }
        CHECK(direct_send(p,len)!=CC_OK && !backend_calls);
    }
    open_pair();direct_header(p,1,1,1,0,0);p[32]=9;
    uint8_t sealed[TD_GPU_RECORD_CAPACITY],reply[TD_GPU_RECORD_CAPACITY];size_t a=sizeof sealed,b=sizeof reply;
    CHECK(cc_spdm_record_encode(&rv_fixture_responder()->records,p,33,NULL,0,sealed,&a)==CC_OK);
    CHECK(td_gpu_peer_handle(&peer,sealed,a,reply,&b)==CC_OK);b=sizeof reply;
    CHECK(td_gpu_peer_handle(&peer,sealed,a,reply,&b)!=CC_OK && !b && !backend_calls && zero(reply,sizeof reply));
    for(size_t cut=0;cut<a;++cut){
        open_pair();b=sizeof reply;
        CHECK(td_gpu_peer_handle(&peer,sealed,cut,reply,&b)!=CC_OK && !b && !backend_calls && zero(reply,sizeof reply));
    }
}
static void alias_tests(void)
{
    open_pair();td_gpu_relay_t before=relay;td_admission_t admitted=admission;cc_responder_t rsp=*rv_fixture_responder();
    void *targets[]={&relay,&admission,rv_fixture_responder(),tx,rx,(void*)rsp.plat,(void*)rsp.cert_chain,(void*)td_intel_root_der,input};
    for(size_t i=0;i<sizeof targets/sizeof targets[0];++i){
        size_t n=0;cc_spdm_transport_type_t kind=CC_SPDM_TRANSPORT_NORMAL;
        CHECK(td_gpu_relay_exchange(&relay,kind,input,1,targets[i],&n,&kind)==CC_ERR_UNSUPPORTED);
        CHECK(!n && kind==CC_SPDM_TRANSPORT_NORMAL && !memcmp(&relay,&before,sizeof before));
        CHECK(!memcmp(&admission,&admitted,sizeof admitted) && !memcmp(rv_fixture_responder(),&rsp,sizeof rsp));
    }
    cc_spdm_transport_type_t kind=CC_SPDM_TRANSPORT_NORMAL;size_t n=sizeof output;
    CHECK(td_gpu_relay_exchange(&relay,kind,input,1,output,(size_t*)(void*)(output+sizeof output-1),&kind)==CC_ERR_UNSUPPORTED);
    CHECK(td_gpu_relay_exchange(&relay,kind,input,1,output,&n,(cc_spdm_transport_type_t*)(void*)&relay)==CC_ERR_UNSUPPORTED);
    CHECK(td_gpu_relay_exchange(&relay,kind,(void*)&admission,1,output,&n,&kind)==CC_ERR_UNSUPPORTED);
    CHECK(td_gpu_relay_exchange(&relay,kind,input,1,output,&n,NULL)==CC_ERR_NULL);
    CHECK(n==sizeof output && !memcmp(&relay,&before,sizeof before) && !courier_calls);
    td_gpu_peer_t psaved=peer;cc_session_t qs=*rv_host_requester();
    void *peer_targets[]={&peer,rv_host_requester(),(void*)qs.plat,(void*)td_intel_root_der,input};
    for(size_t i=0;i<sizeof peer_targets/sizeof peer_targets[0];++i){
        n=0;CHECK(td_gpu_peer_handle(&peer,input,1,peer_targets[i],&n)==CC_ERR_UNSUPPORTED);
        CHECK(!n && !memcmp(&peer,&psaved,sizeof peer) && !memcmp(rv_host_requester(),&qs,sizeof qs));
    }
    CHECK(td_gpu_peer_handle(&peer,input,1,output,(size_t*)(void*)(output+TD_GPU_RECORD_CAPACITY-1))==CC_ERR_UNSUPPORTED);
    CHECK(td_gpu_peer_init(&peer,rv_host_requester(),backend,&peer)==CC_ERR_STATE);
    CHECK(td_gpu_relay_init(&relay,&admission,rv_fixture_responder(),courier,&relay,tx,rx)==CC_ERR_STATE);
    CHECK(td_gpu_relay_init(&relay,&admission,rv_fixture_responder(),courier,&relay,tx,tx)==CC_ERR_UNSUPPORTED);
    CHECK(td_gpu_relay_init((void*)td_intel_root_der,&admission,rv_fixture_responder(),courier,&relay,tx,rx)==CC_ERR_UNSUPPORTED);
    CHECK(td_gpu_peer_init((void*)td_intel_root_der,rv_host_requester(),backend,&peer)==CC_ERR_UNSUPPORTED);
    CHECK(!memcmp(&peer,&psaved,sizeof peer) && !memcmp(&relay,&before,sizeof before));
}
static void nested_gpu(void)
{
    static const uint8_t chain[512]={1,2,3},measurement[8]={0x11,0x60,0,0,0,0,0,0};
    open_pair();gpu_backend=1;
    lb_init(&loop,&gpu_platform,chain,sizeof chain,measurement,sizeof measurement);
    loop.hash=CC_HASH_SHA384;loop.hash_len=48;gpu_raw=gpu_platform.send_recv;
    cc_session_t gpu;CHECK(cc_session_init_firmware(&gpu,&gpu_platform)==CC_OK);
    CHECK(cc_session_set_spdm_transport(&gpu,td_gpu_relay_exchange,&relay)==CC_OK);
    CHECK(cc_session_open(&gpu,0x11,CC_SPDM_HASH_SHA_384,0)==CC_OK);
    CHECK(cc_session_authenticate_peer_p384(&gpu,loop.identity_pub,loop.identity_pub_len)==CC_OK);
    uint8_t nonce[32],evidence[128];size_t n=sizeof evidence;
    CHECK(cc_session_attest(&gpu,0,nonce,evidence,&n)==CC_OK);
    gpu_application=1;
    const uint8_t app[4]={0x11,0xe0,0,0};n=sizeof evidence;
    CHECK(cc_session_exchange(&gpu,app,sizeof app,evidence,&n)==CC_OK);
    CHECK(backend_calls==loop.messages_handled && backend_calls>5);
    cc_session_close(&gpu);td_gpu_relay_close(&relay);td_gpu_peer_close(&peer);
    CHECK(zero(&relay,sizeof relay) && zero(&peer,sizeof peer));
}
static void init_failure_tests(void)
{
    restore();memset(&admission,0,sizeof admission);
    CHECK(td_gpu_relay_init(&relay,&admission,rv_fixture_responder(),courier,&relay,tx,rx)==CC_ERR_AUTH);
    CHECK(relay.phase==TD_GPU_FAILED && rv_fixture_responder()->state==CC_RSP_FAILED && !courier_calls);
    restore();CHECK(td_enroll_take_admission(rv_fixture_enrollment(),&admission)==TD_ENROLL_OK);
    rv_fixture_responder()->state=CC_RSP_RESET;
    CHECK(td_gpu_relay_init(&relay,&admission,rv_fixture_responder(),courier,&relay,tx,rx)==CC_ERR_AUTH);
    CHECK(zero(&admission,sizeof admission));
    restore();rv_host_requester()->peer_authenticated=0;
    CHECK(td_gpu_peer_init(&peer,rv_host_requester(),backend,&peer)==CC_ERR_AUTH);
    CHECK(peer.phase==TD_GPU_FAILED && rv_host_requester()->state==CC_SESSION_FAILED);
    open_pair();size_t n=sizeof output;cc_spdm_transport_type_t kind;
    CHECK(td_gpu_relay_exchange(&relay,CC_SPDM_TRANSPORT_NORMAL,NULL,1,output,&n,&kind)==CC_ERR_NULL);
    failed_output(n,sizeof output);
    open_pair();n=sizeof output;
    CHECK(td_gpu_relay_exchange(&relay,(cc_spdm_transport_type_t)3,input,1,output,&n,&kind)==CC_ERR_UNSUPPORTED);
    failed_output(n,sizeof output);
    open_pair();n=0;CHECK(transfer(1,&n)==CC_ERR_SIZE);failed_output(n,0);
    open_pair();n=sizeof output;CHECK(transfer(TD_GPU_PAYLOAD_MAX+1,&n)==CC_ERR_SIZE);failed_output(n,sizeof output);
    open_pair();n=TD_GPU_RECORD_CAPACITY-1;memset(output,0x5a,sizeof output);
    CHECK(td_gpu_peer_handle(&peer,input,1,output,&n)==CC_ERR_SIZE && !n);
    CHECK(zero(output,TD_GPU_RECORD_CAPACITY-1) && output[TD_GPU_RECORD_CAPACITY-1]==0x5a && peer.phase==TD_GPU_FAILED);
}
int relay_test_run(void)
{
    assertions=0;saved_e=*rv_fixture_enrollment();saved_r=*rv_fixture_responder();saved_q=*rv_host_requester();
    CHECK(saved_e.phase==TD_ENROLL_ADMITTED);handoff_tests();
    for(size_t i=0;i<sizeof input;++i)input[i]=(uint8_t)i;
    const size_t sizes[]={1,31,2047,2048,2049,4096,4160};
    for(unsigned kind=0;kind<3;++kind){
        open_pair();
        for(unsigned j=0;j<sizeof sizes/sizeof sizes[0];++j){
            size_t n=sizeof output;cc_spdm_transport_type_t type=(cc_spdm_transport_type_t)99;
            CHECK(td_gpu_relay_exchange(&relay,(cc_spdm_transport_type_t)kind,input,sizes[j],output,&n,&type)==CC_OK);
            CHECK(n==sizes[j] && (unsigned)type==kind && backend_calls==j+1 && peer.phase==TD_GPU_READY);
            for(size_t i=0;i<n;++i)CHECK(output[i]==(uint8_t)(input[n-1-i]^0xa7));
            CHECK(zero(peer.request,sizeof peer.request) && zero(peer.response,sizeof peer.response));
        }
    }
    for(int f=1;f<=12;++f){
        open_pair();fault=f;size_t n=sizeof output;memset(output,0x5a,n);
        CHECK(transfer(sizeof input,&n)!=CC_OK && backend_calls==1);failed_output(n,sizeof output);
    }
    /* Max request/reply: PUSH x3, EXECUTE, PULL x2, FINISH. */
    for(int f=20;f<=37;++f)for(unsigned at=1;at<=7;++at){
        if(f==29)continue;
        open_pair();fault=f;fail_at=at;size_t n=sizeof output;memset(output,0x5a,n);
        cc_status_t status=transfer(sizeof input,&n);
        if(status==CC_OK)fprintf(stderr,"Unexpected success: fault=%d exchange=%u\n",f,at);
        CHECK(status!=CC_OK);failed_output(n,sizeof output);
        CHECK(backend_calls<=1);
        n=sizeof output;CHECK(transfer(sizeof input,&n)==CC_ERR_STATE);
        td_gpu_peer_close(&peer); /* Remote cleanup after a lost courier ACK requires runtime policy. */
    }
    open_pair();size_t n=1;memset(output,0x5a,sizeof output);
    CHECK(transfer(2049,&n)!=CC_OK);failed_output(n,1);CHECK(output[1]==0x5a);
    open_pair();relay.transaction=UINT64_MAX;n=sizeof output;
    CHECK(transfer(1,&n)!=CC_OK && !backend_calls);failed_output(n,sizeof output);
    open_pair();rv_fixture_responder()->records.tx.sequence_number=UINT64_MAX;n=sizeof output;
    CHECK(transfer(1,&n)!=CC_OK && !backend_calls);failed_output(n,sizeof output);
    peer_protocol_tests();alias_tests();init_failure_tests();nested_gpu();restore();
    printf("Encrypted TD GPU relay: %u assertions PASS (synthetic identity, modeled GPU only)\n",assertions);
    return (int)assertions;
}
