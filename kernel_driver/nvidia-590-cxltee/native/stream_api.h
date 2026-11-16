/* SPDX-License-Identifier: MIT */
#ifndef CXLTEE_NATIVE_STREAM_API_H
#define CXLTEE_NATIVE_STREAM_API_H
#include "probe_api.h"

#define UVM_TEST_CXLTEE_NATIVE_STREAM 317
#define CXLTEE_STREAM_MAX_RECORDS 4096
/* Bounded synthetic records using the already qualified native channel.
 * No user keys, nonces, DMA addresses or GPU destination pointers.
 * input_page_ptr is a TD userspace pointer: copy exactly 4096 bytes into
 * private kernel memory once, then use this page for each record in the batch.
 * The driver assigns fresh increasing reservations; batch_id is output-only.
 * samples_ptr receives records of CXLTEE_NATIVE_PROBE_PARAMS, including the
 * failing record if any. A failed/unknown call must never be retried blindly.
 * Each record includes authenticated GPU readback; this is not KV inference.
 */
typedef struct {
    NvProcessorUuid gpu_uuid;
    NvU64 batch_id NV_ALIGN_BYTES(8);
    NvU32 records, observed_records, completed_records;
    NV_STATUS rmStatus;
    NvU64 samples_ptr NV_ALIGN_BYTES(8);
    NvU64 input_page_ptr NV_ALIGN_BYTES(8);
    NvU64 reserved NV_ALIGN_BYTES(8);
} CXLTEE_NATIVE_STREAM_PARAMS;
#ifdef __KERNEL__
struct file;
long uvm_cxltee_native_stream_ioctl(struct file *, unsigned long);
#endif
#endif
