/* Public synthetic TD K1 and modeled CSR; no FPGA or GPU access. */
#include "native_rm_reservation.h"
#include "producer_key.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

typedef struct {
    uint32_t words[128],status;
    uint64_t result_id;
    unsigned writes,reserves,acks;
} model_t;
static uint32_t rd(void *ctx,uintptr_t address)
{
    model_t *m=ctx;assert(address>=CXLTEE_NATIVE_BASE && address<CXLTEE_NATIVE_BASE+512);
    unsigned w=(unsigned)((address-CXLTEE_NATIVE_BASE)/4);
    if(w==1)return m->status;
    if(w==68)return (uint32_t)m->result_id;
    if(w==69)return (uint32_t)(m->result_id>>32);
    return m->words[w];
}
static void wr(void *ctx,uintptr_t address,uint32_t value)
{
    model_t *m=ctx;assert(address>=CXLTEE_NATIVE_BASE && address<CXLTEE_NATIVE_BASE+512);
    unsigned w=(unsigned)((address-CXLTEE_NATIVE_BASE)/4);
    m->words[w]=value;++m->writes;
    if(w==0 && value==1){++m->reserves;m->status=CXLTEE_NATIVE_INSTALLED|CXLTEE_NATIVE_BUSY_BIT;}
    if(w==0 && value==8){++m->acks;m->status=CXLTEE_NATIVE_INSTALLED;}
}
static void fence(void *ctx){(void)ctx;}
int main(void)
{
    cc_responder_t responder={0};
    responder.state=CC_RSP_ESTABLISHED;
    responder.hash=CC_HASH_SHA256;
    responder.session_id=UINT32_C(0x11223344);
    responder.secrets.hash=CC_HASH_SHA256;
    for(unsigned i=0;i<32;++i)responder.secrets.export_master_secret[i]=(uint8_t)i;
    model_t model={0};model.status=CXLTEE_NATIVE_INSTALLED;
    cxltee_native_io_t io={{rd,wr,fence,&model,4u},NULL};
    td_rm_native_reservation_t d={0};
    d.reservation=UINT64_C(0x100000001);d.input_address=0x10000;
    d.cipher_address=0x20000;d.tag_address=0x21000;d.length=4096;
    for(unsigned i=0;i<12;++i)d.nonce[i]=(uint8_t)(0xa0+i);
    for(unsigned i=0;i<128;++i)d.header[i]=(uint8_t)i;
    uint8_t expected[32];
    assert(cxltee_derive_producer_key(&responder,expected)==CC_OK);
    assert(cxltee_native_reserve_rm(&responder,&io,&d,3,9)==CC_OK);
    assert(model.reserves==1 && model.words[2]==3 && model.words[6]==9);
    assert(model.words[4]==1 && model.words[5]==1);
    for(unsigned i=0;i<8;++i){
        uint32_t w=((uint32_t)expected[4*i]<<24)|((uint32_t)expected[4*i+1]<<16)|
                   ((uint32_t)expected[4*i+2]<<8)|expected[4*i+3];
        assert(model.words[20+i]==w);
    }
    uint8_t ready=9,success=9,error=9;
    assert(cxltee_native_result_rm(&io,d.reservation,&ready,&success,&error)==CC_OK);
    assert(!ready && !success && !error);
    model.result_id=d.reservation;
    model.status=CXLTEE_NATIVE_INSTALLED|CXLTEE_NATIVE_RESULT_VALID|
                 CXLTEE_NATIVE_RESULT_SUCCESS;
    assert(cxltee_native_result_rm(&io,d.reservation,&ready,&success,&error)==CC_OK);
    assert(ready && success && !error);
    assert(cxltee_native_ack_rm(&io,d.reservation)==CC_OK && model.acks==1);
    model.status=CXLTEE_NATIVE_INSTALLED;
    unsigned writes=model.writes;
    d.input_address=UINT64_C(1)<<34;
    assert(cxltee_native_reserve_rm(&responder,&io,&d,3,9)!=CC_OK &&
           model.writes==writes);
    d.input_address=0x10000;responder.state=CC_RSP_NEGOTIATED;
    assert(cxltee_native_reserve_rm(&responder,&io,&d,3,9)!=CC_OK &&
           model.writes==writes);
    memset(expected,0,sizeof expected);
    puts("PASS native RM reservation C-derived K1, one CSR command, pending/result/ACK, range and session negatives");
    return 0;
}
