#include "native_rm_reservation.h"
#include "cc_ingress.h"
#include <string.h>

static void wipe(void *memory,size_t length)
{
    volatile uint8_t *p=memory;
    while(length--)*p++=0;
}

cc_status_t cxltee_native_reserve_rm(const cc_responder_t *responder,
    const cxltee_native_io_t *io,const td_rm_native_reservation_t *d,
    uint64_t generation,uint64_t session)
{
    const uint64_t hdm_limit=UINT64_C(1)<<34;
    if(!responder || !io || !d)return CC_ERR_NULL;
    if(!generation || !session || !d->reservation || d->length!=4096u ||
       !d->input_address || d->input_address>hdm_limit-4352u ||
       !d->cipher_address || d->cipher_address>hdm_limit-4096u ||
       !d->tag_address || d->tag_address>hdm_limit-4096u)
        return CC_ERR_STATE;

    cxltee_native_reservation_t r={0};
    r.generation=generation;r.session=session;r.reservation=d->reservation;
    r.input_address=d->input_address;r.cipher_address=d->cipher_address;
    r.tag_address=d->tag_address;r.length=d->length;
    memcpy(r.nonce,d->nonce,sizeof r.nonce);
    memcpy(r.header,d->header,sizeof r.header);
    cc_status_t status=cc_responder_ingress_key(responder,d->reservation,d->header,r.k1);
    if(status==CC_OK){
        cxltee_native_status_t submitted=cxltee_native_reserve(io,&r);
        status=submitted==CXLTEE_NATIVE_QUEUED?CC_OK:CC_ERR_INTERNAL;
    }
    wipe(&r,sizeof r);
    return status;
}

cc_status_t cxltee_native_result_rm(const cxltee_native_io_t *io,
    uint64_t reservation,uint8_t *ready,uint8_t *success,uint8_t *error)
{
    if(!io || !ready || !success || !error)return CC_ERR_NULL;
    *ready=0;*success=0;*error=0;
    if(!io->mmio.max_polls)return CC_ERR_STATE;
    /* RESULT is a nonblocking service query. A long MMIO wait would keep the
     * single runtime owner away from TD expiry checks and the one-second
     * hardware lease refresh. Return PENDING after one status observation;
     * the outer authenticated service loop owns deadlines and renewals. */
    cxltee_native_io_t query=*io;
    query.mmio.max_polls=1;
    cxltee_native_result_t result={0};
    cxltee_native_status_t status=cxltee_native_wait_result(&query,reservation,&result);
    if(status==CXLTEE_NATIVE_TIMEOUT)return CC_OK;
    if(status!=CXLTEE_NATIVE_OK)return CC_ERR_INTERNAL;
    *ready=1;*success=result.success;*error=result.error;
    return CC_OK;
}

cc_status_t cxltee_native_ack_rm(const cxltee_native_io_t *io,
    uint64_t reservation)
{
    if(!io)return CC_ERR_NULL;
    return cxltee_native_ack_result(io,reservation)==CXLTEE_NATIVE_OK?
        CC_OK:CC_ERR_INTERNAL;
}
