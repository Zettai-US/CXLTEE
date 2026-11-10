#include "control_state.h"
#include "td_profile.h"
#include <assert.h>
#include <string.h>
static cxltee_control_state_t control;
static cc_status_t random_bytes(void *c,uint8_t *p,size_t n)
{ (void)c;memset(p,0x42,n);return CC_OK; }
static cc_status_t sign_bytes(void *c,const uint8_t *p,size_t n,uint8_t *out,size_t *m)
{ (void)c;(void)p;(void)n;(void)out;(void)m;return CC_ERR_UNSUPPORTED; }
static cc_status_t courier(void *c,const uint8_t *p,size_t n,uint8_t *out,size_t *m)
{ (void)c;(void)p;(void)n;(void)out;(void)m;assert(0);return CC_ERR_INTERNAL; }
static cc_status_t install(void *c,unsigned slot,const uint8_t *p,size_t n)
{ (void)c;(void)slot;(void)p;(void)n;assert(0);return CC_ERR_INTERNAL; }
static const cc_platform_t platform={.send_recv=courier,.random=random_bytes,.key_install=install,.sign=sign_bytes};
static const uint8_t chain[16]={1};
int main(void)
{
    td_admission_policy_t policy;
    memset(&policy,0x5a,sizeof policy);
    assert(!cxltee_td_policy_load(&policy));
    const uint8_t *clear=(const uint8_t*)&policy;
    for(size_t i=0;i<sizeof policy;++i)assert(!clear[i]);
    uint64_t wall=1,ticks=1;
    assert(!cxltee_runtime_trusted_clock(&wall,&ticks) && !wall && !ticks);
    assert(cxltee_control_init(&control,&platform,chain,sizeof chain)==CC_OK);
    assert(control.phase==CXLTEE_CONTROL_HANDSHAKE);
    assert(cxltee_control_init(&control,&platform,chain,sizeof chain)==CC_ERR_STATE);
    assert(cxltee_control_enter_gpu(&control,&platform,courier,NULL)==CC_ERR_STATE);
    assert(control.phase==CXLTEE_CONTROL_FAILED);
    cxltee_control_close(&control);
    const uint8_t *p=(const uint8_t*)&control;
    for(size_t i=0;i<sizeof control;++i)assert(!p[i]);
    assert(cxltee_control_init(&control,(void*)&control,chain,sizeof chain)==CC_ERR_UNSUPPORTED);
    assert(cxltee_control_init(&control,&platform,(void*)&control,16)==CC_ERR_UNSUPPORTED);
    assert(cxltee_control_init(NULL,&platform,chain,sizeof chain)==CC_ERR_NULL);
    return 0;
}
