#ifndef CXLTEE_NATIVE_CONTROL_H
#define CXLTEE_NATIVE_CONTROL_H
#include "admission.h"
#include <stdint.h>
#define CXLTEE_NATIVE_BASE UINT64_C(0x47fff0800)
#define CXLTEE_NATIVE_INSTALLED UINT32_C(1)
#define CXLTEE_NATIVE_BUSY_BIT UINT32_C(2)
#define CXLTEE_NATIVE_RESULT_VALID UINT32_C(4)
#define CXLTEE_NATIVE_RESULT_SUCCESS UINT32_C(8)
#define CXLTEE_NATIVE_QUARANTINE_BIT UINT32_C(16)
#define CXLTEE_NATIVE_COMMAND_ERROR_BIT UINT32_C(32)
typedef enum {
    CXLTEE_NATIVE_OK=0, CXLTEE_NATIVE_QUEUED, CXLTEE_NATIVE_INVALID,
    CXLTEE_NATIVE_BUSY, CXLTEE_NATIVE_QUARANTINED,
    CXLTEE_NATIVE_NOT_INSTALLED, CXLTEE_NATIVE_COMMAND_ERROR,
    CXLTEE_NATIVE_RESULT_PENDING, CXLTEE_NATIVE_RESULT_MISMATCH,
    CXLTEE_NATIVE_TIMEOUT, CXLTEE_NATIVE_CANCELLED
} cxltee_native_status_t;
typedef struct {
    cxltee_runtime_admission_io_t mmio;
    int (*cancelled)(void *ctx);
} cxltee_native_io_t;
typedef struct {
    uint64_t generation, reservation, session;
    uint64_t input_address, cipher_address, tag_address;
    uint32_t length;
    uint8_t nonce[12], k1[32], header[128];
} cxltee_native_reservation_t;
typedef struct { uint64_t reservation; uint8_t error, success; } cxltee_native_result_t;
/* Caller owns native key/IV reservation and all mappings. QUEUED acknowledges
 * submission only; timeout/error never permits nonce reuse or slot retirement.
 * This API neither manufactures GPU IVs nor performs native GPU submission. */
/* INSTALL requires an observed uninstalled/idle slot. An installed slot returns
 * BUSY: explicit revoke/drain and reservation retirement precede any rekey. */
cxltee_native_status_t cxltee_native_install(const cxltee_native_io_t *,uint64_t,uint64_t,const uint8_t key[32]);
cxltee_native_status_t cxltee_native_reserve(const cxltee_native_io_t *,const cxltee_native_reservation_t *);
cxltee_native_status_t cxltee_native_wait_result(const cxltee_native_io_t *,uint64_t,cxltee_native_result_t *);
cxltee_native_status_t cxltee_native_ack_result(const cxltee_native_io_t *,uint64_t);
/* REVOKE issues cancellation; it does not assert DMA drain or cleanup. */
cxltee_native_status_t cxltee_native_revoke(const cxltee_native_io_t *);
cxltee_native_io_t cxltee_native_riscv_io(void *,uint32_t,int (*)(void *));
#endif
