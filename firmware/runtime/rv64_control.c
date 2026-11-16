/* Instruction-set replay only. TEST identities, clocks, entropy and GPU data. */
#include "control_state.h"
#include "rv64_fixture.h"
#include <string.h>
typedef struct {const uint8_t *request,*response;size_t request_len,response_len;int status;} message_t;
typedef struct {const message_t *messages;size_t count,begin,data,commit;int admitted;} scenario_t;
#include "rv64_vectors.h"
typedef struct {const uint8_t *request,*response;size_t request_len,response_len;} gpu_message_t;
typedef struct {const gpu_message_t *messages;size_t count;const uint32_t *ids;const uint8_t *keys,*public_key;} gpu_scenario_t;
#include "gpu_vectors.h"
#ifdef TD_RM_REPLAY
#include "native_rm_binding.h"
#include "native_rm_reservation.h"
#include "producer_key.h"
#include "cc_ingress.h"
typedef struct {const uint8_t *request,*reply;size_t request_len;} rm_message_t;
typedef struct {const rm_message_t *messages;size_t count;} rm_scenario_t;
#include "rm_vectors.h"
static struct {uint32_t words[128],status;unsigned installs,reserves,acks,revokes,bad;uint64_t result_id;} native_model;
static cxltee_control_state_t *native_control;
static uint32_t native_read32(void *ctx,uintptr_t address)
{
    (void)ctx;
    if(address<CXLTEE_NATIVE_BASE || address>=CXLTEE_NATIVE_BASE+512u){native_model.bad=1;return 0;}
    unsigned word=(unsigned)((address-CXLTEE_NATIVE_BASE)/4u);
    if(word==1u)return native_model.status;
    if(word==68u)return (uint32_t)native_model.result_id;
    if(word==69u)return (uint32_t)(native_model.result_id>>32);
    return native_model.words[word];
}
static void native_write32(void *ctx,uintptr_t address,uint32_t value)
{
    (void)ctx;
    if(address<CXLTEE_NATIVE_BASE || address>=CXLTEE_NATIVE_BASE+512u){native_model.bad=1;return;}
    unsigned word=(unsigned)((address-CXLTEE_NATIVE_BASE)/4u);
    native_model.words[word]=value;
    if(word==0u && value==4u){++native_model.installs;native_model.status=CXLTEE_NATIVE_INSTALLED;}
    if(word==0u && value==1u){++native_model.reserves;native_model.status=CXLTEE_NATIVE_INSTALLED|CXLTEE_NATIVE_BUSY_BIT;}
    if(word==0u && value==8u){++native_model.acks;native_model.status=CXLTEE_NATIVE_INSTALLED;}
    if(word==0u && value==2u){++native_model.revokes;native_model.status=0u;}
}
static void native_fence(void *ctx){(void)ctx;}
static cxltee_native_io_t native_io={{native_read32,native_write32,native_fence,NULL,16u},NULL};
static cc_status_t native_bind(void *ctx,cc_session_t *gpu,uint64_t cookie,
    uint64_t generation,uint64_t session,const uint8_t key[32])
{(void)ctx;return cxltee_native_bind_rm_h2d(gpu,&native_io,cookie,generation,session,key);}
static void native_revoke(void *ctx)
{(void)ctx;(void)cxltee_native_revoke(&native_io);}
static cc_status_t native_reserve(void *ctx,const td_rm_native_reservation_t *d,
    uint64_t generation,uint64_t session)
{(void)ctx;return cxltee_native_reserve_rm(&native_control->responder,&native_io,d,generation,session);}
static cc_status_t native_result(void *ctx,uint64_t id,uint8_t *ready,
    uint8_t *success,uint8_t *error)
{(void)ctx;return cxltee_native_result_rm(&native_io,id,ready,success,error);}
static cc_status_t native_ack(void *ctx,uint64_t id)
{(void)ctx;return cxltee_native_ack_rm(&native_io,id);}
#endif
static const gpu_scenario_t *gpu_scenario;
static size_t gpu_index;
static uint32_t random_state;
extern uint8_t __stack_bottom[],__stack_top[],__bss_end[];
static void write_text(const char *text,size_t n)
{
    register long a0 __asm__("a0")=1;register const char *a1 __asm__("a1")=text;
    register size_t a2 __asm__("a2")=n;register long a7 __asm__("a7")=64;
    __asm__ volatile("ecall":"+r"(a0):"r"(a1),"r"(a2),"r"(a7):"memory");
}
static void number(const char *label,size_t n)
{
    char digits[32];size_t k=sizeof digits;digits[--k]='\n';
    do{digits[--k]=(char)('0'+n%10);n/=10;}while(n);
    write_text(label,strlen(label));write_text(digits+k,sizeof digits-k);
}
static int zero(const void *p,size_t n){const uint8_t *b=p;uint8_t v=0;while(n--)v|=*b++;return !v;}
static cc_status_t entropy(void *unused,uint8_t *p,size_t n)
{(void)unused;for(size_t i=0;i<n;++i){random_state=1664525*random_state+1013904223;p[i]=(uint8_t)(random_state>>24);}return CC_OK;}
static cc_status_t no_io(void *ctx,const uint8_t *p,size_t n,uint8_t *out,size_t *m)
{(void)ctx;(void)p;(void)n;(void)out;(void)m;return CC_ERR_UNSUPPORTED;}
static cc_status_t no_install(void *ctx,unsigned slot,const uint8_t *p,size_t n)
{(void)ctx;(void)slot;(void)p;(void)n;return CC_ERR_UNSUPPORTED;}
static const cc_platform_t platform={.send_recv=no_io,.random=entropy,.key_install=no_install};
static cc_status_t courier(void *ctx,const uint8_t *p,size_t n,uint8_t *out,size_t *m)
{
    (void)ctx;if(gpu_index>=gpu_scenario->count)return CC_ERR_STATE;
    const gpu_message_t *v=&gpu_scenario->messages[gpu_index++];
    if(n!=v->request_len || memcmp(p,v->request,n) || *m<v->response_len)return CC_ERR_AUTH;
    memcpy(out,v->response,v->response_len);*m=v->response_len;return CC_OK;
}
static int replay(unsigned index,int production)
{
    const scenario_t *s=&SCENARIOS[index];
    if(rv_fixture_reset(TEST_ROOT,sizeof TEST_ROOT,production))return 10;
    cxltee_control_state_t *c=rv_fixture_control();
    for(size_t i=0;i<s->count;++i){
        const message_t *v=&s->messages[i];
        if(v->request_len>sizeof c->storage.enroll.input)return 11;
        memcpy(c->storage.enroll.input,v->request,v->request_len);
        size_t n=sizeof c->storage.enroll.output;
        int status=rv_fixture_exchange(c->storage.enroll.input,v->request_len,c->storage.enroll.output,&n);
        int expected=(production && i==s->commit)?TD_ENROLL_ERR_ADMISSION:v->status;
        if(status!=expected)return 12;
        if(status){
            if(n || !rv_fixture_erased() || cxltee_control_poll(c)==CC_OK || c->phase!=CXLTEE_CONTROL_FAILED)return 13;
            return zero(&c->storage,sizeof c->storage)?0:14;
        }
        if(n!=v->response_len || memcmp(c->storage.enroll.output,v->response,n))return 15;
    }
    if(!s->admitted || production || index>=3)return 16;
    random_state=0x31415926;gpu_scenario=&GPU_SCENARIOS[index];gpu_index=0;
    if(cxltee_control_enter_gpu(c,&platform,courier,NULL)!=CC_OK || c->phase!=CXLTEE_CONTROL_GPU)return 17;
    if(!zero((uint8_t*)&c->storage+sizeof c->storage.gpu,sizeof c->storage-sizeof c->storage.gpu))return 18;
    cc_session_t *q=&c->storage.gpu.requester;
    if(cc_session_open(q,0x11,CC_SPDM_HASH_SHA_384,0)!=CC_OK)return 19;
    if(cc_session_authenticate_peer_p384(q,gpu_scenario->public_key,97)!=CC_OK)return 20;
    uint8_t nonce[32];size_t n=sizeof c->storage.gpu.evidence;
    if(cc_session_attest(q,0,nonce,c->storage.gpu.evidence,&n)!=CC_OK)return 21;
    /* Modeled report; full GPU policy is separately required in actual main.c. */
    if(cc_session_rm_start(q)!=CC_OK || gpu_index!=gpu_scenario->count)return 22;
    for(unsigned i=0;i<13;++i){
        cc_rm_global_material_t material;
        if(cc_session_rm_global(q,gpu_scenario->ids[i],&material)!=CC_OK || material.generation!=0 ||
           memcmp(material.key,gpu_scenario->keys+32*i,32))return 23;
    }
    if(cxltee_control_poll(c)!=CC_OK)return 24;
#ifdef TD_RM_REPLAY
    if(cxltee_control_start_rm(c)!=CC_OK)return 27;
    memset(&native_model,0,sizeof native_model);
    native_control=c;
    if(td_rm_server_enable_native(&c->storage.gpu.rm_service,native_bind,native_revoke,NULL)!=CC_OK)return 30;
    if(td_rm_server_enable_native_reservation(&c->storage.gpu.rm_service,
        native_reserve,native_result,native_ack)!=CC_OK)return 35;
    const rm_scenario_t *rm=&RM_SCENARIOS[index];
    for(size_t i=0;i<rm->count;++i){
        size_t request_len=rm->messages[i].request_len;
        if((request_len!=TD_RM_REQUEST_RECORD_BYTES &&
            request_len!=TD_RM_NATIVE_REQUEST_RECORD_BYTES &&
            request_len!=TD_RM_RESERVE_REQUEST_RECORD_BYTES) ||
           request_len>sizeof c->storage.gpu.rx)return 31;
        if(i==25u){
            native_model.result_id=UINT64_C(0x100000001);
            native_model.status=CXLTEE_NATIVE_INSTALLED|CXLTEE_NATIVE_RESULT_VALID|
                                CXLTEE_NATIVE_RESULT_SUCCESS;
        }
        memcpy(c->storage.gpu.rx,rm->messages[i].request,request_len);
        size_t length=TD_RM_REPLY_RECORD_BYTES;
        if(td_rm_server_handle(&c->storage.gpu.rm_service,c->storage.gpu.rx,
            request_len,c->storage.gpu.tx,&length)!=CC_OK)return 28;
        if(length!=TD_RM_REPLY_RECORD_BYTES || memcmp(c->storage.gpu.tx,rm->messages[i].reply,length))return 29;
    }
    cc_rm_channel_material_t bound;
    if(cc_session_rm_channel(q,2,3,&bound)!=CC_OK || native_model.bad ||
       native_model.installs!=1 || native_model.revokes ||
       native_model.words[2]!=3 || native_model.words[3] ||
       native_model.words[6]!=c->responder.session_id || native_model.words[7])return 32;
    for(unsigned word=0;word<8;++word){
        uint32_t expected=((uint32_t)bound.h2d[4*word]<<24)|
            ((uint32_t)bound.h2d[4*word+1]<<16)|
            ((uint32_t)bound.h2d[4*word+2]<<8)|bound.h2d[4*word+3];
        if(native_model.words[28+word]!=expected)return 33;
    }
    uint8_t k1[32]={0};
    uint8_t header[128];
    for(unsigned i=0;i<128;++i)
        header[i]=(uint8_t)(native_model.words[36+i/4]>>(24-8*(i%4)));
    uint64_t reservation=native_model.words[4]|((uint64_t)native_model.words[5]<<32);
    if(cc_responder_ingress_key(&c->responder,reservation,header,k1)!=CC_OK)return 36;
    for(unsigned word=0;word<8;++word){
        uint32_t expected=((uint32_t)k1[4*word]<<24)|
            ((uint32_t)k1[4*word+1]<<16)|
            ((uint32_t)k1[4*word+2]<<8)|k1[4*word+3];
        if(native_model.words[20+word]!=expected)return 37;
    }
    memset(k1,0,sizeof k1);
    if(native_model.reserves!=1 || native_model.acks!=1 ||
       native_model.status!=CXLTEE_NATIVE_INSTALLED)return 38;
    memset(&bound,0,sizeof bound);
#endif
    rv_fixture_set_clock(UINT64_C(1792992601),210);
    if(cxltee_control_poll(c)!=CC_ERR_AUTH || c->phase!=CXLTEE_CONTROL_FAILED ||
       !zero(&c->storage,sizeof c->storage) || !zero(&c->admission,sizeof c->admission))return 25;
#ifdef TD_RM_REPLAY
    if(native_model.revokes!=1 || native_model.status!=0u)return 34;
#endif
    cxltee_control_close(c);return zero(c,sizeof(*c))?0:26;
}
int main(void)
{
    for(unsigned i=0;i<5;++i){int s=replay(i,0);if(s){number("scenario=",i);number("failure=",(size_t)s);return s;}}
    int s=replay(0,1);if(s)return s;
    size_t untouched=0;while(__stack_bottom+untouched<__stack_top && __stack_bottom[untouched]==0xa5)++untouched;
    number("observed_stack_touched_bytes=",(size_t)(__stack_top-__stack_bottom)-untouched);
    number("mutable_static_bytes=",(size_t)(__bss_end-(uint8_t*)(uintptr_t)UINT64_C(0x80080000)));
    const char message[]="RV64 TD admission -> phase reuse -> GPU relay -> C RM keys PASS\n";
    write_text(message,sizeof message-1);
#ifdef TD_RM_REPLAY
    const char rm_message[]="RV64 authenticated RM service: 81 encrypted exchanges, native K1/K2 reservation and expiry revoke PASS\n";
    write_text(rm_message,sizeof rm_message-1);
#endif
    return 0;
}
