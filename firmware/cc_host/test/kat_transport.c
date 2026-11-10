#include "cc_session.h"
#include "cc_nv_spdm_transport.h"
#include "plat_loopback.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

static lb_ctx_t loop;
static cc_platform_t platform;
static cc_plat_send_recv_fn raw_exchange;
static unsigned calls,normal,secured,application,legacy_calls,fault_call;
static int fault,expect_application;
static const uint8_t chain[512]={1,2,3};
static const uint8_t measurement[8]={0x11,0x60,0,0,0,0,0,0};
static cc_status_t forbidden(void *ctx,const uint8_t *in,size_t n,uint8_t *out,size_t *m)
{ (void)ctx;(void)in;(void)n;(void)out;(void)m;++legacy_calls;return CC_ERR_INTERNAL; }
static cc_status_t typed(void *ctx,cc_spdm_transport_type_t kind,const uint8_t *in,size_t n,
    uint8_t *out,size_t *m,cc_spdm_transport_type_t *response_kind)
{
    assert(ctx==&loop);++calls;
    cc_spdm_transport_type_t expected=loop.established?(expect_application?CC_SPDM_TRANSPORT_APPLICATION:CC_SPDM_TRANSPORT_SECURED):
        (loop.handshaking?CC_SPDM_TRANSPORT_SECURED:CC_SPDM_TRANSPORT_NORMAL);
    assert(kind==expected);
    if(kind==CC_SPDM_TRANSPORT_NORMAL)++normal;
    if(kind==CC_SPDM_TRANSPORT_SECURED)++secured;
    if(kind==CC_SPDM_TRANSPORT_APPLICATION)++application;
    uint8_t frame[CC_NV_SPDM_MAX_FRAME];
    assert(cc_nv_spdm_header(kind,n,frame)==CC_OK);memcpy(frame+12,in,n);
    cc_nv_spdm_view_t view;
    assert(cc_nv_spdm_parse(frame,n+12,kind,&view)==CC_OK && view.length==n);
    size_t capacity=*m;
    cc_status_t s=raw_exchange(ctx,view.payload,view.length,out,m);
    if(!(calls==fault_call && fault==5))*response_kind=kind;
    if(calls==fault_call){
        if(fault==1)*response_kind=(cc_spdm_transport_type_t)((kind+1)%3);
        if(fault==2){memset(out,0x5a,capacity);return CC_ERR_INTERNAL;}
        if(fault==3)*m=capacity+1;
        if(fault==4)*m=0;
    }
    return s;
}
static void reset(cc_session_t *s)
{
    memset(&loop,0,sizeof loop);memset(&platform,0,sizeof platform);
    lb_init(&loop,&platform,chain,sizeof chain,measurement,sizeof measurement);
    loop.hash=CC_HASH_SHA384;loop.hash_len=48;
    raw_exchange=platform.send_recv;platform.send_recv=forbidden;
    calls=normal=secured=application=legacy_calls=fault_call=0;fault=expect_application=0;
    assert(cc_session_init_firmware(s,&platform)==CC_OK);
    assert(cc_session_set_spdm_transport(s,typed,&loop)==CC_OK);
}
static void authenticated(cc_session_t *s)
{
    assert(cc_session_open(s,0x11,CC_SPDM_HASH_SHA_384,0)==CC_OK);
    assert(cc_session_authenticate_peer_p384(s,loop.identity_pub,loop.identity_pub_len)==CC_OK);
}
static int zero(const void *p,size_t n)
{ const uint8_t *b=p;uint8_t v=0;for(size_t i=0;i<n;++i)v|=b[i];return !v; }
static void failed(const cc_session_t *s)
{
    assert(s->state==CC_SESSION_FAILED && !s->peer_authenticated && !legacy_calls);
    assert(zero(&s->secrets,sizeof s->secrets) && zero(&s->records,sizeof s->records) && zero(&s->rm,sizeof s->rm));
}
int main(void)
{
    uint8_t frame[CC_NV_SPDM_MAX_FRAME],header[12];cc_nv_spdm_view_t view;
    const uint8_t expected[12]={1,0,0,0,0x40,0x10,0,0,0x10,0,0,0};
    assert(cc_nv_spdm_header(CC_SPDM_TRANSPORT_SECURED,4160,header)==CC_OK);
    assert(!memcmp(header,expected,12));
    for(unsigned kind=0;kind<3;++kind){
        memset(frame+12,0x5a,sizeof frame-12);
        assert(cc_nv_spdm_header((cc_spdm_transport_type_t)kind,sizeof frame-12,frame)==CC_OK);
        assert(cc_nv_spdm_parse(frame,sizeof frame,(cc_spdm_transport_type_t)kind,&view)==CC_OK);
        assert(view.payload==frame+12 && view.length==sizeof frame-12);
        for(size_t n=0;n<sizeof frame;++n){
            memset(&view,0x5a,sizeof view);
            assert(cc_nv_spdm_parse(frame,n,(cc_spdm_transport_type_t)kind,&view)!=CC_OK);
            assert(zero(&view,sizeof view));
        }
        assert(cc_nv_spdm_parse(frame,sizeof frame,(cc_spdm_transport_type_t)((kind+1)%3),&view)==CC_ERR_AUTH);
        assert(zero(&view,sizeof view));
    }
    memset(header,0x5a,12);
    assert(cc_nv_spdm_header(CC_SPDM_TRANSPORT_NORMAL,0,header)==CC_ERR_SIZE && zero(header,12));
    assert(cc_nv_spdm_header(CC_SPDM_TRANSPORT_NORMAL,CC_NV_SPDM_MAX_PAYLOAD+1,header)==CC_ERR_SIZE);
    assert(cc_nv_spdm_header((cc_spdm_transport_type_t)3,1,header)==CC_ERR_UNSUPPORTED);
    assert(cc_nv_spdm_parse(frame,sizeof frame,CC_SPDM_TRANSPORT_APPLICATION,(cc_nv_spdm_view_t *)(void *)frame)==CC_ERR_UNSUPPORTED);
    assert(cc_nv_spdm_parse(NULL,1,CC_SPDM_TRANSPORT_NORMAL,&view)==CC_ERR_NULL && zero(&view,sizeof view));

    cc_session_t s;reset(&s);authenticated(&s);
    unsigned handshake_calls=calls;
    assert(normal==handshake_calls-1 && secured==1 && !application && !legacy_calls);
    assert(cc_session_set_spdm_transport(&s,typed,&loop)==CC_ERR_STATE);
    uint8_t evidence[128],nonce[32];size_t n=sizeof evidence;
    assert(cc_session_attest(&s,0,nonce,evidence,&n)==CC_OK && secured==2 && !application);
    expect_application=1;n=sizeof evidence;
    const uint8_t app[4]={0x11,0xe0,0,0};
    assert(cc_session_exchange(&s,app,sizeof app,evidence,&n)==CC_OK && application==1);
    cc_session_close(&s);
    assert(s.spdm_transport==NULL && s.spdm_transport_ctx==NULL);
    assert(cc_session_set_spdm_transport(&s,NULL,NULL)==CC_ERR_NULL);
    for(unsigned at=1;at<=handshake_calls;++at){
        reset(&s);fault_call=at;fault=1;
        assert(cc_session_open(&s,0x11,CC_SPDM_HASH_SHA_384,0)==CC_ERR_AUTH);failed(&s);
    }
    for(int mode=1;mode<=5;++mode){
        reset(&s);authenticated(&s);fault=mode;fault_call=calls+1;expect_application=1;
        memset(evidence,0x5a,sizeof evidence);n=sizeof evidence;
        assert(cc_session_exchange(&s,app,sizeof app,evidence,&n)!=CC_OK);
        assert(!n && zero(evidence,sizeof evidence));failed(&s);
    }
    puts("Typed SPDM transport and NVIDIA descriptor: routing, bounds, no fallback and terminal failure PASS");
    return 0;
}
