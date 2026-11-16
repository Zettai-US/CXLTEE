#include "td_enroll.h"
#include "td_spdm_fixture.h"
#include "bearssl.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
extern const uint8_t td_intel_root_der[];
static td_enroll_t enrollment,saved;
static td_proof_workspace_t work;
static uint8_t arena[32768];
static int random_bytes(void *unused,uint8_t *out,size_t n)
{ (void)unused;memset(out,0x42,n);return 1; }
static int clock_values(void *unused,uint64_t *wall,uint64_t *ticks)
{ (void)unused;*wall=1792992600;*ticks=1;return 1; }
static int zero(const void *p,size_t n)
{ const uint8_t *b=p;while(n--)if(*b++)return 0;return 1; }

int main(void)
{
    td_admission_policy_t p={.version=1,.minimum_evaluation=20,.quote_versions=0x30,
        .epoch=1,.challenge_ticks=10,.lease_ticks=20};p.tdinfo[16]=1;
    td_admission_services_t services={random_bytes,clock_values,NULL,NULL};
    uint8_t identity[48]={1};cc_responder_t *r=td_test_responder();
    assert(td_test_open(1,0)==CC_OK);
    assert(td_enroll_init(&enrollment,r,&p,&services,identity,arena,sizeof arena,&work)==TD_ENROLL_OK);
    saved=enrollment;
    assert(td_enroll_init(&enrollment,r,&p,&services,identity,arena,sizeof arena,&work)==TD_ENROLL_ERR_STATE);
    assert(!memcmp(&enrollment,&saved,sizeof saved));
    assert(td_enroll_poll(&enrollment)==TD_ENROLL_OK);
    uint8_t plain[256]={ 'C','T','D','E',1,TD_ENROLL_BEGIN,0,0 };
    uint8_t one=1;
    assert(br_ec_prime_i31.mulgen(plain+16,&one,1,BR_EC_secp384r1)==97);
    uint8_t request[512],response[512];size_t n=sizeof request,m=sizeof response;
    assert(cc_spdm_record_encode(&td_test_requester()->records,plain,113,NULL,0,request,&n)==CC_OK);
    assert(td_enroll_handle(&enrollment,request,n,response,&m)==TD_ENROLL_OK);
    size_t opened=sizeof plain;
    assert(cc_spdm_record_decode(&td_test_requester()->records,response,m,plain,&opened)==CC_OK);
    assert(opened==208 && plain[5]==(TD_ENROLL_BEGIN|0x80));
    assert(enrollment.phase==TD_ENROLL_CHALLENGED);
    assert(td_control_check_pending(&enrollment.admission,r)==TD_ADMISSION_OK);
    assert(enrollment.admission.state==2); /* Pending success is not authorization. */
    saved=enrollment;size_t zero_capacity=0;
    assert(td_enroll_handle(&enrollment,request,n,(uint8_t *)(void *)&enrollment,
        &zero_capacity)==TD_ENROLL_ERR_ALIAS);
    assert(!memcmp(&enrollment,&saved,sizeof saved));
    assert(td_enroll_handle(&enrollment,request,n,(uint8_t *)(void *)td_intel_root_der,
        &zero_capacity)==TD_ENROLL_ERR_ALIAS);
    assert(!memcmp(&enrollment,&saved,sizeof saved));
    memset(plain+16,0,124);plain[5]=TD_ENROLL_PREPARE;
    n=sizeof request;m=sizeof response;
    assert(cc_spdm_record_encode(&td_test_requester()->records,plain,140,NULL,0,request,&n)==CC_OK);
    assert(td_enroll_handle(&enrollment,request,n,response,&m)==TD_ENROLL_ERR_SIZE);
    assert(m==0 && enrollment.phase==TD_ENROLL_FAILED && r->state==CC_RSP_FAILED);
    assert(zero(arena,sizeof arena) && zero(&work,sizeof work));
    assert(zero(&enrollment.admission,sizeof enrollment.admission));
    td_enroll_close(&enrollment);assert(zero(&enrollment,sizeof enrollment));

    assert(td_test_open(1,0)==CC_OK);
    assert(td_enroll_init(&enrollment,r,&p,&services,identity,
        (uint8_t *)(void *)td_intel_root_der,sizeof arena,&work)==TD_ENROLL_ERR_ALIAS);
    assert(td_enroll_init(&enrollment,r,&p,&services,identity,arena,sizeof arena,
        (td_proof_workspace_t *)(void *)td_intel_root_der)==TD_ENROLL_ERR_ALIAS);
    assert(td_enroll_init((td_enroll_t *)(void *)r,r,&p,&services,identity,
        arena,sizeof arena,&work)==TD_ENROLL_ERR_ALIAS);
    assert(td_enroll_init(&enrollment,(cc_responder_t *)(void *)td_intel_root_der,
        &p,&services,identity,arena,sizeof arena,&work)==TD_ENROLL_ERR_ALIAS);
    assert(zero(&enrollment,sizeof enrollment));
    td_test_close();
    puts("Encrypted enrollment production KAT: challenge, pending check, malformed lengths, terminal wipe and implicit-root aliases PASS");
}
