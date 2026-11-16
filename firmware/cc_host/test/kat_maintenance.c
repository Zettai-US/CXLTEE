/* Authenticated synthetic peer, not a physical GPU test. The independent
 * Python oracle checks every maintenance record and key transition afterward. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cc_session.h"
#include "plat_loopback.h"

static cc_session_t session;
static lb_ctx_t peer;
static cc_platform_t platform;
static unsigned failures, calls, fault_at, fault;
static int running, entropy_failure;
static FILE *trace;
static cc_plat_send_recv_fn handshake;
static cc_status_t (*random_bytes)(void *, uint8_t *, size_t);
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); ++failures; } } while (0)

enum { CORRUPT_TAG=1, WRONG_VERSION, WRONG_CODE, WRONG_OPERATION, WRONG_TAG,
       TOO_LONG, TOO_SHORT, OLD_RX, TIMEOUT, WRONG_TRANSPORT, REPLAY };
static uint8_t previous[128];
static size_t previous_len;
static cc_spdm_dir_t retired_tx;
static int zero(const void *data, size_t n)
{ const uint8_t *p=data; while(n--) if(*p++) return 0; return 1; }
static void hex(const uint8_t *p, size_t n)
{ while(n--) fprintf(trace,"%02x",*p++); }
static cc_status_t entropy(void *ctx, uint8_t *out, size_t n)
{ return entropy_failure ? CC_ERR_INTERNAL : random_bytes(ctx,out,n); }

static void rotate(uint8_t *secret, cc_spdm_dir_t *dir)
{
    uint8_t next[CC_HASH_MAX_SIZE];
    CHECK(cc_spdm_next_traffic_secret(&peer.secrets,secret,next)==CC_OK);
    memcpy(secret,next,sizeof next);
    CHECK(cc_spdm_derive_aead_key_iv(&peer.secrets,secret,dir->key,32,dir->salt,12)==CC_OK);
    dir->sequence_number=0;
}

static cc_status_t exchange(void *ctx, cc_spdm_transport_type_t type,
    const uint8_t *req,size_t n,uint8_t *out,size_t *m,cc_spdm_transport_type_t *returned)
{
    *returned=type;
    if(!running) {
        if(n>=12 && req[1]==CC_SPDM_GET_CAPABILITIES)
            CHECK((req[9]&0x60)==0x60); /* independent wire capability bits */
        return handshake(ctx,req,n,out,m);
    }
    ++calls; unsigned f=calls==fault_at ? fault : 0;
    CHECK(type==CC_SPDM_TRANSPORT_SECURED);
    uint8_t plain[16]; size_t count=sizeof plain;
    cc_status_t st=cc_spdm_record_decode(&peer.records,req,n,plain,&count);
    if(st!=CC_OK) return st;
    CHECK(count==4 && plain[0]==0x11);
    if(f==TIMEOUT) return CC_ERR_INTERNAL;
    uint8_t reply[5]={plain[0],(uint8_t)(plain[1]&0x7f),plain[2],plain[3],0};
    if(plain[1]==0xe9 && plain[2]!=3) retired_tx=peer.records.tx;
    if(plain[1]==0xe9 && plain[2]==2)
        rotate(peer.secrets.response_data_secret,&peer.records.tx);
    else CHECK(plain[1]==0xe8 || (plain[1]==0xe9 && (plain[2]==1 || plain[2]==3)));
    if(f==WRONG_VERSION) reply[0]^=1;
    if(f==WRONG_CODE) reply[1]^=1;
    if(f==WRONG_OPERATION) reply[2]^=1;
    if(f==WRONG_TAG) reply[3]^=1;
    size_t bytes=f==TOO_LONG ? 5 : f==TOO_SHORT ? 3 : 4;
    if(f==OLD_RX) peer.records.tx=retired_tx;
    st=cc_spdm_record_encode(&peer.records,reply,bytes,NULL,0,out,m);
    CHECK(st==CC_OK);
    if(f==CORRUPT_TAG) out[*m-1]^=1;
    if(f==WRONG_TRANSPORT) *returned=CC_SPDM_TRANSPORT_APPLICATION;
    if(f==REPLAY) { memcpy(out,previous,previous_len); *m=previous_len; }
    else { CHECK(*m<=sizeof previous); memcpy(previous,out,*m); previous_len=*m; }
    if(trace) {
        fprintf(trace,"{\"request\":\""); hex(req,n);
        fprintf(trace,"\",\"response\":\""); hex(out,*m); fprintf(trace,"\"}\n");
    }
    if(plain[1]==0xe9 && (plain[2]==1 || plain[2]==2))
        rotate(peer.secrets.request_data_secret,&peer.records.rx);
    return st;
}

