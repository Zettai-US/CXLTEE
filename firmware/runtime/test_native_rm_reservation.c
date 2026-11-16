/* Public synthetic TD K1 and modeled CSR; no FPGA or GPU access. */
#include "native_rm_reservation.h"
#include "producer_key.h"
#include "cc_ingress.h"
#include "td_spdm_fixture.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

typedef struct {
    uint32_t words[128],status;
    uint64_t result_id;
    unsigned writes,reserves,acks,status_reads;
} model_t;
static uint32_t rd(void *ctx,uintptr_t address)
{
    model_t *m=ctx;assert(address>=CXLTEE_NATIVE_BASE && address<CXLTEE_NATIVE_BASE+512);
    unsigned w=(unsigned)((address-CXLTEE_NATIVE_BASE)/4);
    if(w==1){++m->status_reads;return m->status;}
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
    assert(td_test_open(1,0)==CC_OK);
    cc_responder_t responder=*td_test_responder(); /* TEST snapshot only. */
    model_t model={0};model.status=CXLTEE_NATIVE_INSTALLED;
    cxltee_native_io_t io={{rd,wr,fence,&model,4u},NULL};
    td_rm_native_reservation_t d={0};
    d.reservation=UINT64_C(0x100000001);d.input_address=0x10000;
    d.cipher_address=0x20000;d.tag_address=0x21000;d.length=4096;
    for(unsigned i=0;i<12;++i)d.nonce[i]=(uint8_t)(0xa0+i);
    memcpy(d.header,"CXLTC001",8);d.header[47]=1;d.header[58]=0x10;
    memcpy(d.header+60,"CXLS",4);
    uint8_t expected[32];
    assert(cc_responder_ingress_key(&responder,d.reservation,d.header,expected)==CC_OK);
    assert(cxltee_native_reserve_rm(&responder,&io,&d,3,9)==CC_OK);
    assert(model.reserves==1 && model.words[2]==3 && model.words[6]==9);
    assert(model.words[4]==1 && model.words[5]==1);
    for(unsigned i=0;i<8;++i){
        uint32_t w=((uint32_t)expected[4*i]<<24)|((uint32_t)expected[4*i+1]<<16)|
                   ((uint32_t)expected[4*i+2]<<8)|expected[4*i+3];
        assert(model.words[20+i]==w);
    }
    uint8_t ready=9,success=9,error=9;
    io.mmio.max_polls=1000000u;
    unsigned reads=model.status_reads;
    assert(cxltee_native_result_rm(&io,d.reservation,&ready,&success,&error)==CC_OK);
    assert(!ready && !success && !error && model.status_reads==reads+1);
    assert(io.mmio.max_polls==1000000u); /* Other commands retain their bound. */
    io.mmio.max_polls=0;
    assert(cxltee_native_result_rm(&io,d.reservation,&ready,&success,&error)==CC_ERR_STATE);
    assert(model.status_reads==reads+1);
    io.mmio.max_polls=4;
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
    td_test_close();
    puts("PASS native RM reservation per-record K1, bounded nonblocking RESULT, pending/result/ACK, range and session negatives");
    return 0;
}
