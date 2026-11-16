#include "rv64_fixture.h"
#include "td_enroll_test.h"
#include "bearssl.h"
#include <string.h>
#ifndef TD_ENROLL_TEST_ROOT
#error "This fixture requires an explicit TEST-only build"
#endif

#ifdef TD_RUNTIME_TEST_STORAGE
static cxltee_control_state_t control;
#define responder control.responder
#define enrollment control.storage.enroll.context
#define arena control.storage.enroll.proof_bytes
#define workspace control.storage.enroll.proof
cxltee_control_state_t *rv_fixture_control(void){return &control;}
#else
static cc_responder_t responder;
static td_enroll_t enrollment;
static uint8_t arena[20480];
static td_proof_workspace_t workspace;
#endif
static td_der_t test_root;
static int use_production;
static uint32_t entropy;
static uint64_t wall,ticks;
static unsigned clock_reads_until_expiry;
static const uint8_t modeled_chain[512]={1,2,3};

static int zero(const void *p,size_t n)
{ const uint8_t *b=p;uint8_t v=0;for(size_t i=0;i<n;++i)v|=b[i];return !v; }
static cc_status_t random_bytes(void *unused,uint8_t *out,size_t n)
{
    (void)unused;
    for(size_t i=0;i<n;++i){entropy=1664525*entropy+1013904223;out[i]=(uint8_t)(entropy>>24);}
    return CC_OK;
}
static cc_status_t sign_bytes(void *unused,const uint8_t *digest,size_t n,uint8_t *out,size_t *out_len)
{
    (void)unused;if(n!=48 || *out_len<96)return CC_ERR_SIZE;
    uint8_t private_key[48];for(unsigned i=0;i<48;++i)private_key[i]=(uint8_t)(3+i);
    br_ec_private_key key={BR_EC_secp384r1,private_key,sizeof private_key};
    *out_len=br_ecdsa_i31_sign_raw(&br_ec_prime_i31,&br_sha384_vtable,digest,&key,out);
    memset(private_key,0,sizeof private_key);
    return *out_len==96?CC_OK:CC_ERR_INTERNAL;
}
static const cc_platform_t platform={.random=random_bytes,.sign=sign_bytes};
static int nonce_bytes(void *unused,uint8_t *out,size_t n)
{ (void)unused;memset(out,0x42,n);return 1; }
static int test_clock(void *unused,uint64_t *w,uint64_t *t)
{
    (void)unused;
    if(clock_reads_until_expiry && !--clock_reads_until_expiry){++wall;ticks=210;}
    *w=wall;*t=ticks;return 1;
}
static const td_admission_services_t services={nonce_bytes,test_clock,NULL,NULL};
static void hash(const char *label,uint8_t out[48])
{ br_sha384_context h;br_sha384_init(&h);br_sha384_update(&h,label,strlen(label));br_sha384_out(&h,out); }

void rv_fixture_close(void)
{
#ifdef TD_RUNTIME_TEST_STORAGE
    cxltee_control_close(&control);
#else
    td_enroll_close(&enrollment);cc_responder_close(&responder);
#endif
}
int rv_fixture_reset(const uint8_t *root,size_t root_len,int production)
{
    rv_fixture_close();test_root=(td_der_t){root,root_len};use_production=production;
    entropy=0x12345678;wall=UINT64_C(1792992600);ticks=10;clock_reads_until_expiry=0;
#ifdef TD_RUNTIME_TEST_STORAGE
    return cxltee_control_init(&control,&platform,modeled_chain,sizeof modeled_chain);
#else
    return cc_responder_init(&responder,&platform,0x11,CC_SPDM_HASH_SHA_384,modeled_chain,sizeof modeled_chain);
#endif
}
int rv_fixture_exchange(const uint8_t *request,size_t n,uint8_t *response,size_t *response_len)
{
    if(responder.state==CC_RSP_ESTABLISHED)
        return use_production?td_enroll_handle(&enrollment,request,n,response,response_len):
            td_enroll_test_handle(test_root,&enrollment,request,n,response,response_len);
    cc_status_t s=cc_responder_handle(&responder,request,n,response,response_len);
    if(s==CC_OK && responder.state==CC_RSP_ESTABLISHED){
        td_admission_policy_t p={.version=1,.minimum_evaluation=20,.quote_versions=0x30,
            .epoch=1,.challenge_ticks=100,.lease_ticks=200};
        uint8_t identity[48];hash("TEST RV64 TD",p.tdinfo+16);hash("TEST RV64 FPGA",identity);
#ifdef TD_RUNTIME_TEST_STORAGE
        return cxltee_control_begin_enrollment(&control,&p,&services,identity);
#else
        return td_enroll_init(&enrollment,&responder,&p,&services,identity,arena,sizeof arena,&workspace);
#endif
    }
    return s;
}
unsigned rv_fixture_phase(void){return enrollment.phase;}
cc_responder_t *rv_fixture_responder(void){return &responder;}
td_enroll_t *rv_fixture_enrollment(void){return &enrollment;}
void rv_fixture_set_clock(uint64_t w,uint64_t t){wall=w;ticks=t;clock_reads_until_expiry=0;}
void rv_fixture_expire_after(unsigned n){clock_reads_until_expiry=n;}
int rv_fixture_clean_proof(void)
{ return zero(arena,sizeof arena) && zero(&workspace,sizeof workspace) && zero(enrollment.signature,96); }
int rv_fixture_erased(void)
{
    return enrollment.phase==TD_ENROLL_FAILED && responder.state==CC_RSP_FAILED &&
        rv_fixture_clean_proof() && zero(&enrollment.admission,sizeof enrollment.admission) &&
        zero(&responder.secrets,sizeof responder.secrets) && zero(&responder.records,sizeof responder.records) &&
        zero(responder.scratch,sizeof responder.scratch);
}
int rv_fixture_expire(void)
{ ++wall;ticks=210;return td_enroll_poll(&enrollment); }
int rv_fixture_alias(void)
{
    td_enroll_t before=enrollment;uint8_t request=0;size_t cap=0;
    int s=td_enroll_handle(&enrollment,&request,1,(uint8_t *)(void *)&enrollment,&cap);
    return s==TD_ENROLL_ERR_ALIAS && !cap && !memcmp(&before,&enrollment,sizeof before);
}
