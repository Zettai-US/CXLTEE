#include "td_lab_client.h"
#ifdef CXLTEE_OPERATOR_LAB_PROFILE
#include "td_der.h"
#include "td_enroll.h"
#include "cc_channel_binding.h"
#include "bearssl.h"
#include <string.h>

#define MAGIC UINT32_C(0x544c4331)
#define HEADER 16u
#define CHALLENGE 208u
#define TX_BYTES (HEADER+TD_LAB_COMMIT_BYTES+24u)
static void wipe(void *p,size_t n){volatile uint8_t *b=p;while(n--)*b++=0;}
static int zero(const void *p,size_t n){const uint8_t *b=p;uint8_t v=0;while(n--)v|=*b++;return !v;}
static int overlap(const void *a,size_t n,const void *b,size_t m)
{return a && b && td_der_overlap((td_der_t){a,n},b,m);}
static uint64_t get64(const uint8_t *p)
{uint64_t v=0;for(unsigned i=0;i<8;++i)v|=(uint64_t)p[i]<<(8*i);return v;}
static void put64(uint8_t *p,uint64_t v)
{for(unsigned i=0;i<8;++i)p[i]=(uint8_t)(v>>(8*i));}
static int valid_point(const uint8_t p[97])
{
    uint8_t point[97],one=1;memcpy(point,p,97);
    int ok=p[0]==4 && br_ec_prime_i31.mul(point,97,&one,1,BR_EC_secp384r1);
    wipe(point,sizeof point);return ok;
}
static int borrowed_alias(cc_session_t *s,const void *p,size_t n)
{
    return overlap(p,n,s->plat,sizeof(*s->plat)) ||
        (s->plat && overlap(p,n,s->plat->ctx,1)) ||
        overlap(p,n,s->spdm_transport_ctx,1) ||
        overlap(p,n,td_lab_operator_public_key,97);
}
static int protected_alias(td_lab_client_t *c,const void *p,size_t n)
{
    if(overlap(c,sizeof(*c),p,n) || overlap(p,n,td_lab_operator_public_key,97))return 1;
    return c->magic==MAGIC && (overlap(c->session,sizeof(*c->session),p,n) ||
        borrowed_alias(c->session,p,n) || overlap(p,n,c->clock_ctx,1) ||
        overlap(p,n,c->courier_ctx,1));
}
static cc_status_t fail(td_lab_client_t *c,cc_status_t result)
{
    cc_session_t *s=c->session;
    cc_session_close(s);s->state=CC_SESSION_FAILED;
    wipe(c,sizeof(*c));c->session=s;c->magic=MAGIC;c->phase=TD_LAB_CLIENT_FAILED;
    return result;
}
void td_lab_client_close(td_lab_client_t *c)
{
    if(!c)return;
    if(c->magic==MAGIC && c->busy)return; /* Nonreentrant ownership contract. */
    if(c->magic==MAGIC)cc_session_close(c->session);
    wipe(c,sizeof(*c));
}
static cc_status_t live(td_lab_client_t *c)
{
    uint8_t binding[48];uint64_t wall=0,ticks=0;
    int same=cc_session_td_binding(c->session,binding)==CC_OK && !memcmp(binding,c->binding,48);
    wipe(binding,sizeof binding);
    if(!same || !c->clock(c->clock_ctx,&wall,&ticks) || !wall ||
       wall<c->last_wall || ticks<c->last_ticks)return CC_ERR_AUTH;
    if(c->deadline && ticks>=c->deadline)return CC_ERR_AUTH;
    if(c->valid_until && wall>=c->valid_until)return CC_ERR_AUTH;
    c->last_wall=wall;c->last_ticks=ticks;return CC_OK;
}
cc_status_t td_lab_client_init(td_lab_client_t *c,cc_session_t *s,
    const td_admission_policy_t *policy,const uint8_t identity[48],const uint8_t endpoint[97],
    cc_plat_send_recv_fn courier,void *courier_ctx,td_lab_clock_fn clock,void *clock_ctx)
{
    if(!c || !s || !policy || !identity || !endpoint || !courier || !clock)return CC_ERR_NULL;
    if(overlap(c,sizeof(*c),s,sizeof(*s)))return CC_ERR_UNSUPPORTED;
    const td_der_t inputs[]={{(const uint8_t *)policy,sizeof(*policy)},{identity,48},{endpoint,97},
        {(const uint8_t *)courier_ctx,courier_ctx?1u:0u},{(const uint8_t *)clock_ctx,clock_ctx?1u:0u}};
    for(unsigned i=0;i<5;++i)
        if(overlap(c,sizeof(*c),inputs[i].data,inputs[i].len) ||
           overlap(s,sizeof(*s),inputs[i].data,inputs[i].len))return CC_ERR_UNSUPPORTED;
    if(borrowed_alias(s,c,sizeof(*c)) || borrowed_alias(s,s,sizeof(*s)))return CC_ERR_UNSUPPORTED;
    if(!zero(c,sizeof(*c)))return CC_ERR_STATE;
    uint8_t digest[48];
    if(policy->version!=TD_LAB_POLICY_VERSION || zero(identity,48) ||
       !valid_point(endpoint) || !valid_point(td_lab_operator_public_key) ||
       td_admission_policy_digest(policy,digest)!=TD_ADMISSION_OK)return CC_ERR_VERIFY;
    c->session=s;c->courier=courier;c->courier_ctx=courier_ctx;
    c->clock=clock;c->clock_ctx=clock_ctx;c->epoch=policy->epoch;
    c->challenge_ticks=policy->challenge_ticks;c->lease_ticks=policy->lease_ticks;
    memcpy(c->policy_digest,digest,48);wipe(digest,sizeof digest);
    memcpy(c->identity,identity,48);memcpy(c->endpoint,endpoint,97);
    c->magic=MAGIC;c->phase=TD_LAB_CLIENT_READY;c->busy=1;
    if(cc_session_td_binding(s,c->binding)!=CC_OK || live(c)!=CC_OK)return fail(c,CC_ERR_AUTH);
    c->busy=0;return CC_OK;
}

