/* TEST ONLY: real SPDM/client/server; synthetic identities, clocks and entropy. */
#include "td_lab_client.h"
#include "td_enroll.h"
#include "td_spdm_fixture.h"
#include <string.h>

static td_lab_client_t client;
static td_enroll_t server;
static td_proof_workspace_t work;
static uint8_t arena[20480],previous[TD_ENROLL_REPLY_CAPACITY];
static size_t previous_len;
static uint64_t wall,ticks;
static unsigned seed=31,calls,fault;
static int clock_ok=1;
static int clock_read(void *ctx,uint64_t *w,uint64_t *t)
{(void)ctx;*w=wall;*t=ticks;return clock_ok;}
static int random_fill(void *ctx,uint8_t *p,size_t n)
{(void)ctx;while(n--){seed=seed*1664525u+1013904223u;*p++=(uint8_t)(seed>>24);}return 1;}
static cc_status_t courier(void *ctx,const uint8_t *in,size_t n,uint8_t *out,size_t *m)
{
    (void)ctx;++calls;
    uint8_t request[512];if(n>sizeof request)return CC_ERR_SIZE;
    memcpy(request,in,n);if(fault==1)request[n-1]^=1;
    int result=td_enroll_handle(&server,request,n,out,m);
    if(result)return CC_ERR_AUTH;
    if(fault==2)out[*m-1]^=1;
    if(fault==3)return CC_ERR_INTERNAL; /* Applied, but ACK delivery was lost. */
    if(fault==4)wall+=101;
    if(fault==5){memcpy(out,previous,previous_len);*m=previous_len;}
    else {memcpy(previous,out,*m);previous_len=*m;}
    return CC_OK;
}
static void put64(uint8_t *p,uint64_t v)
{for(unsigned i=0;i<8;++i)p[i]=(uint8_t)(v>>(8*i));}
int lc_start(const uint8_t endpoint[97],uint8_t out[345],unsigned config_fault)
{
    td_lab_client_close(&client);td_enroll_close(&server);td_test_close();
    wall=1800000000;ticks=10;clock_ok=1;calls=0;fault=0;
    if(td_test_open(1,0)!=CC_OK)return 100;
    td_admission_policy_t policy={.version=2,.epoch=7,.challenge_ticks=100,.lease_ticks=50};
    policy.tdinfo[16]=1;
    td_admission_services_t services={random_fill,clock_read,NULL,NULL};uint8_t identity[48]={1};
    if(td_enroll_init(&server,td_test_responder(),&policy,&services,identity,arena,sizeof arena,&work))return 101;
    if(config_fault==1)policy.epoch++;
    if(config_fault==2)identity[0]++;
    if(config_fault==3){policy.version=1;policy.minimum_evaluation=1;policy.quote_versions=0x30;}
    int result=td_lab_client_init(&client,td_test_requester(),&policy,identity,endpoint,
        courier,NULL,clock_read,NULL);
    if(result)return result;
    td_lab_client_challenge_t c;
    result=td_lab_client_begin(&client,&c);if(result)return result;
    put64(out,c.challenge.generation);memcpy(out+8,c.challenge.nonce,32);
    memcpy(out+40,c.challenge.policy_digest,48);memcpy(out+88,c.challenge.fpga_identity,48);
    memcpy(out+136,c.challenge.reportdata,64);memcpy(out+200,c.channel_binding,48);
    memcpy(out+248,c.endpoint_public_key,97);return 0;
}
int lc_commit(const uint8_t *token,size_t length)
{return td_lab_client_commit(&client,token,length);}
int lc_release(void){return td_lab_client_release(&client);}
unsigned lc_calls(void){return calls;}
void lc_fault(unsigned value){fault=value;}
void lc_clock(uint64_t w,uint64_t t,int ok){wall=w;ticks=t;clock_ok=ok;}
int lc_failed(void)
{
    uint8_t any=0;for(size_t i=0;i<sizeof client.binding;++i)any|=client.binding[i];
    for(size_t i=0;i<sizeof client.challenge;++i)any|=((uint8_t *)&client.challenge)[i];
    return client.phase==TD_LAB_CLIENT_FAILED && !any && td_test_requester()->state==CC_SESSION_FAILED;
}
int lc_handoff(void)
{
    uint8_t any=0;for(size_t i=0;i<sizeof client;++i)any|=((uint8_t *)&client)[i];
    return !any && td_test_requester()->state==CC_SESSION_ESTABLISHED &&
        td_enroll_poll(&server)==TD_ENROLL_OK &&
        td_test_requester()->records.tx.sequence_number==td_test_responder()->records.rx.sequence_number &&
        td_test_requester()->records.rx.sequence_number==td_test_responder()->records.tx.sequence_number;
}
int lc_alias(void)
{
    td_lab_client_t before=client;
    int r=td_lab_client_begin(&client,(td_lab_client_challenge_t *)&client);
    return r==CC_ERR_UNSUPPORTED && !memcmp(&client,&before,sizeof client);
}
