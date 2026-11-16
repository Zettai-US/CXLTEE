/* TEST ONLY: two threads carry actual encrypted C endpoints over bounded Unix
 * sockets. TD enrollment is the existing synthetic proof fixture; GPU is a
 * software responder, not a physical GPU. Snapshot reuse is confined here. */
#include "control_state.h"
#include "td_gpu_maintenance.h"
#include "plat_loopback.h"
#include "rv64_fixture.h"
#include <assert.h>
#include <pthread.h>
#include <stdatomic.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>

static cxltee_control_state_t saved, *control;
static cc_session_t saved_td,*td;
static lb_ctx_t saved_gpu,*gpu;
static td_rm_client_t rm;
static td_gpu_peer_t peer;
static td_gpu_maintenance_client_t client;
static uint8_t tx[TD_GPU_RECORD_CAPACITY],rx[TD_GPU_RECORD_CAPACITY];
static int sockets[2], fault;
static unsigned assertions,backend_calls,nested_calls;
static uint64_t nested_generation[2];
static int nested_enabled,nested_done;
static atomic_int stop_worker;
static cc_status_t worker_result;
#define CHECK(x) do {++assertions;if(!(x)){fprintf(stderr,"maintenance FAIL line %d: %s\n",__LINE__,#x);assert(x);}}while(0)
static int zero(const void *p,size_t n){const uint8_t *b=p;while(n--)if(*b++)return 0;return 1;}
static cc_status_t send_record(void *ctx,const uint8_t *p,size_t n)
{
    int fd=*(int *)ctx;
    return send(fd,p,n,MSG_NOSIGNAL)==(ssize_t)n?CC_OK:CC_ERR_INTERNAL;
}
static cc_status_t receive_record(void *ctx,uint8_t *p,size_t *n)
{
    ssize_t got=recv(*(int *)ctx,p,*n,MSG_TRUNC);
    if(got<=0 || (size_t)got>*n)return CC_ERR_INTERNAL;
    *n=(size_t)got;return CC_OK;
}
static cc_status_t exchange(void *ctx,const uint8_t *p,size_t n,uint8_t *out,size_t *m)
{
    cc_status_t status=send_record(ctx,p,n);
    if(status==CC_OK)status=receive_record(ctx,out,m);
    return status;
}
static td_gpu_bootstrap_io_t io={receive_record,send_record,exchange,&sockets[1],256};
static void *firmware_thread(void *unused)
{
    (void)unused;worker_result=CC_OK;
    while(!atomic_load(&stop_worker)) {
        size_t n=sizeof control->storage.gpu.rx,m=sizeof control->storage.gpu.tx;
        cc_status_t status=receive_record(&sockets[0],control->storage.gpu.rx,&n);
        if(status!=CC_OK){if(!atomic_load(&stop_worker))worker_result=status;break;}
        if(n==TD_GPU_MAINT_REQUEST_BYTES)
            status=td_gpu_maintenance_handle(&control->storage.gpu.maintenance,
                control->storage.gpu.rx,n,control->storage.gpu.tx,&m);
        else if(td_gpu_maintenance_idle(&control->storage.gpu.maintenance))
            status=td_rm_server_handle(&control->storage.gpu.rm_service,
                control->storage.gpu.rx,n,control->storage.gpu.tx,&m);
        else status=CC_ERR_STATE;
        if(status==CC_OK && fault==2)status=CC_ERR_INTERNAL;
        if(status==CC_OK && fault==3)control->storage.gpu.tx[m-1]^=1;
        if(status==CC_OK)status=send_record(&sockets[0],control->storage.gpu.tx,m);
        if(status!=CC_OK){worker_result=status;break;}
    }
    if(worker_result!=CC_OK)td_gpu_maintenance_server_close(&control->storage.gpu.maintenance);
    shutdown(sockets[0],SHUT_RDWR);return NULL;
}
static void rotate(uint8_t *secret,cc_spdm_dir_t *direction)
{
    uint8_t next[48];
    CHECK(cc_spdm_next_traffic_secret(&gpu->secrets,secret,next)==CC_OK);
    memcpy(secret,next,sizeof next);
    CHECK(cc_spdm_derive_aead_key_iv(&gpu->secrets,secret,direction->key,32,direction->salt,12)==CC_OK);
    direction->sequence_number=0;
}
static cc_status_t backend(void *ctx,const uint8_t *in,size_t n,uint8_t *out,size_t *m)
{
    (void)ctx;++backend_calls;
    cc_spdm_transport_type_t kind=(cc_spdm_transport_type_t)in[0];
    cc_nv_spdm_view_t view;
    CHECK(cc_nv_spdm_parse(in,n,kind,&view)==CC_OK);
    if(nested_enabled && (!nested_done || fault==9)){
        nested_done=1;
        for(unsigned i=0;i<(fault==6?3u:2u);++i){
            unsigned id=fault==5?2:i%2;
            td_rm_request_t q={TD_RM_GLOBAL_UPDATE,id,0,id<2?nested_generation[id]:0,0};
            td_rm_reply_t reply;
            cc_status_t status=td_rm_client_call(&rm,&q,&reply);
            ++nested_calls;
            if(status!=CC_OK)return status;
            CHECK(reply.id==id && reply.generation==q.generation+1 && !zero(reply.keys,32));
            CHECK(id<2);++nested_generation[id];
            memset(&reply,0,sizeof reply);
        }
    }
    uint8_t plain[4096],response[4000];size_t bytes=sizeof plain;
    cc_status_t status=cc_spdm_record_decode(&gpu->records,view.payload,view.length,plain,&bytes);
    if(status!=CC_OK)return status;
    size_t response_length=4;
    if(kind==CC_SPDM_TRANSPORT_APPLICATION){
        CHECK(bytes==176);response_length=sizeof response;
        for(size_t i=0;i<response_length;++i)response[i]=(uint8_t)(i^0xa5);
    }else{
        CHECK(kind==CC_SPDM_TRANSPORT_SECURED && bytes>=4 && plain[0]==0x11);
        memcpy(response,plain,4);response[1]&=0x7f;
        if(plain[1]==0xe9 && plain[2]==2)rotate(gpu->secrets.response_data_secret,&gpu->records.tx);
        if(plain[1]==0xe0){
            CHECK(bytes==CC_ATTEST_REQ_LEN);response_length=sizeof response;
            memset(response,0,response_length);response[0]=0x11;response[1]=0x60;
        }else CHECK(plain[1]==0xe8 || plain[1]==0xe9);
    }
    size_t produced=*m-12;
    status=cc_spdm_record_encode(&gpu->records,response,response_length,NULL,0,out+12,&produced);
    if(status!=CC_OK)return status;
    if(plain[1]==0xe9 && kind==CC_SPDM_TRANSPORT_SECURED && plain[2]!=3)
        rotate(gpu->secrets.request_data_secret,&gpu->records.rx);
    CHECK(cc_nv_spdm_header(kind,produced,out)==CC_OK);*m=produced+12;
    if(fault==1)out[*m-1]^=1;
    if(fault==4)rv_fixture_set_clock(UINT64_C(1792992601),210);
    if(fault==7)*m=CC_NV_SPDM_MAX_FRAME+1;
    memset(plain,0,sizeof plain);return CC_OK;
}
static unsigned authorize_calls;
static cc_status_t authorize_report(const uint8_t *report,size_t n,const uint8_t nonce[32])
{
    ++authorize_calls;
    CHECK(control->storage.gpu.rm_service.boot_only);
    CHECK(n==4000+CC_ATTEST_REQ_LEN && !zero(nonce,32) && !memcmp(report+4,nonce,32));
    if(fault==10)return CC_ERR_VERIFY;
    return td_rm_server_complete_boot(&control->storage.gpu.rm_service);
}
static void reset_mode(int boot)
{
    *control=saved;*td=saved_td;*gpu=saved_gpu;
    memset(&rm,0,sizeof rm);memset(&peer,0,sizeof peer);memset(&client,0,sizeof client);
    memset(tx,0,sizeof tx);memset(rx,0,sizeof rx);
    fault=0;nested_enabled=nested_done=0;backend_calls=nested_calls=0;authorize_calls=0;
    memset(nested_generation,0,sizeof nested_generation);
    rv_fixture_set_clock(UINT64_C(1792992600),10);
    CHECK(socketpair(AF_UNIX,SOCK_SEQPACKET,0,sockets)==0);
    struct timeval timeout={.tv_sec=2};
    CHECK(setsockopt(sockets[0],SOL_SOCKET,SO_RCVTIMEO,&timeout,sizeof timeout)==0);
    CHECK(setsockopt(sockets[1],SOL_SOCKET,SO_RCVTIMEO,&timeout,sizeof timeout)==0);
    control->storage.gpu.relay.courier=exchange;
    control->storage.gpu.relay.courier_ctx=&sockets[0];
    if(boot){
        /* Synthetic snapshot restoration only; real runtime uses init_boot. */
        control->storage.gpu.rm_service.boot_only=1;
        CHECK(td_gpu_maintenance_server_init_boot(&control->storage.gpu.maintenance,
            &control->storage.gpu.rm_service,&control->storage.gpu.relay,
            control->storage.gpu.evidence,sizeof control->storage.gpu.evidence,authorize_report)==CC_OK);
    }else{
    CHECK(td_gpu_maintenance_server_init(&control->storage.gpu.maintenance,
        &control->storage.gpu.rm_service,&control->storage.gpu.relay,
        control->storage.gpu.evidence,sizeof control->storage.gpu.evidence)==CC_OK);
    }
    CHECK(td_rm_client_init(&rm,td,exchange,&sockets[1])==CC_OK);
    CHECK(td_gpu_maintenance_client_init(&client,&rm,&peer,&io,backend,NULL,tx,rx)==CC_OK);
    atomic_store(&stop_worker,0);
}
static void reset(void){reset_mode(0);}
static void finish(pthread_t worker,int success)
{
    atomic_store(&stop_worker,1);shutdown(sockets[1],SHUT_RDWR);
    CHECK(pthread_join(worker,NULL)==0);
    close(sockets[0]);close(sockets[1]);
    if(success)CHECK(worker_result==CC_OK);
    else td_gpu_maintenance_server_close(&control->storage.gpu.maintenance);
}
unsigned runtime_maintenance_assertions(void){return assertions;}
int runtime_maintenance_test(cxltee_control_state_t *c,cc_session_t *q,lb_ctx_t *loop)
{
    control=c;td=q;gpu=loop;saved=*c;saved_td=*q;saved_gpu=*loop;assertions=0;
    uint8_t output[8192],input[176]={0};pthread_t worker;
    reset_mode(1);nested_enabled=1;
    CHECK(pthread_create(&worker,NULL,firmware_thread,NULL)==0);
    size_t boot_length=sizeof output;
    CHECK(td_gpu_maintenance_call(&client,TD_GPU_MAINT_AUTHORIZE,NULL,0,output,&boot_length)==CC_OK);
    CHECK(boot_length==TD_GPU_AUTH_RECEIPT_BYTES && !memcmp(output,TD_GPU_AUTH_RECEIPT,boot_length));
    CHECK(authorize_calls==1 && nested_calls==2 && !control->storage.gpu.rm_service.boot_only);
    td_rm_request_t boot_request={TD_RM_CHANNEL_ALLOC,0,1,0,1};td_rm_reply_t boot_reply;
    CHECK(td_rm_client_call(&rm,&boot_request,&boot_reply)==CC_OK);
    CHECK(zero(control->storage.gpu.evidence,sizeof control->storage.gpu.evidence));
    /* Duplicate authorization cannot silently re-open or return a cached pass. */
    boot_length=sizeof output;
    CHECK(td_gpu_maintenance_call(&client,TD_GPU_MAINT_AUTHORIZE,NULL,0,output,&boot_length)!=CC_OK);
    CHECK(!boot_length && zero(output,sizeof output) && authorize_calls==1);
    finish(worker,0);
    for(unsigned op=TD_GPU_MAINT_HEARTBEAT;op<=TD_GPU_MAINT_KEY_UPDATE;++op){
        reset_mode(1);CHECK(pthread_create(&worker,NULL,firmware_thread,NULL)==0);
        boot_length=sizeof output;size_t bytes=op==TD_GPU_MAINT_MEASUREMENT?32:
            op==TD_GPU_MAINT_KEY_UPDATE?4:op==TD_GPU_MAINT_APPLICATION?176:0;
        CHECK(td_gpu_maintenance_call(&client,op,input,bytes,output,&boot_length)!=CC_OK);
        CHECK(!boot_length && !backend_calls && !authorize_calls && zero(output,sizeof output));
        finish(worker,0);
    }
    reset_mode(1);fault=10;CHECK(pthread_create(&worker,NULL,firmware_thread,NULL)==0);
    boot_length=sizeof output;
    CHECK(td_gpu_maintenance_call(&client,TD_GPU_MAINT_AUTHORIZE,NULL,0,output,&boot_length)!=CC_OK);
    CHECK(authorize_calls==1 && !boot_length && zero(output,sizeof output));
    finish(worker,0);
    CHECK(zero(&control->storage.gpu.requester.rm,sizeof control->storage.gpu.requester.rm));
    reset();nested_enabled=1;CHECK(pthread_create(&worker,NULL,firmware_thread,NULL)==0);
    size_t length=0;
    CHECK(td_gpu_maintenance_call(&client,TD_GPU_MAINT_HEARTBEAT,NULL,0,NULL,&length)==CC_OK && !length);
    CHECK(nested_calls==2 && control->storage.gpu.requester.rm.globals[0].generation==1 &&
          control->storage.gpu.requester.rm.globals[1].generation==1);
    for(unsigned i=0;i<3;++i){
        length=0;CHECK(td_gpu_maintenance_call(&client,TD_GPU_MAINT_KEY_UPDATE,input,4,NULL,&length)==CC_OK);
        CHECK(td_gpu_maintenance_call(&client,TD_GPU_MAINT_HEARTBEAT,NULL,0,NULL,&length)==CC_OK);
    }
    for(unsigned i=0;i<sizeof input;++i)input[i]=(uint8_t)i;
    length=sizeof output;
    CHECK(td_gpu_maintenance_call(&client,TD_GPU_MAINT_APPLICATION,input,sizeof input,output,&length)==CC_OK);
    CHECK(length==4000);for(unsigned i=0;i<length;++i)CHECK(output[i]==(uint8_t)(i^0xa5));
    length=sizeof output;
    CHECK(td_gpu_maintenance_call(&client,TD_GPU_MAINT_MEASUREMENT,input,32,output,&length)==CC_OK);
    CHECK(length==4000+CC_ATTEST_REQ_LEN && !memcmp(output+4,input,32));
    td_rm_request_t request={TD_RM_INFO,0,0,0,0};td_rm_reply_t reply;
    CHECK(td_rm_client_call(&rm,&request,&reply)==CC_OK);
    CHECK(td_gpu_maintenance_idle(&control->storage.gpu.maintenance));
    CHECK(zero(control->storage.gpu.evidence,sizeof control->storage.gpu.evidence));
    CHECK(!memcmp(control->storage.gpu.requester.secrets.export_master_secret,saved.storage.gpu.requester.secrets.export_master_secret,48));
    finish(worker,1);
    reset();fault=9;nested_enabled=1;
    CHECK(pthread_create(&worker,NULL,firmware_thread,NULL)==0);
    length=0;
    CHECK(td_gpu_maintenance_call(&client,TD_GPU_MAINT_KEY_UPDATE,input,4,NULL,&length)==CC_OK);
    CHECK(nested_calls==4 && nested_generation[0]==2 && nested_generation[1]==2);
    finish(worker,1);
    for(unsigned f=1;f<=8;++f){
        reset();fault=f;nested_enabled=f==5 || f==6;
        CHECK(pthread_create(&worker,NULL,firmware_thread,NULL)==0);
        memset(output,0xa5,sizeof output);length=f==8?1:sizeof output;
        CHECK(td_gpu_maintenance_call(&client,TD_GPU_MAINT_APPLICATION,
            input,sizeof input,output,&length)!=CC_OK);
        CHECK(!length && zero(output,f==8?1:sizeof output));
        CHECK(td->state==CC_SESSION_FAILED && zero(&td->secrets,sizeof td->secrets));
        finish(worker,0);
        CHECK(zero(control->storage.gpu.evidence,sizeof control->storage.gpu.evidence));
    }
    /* Authenticated semantic mutations: a compromised TD control peer still
     * cannot skip ownership, replay a transaction or smuggle trailing bytes. */
    const unsigned offsets[]={0,4,5,6,7,8,12,16,20,24,28,32};
    for(unsigned i=0;i<sizeof offsets/sizeof offsets[0];++i){
        reset();uint8_t plain[208]={0};
        memcpy(plain,"CTGM",4);plain[4]=plain[5]=plain[6]=plain[8]=1;
        plain[offsets[i]]^=1;
        size_t n=sizeof tx,m=sizeof rx;
        CHECK(cc_spdm_record_encode(&td->records,plain,sizeof plain,NULL,0,tx,&n)==CC_OK);
        CHECK(td_gpu_maintenance_handle(&control->storage.gpu.maintenance,tx,n,rx,&m)!=CC_OK);
        CHECK(!m && !backend_calls && zero(rx,sizeof rx));
        CHECK(zero(control->storage.gpu.evidence,sizeof control->storage.gpu.evidence));
        close(sockets[0]);close(sockets[1]);
    }
    reset();
    td_gpu_maintenance_client_t client_before=client;
    length=sizeof output;
    CHECK(td_gpu_maintenance_call(&client,TD_GPU_MAINT_HEARTBEAT,NULL,0,output,
        (size_t *)&client.transaction)==CC_ERR_UNSUPPORTED);
    CHECK(!memcmp(&client,&client_before,sizeof client));
    CHECK(td_gpu_maintenance_call(&client,TD_GPU_MAINT_APPLICATION,input,sizeof input+1,output,&length)==CC_ERR_STATE);
    CHECK(length==sizeof output && !memcmp(&client,&client_before,sizeof client));
    size_t invalid_size=sizeof rx;
    CHECK(td_gpu_maintenance_handle(&control->storage.gpu.maintenance,tx,232,
        control->storage.gpu.evidence,&invalid_size)==CC_ERR_UNSUPPORTED);
    CHECK(td_gpu_maintenance_idle(&control->storage.gpu.maintenance));
    close(sockets[0]);close(sockets[1]);
    *control=saved;*td=saved_td;*gpu=saved_gpu;
    printf("Authenticated maintenance relay: %u assertions, nested RPC rotations, fragmented reports and terminal failures PASS (modeled GPU)\n",assertions);
    return (int)assertions;
}
