#include "td_spdm_fixture.h"
#include "bearssl.h"
#include <string.h>

static cc_session_t requester;
static cc_responder_t responder;
static uint8_t identity_private[48],identity_public[97],chain[512];
static uint32_t entropy=0x12345678; /* Deterministic public TEST state. */
static unsigned installations;
static int corrupt_response;

static cc_status_t random_bytes(void *unused,uint8_t *out,size_t len)
{
    (void)unused;
    for (size_t i=0;i<len;++i) {
        entropy=1664525*entropy+1013904223;out[i]=(uint8_t)(entropy>>24);
    }
    return CC_OK;
}
static cc_status_t sign_bytes(void *unused,const uint8_t *digest,size_t len,uint8_t *out,size_t *out_len)
{
    (void)unused;
    if (len!=48 || *out_len<96) return CC_ERR_SIZE;
    br_ec_private_key key={BR_EC_secp384r1,identity_private,sizeof identity_private};
    *out_len=br_ecdsa_i31_sign_raw(&br_ec_prime_i31,&br_sha384_vtable,digest,&key,out);
    return *out_len==96?CC_OK:CC_ERR_INTERNAL;
}
static cc_status_t install(void *unused,unsigned slot,const uint8_t *key,size_t len)
{
    (void)unused;(void)slot;(void)key;(void)len;++installations;
    return CC_ERR_UNSUPPORTED; /* Control tests must never install data keys. */
}
static cc_status_t exchange(void *unused,const uint8_t *req,size_t len,uint8_t *rsp,size_t *rsp_len)
{
    (void)unused;
    cc_responder_state_t before=responder.state;
    cc_status_t s=cc_responder_handle(&responder,req,len,rsp,rsp_len);
    if (s==CC_OK && corrupt_response && before==CC_RSP_HANDSHAKING && *rsp_len)
        rsp[*rsp_len-1]^=1;
    return s;
}
static const cc_platform_t platform={.send_recv=exchange,.random=random_bytes,
    .key_install=install,.sign=sign_bytes};

cc_status_t td_test_authenticate(void)
{ return cc_session_authenticate_peer_p384(&requester,identity_public,sizeof identity_public); }
cc_status_t td_test_open(int authenticate,int corrupt_finish)
{
    td_test_close();installations=0;corrupt_response=corrupt_finish;
    for (size_t i=0;i<sizeof chain;++i) chain[i]=(uint8_t)(11+7*i);
    for (size_t i=0;i<sizeof identity_private;++i) identity_private[i]=(uint8_t)(3+i);
    br_ec_private_key key={BR_EC_secp384r1,identity_private,sizeof identity_private};
    br_ec_public_key pub;
    if (br_ec_compute_pub(&br_ec_prime_i31,&pub,identity_public,&key)!=97) return CC_ERR_INTERNAL;
    cc_status_t s=cc_responder_init(&responder,&platform,0x11,CC_SPDM_HASH_SHA_384,chain,sizeof chain);
    if (s==CC_OK) s=cc_session_init_firmware(&requester,&platform);
    if (s==CC_OK) s=cc_session_open(&requester,0x11,CC_SPDM_HASH_SHA_384,0);
    /* Known TEST public key stands in for a separately verified FPGA leaf.
     * Modeled chain bytes are not a real certificate chain or SDM identity. */
    if (s==CC_OK && authenticate) s=td_test_authenticate();
    return s;
}
cc_session_t *td_test_requester(void) { return &requester; }
cc_responder_t *td_test_responder(void) { return &responder; }
void td_test_close(void) { cc_session_close(&requester);cc_responder_close(&responder); }
unsigned td_test_key_installs(void) { return installations; }
cc_status_t td_test_export_inputs(uint8_t exporter[48],uint8_t th2[48],uint32_t *session_id)
{
    /* Public deterministic TEST keys only; this oracle bridge is not firmware. */
    if (!exporter || !th2 || !session_id) return CC_ERR_NULL;
    if (requester.state!=CC_SESSION_ESTABLISHED || !requester.peer_authenticated) return CC_ERR_STATE;
    *session_id=requester.session_id;
    cc_status_t s=cc_spdm_export_master_key(&requester.secrets,exporter,48);
    return s==CC_OK?cc_transcript_hash(&requester.transcript,th2):s;
}
