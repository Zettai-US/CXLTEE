/* Hosted transcript producer only; this requester is not linked in RV64 replay. */
#include "rv64_fixture.h"
#include "cc_session.h"
#include "cc_channel_binding.h"
#include "bearssl.h"
#include <string.h>
typedef void (*trace_fn)(const uint8_t *,size_t,const uint8_t *,size_t,int);
static trace_fn trace;
static cc_session_t requester;
cc_session_t *rv_host_requester(void){return &requester;}
static uint32_t entropy;
void rv_host_trace(trace_fn callback){trace=callback;}
static cc_status_t exchange(void *unused,const uint8_t *in,size_t n,uint8_t *out,size_t *out_len)
{
    (void)unused;int s=rv_fixture_exchange(in,n,out,out_len);
    if(trace)trace(in,n,out,*out_len,s);
    return s==0?CC_OK:CC_ERR_AUTH;
}
static cc_status_t random_bytes(void *unused,uint8_t *out,size_t n)
{
    (void)unused;for(size_t i=0;i<n;++i){entropy=1664525*entropy+1013904223;out[i]=(uint8_t)(entropy>>24);}
    return CC_OK;
}
static cc_status_t forbidden_install(void *unused,unsigned slot,const uint8_t *key,size_t n)
{ (void)unused;(void)slot;(void)key;(void)n;return CC_ERR_UNSUPPORTED; }
static const cc_platform_t platform={.send_recv=exchange,.random=random_bytes,.key_install=forbidden_install};
int rv_host_open(const uint8_t *root,size_t n,int production)
{
    cc_session_close(&requester);entropy=0x87654321;
    int s=rv_fixture_reset(root,n,production);if(s)return s;
    s=cc_session_init_firmware(&requester,&platform);if(s)return s;
    s=cc_session_open(&requester,0x11,CC_SPDM_HASH_SHA_384,0);if(s)return s;
    uint8_t private_key[48],public_key[97];for(unsigned i=0;i<48;++i)private_key[i]=(uint8_t)(3+i);
    br_ec_private_key key={BR_EC_secp384r1,private_key,sizeof private_key};br_ec_public_key pub;
    if(br_ec_compute_pub(&br_ec_prime_i31,&pub,public_key,&key)!=97)return CC_ERR_INTERNAL;
    return cc_session_authenticate_peer_p384(&requester,public_key,sizeof public_key);
}
int rv_host_binding(uint8_t out[48]){return cc_session_td_binding(&requester,out);}
int rv_host_app(const uint8_t *plain,size_t n,uint8_t *out,size_t *out_len)
{
    size_t sealed=sizeof requester.msgbuf,response=sizeof requester.rspbuf;
    cc_status_t s=cc_spdm_record_encode(&requester.records,plain,n,NULL,0,requester.msgbuf,&sealed);
    if(s==CC_OK)s=exchange(NULL,requester.msgbuf,sealed,requester.rspbuf,&response);
    if(s==CC_OK)s=cc_spdm_record_decode(&requester.records,requester.rspbuf,response,out,out_len);
    if(s!=CC_OK)*out_len=0;
    return s;
}
