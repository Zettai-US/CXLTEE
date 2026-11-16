/* SPDX-License-Identifier: MIT */
#ifndef CXLTEE_NATIVE_PROBE_API_H
#define CXLTEE_NATIVE_PROBE_API_H
#include "nvtypes.h"
#include "nvCpuUuid.h"
#include "nvstatus.h"

/* UVM test ioctl number, not a general-purpose DMA or plaintext interface. */
#define UVM_TEST_CXLTEE_NATIVE 316
enum {
    CXLTEE_PROBE_ALLOCATED = 1, CXLTEE_PROBE_BOUND, CXLTEE_PROBE_RESERVED,
    CXLTEE_PROBE_PUBLISHED, CXLTEE_PROBE_FPGA_READY, CXLTEE_PROBE_GPU_SUBMITTED,
    CXLTEE_PROBE_GPU_VERIFIED, CXLTEE_PROBE_ACKED, CXLTEE_PROBE_QUARANTINED
};
typedef struct {
    NvProcessorUuid gpu_uuid;
    NvU64 request_id NV_ALIGN_BYTES(8);
    NvU32 stage, verified, iv_reserved, gpu_submissions;
    NV_STATUS rmStatus;
    NvU32 reserved;
    /* TD CLOCK_MONOTONIC observations, not FPGA internal phase timestamps.
     * Entries: start, prepared, published, FPGA result, GPU submitted,
     * authenticated readback/drain, ACK. Overlapping work is not additive. */
    NvU64 observed_ns[7] NV_ALIGN_BYTES(8);
} CXLTEE_NATIVE_PROBE_PARAMS;
#ifdef __KERNEL__
struct file;
long uvm_cxltee_native_probe_ioctl(struct file *, unsigned long);
#endif
#endif
