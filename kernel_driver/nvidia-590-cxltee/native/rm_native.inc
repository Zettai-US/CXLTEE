/* SPDX-License-Identifier: MIT */
#include "nv-cxltee-native.h"

NV_STATUS NV_API_CALL rm_gpu_ops_cxltee_native(
    nvidia_stack_t *sp, struct ccslContext_t *context,
    NV_CXLTEE_NATIVE_REQUEST *request, const NvU8 *page, NvU8 *record)
{
    NV_STATUS status;
    void *fp;
    NV_ENTER_RM_RUNTIME(sp, fp);
    status = nvGpuOpsCxlteeNative(context, request, page, record);
    NV_EXIT_RM_RUNTIME(sp, fp);
    return status;
}
