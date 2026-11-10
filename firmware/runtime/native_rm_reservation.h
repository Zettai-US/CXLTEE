#ifndef CXLTEE_NATIVE_RM_RESERVATION_H
#define CXLTEE_NATIVE_RM_RESERVATION_H
#include "native_control.h"
#include "td_rm_service.h"

cc_status_t cxltee_native_reserve_rm(const cc_responder_t *,
    const cxltee_native_io_t *,const td_rm_native_reservation_t *,
    uint64_t generation,uint64_t session);
cc_status_t cxltee_native_result_rm(const cxltee_native_io_t *,
    uint64_t reservation,uint8_t *ready,uint8_t *success,uint8_t *error);
cc_status_t cxltee_native_ack_rm(const cxltee_native_io_t *,
    uint64_t reservation);
#endif
