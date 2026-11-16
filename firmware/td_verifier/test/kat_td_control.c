#include "td_control.h"
#include "td_spdm_fixture.h"
#include "bearssl.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
extern const uint8_t td_intel_root_der[];
static int random_bytes(void *unused,uint8_t *out,size_t n)
{ (void)unused;memset(out,0x42,n);return 1; }
static int clock_values(void *unused,uint64_t *wall,uint64_t *ticks)
{ (void)unused;*wall=1792992600;*ticks=1;return 1; }
static td_admission_t a,before;
static cc_responder_t saved;
static td_proof_workspace_t work;

int main(void)
{
    td_admission_policy_t p={.version=1,.minimum_evaluation=20,.quote_versions=0x30,
        .epoch=1,.challenge_ticks=10,.lease_ticks=20};p.tdinfo[16]=1;
    td_admission_services_t services={random_bytes,clock_values,NULL,NULL};
    uint8_t identity[48]={1},endpoint[97],one=1,signature[96]={0};
    assert(br_ec_prime_i31.mulgen(endpoint,&one,1,BR_EC_secp384r1)==97);
    td_admission_challenge_t challenge;td_proof_input_t proof={0};
    assert(td_admission_init(&a,&p,&services,identity)==TD_ADMISSION_OK);
    cc_responder_t *r=td_test_responder();
    assert(td_control_begin(&a,r,endpoint,&challenge)==TD_ADMISSION_ERR_TRANSPORT);
    assert(a.state==1 && !a.deadline_ticks);
    assert(td_test_open(1,0)==CC_OK);
    assert(td_control_check(&a,r)==TD_ADMISSION_ERR_STATE); /* SPDM alone cannot authorize. */
    assert(td_control_begin(&a,r,endpoint,&challenge)==TD_ADMISSION_OK);
    before=a;saved=*r;
    assert(td_control_begin(&a,r,endpoint,(td_admission_challenge_t *)(void *)r)==TD_ADMISSION_ERR_ALIAS);
    assert(!memcmp(&a,&before,sizeof a) && !memcmp(r,&saved,sizeof *r));
    assert(td_control_begin((td_admission_t *)(void *)r,r,endpoint,&challenge)==TD_ADMISSION_ERR_ALIAS);
    assert(!memcmp(r,&saved,sizeof *r));
    assert(td_control_finish(&a,r,&proof,(td_proof_workspace_t *)(void *)r,signature)==TD_ADMISSION_ERR_ALIAS);
    assert(td_control_check((td_admission_t *)(void *)r,r)==TD_ADMISSION_ERR_ALIAS);
    assert(!memcmp(&a,&before,sizeof a) && !memcmp(r,&saved,sizeof *r));
    assert(td_control_begin(&a,r,endpoint,(td_admission_challenge_t *)(void *)r->cert_chain)==TD_ADMISSION_ERR_ALIAS);
    assert(td_control_finish(&a,r,&proof,(td_proof_workspace_t *)(void *)r->plat,signature)==TD_ADMISSION_ERR_ALIAS);

    /* The implicit production Intel anchor must remain protected even when
     * transport derivation fails before proof verification is attempted. */
    cc_responder_close(r);
    assert(td_control_finish(&a,r,&proof,(td_proof_workspace_t *)(void *)td_intel_root_der,signature)==TD_ADMISSION_ERR_ALIAS);
    assert(!memcmp(&a,&before,sizeof a));
    memset(&work,0xa5,sizeof work);
    assert(td_control_finish(&a,r,&proof,&work,signature)==TD_ADMISSION_ERR_TRANSPORT);
    assert(a.state==1 && !a.deadline_ticks);
    for(size_t i=0;i<sizeof work;++i)assert(((uint8_t *)&work)[i]==0);
    assert(td_test_open(1,0)==CC_OK);
    assert(td_control_begin(&a,r,endpoint,&challenge)==TD_ADMISSION_OK);
    assert(td_control_finish(&a,r,&proof,&work,signature)==TD_ADMISSION_ERR_PROOF);
    assert(a.state==1);
    assert(td_test_key_installs()==0);
    td_test_close();td_admission_close(&a);
    puts("TD/SPDM adapter: production denial, transport revocation and state/workspace/borrowed-input/compiled-root alias KAT PASS");
}
