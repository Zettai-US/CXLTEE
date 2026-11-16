#include "control_state.h"
#include <string.h>
extern const uint8_t td_intel_root_der[];
extern const size_t td_intel_root_der_len;
#define MAGIC UINT32_C(0x43544331)
static void wipe(void *p,size_t n){volatile uint8_t *b=p;while(n--)*b++=0;}
static int zero(const void *p,size_t n){const uint8_t *b=p;uint8_t v=0;while(n--)v|=*b++;return !v;}
static int alias(cxltee_control_state_t *c,const void *p,size_t n)
{
    if(!p || !n)return 0;
    uintptr_t a=(uintptr_t)c,b=(uintptr_t)p;
    return a<=b?b-a<sizeof(*c):a-b<n;
}
static int root_alias(cxltee_control_state_t *c)
{return alias(c,td_intel_root_der,td_intel_root_der_len);}
void cxltee_control_close(cxltee_control_state_t *c)
{
    if(!c)return;
    if(c->magic==MAGIC){
        if(c->phase==CXLTEE_CONTROL_ENROLLMENT)td_enroll_close(&c->storage.enroll.context);
        if(c->phase==CXLTEE_CONTROL_GPU || c->phase==CXLTEE_CONTROL_RM){
            td_rm_server_close(&c->storage.gpu.rm_service);
            cc_session_close(&c->storage.gpu.requester);
            td_gpu_relay_close(&c->storage.gpu.relay);
        }
        cc_responder_close(&c->responder);td_admission_close(&c->admission);
    }
    wipe(c,sizeof(*c));
}
static cc_status_t fail(cxltee_control_state_t *c,cc_status_t status)
{cxltee_control_close(c);c->magic=MAGIC;c->phase=CXLTEE_CONTROL_FAILED;return status;}
cc_status_t cxltee_control_init(cxltee_control_state_t *c,const cc_platform_t *p,const uint8_t *chain,size_t n)
{
    if(!c || !p || !chain)return CC_ERR_NULL;
    if(root_alias(c) || alias(c,p,sizeof(*p)) || alias(c,chain,n))return CC_ERR_UNSUPPORTED;
    if(alias(c,p->ctx,1))return CC_ERR_UNSUPPORTED;
    if(!zero(c,sizeof(*c)))return CC_ERR_STATE;
    cc_status_t s=cc_responder_init(&c->responder,p,0x11,CC_SPDM_HASH_SHA_384,chain,n);
    if(s!=CC_OK){wipe(c,sizeof(*c));return s;}
    c->magic=MAGIC;c->phase=CXLTEE_CONTROL_HANDSHAKE;return CC_OK;
}
cc_status_t cxltee_control_begin_enrollment(cxltee_control_state_t *c,const td_admission_policy_t *p,
    const td_admission_services_t *s,const uint8_t identity[48])
{
    if(!c || !p || !s || !identity)return CC_ERR_NULL;
    if(root_alias(c) || alias(c,p,sizeof(*p)) || alias(c,s,sizeof(*s)) || alias(c,identity,48))return CC_ERR_UNSUPPORTED;
    if(alias(c,s->ctx,1))return CC_ERR_UNSUPPORTED;
    if(c->magic!=MAGIC || c->phase==CXLTEE_CONTROL_FAILED)return CC_ERR_STATE;
    if(c->phase!=CXLTEE_CONTROL_HANDSHAKE || c->responder.state!=CC_RSP_ESTABLISHED)return fail(c,CC_ERR_STATE);
    td_enroll_status_t status=td_enroll_init(&c->storage.enroll.context,&c->responder,p,s,identity,
        c->storage.enroll.proof_bytes,sizeof c->storage.enroll.proof_bytes,&c->storage.enroll.proof);
    if(status!=TD_ENROLL_OK)return fail(c,CC_ERR_AUTH);
    c->phase=CXLTEE_CONTROL_ENROLLMENT;return CC_OK;
}
cc_status_t cxltee_control_enter_gpu(cxltee_control_state_t *c,const cc_platform_t *p,
    cc_plat_send_recv_fn courier,void *ctx)
{
    if(!c || !p || !courier)return CC_ERR_NULL;
    if(root_alias(c) || alias(c,p,sizeof(*p)) || alias(c,ctx,1))return CC_ERR_UNSUPPORTED;
    if(alias(c,p->ctx,1))return CC_ERR_UNSUPPORTED;
    if(c->magic!=MAGIC || c->phase==CXLTEE_CONTROL_FAILED)return CC_ERR_STATE;
    if(c->phase!=CXLTEE_CONTROL_ENROLLMENT || c->storage.enroll.context.phase!=TD_ENROLL_ADMITTED)return fail(c,CC_ERR_STATE);
    if(td_enroll_take_admission(&c->storage.enroll.context,&c->admission)!=TD_ENROLL_OK)return fail(c,CC_ERR_AUTH);
    wipe(&c->storage,sizeof c->storage);c->phase=CXLTEE_CONTROL_GPU;
    cc_status_t status=cc_session_init_firmware(&c->storage.gpu.requester,p);
    if(status==CC_OK)status=td_gpu_relay_init(&c->storage.gpu.relay,&c->admission,&c->responder,courier,ctx,
        c->storage.gpu.tx,c->storage.gpu.rx);
    if(status==CC_OK)status=cc_session_set_spdm_transport(&c->storage.gpu.requester,td_gpu_relay_exchange,&c->storage.gpu.relay);
    return status==CC_OK?CC_OK:fail(c,status);
}
cc_status_t cxltee_control_poll(cxltee_control_state_t *c)
{
    if(!c)return CC_ERR_NULL;
    if(c->magic!=MAGIC || c->phase==CXLTEE_CONTROL_FAILED)return CC_ERR_STATE;
    if(c->phase==CXLTEE_CONTROL_HANDSHAKE)
        return c->responder.state==CC_RSP_FAILED?fail(c,CC_ERR_AUTH):CC_OK;
    if(c->phase==CXLTEE_CONTROL_ENROLLMENT)
        return td_enroll_poll(&c->storage.enroll.context)==TD_ENROLL_OK?CC_OK:fail(c,CC_ERR_AUTH);
    if(c->phase==CXLTEE_CONTROL_GPU)
        return td_control_check(&c->admission,&c->responder)==TD_ADMISSION_OK?CC_OK:fail(c,CC_ERR_AUTH);
    if(c->phase==CXLTEE_CONTROL_RM)
        return td_rm_server_poll(&c->storage.gpu.rm_service)==CC_OK?CC_OK:fail(c,CC_ERR_AUTH);
    return fail(c,CC_ERR_STATE);
}
static cc_status_t start_rm(cxltee_control_state_t *c,int boot)
{
    if(!c)return CC_ERR_NULL;
    if(c->magic!=MAGIC || c->phase==CXLTEE_CONTROL_FAILED)return CC_ERR_STATE;
    if(c->phase!=CXLTEE_CONTROL_GPU)return fail(c,CC_ERR_STATE);
    cc_status_t s=(boot?td_rm_server_init_boot:td_rm_server_init)(
        &c->storage.gpu.rm_service,&c->admission,&c->responder,&c->storage.gpu.requester);
    if(s!=CC_OK)return fail(c,s);
    c->phase=CXLTEE_CONTROL_RM;return CC_OK;
}
cc_status_t cxltee_control_start_rm(cxltee_control_state_t *c){return start_rm(c,0);}
cc_status_t cxltee_control_start_rm_boot(cxltee_control_state_t *c){return start_rm(c,1);}
