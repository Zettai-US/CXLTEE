/* TEST ONLY: copies of synthetic contexts isolate faults; never restore live keys. */
#include "control_state.h"
#include "td_rm_service.h"
#include "rv64_fixture.h"
#include "native_rm_binding.h"
#include "producer_key.h"
#include "native_rm_reservation.h"
#include "td_native_flow.h"
#include "cc_ingress.h"
#include "cc_aead.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static cxltee_control_state_t before;
static cc_session_t td_before;
static cxltee_control_state_t *control;
static cc_session_t *td;
static td_rm_client_t client;
static unsigned assertions,calls,fault;
static uint8_t material[13*32+32+192];
static uint8_t last_request[264u];
static size_t last_request_len;
static uint8_t vector_request[32][TD_RM_RESERVE_REQUEST_RECORD_BYTES],vector_reply[32][TD_RM_REPLY_RECORD_BYTES];
static size_t vector_request_length[32];
static unsigned capture_vectors,vector_count;
static unsigned native_calls,native_revokes;
static uint8_t native_key[32];
static uint64_t native_session;
static unsigned flow_model,flow_drained,flow_released,flow_quarantined;
static uint8_t flow_plain[4096],flow_scratch[4352],flow_published[4352];
static struct {uint32_t words[128],status;unsigned installs,reserves,acks,revokes;uint64_t result_id;} native_model;
static uint32_t native_read32(void *ctx,uintptr_t address)
{
    (void)ctx;assert(address>=CXLTEE_NATIVE_BASE && address<CXLTEE_NATIVE_BASE+512u);
    unsigned word=(unsigned)((address-CXLTEE_NATIVE_BASE)/4u);
    if(word==1u)return native_model.status;
    if(word==68u)return (uint32_t)native_model.result_id;
    if(word==69u)return (uint32_t)(native_model.result_id>>32);
    return native_model.words[word];
}
static void native_write32(void *ctx,uintptr_t address,uint32_t value)
{
    (void)ctx;assert(address>=CXLTEE_NATIVE_BASE && address<CXLTEE_NATIVE_BASE+512u);
    unsigned word=(unsigned)((address-CXLTEE_NATIVE_BASE)/4u);
    native_model.words[word]=value;
    if(word==0u && value==4u){++native_model.installs;native_model.status=CXLTEE_NATIVE_INSTALLED;}
    if(word==0u && value==1u){++native_model.reserves;native_model.status=CXLTEE_NATIVE_INSTALLED|CXLTEE_NATIVE_BUSY_BIT;
}
    if(word==0u && value==8u){++native_model.acks;native_model.status=CXLTEE_NATIVE_INSTALLED;}
    if(word==0u && value==2u){++native_model.revokes;native_model.status=0u;}
}
static void native_fence(void *ctx){(void)ctx;}
static cxltee_native_io_t native_mmio={{native_read32,native_write32,native_fence,NULL,16u},NULL};
#define CHECK(x) do{++assertions;assert(x);}while(0)
static int zero(const void *p,size_t n){const uint8_t *b=p;uint8_t v=0;while(n--)v|=*b++;return !v;}
static void ingress_header(uint8_t h[128])
{
    memset(h,0,128);memcpy(h,"CXLTC001",8);h[47]=1;h[58]=0x10;
    memcpy(h+60,"CXLS",4);
}
static cc_status_t courier(void *ctx,const uint8_t *req,size_t n,uint8_t *out,size_t *m)
{
    (void)ctx;++calls;CHECK(n==TD_RM_REQUEST_RECORD_BYTES ||
                             n==TD_RM_NATIVE_REQUEST_RECORD_BYTES || n==264u);
    memcpy(last_request,req,n);last_request_len=n;
    if(fault==1)last_request[n-1]^=1;
    cc_spdm_record_ctx_t server_records=control->responder.records;
    cc_status_t s=td_rm_server_handle(&control->storage.gpu.rm_service,last_request,n,out,m);
    if(capture_vectors){CHECK(s==CC_OK && *m==TD_RM_REPLY_RECORD_BYTES && vector_count<32);
        memcpy(vector_request[vector_count],req,n);vector_request_length[vector_count]=n;
        memcpy(vector_reply[vector_count],out,*m);++vector_count;}
    if(s==CC_OK && fault==2)out[*m-1]^=1;
    if(s==CC_OK && fault==3)return CC_ERR_INTERNAL;
    if(s==CC_OK && fault==4)td->secrets.export_master_secret[0]^=1;
    if(s==CC_OK && fault>=5){
        /* TEST-only authenticated malformed reply; do not reuse live nonces. */
        uint8_t plain[128];size_t length=sizeof plain;
        cc_spdm_record_ctx_t client_records=td->records;
        CHECK(cc_spdm_record_decode(&client_records,out,*m,plain,&length)==CC_OK && length==128);
        const unsigned offsets[]={5,8,16,24,32,40,48,96,72,73,74,86};
        plain[offsets[fault-5]]^=1;*m=TD_RM_REPLY_RECORD_BYTES;
        CHECK(cc_spdm_record_encode(&server_records,plain,length,NULL,0,out,m)==CC_OK);
    }
    return s;
}
static void reset(void)
{
    *control=before;*td=td_before;memset(&client,0,sizeof client);calls=fault=0;
    rv_fixture_set_clock(UINT64_C(1792992600),10);
    CHECK(cxltee_control_start_rm(control)==CC_OK);
    CHECK(td_rm_client_init(&client,td,courier,NULL)==CC_OK);
}
static cc_status_t native_bind(void *ctx,cc_session_t *gpu,uint64_t cookie,
    uint64_t generation,uint64_t session,const uint8_t key[32])
{
    (void)ctx;
    ++native_calls;
    native_session=session;
    memcpy(native_key,key,32);
    return cxltee_native_bind_rm_h2d(gpu,&native_mmio,cookie,generation,session,key);
}
static void native_revoke(void *ctx)
{(void)ctx;++native_revokes;(void)cxltee_native_revoke(&native_mmio);}
static cc_status_t native_reserve(void *ctx,const td_rm_native_reservation_t *d,
    uint64_t generation,uint64_t session)
{
    (void)ctx;
    return cxltee_native_reserve_rm(&control->responder,&native_mmio,d,
                                    generation,session);
}
static cc_status_t native_result(void *ctx,uint64_t id,uint8_t *ready,
    uint8_t *success,uint8_t *error)
{
    (void)ctx;
    return cxltee_native_result_rm(&native_mmio,id,ready,success,error);
}
static cc_status_t native_ack(void *ctx,uint64_t id)
{(void)ctx;return cxltee_native_ack_rm(&native_mmio,id);}
static cc_status_t flow_acquire(void *ctx,const td_rm_native_reservation_t *d)
{(void)ctx;CHECK(d->length==4096 && !native_model.reserves);return CC_OK;}
static cc_status_t flow_submit(void *ctx,const td_rm_native_reservation_t *d)
{
    (void)ctx;CHECK(native_model.result_id==d->reservation && native_model.reserves==1 && !native_model.acks);
    if(flow_model>=4){
        uint8_t k1[32],decoded[4096];
        for(unsigned i=0;i<32;i++) k1[i]=(uint8_t)(native_model.words[20+i/4]>>(24-8*(i%4)));
        CHECK(cc_aes_gcm_open(k1,32,d->header+60,12,d->header,128,
            flow_published+128,4096,decoded,flow_published+4224)==CC_OK);
        CHECK(!memcmp(decoded,flow_plain,4096) && zero(flow_scratch,sizeof flow_scratch));
        memset(k1,0,sizeof k1);memset(decoded,0,sizeof decoded);
    }
    return CC_OK;
}
static cc_status_t flow_publish(void *ctx,const td_rm_native_reservation_t *d,const uint8_t *record)
{
    (void)ctx;CHECK(d->length==4096 && native_model.reserves==1 && !native_model.acks);
    if(flow_model>=4){
        if(!record)return CC_ERR_STATE;
        CHECK(!memcmp(d->header,record,128) && memcmp(record+128,flow_plain,4096));
        memcpy(flow_published,record,4352);
    }else CHECK(!record);
    if(flow_model==5)return CC_ERR_INTERNAL;
    native_model.result_id=d->reservation;
    native_model.status=CXLTEE_NATIVE_INSTALLED|CXLTEE_NATIVE_RESULT_VALID|CXLTEE_NATIVE_RESULT_SUCCESS;
    return CC_OK;
}
static int flow_completed(void *ctx,const td_rm_native_reservation_t *d)
{(void)ctx;(void)d;CHECK(!native_model.acks);return flow_model==2?-1:1;}
static cc_status_t flow_drain(void *ctx,const td_rm_native_reservation_t *d)
{(void)ctx;(void)d;CHECK(!native_model.acks);flow_drained++;return flow_model==3?CC_ERR_INTERNAL:CC_OK;}
static void flow_release(void *ctx,const td_rm_native_reservation_t *d)
{(void)ctx;(void)d;CHECK(flow_drained==1 && native_model.acks==1);flow_released++;}
static void flow_quarantine(void *ctx,const td_rm_native_reservation_t *d)
{(void)ctx;(void)d;CHECK(!flow_released && !native_model.acks);flow_quarantined++;}
static const td_native_flow_ops_t flow_ops={flow_acquire,flow_submit,flow_completed,
    flow_drain,flow_release,flow_quarantine,NULL,4,flow_publish};
