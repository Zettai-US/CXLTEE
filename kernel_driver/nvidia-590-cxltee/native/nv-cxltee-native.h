/* SPDX-License-Identifier: MIT */
#ifndef NV_CXLTEE_NATIVE_API_H
#define NV_CXLTEE_NATIVE_API_H
#include "nvtypes.h"
#include "nvstatus.h"

enum { NV_CXLTEE_BIND = 1, NV_CXLTEE_PREPARE, NV_CXLTEE_RESULT, NV_CXLTEE_ACK };
/* Internal measured-TD driver API, not an ioctl ABI or host command.
 * UVM owns the channel push reservation, CSL context lock and GPU lifetime.
 * PREPARE allocates/consumes the actual native IV; the caller cannot supply it.
 * A pre-lock BUSY has no side effect. Once iv_reserved is set, any ambiguity
 * requires quarantine; never retry, reuse the IV, or free active mappings.
 * ACK is permitted only after real authenticated readback and GPU drain.
 */
typedef struct {
    NvU32 op, log_encryption;
    NvU64 reservation, input_dpa, cipher_dpa, tag_dpa;
    NvU8 header[128];
    NvU8 effective_iv[12];          /* Output only, not an input nonce. */
    NvU32 iv_reserved, fpga_status; /* Observations, not GPU completion. */
    NvU32 lock_busy;                /* Retryable only when an RM lock was not acquired. */
} NV_CXLTEE_NATIVE_REQUEST;
struct ccslContext_t;
NV_STATUS nvGpuOpsCxlteeNative(struct ccslContext_t *, NV_CXLTEE_NATIVE_REQUEST *,
                               const NvU8 *private_page, NvU8 *private_record);
#endif