/* Private request/response scratch belongs to this invocation. The courier
 * transports ciphertext only and is never allowed to replace session state. */
static cc_status_t exchange(td_lab_client_t *c,uint8_t op,const uint8_t *body,size_t len,
    uint8_t reply[CHALLENGE],size_t expected)
{
    uint8_t tx[TX_BYTES],rx[TD_ENROLL_REPLY_CAPACITY];
    uint8_t *p=c->session->msgbuf;memset(p,0,HEADER);memcpy(p,"CTDE",4);
    p[4]=1;p[5]=op;put64(p+8,c->challenge.generation);
    if(len)memcpy(p+HEADER,body,len);
    size_t n=sizeof tx,m=sizeof rx;
    cc_status_t st=cc_spdm_record_encode(&c->session->records,p,HEADER+len,NULL,0,tx,&n);
    wipe(p,CC_SESSION_BUF_LEN);
    if(st==CC_OK)st=c->courier(c->courier_ctx,tx,n,rx,&m);
    if(st==CC_OK)st=live(c);
    if(st==CC_OK && m!=expected+24u)st=CC_ERR_SIZE;
    if(st==CC_OK){n=CHALLENGE;st=cc_spdm_record_decode(&c->session->records,rx,m,reply,&n);}
    wipe(tx,sizeof tx);wipe(rx,sizeof rx);
    if(st!=CC_OK)return st;
    if(n!=expected || memcmp(reply,"CTDE",4) || reply[4]!=1 || reply[5]!=(op|0x80) ||
       !zero(reply+6,2) || !get64(reply+8))return CC_ERR_AUTH;
    return live(c);
}
cc_status_t td_lab_client_begin(td_lab_client_t *c,td_lab_client_challenge_t *out)
{
    if(!c || !out)return CC_ERR_NULL;
    if(protected_alias(c,out,sizeof(*out)))return CC_ERR_UNSUPPORTED;
    wipe(out,sizeof(*out));
    if(c->magic!=MAGIC || c->busy || c->phase==TD_LAB_CLIENT_FAILED)return CC_ERR_STATE;
    if(c->phase!=TD_LAB_CLIENT_READY)return fail(c,CC_ERR_STATE);
    c->busy=1;
    if(live(c)!=CC_OK || c->last_ticks>UINT64_MAX-c->challenge_ticks)return fail(c,CC_ERR_AUTH);
    c->deadline=c->last_ticks+c->challenge_ticks;
    uint8_t reply[CHALLENGE]={0},expected[64]={0};
    cc_status_t st=exchange(c,TD_ENROLL_BEGIN,c->endpoint,97,reply,CHALLENGE);
    if(st==CC_OK){
        uint64_t generation=get64(reply+8);
        if(memcmp(reply+48,c->policy_digest,48) || memcmp(reply+96,c->identity,48) ||
           zero(reply+16,32) || td_admission_reportdata(c->policy_digest,c->identity,c->binding,
               reply+16,generation,c->endpoint,expected)!=TD_ADMISSION_OK ||
           memcmp(reply+144,expected,64))st=CC_ERR_AUTH;
        else {
            c->challenge.generation=generation;memcpy(c->challenge.nonce,reply+16,32);
            memcpy(c->challenge.policy_digest,c->policy_digest,48);memcpy(c->challenge.fpga_identity,c->identity,48);
            memcpy(c->challenge.reportdata,expected,64);out->challenge=c->challenge;
            memcpy(out->channel_binding,c->binding,48);memcpy(out->endpoint_public_key,c->endpoint,97);
        }
    }
    wipe(reply,sizeof reply);wipe(expected,sizeof expected);
    if(st!=CC_OK)return fail(c,st);
    c->phase=TD_LAB_CLIENT_CHALLENGED;c->busy=0;return CC_OK;
}
static int verify(const uint8_t point[97],const char *label,size_t label_len,
    const uint8_t *body,size_t length,const uint8_t signature[96])
{
    uint8_t digest[48];br_sha384_context h;br_sha384_init(&h);
    br_sha384_update(&h,label,label_len);br_sha384_update(&h,body,length);br_sha384_out(&h,digest);
    br_ec_public_key key={BR_EC_secp384r1,(unsigned char *)point,97};
    int ok=br_ecdsa_i31_vrfy_raw(&br_ec_prime_i31,digest,48,&key,signature,96);
    wipe(digest,sizeof digest);return ok;
}
cc_status_t td_lab_client_commit(td_lab_client_t *c,const uint8_t *token,size_t length)
{
    static const char owner_domain[]="CXLTEE operator lab authorization v1";
    static const char endpoint_domain[]="CXLTEE operator lab endpoint v1";
    if(!c || !token)return CC_ERR_NULL;
    if(protected_alias(c,token,length))return CC_ERR_UNSUPPORTED;
    if(c->magic!=MAGIC || c->busy || c->phase==TD_LAB_CLIENT_FAILED)return CC_ERR_STATE;
    if(c->phase!=TD_LAB_CLIENT_CHALLENGED)return fail(c,CC_ERR_STATE);
    c->busy=1;
    if(length!=TD_LAB_COMMIT_BYTES)return fail(c,CC_ERR_SIZE);
    if(live(c)!=CC_OK || memcmp(token,"CTLAB001",8) ||
       get64(token+8)!=c->challenge.generation || memcmp(token+16,c->challenge.reportdata,64) ||
       get64(token+96)!=c->epoch || !zero(token+104,8))return fail(c,CC_ERR_AUTH);
    uint64_t before=get64(token+80),after=get64(token+88);
    if(!before || after<=before || after-before>TD_LAB_MAX_VALIDITY_SECONDS ||
       c->last_wall<before || c->last_wall>=after)return fail(c,CC_ERR_AUTH);
    if(!verify(td_lab_operator_public_key,owner_domain,sizeof owner_domain,token,112,token+112) ||
       !verify(c->endpoint,endpoint_domain,sizeof endpoint_domain,token,208,token+208))return fail(c,CC_ERR_VERIFY);
    c->valid_until=after;
    if(live(c)!=CC_OK || c->last_ticks>UINT64_MAX-c->lease_ticks)return fail(c,CC_ERR_AUTH);
    uint64_t deadline=c->last_ticks+c->lease_ticks;
    uint8_t reply[CHALLENGE]={0};cc_status_t st=exchange(c,TD_ENROLL_LAB_COMMIT,token,length,reply,HEADER);
    if(st==CC_OK && get64(reply+8)!=c->challenge.generation)st=CC_ERR_AUTH;
    wipe(reply,sizeof reply);
    if(st!=CC_OK)return fail(c,st);
    c->deadline=deadline;
    if(live(c)!=CC_OK)return fail(c,CC_ERR_AUTH);
    wipe(&c->challenge,sizeof c->challenge);c->phase=TD_LAB_CLIENT_ADMITTED;c->busy=0;return CC_OK;
}
cc_status_t td_lab_client_release(td_lab_client_t *c)
{
    if(!c)return CC_ERR_NULL;
    if(c->magic!=MAGIC || c->busy || c->phase==TD_LAB_CLIENT_FAILED)return CC_ERR_STATE;
    if(c->phase!=TD_LAB_CLIENT_ADMITTED)return fail(c,CC_ERR_STATE);
    c->busy=1;
    if(live(c)!=CC_OK)return fail(c,CC_ERR_AUTH);
    wipe(c,sizeof(*c));return CC_OK;
}
#endif
