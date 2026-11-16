/* HOSTED TEST ONLY: modeled clock/entropy and SPDM fixture identities. */
#include "td_enroll.h"
#include "td_spdm_fixture.h"
#include "cc_channel_binding.h"
#include <string.h>
static td_enroll_t enrollment;
static td_admission_t moved;
static td_proof_workspace_t workspace;
static uint8_t arena[20480];
static uint64_t wall,ticks,uncertainty;
static unsigned seed=17;
static int clock_ok=1;
static int rng(void *ctx,uint8_t *out,size_t n)
{
    (void)ctx;
    for(size_t i=0;i<n;++i){seed=1664525u*seed+1013904223u;out[i]=(uint8_t)(seed>>24);}
    return 1;
}
static int clock_read(void *ctx,uint64_t *w,uint64_t *t)
{ (void)ctx;*w=wall;*t=ticks;return clock_ok; }
static int clock_window(void *ctx,uint64_t *lo,uint64_t *hi,uint64_t *t)
{int ok=clock_read(ctx,lo,t);*hi=*lo+uncertainty;return ok;}
void lab_uncertainty(uint64_t v) { uncertainty=v; }
void lab_clock(uint64_t w,uint64_t t,int ok) { wall=w;ticks=t;clock_ok=ok; }
static void put64(uint8_t *p,uint64_t value)
{ for(unsigned i=0;i<8;++i)p[i]=(uint8_t)(value>>(8*i)); }
static int exchange(const uint8_t *plain,size_t length,uint8_t *out,size_t *out_len,int corrupt)
{
    uint8_t request[512],response[512];size_t n=sizeof request,m=sizeof response;
    if(cc_spdm_record_encode(&td_test_requester()->records,plain,length,NULL,0,request,&n)!=CC_OK)return 100;
    if(corrupt)request[n-1]^=1;
    int s=td_enroll_handle(&enrollment,request,n,response,&m);
    if(s)return s;
    return cc_spdm_record_decode(&td_test_requester()->records,response,m,out,out_len)==CC_OK?0:101;
}
int lab_begin(unsigned version,const uint8_t endpoint[97],uint8_t reply[208],uint8_t binding[48])
{
    td_enroll_close(&enrollment);td_admission_close(&moved);td_test_close();
    wall=1800000000;ticks=10;clock_ok=1;uncertainty=0;
    if(td_test_open(1,0)!=CC_OK)return 102;
    td_admission_policy_t policy={.version=version,.epoch=7,.challenge_ticks=100,.lease_ticks=50};
    if(version==1){policy.minimum_evaluation=1;policy.quote_versions=0x30;}
    policy.tdinfo[16]=1;
    td_admission_services_t services={rng,NULL,NULL,clock_window};uint8_t identity[48]={1};
    int s=td_enroll_init(&enrollment,td_test_responder(),&policy,&services,identity,
                        arena,sizeof arena,&workspace);
    if(s)return s;
    uint8_t plain[113]={'C','T','D','E',1,TD_ENROLL_BEGIN};
    memcpy(plain+16,endpoint,97);size_t n=208;
    s=exchange(plain,sizeof plain,reply,&n,0);
    if(s || n!=208)return s?s:103;
    return cc_session_td_binding(td_test_requester(),binding)==CC_OK?0:104;
}
int lab_commit(const uint8_t *commit,size_t length,int corrupt)
{
    uint8_t plain[512]={'C','T','D','E',1,TD_ENROLL_LAB_COMMIT},reply[232];size_t n=sizeof reply;
    if(length>sizeof plain-16)return 105;
    put64(plain+8,enrollment.generation);memcpy(plain+16,commit,length);
    return exchange(plain,length+16,reply,&n,corrupt);
}
int lab_poll(void) { return td_enroll_poll(&enrollment); }
int lab_failed_closed(void)
{
    uint8_t any=0;
    for(size_t i=0;i<sizeof arena;++i)any|=arena[i];
    for(size_t i=0;i<sizeof workspace;++i)any|=((uint8_t *)&workspace)[i];
    for(size_t i=0;i<sizeof enrollment.admission;++i)any|=((uint8_t *)&enrollment.admission)[i];
    return !any && enrollment.phase==TD_ENROLL_FAILED && td_test_responder()->state==CC_RSP_FAILED;
}
int lab_move(void)
{
    int s=td_enroll_take_admission(&enrollment,&moved);
    return s?s:(int)td_control_check(&moved,td_test_responder());
}
int lab_moved_profile(void) { return (int)moved.policy.version; }
int lab_moved_check(void) { return td_control_check(&moved,td_test_responder()); }
void lab_replace_channel(void) { (void)td_test_open(1,0); }