static void setup(cc_hash_t hash)
{
    static const uint8_t chain[128]={1,2,3};
    running=0; calls=fault=fault_at=0; entropy_failure=0; previous_len=0;
    lb_init(&peer,&platform,chain,sizeof chain,NULL,0);
    peer.hash=hash; peer.hash_len=cc_hash_size(hash); peer.maintenance_period=2;
    handshake=platform.send_recv; random_bytes=platform.random; platform.random=entropy;
    CHECK(cc_session_init_firmware(&session,&platform)==CC_OK);
    CHECK(cc_session_set_spdm_transport(&session,exchange,&peer)==CC_OK);
    CHECK(cc_session_open(&session,0x11,hash==CC_HASH_SHA384 ? CC_SPDM_HASH_SHA_384 : CC_SPDM_HASH_SHA_256,0)==CC_OK);
    CHECK(cc_session_authenticate_peer_p384(&session,peer.identity_pub,peer.identity_pub_len)==CC_OK);
    CHECK(session.heartbeat_period==2);
    CHECK(cc_session_rm_start(&session)==CC_OK);
    running=1;
    if(trace) {
        fprintf(trace,"{\"init\":true,\"hash\":%zu,\"session\":%u,\"tx\":\"",peer.hash_len*8,session.session_id);
        hex(session.secrets.request_data_secret,peer.hash_len);
        fprintf(trace,"\",\"rx\":\""); hex(session.secrets.response_data_secret,peer.hash_len);
        fprintf(trace,"\"}\n");
    }
}

static void erased(void)
{
    CHECK(session.state==CC_SESSION_FAILED && !session.peer_authenticated);
    CHECK(zero(&session.secrets,sizeof session.secrets));
    CHECK(zero(&session.records,sizeof session.records));
    CHECK(zero(&session.rm,sizeof session.rm));
    unsigned before=calls;
    CHECK(cc_session_heartbeat(&session)==CC_ERR_STATE);
    CHECK(cc_session_key_update(&session,1)==CC_ERR_STATE);
    CHECK(calls==before); /* no retry under uncertain counter/key state */
}

int main(int argc,char **argv)
{
    if(argc!=2) return 2;
    trace=fopen(argv[1],"w"); if(!trace) return 2;
    for(unsigned h=0;h<2;++h) {
        setup(h ? CC_HASH_SHA384 : CC_HASH_SHA256);
        cc_rm_state_t rm=session.rm;
        uint8_t master[48]; memcpy(master,session.secrets.export_master_secret,48);
        for(unsigned i=0;i<6;++i) {
            CHECK(cc_session_heartbeat(&session)==CC_OK);
            CHECK(cc_session_key_update(&session,(i&1)==0)==CC_OK);
            CHECK(session.records.tx.sequence_number==1);
            CHECK(session.records.rx.sequence_number==peer.records.tx.sequence_number);
            CHECK(session.records.tx.sequence_number==peer.records.rx.sequence_number);
            CHECK(!memcmp(&rm,&session.rm,sizeof rm));
            CHECK(!memcmp(master,session.secrets.export_master_secret,48));
        }
        CHECK(cc_session_heartbeat(&session)==CC_OK);
    }
    fclose(trace); trace=NULL;
    for(unsigned f=CORRUPT_TAG;f<=REPLAY;++f) {
        for(unsigned step=1;step<=2;++step) {
            setup(CC_HASH_SHA384);
            CHECK(cc_session_heartbeat(&session)==CC_OK);
            calls=0; fault=f; fault_at=step;
            CHECK(cc_session_key_update(&session,1)!=CC_OK); erased();
            CHECK(calls==step);
        }
    }
    for(unsigned f=CORRUPT_TAG;f<=REPLAY;++f) {
        if(f==OLD_RX) continue;
        setup(CC_HASH_SHA384);
        CHECK(cc_session_heartbeat(&session)==CC_OK);
        calls=0; fault=f; fault_at=1;
        CHECK(cc_session_heartbeat(&session)!=CC_OK); erased();
    }
    setup(CC_HASH_SHA384); entropy_failure=1;
    CHECK(cc_session_key_update(&session,1)!=CC_OK && calls==0); erased();
    setup(CC_HASH_SHA384); session.records.tx.sequence_number=UINT64_MAX;
    CHECK(cc_session_key_update(&session,1)!=CC_OK && calls==0); erased();
    setup(CC_HASH_SHA384); session.records.rx.sequence_number=UINT64_MAX;
    CHECK(cc_session_key_update(&session,0)!=CC_OK); erased();
    setup(CC_HASH_SHA384); session.conn.responder_flags=0;
    CHECK(cc_session_key_update(&session,1)==CC_ERR_UNSUPPORTED);
    CHECK(cc_session_heartbeat(&session)==CC_ERR_UNSUPPORTED && calls==0);
    setup(CC_HASH_SHA384); session.heartbeat_period=0;
    CHECK(cc_session_heartbeat(&session)==CC_ERR_STATE && calls==0);
    setup(CC_HASH_SHA384); session.peer_authenticated=0;
    CHECK(cc_session_heartbeat(&session)==CC_ERR_STATE);
    CHECK(cc_session_key_update(&session,1)==CC_ERR_STATE && calls==0);
    setup(CC_HASH_SHA384);
    CHECK(cc_session_key_update(&session,2)==CC_ERR_UNSUPPORTED && calls==0);
    CHECK(cc_session_heartbeat(NULL)==CC_ERR_NULL);
    CHECK(cc_session_key_update(NULL,1)==CC_ERR_NULL);
    printf("SPDM maintenance: %u failures (synthetic authenticated peer; no physical GPU claim)\n",failures);
    return failures ? 1 : 0;
}
