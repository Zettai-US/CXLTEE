#include "td_admission.h"
#include "bearssl.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

extern const uint8_t td_intel_root_der[];

static int random_bytes(void *unused,uint8_t *out,size_t len)
{ (void)unused; memset(out,0x42,len); return 1; }
static int clock_values(void *unused,uint64_t *wall,uint64_t *ticks)
{ (void)unused; *wall=1792992600; *ticks=1; return 1; }

int main(void)
{
    td_admission_t state;
    td_admission_policy_t policy={0};
    td_admission_services_t services={random_bytes,clock_values,NULL,NULL};
    uint8_t identity[48]={1},binding[48]={2};
    assert(td_admission_init(&state,&policy,&services,identity)==TD_ADMISSION_ERR_POLICY);
    policy.version=1; policy.epoch=1; policy.minimum_evaluation=20;
    policy.quote_versions=(1u<<4)|(1u<<5);
    policy.challenge_ticks=10; policy.lease_ticks=20; policy.tdinfo[16]=1;
    assert(td_admission_init(&state,&policy,&services,identity)==TD_ADMISSION_OK);
    assert(td_admission_check(&state,binding)!=TD_ADMISSION_OK);
    /* Ordinary production entry must protect its implicit immutable anchor,
     * even before parsing an empty proof. Do not test only explicit test roots. */
    uint8_t endpoint[97],scalar=1,signature[96]={0};
    assert(br_ec_prime_i31.mulgen(endpoint,&scalar,1,BR_EC_secp384r1)==sizeof(endpoint));
    td_admission_challenge_t challenge;
    assert(td_admission_begin(&state,binding,endpoint,&challenge)==TD_ADMISSION_OK);
    td_admission_t before=state;
    td_proof_input_t input={0};td_proof_workspace_t workspace;
    assert(td_admission_finish(&state,binding,&input,
        (td_proof_workspace_t *)(void *)td_intel_root_der,signature)==TD_ADMISSION_ERR_ALIAS);
    assert(!memcmp(&state,&before,sizeof(state)));
    memset(&workspace,0xa5,sizeof(workspace));
    assert(td_admission_finish((td_admission_t *)(void *)td_intel_root_der,
        binding,&input,&workspace,signature)==TD_ADMISSION_ERR_ALIAS);
    for (size_t i=0;i<sizeof(workspace);++i) assert(((const uint8_t *)&workspace)[i]==0xa5);
    td_admission_close(&state);
    const uint8_t zero[sizeof(state)]={0}; assert(!memcmp(&state,zero,sizeof(state)));
    puts("Private TD policy/default-denial/production-anchor alias KAT: PASS");
}