static void terminal(void)
{
    CHECK(control->storage.gpu.rm_service.phase==TD_RM_FAILED);
    CHECK(zero(&control->admission,sizeof control->admission));
    CHECK(zero(&control->storage.gpu.requester.rm,sizeof control->storage.gpu.requester.rm));
    CHECK(control->storage.gpu.requester.state==CC_SESSION_FAILED);
    CHECK(control->responder.state==CC_RSP_FAILED);
    CHECK(zero(control->storage.gpu.rm_service.td_binding,48));
    CHECK(zero(control->storage.gpu.rm_service.gpu_binding,48));
}
static cc_status_t call(uint32_t op,uint32_t id,uint64_t cookie,uint64_t generation,uint64_t next,td_rm_reply_t *out)
{
    td_rm_request_t req={op,id,cookie,generation,next};
    return td_rm_client_call(&client,&req,out);
}
static void prepare_native(void)
{
    td_rm_reply_t channel={0};
    reset();native_calls=native_revokes=0;memset(&native_model,0,sizeof native_model);
    CHECK(td_rm_server_enable_native(&control->storage.gpu.rm_service,
        native_bind,native_revoke,NULL)==CC_OK);
    CHECK(td_rm_server_enable_native_reservation(&control->storage.gpu.rm_service,
        native_reserve,native_result,native_ack)==CC_OK);
    CHECK(call(TD_RM_CHANNEL_ALLOC,0,1,0,1,&channel)==CC_OK);
    CHECK(td_rm_client_bind_native(&client,1,1,channel.keys)==CC_OK);
    CHECK(native_model.installs==1 && native_model.status==CXLTEE_NATIVE_INSTALLED);
}
static void raw_bad(unsigned offset,uint8_t value,size_t bytes)
{
    uint8_t plain[64]={ 'C','T','R','M',1,TD_RM_INFO },wire[TD_RM_REQUEST_RECORD_BYTES],reply[TD_RM_REPLY_RECORD_BYTES];
    plain[8]=1;plain[offset]=value;
    size_t n=sizeof wire,m=sizeof reply;
    CHECK(cc_spdm_record_encode(&td->records,plain,bytes,NULL,0,wire,&n)==CC_OK);
    memset(reply,0xa5,sizeof reply);
    CHECK(td_rm_server_handle(&control->storage.gpu.rm_service,wire,n,reply,&m)!=CC_OK);
    CHECK(!m && zero(reply,sizeof reply));terminal();
}
unsigned runtime_rm_assertions(void){return assertions;}
void runtime_rm_material(uint8_t *out){memcpy(out,material,sizeof material);}
unsigned runtime_rm_vectors(unsigned index,uint8_t *request,uint8_t *reply)
{if(index<vector_count){memcpy(request,vector_request[index],TD_RM_RESERVE_REQUEST_RECORD_BYTES);memcpy(reply,vector_reply[index],TD_RM_REPLY_RECORD_BYTES);}return vector_count;}
size_t runtime_rm_vector_request_length(unsigned index)
{return index<vector_count?vector_request_length[index]:0u;}
int runtime_rm_service_test(cxltee_control_state_t *c,cc_session_t *q)
{
    control=c;td=q;before=*c;td_before=*q;assertions=0;reset();
    /* Boot-only service rejects every data operation while permitting the
     * authenticated GSP globals. Fixture restoration is test-only. */
    for(unsigned denied=TD_RM_CHANNEL_ALLOC;denied<=TD_RM_NATIVE_ACK_RESULT;++denied){
        if(denied==TD_RM_INFO)continue;
        *control=before;*td=td_before;memset(&client,0,sizeof client);
        rv_fixture_set_clock(UINT64_C(1792992600),10);
        CHECK(cxltee_control_start_rm_boot(control)==CC_OK);
        CHECK(control->storage.gpu.rm_service.boot_only);
        CHECK(td_rm_client_init(&client,td,courier,NULL)==CC_OK);
        CHECK(td_rm_server_enable_native(&control->storage.gpu.rm_service,
            native_bind,native_revoke,NULL)==CC_ERR_STATE);
        uint8_t plain[240]={0},wire[264],reply[152];
        memcpy(plain,"CTRM",4);plain[4]=1;plain[5]=denied;plain[8]=1;
        plain[24]=1;
        if(denied!=TD_RM_CHANNEL_ALLOC)plain[32]=1;
        if(denied==TD_RM_CHANNEL_ALLOC || denied==TD_RM_CHANNEL_ROTATE)plain[40]=2;
        if(denied==TD_RM_NATIVE_RESULT || denied==TD_RM_NATIVE_ACK_RESULT)plain[40]=3;
        size_t bytes=denied==TD_RM_NATIVE_BIND?96:denied==TD_RM_NATIVE_RESERVE?240:64;
        size_t n=sizeof wire,m=sizeof reply;
        CHECK(cc_spdm_record_encode(&td->records,plain,bytes,NULL,0,wire,&n)==CC_OK);
        CHECK(td_rm_server_handle(&control->storage.gpu.rm_service,wire,n,reply,&m)!=CC_OK);
        CHECK(!m && zero(reply,sizeof reply));terminal();
    }
    *control=before;*td=td_before;memset(&client,0,sizeof client);
    rv_fixture_set_clock(UINT64_C(1792992600),10);
    CHECK(cxltee_control_start_rm_boot(control)==CC_OK);
    CHECK(td_rm_client_init(&client,td,courier,NULL)==CC_OK);
    td_rm_reply_t boot_reply;
    CHECK(call(TD_RM_INFO,0,0,0,0,&boot_reply)==CC_OK && boot_reply.id==32);
    CHECK(call(TD_RM_GLOBAL_GET,0,0,0,0,&boot_reply)==CC_OK);
    CHECK(call(TD_RM_GLOBAL_UPDATE,1,0,0,0,&boot_reply)==CC_OK);
    CHECK(td_rm_server_complete_boot(&control->storage.gpu.rm_service)==CC_OK);
    CHECK(td_rm_server_complete_boot(&control->storage.gpu.rm_service)==CC_ERR_STATE);
    CHECK(call(TD_RM_CHANNEL_ALLOC,0,1,0,1,&boot_reply)==CC_OK);
    reset();
    vector_count=0;capture_vectors=1;
    td_rm_reply_t out;
    CHECK(call(TD_RM_INFO,0,0,0,0,&out)==CC_OK);
    CHECK(out.id==32 && !out.cookie && !out.generation && zero(out.keys,64));
    for(unsigned i=0;i<13;++i){
        uint32_t id=c->storage.gpu.requester.rm.globals[i].id;
        CHECK(call(TD_RM_GLOBAL_GET,id,0,0,0,&out)==CC_OK);
        CHECK(out.id==id && !out.generation && !out.cookie && zero(out.keys+32,32));
        CHECK(!memcmp(out.keys,c->storage.gpu.requester.rm.globals[i].key,32));
        memcpy(material+32*i,out.keys,32);
    }
    CHECK(call(TD_RM_GLOBAL_UPDATE,0,0,0,0,&out)==CC_OK && out.generation==1);
    memcpy(material+13*32,out.keys,32);
    CHECK(call(TD_RM_CHANNEL_ALLOC,0,1,0,1,&out)==CC_OK && out.generation==1 && out.cookie==1);
    memcpy(material+14*32,out.keys,64);
    CHECK(call(TD_RM_CHANNEL_GET,0,1,1,0,&out)==CC_OK);
    CHECK(!memcmp(out.keys,material+14*32,64));
    CHECK(call(TD_RM_CHANNEL_ROTATE,0,1,1,2,&out)==CC_OK && out.generation==2);
    memcpy(material+16*32,out.keys,64);
    CHECK(call(TD_RM_INFO,0,0,0,0,&out)==CC_OK && out.id==31 && out.cookie==1 && out.generation==2);
    CHECK(call(TD_RM_CHANNEL_RETIRE,0,1,2,0,&out)==CC_OK && zero(out.keys,64));
    CHECK(call(TD_RM_INFO,0,0,0,0,&out)==CC_OK && out.id==32 && out.cookie==1 && out.generation==2);
    memset(&native_model,0,sizeof native_model);
    CHECK(td_rm_server_enable_native(&c->storage.gpu.rm_service,native_bind,native_revoke,NULL)==CC_OK);
    CHECK(call(TD_RM_CHANNEL_ALLOC,0,2,0,3,&out)==CC_OK && out.cookie==2 && out.generation==3);
    memcpy(material+18*32,out.keys,64);
    CHECK(td_rm_client_bind_native(&client,2,3,out.keys)==CC_OK);
    CHECK(native_model.installs==1 && !native_model.revokes);
    CHECK(td_rm_server_enable_native_reservation(&c->storage.gpu.rm_service,
        native_reserve,native_result,native_ack)==CC_OK);
    td_rm_native_reservation_t captured={0};
    captured.reservation=UINT64_C(0x100000001);
    captured.input_address=0x10000u;captured.cipher_address=0x20000u;
    captured.tag_address=0x21000u;captured.length=4096u;
    for(unsigned i=0;i<12;++i)captured.nonce[i]=(uint8_t)(0xa0u+i);
    ingress_header(captured.header);
    td_rm_native_reply_t captured_reply={0};
    CHECK(td_rm_client_reserve_native(&client,2,3,&captured,&captured_reply)==CC_OK &&
          captured_reply.status==TD_RM_NATIVE_QUEUED && native_model.reserves==1);
    CHECK(td_rm_client_native_result(&client,2,3,captured.reservation,&captured_reply)==CC_OK &&
          captured_reply.status==TD_RM_NATIVE_PENDING);
    native_model.result_id=captured.reservation;
    native_model.status=CXLTEE_NATIVE_INSTALLED|CXLTEE_NATIVE_RESULT_VALID|
                        CXLTEE_NATIVE_RESULT_SUCCESS;
    CHECK(td_rm_client_native_result(&client,2,3,captured.reservation,&captured_reply)==CC_OK &&
          captured_reply.status==TD_RM_NATIVE_SUCCESS);
    CHECK(td_rm_client_native_ack_result(&client,2,3,captured.reservation,&captured_reply)==CC_OK &&
          captured_reply.status==TD_RM_NATIVE_ACKED && native_model.acks==1);
    CHECK(td_rm_server_poll(&c->storage.gpu.rm_service)==CC_OK);
    capture_vectors=0;
    /* A separate authenticated request binds the live RM H2D key to the
     * server's TD session; a later failure must revoke the installed slot. */
    reset();native_calls=native_revokes=0;memset(native_key,0,sizeof native_key);
    memset(&native_model,0,sizeof native_model);
    CHECK(td_rm_server_enable_native(&c->storage.gpu.rm_service,native_bind,native_revoke,NULL)==CC_OK);
    CHECK(call(TD_RM_CHANNEL_ALLOC,0,1,0,1,&out)==CC_OK);
    CHECK(td_rm_client_bind_native(&client,1,1,out.keys)==CC_OK);
    CHECK(native_calls==1 && !native_revokes &&
          native_session==c->responder.session_id &&
          !memcmp(native_key,out.keys,32));
    CHECK(native_model.installs==1 && native_model.status==CXLTEE_NATIVE_INSTALLED);
    for(unsigned word=0;word<8;++word){
        uint32_t expected=((uint32_t)native_key[4*word]<<24)|
            ((uint32_t)native_key[4*word+1]<<16)|
            ((uint32_t)native_key[4*word+2]<<8)|native_key[4*word+3];
        CHECK(native_model.words[28+word]==expected);
    }
    CHECK(td_rm_server_enable_native_reservation(&c->storage.gpu.rm_service,
        native_reserve,native_result,native_ack)==CC_OK);
    td_rm_native_reservation_t descriptor={0};
    descriptor.reservation=UINT64_C(0x100000001);
    descriptor.input_address=0x10000u;
    descriptor.cipher_address=0x20000u;
    descriptor.tag_address=0x21000u;
    descriptor.length=4096u;
    for(unsigned i=0;i<12;++i)descriptor.nonce[i]=(uint8_t)(0xa0u+i);
    ingress_header(descriptor.header);
    td_rm_native_reply_t native_reply={0};
    CHECK(td_rm_client_reserve_native(&client,1,1,&descriptor,&native_reply)==CC_OK);
    CHECK(native_reply.reservation==descriptor.reservation &&
          native_reply.status==TD_RM_NATIVE_QUEUED &&
          !memcmp(native_reply.nonce,descriptor.nonce,12) && native_model.reserves==1);
    CHECK(td_rm_client_native_result(&client,1,1,descriptor.reservation,&native_reply)==CC_OK &&
          native_reply.status==TD_RM_NATIVE_PENDING && native_model.reserves==1);
    native_model.result_id=descriptor.reservation;
    native_model.status=CXLTEE_NATIVE_INSTALLED|CXLTEE_NATIVE_RESULT_VALID|
                        CXLTEE_NATIVE_RESULT_SUCCESS;
    CHECK(td_rm_client_native_result(&client,1,1,descriptor.reservation,&native_reply)==CC_OK &&
          native_reply.status==TD_RM_NATIVE_SUCCESS && native_model.reserves==1);
    CHECK(td_rm_client_native_ack_result(&client,1,1,descriptor.reservation,&native_reply)==CC_OK &&
          native_reply.status==TD_RM_NATIVE_ACKED && native_model.acks==1);
    CHECK(call(TD_RM_CHANNEL_RETIRE,0,1,1,0,&out)!=CC_OK);
    CHECK(native_revokes==1 && native_model.revokes==1);terminal();
    /* Actual encrypted RM endpoints and native CSR adapter, with modeled GPU
     * completion/drain. No ACK or unmap on authentication/drain failure. */
    for(unsigned mode=1;mode<=5;mode++){
        prepare_native();flow_model=mode;flow_drained=flow_released=flow_quarantined=0;
        td_native_flow_t flow={0};
        td_native_flow_ops_t ops=flow_ops;
        if(mode>=4)ops.publish_ingress=flow_publish;
        CHECK(td_native_flow_init(&flow,&client,1,1,&ops)==CC_OK);
        cc_status_t result;
        if(mode>=4){
            for(unsigned i=0;i<sizeof flow_plain;i++)flow_plain[i]=(uint8_t)(i*13+7);
            CHECK(td_native_flow_run_page(&flow,&descriptor,flow_scratch,flow_scratch)==CC_ERR_UNSUPPORTED);
            result=td_native_flow_run_page(&flow,&descriptor,flow_plain,flow_scratch);
            CHECK(zero(flow_scratch,sizeof flow_scratch));
            if(mode==5)CHECK(native_model.reserves==1 && !flow_drained && !flow_released);
        }else result=td_native_flow_run(&flow,&descriptor);
        if(mode==1 || mode==4)CHECK(result==CC_OK && flow_released==1 && !flow_quarantined);
        else CHECK(result!=CC_OK && !flow_released && flow_quarantined==1 && !native_model.acks);
        /* Remote timeout owns revocation if the TD disappears. */
        rv_fixture_set_clock(UINT64_C(1792992601),210);
        CHECK(td_rm_server_poll(&control->storage.gpu.rm_service)!=CC_OK);
        CHECK(native_model.revokes==1);
        flow_model=0;
    }
    /* The authenticated reservation operation is single-shot and cannot
     * infer completion or drain from a client's claimed ACK. */
    prepare_native();
    CHECK(td_rm_client_native_ack_result(&client,1,1,1,&native_reply)!=CC_OK);
    CHECK(!native_model.reserves && native_model.revokes==1);terminal();
    prepare_native();
    descriptor.reservation=UINT64_C(0x100000001);
    CHECK(td_rm_client_reserve_native(&client,1,1,&descriptor,&native_reply)==CC_OK);
    descriptor.nonce[0]^=1;
    CHECK(td_rm_client_reserve_native(&client,1,1,&descriptor,&native_reply)!=CC_OK);
    CHECK(native_model.reserves==1 && native_model.revokes==1);terminal();
    descriptor.nonce[0]^=1;
    prepare_native();
    CHECK(td_rm_client_reserve_native(&client,2,1,&descriptor,&native_reply)!=CC_OK);
    CHECK(!native_model.reserves && native_model.revokes==1);terminal();
    prepare_native();
    CHECK(td_rm_client_reserve_native(&client,1,1,&descriptor,&native_reply)==CC_OK);
    CHECK(td_rm_client_native_result(&client,1,1,descriptor.reservation+1,&native_reply)!=CC_OK);
    CHECK(native_model.reserves==1 && native_model.revokes==1);terminal();
    prepare_native();
    descriptor.input_address=UINT64_C(1)<<34;
    CHECK(td_rm_client_reserve_native(&client,1,1,&descriptor,&native_reply)!=CC_OK);
    CHECK(!native_model.reserves && native_model.revokes==1);terminal();
    descriptor.input_address=0x10000;
    prepare_native();
    CHECK(td_rm_client_reserve_native(&client,1,1,&descriptor,&native_reply)==CC_OK);
    native_model.result_id=descriptor.reservation+1;
    native_model.status=CXLTEE_NATIVE_INSTALLED|CXLTEE_NATIVE_RESULT_VALID|
                        CXLTEE_NATIVE_RESULT_SUCCESS;
    CHECK(td_rm_client_native_result(&client,1,1,descriptor.reservation,&native_reply)!=CC_OK);
    CHECK(native_model.revokes==1);terminal();
    prepare_native();
    CHECK(td_rm_client_reserve_native(&client,1,1,&descriptor,&native_reply)==CC_OK);
    native_model.result_id=descriptor.reservation;
    native_model.status=CXLTEE_NATIVE_INSTALLED|CXLTEE_NATIVE_RESULT_VALID;
    CHECK(td_rm_client_native_result(&client,1,1,descriptor.reservation,&native_reply)!=CC_OK);
    CHECK(native_model.revokes==1);terminal();
    prepare_native();fault=3;
    CHECK(td_rm_client_reserve_native(&client,1,1,&descriptor,&native_reply)!=CC_OK);
    CHECK(native_model.reserves==1 && !native_model.revokes &&
          control->storage.gpu.rm_service.phase==TD_RM_READY);
    rv_fixture_set_clock(UINT64_C(1792992601),210);
    CHECK(td_rm_server_poll(&control->storage.gpu.rm_service)!=CC_OK);
    CHECK(native_model.revokes==1);terminal();
    /* Authenticated but malformed native replies cannot authorize a GPU
     * submit. The remote reservation remains live until its own lease expires. */
    for(unsigned f=13;f<=16;++f){
        prepare_native();fault=f;
        CHECK(td_rm_client_reserve_native(&client,1,1,&descriptor,&native_reply)!=CC_OK);
        CHECK(native_model.reserves==1 && !native_model.revokes &&
              control->storage.gpu.rm_service.phase==TD_RM_READY);
        rv_fixture_set_clock(UINT64_C(1792992601),210);
        CHECK(td_rm_server_poll(&control->storage.gpu.rm_service)!=CC_OK);
        CHECK(native_model.revokes==1);terminal();
    }
    reset();native_calls=native_revokes=0;memset(&native_model,0,sizeof native_model);
    CHECK(td_rm_server_enable_native(&c->storage.gpu.rm_service,native_bind,native_revoke,NULL)==CC_OK);
    CHECK(call(TD_RM_CHANNEL_ALLOC,0,1,0,1,&out)==CC_OK);
    uint8_t wrong_key[32];memcpy(wrong_key,out.keys,32);wrong_key[7]^=1;
    CHECK(td_rm_client_bind_native(&client,1,1,wrong_key)!=CC_OK);
    CHECK(native_calls==1 && native_model.installs==0 && native_model.revokes==1);
    terminal();
    /* A lost encrypted reply can leave the remote slot live. The independent
     * server lease must revoke it even though the TD client has failed. */
    reset();native_calls=native_revokes=0;memset(&native_model,0,sizeof native_model);
    CHECK(td_rm_server_enable_native(&c->storage.gpu.rm_service,native_bind,native_revoke,NULL)==CC_OK);
    CHECK(call(TD_RM_CHANNEL_ALLOC,0,1,0,1,&out)==CC_OK);
    fault=3;
    CHECK(td_rm_client_bind_native(&client,1,1,out.keys)!=CC_OK);
    CHECK(native_model.installs==1 && native_model.revokes==0 &&
          c->storage.gpu.rm_service.phase==TD_RM_READY);
    rv_fixture_set_clock(UINT64_C(1792992601),210);
    CHECK(td_rm_server_poll(&c->storage.gpu.rm_service)!=CC_OK);
    CHECK(native_model.revokes==1 && native_revokes==1);terminal();
    /* Exhaustion is checked before consuming a new GPU ratchet step. */
    reset();for(unsigned i=1;i<=32;++i)CHECK(call(TD_RM_CHANNEL_ALLOC,0,i,0,i,&out)==CC_OK);
    CHECK(call(TD_RM_INFO,0,0,0,0,&out)==CC_OK && !out.id);
    CHECK(call(TD_RM_CHANNEL_ALLOC,0,33,0,33,&out)!=CC_OK && zero(&out,sizeof out));terminal();
    /* Stale/misordered operations and pinned channels must never release keys. */
    const td_rm_request_t invalid[]={
        {TD_RM_GLOBAL_GET,4,0,0,0},{TD_RM_GLOBAL_GET,0,0,1,0},
        {TD_RM_GLOBAL_UPDATE,0,0,1,0},{TD_RM_CHANNEL_ALLOC,0,1,0,2},
        {TD_RM_CHANNEL_GET,0,1,1,0},{TD_RM_CHANNEL_ROTATE,0,1,1,2},
        {TD_RM_CHANNEL_RETIRE,0,1,1,0}
    };
    for(unsigned i=0;i<sizeof invalid/sizeof invalid[0];++i){reset();CHECK(td_rm_client_call(&client,&invalid[i],&out)!=CC_OK);CHECK(zero(&out,sizeof out));terminal();}
    for(unsigned op=TD_RM_CHANNEL_ROTATE;op<=TD_RM_CHANNEL_RETIRE;++op){
        reset();CHECK(call(TD_RM_CHANNEL_ALLOC,0,1,0,1,&out)==CC_OK);
        CHECK(cc_session_rm_pin_channel(&c->storage.gpu.requester,1,1)==CC_OK);
        CHECK(call(op,0,1,1,op==TD_RM_CHANNEL_ROTATE?2:0,&out)!=CC_OK);terminal();
    }
    for(unsigned f=1;f<=4;++f){reset();fault=f;CHECK(call(TD_RM_GLOBAL_GET,0,0,0,0,&out)!=CC_OK);CHECK(zero(&out,sizeof out));CHECK(td->state==CC_SESSION_FAILED);if(f==1)terminal();}
    for(unsigned f=5;f<=12;++f){reset();fault=f;CHECK(call(TD_RM_GLOBAL_GET,0,0,0,0,&out)!=CC_OK);CHECK(zero(&out,sizeof out) && td->state==CC_SESSION_FAILED);}
    /* Authenticated replay, truncation, every reserved field, opcode and header. */
    reset();CHECK(call(TD_RM_INFO,0,0,0,0,&out)==CC_OK);
    uint8_t response[TD_RM_REPLY_RECORD_BYTES];size_t length=sizeof response;
    CHECK(td_rm_server_handle(&c->storage.gpu.rm_service,last_request,last_request_len,response,&length)!=CC_OK);terminal();
    const unsigned offsets[]={0,4,5,6,7,8,16,20,24,32,40,48,63};
    for(unsigned i=0;i<sizeof offsets/sizeof offsets[0];++i){reset();raw_bad(offsets[i],0x7f,64);}
    reset();raw_bad(8,1,63);
    /* Trusted-clock expiry at every check including after reply encryption. */
    for(unsigned at=1;at<=3;++at){reset();rv_fixture_expire_after(at);CHECK(call(TD_RM_GLOBAL_GET,0,0,0,0,&out)!=CC_OK);CHECK(zero(&out,sizeof out));terminal();}
    reset();c->responder.secrets.export_master_secret[0]^=1;CHECK(call(TD_RM_INFO,0,0,0,0,&out)!=CC_OK);terminal();
    reset();c->storage.gpu.requester.secrets.export_master_secret[0]^=1;CHECK(call(TD_RM_INFO,0,0,0,0,&out)!=CC_OK);terminal();
    /* NULL and aliased objects are no-write, including capacity-zero output spans. */
    reset();td_rm_server_t saved=c->storage.gpu.rm_service;cc_session_t saved_td=*td;
    td_rm_request_t req={TD_RM_INFO,0,0,0,0};
    CHECK(td_rm_client_call(&client,&req,(void*)td)==CC_ERR_UNSUPPORTED);
    CHECK(!memcmp(td,&saved_td,sizeof saved_td) && !calls);
    CHECK(td_rm_client_call(&client,NULL,&out)==CC_ERR_NULL && !calls);
    length=0;CHECK(td_rm_server_handle(&c->storage.gpu.rm_service,last_request,last_request_len,(void*)&c->admission,&length)==CC_ERR_UNSUPPORTED);
    CHECK(!memcmp(&saved,&c->storage.gpu.rm_service,sizeof saved));
    length=sizeof response;CHECK(td_rm_server_handle(&c->storage.gpu.rm_service,NULL,0,response,&length)==CC_ERR_NULL);
    CHECK(!memcmp(&saved,&c->storage.gpu.rm_service,sizeof saved));
    td_gpu_relay_t saved_relay=c->storage.gpu.relay;
    CHECK(td_rm_server_handle(&c->storage.gpu.rm_service,last_request,last_request_len,response,
        (size_t*)&c->storage.gpu.relay.admission)==CC_ERR_UNSUPPORTED);
    CHECK(!memcmp(&saved_relay,&c->storage.gpu.relay,sizeof saved_relay));
    td->spdm_transport_ctx=&out;td_rm_client_t saved_client=client;
    CHECK(td_rm_client_call(&client,&req,&out)==CC_ERR_UNSUPPORTED);
    CHECK(!memcmp(&client,&saved_client,sizeof client) && !calls);
    reset();td_rm_server_t empty={0};
    CHECK(td_rm_server_init(&empty,&c->admission,&c->responder,(void*)&empty)==CC_ERR_UNSUPPORTED && zero(&empty,sizeof empty));
    CHECK(td_rm_server_init(&c->storage.gpu.rm_service,&c->admission,&c->responder,&c->storage.gpu.requester)==CC_ERR_STATE);
    CHECK(td_rm_client_init(&client,td,courier,NULL)==CC_ERR_STATE);
    reset();c->storage.gpu.rm_service.transaction=UINT64_MAX;CHECK(call(TD_RM_INFO,0,0,0,0,&out)!=CC_OK);terminal();
    reset();client.transaction=UINT64_MAX;CHECK(call(TD_RM_INFO,0,0,0,0,&out)!=CC_OK && !calls && zero(&out,sizeof out));
    reset();rv_fixture_set_clock(UINT64_C(1792992601),210);CHECK(cxltee_control_poll(c)==CC_ERR_AUTH && c->phase==CXLTEE_CONTROL_FAILED);
    CHECK(zero(&c->storage,sizeof c->storage));
    *c=before;*q=td_before;rv_fixture_set_clock(UINT64_C(1792992600),10);
    printf("Authenticated RM service: %u assertions PASS (synthetic identities)\n",assertions);
    return (int)assertions;
}
