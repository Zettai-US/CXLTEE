/* SPDX-License-Identifier: MIT */
#include "nv-cxltee-native.h"
#ifdef CONFIG_X86_64
#include <asm/cpufeature.h>
#endif

/* Kernel-only entry point. The UVM owner retains the GPU and serializes this
 * context. No key, plaintext, or caller-supplied nonce crosses a host ABI. */
NV_STATUS nvUvmInterfaceCxlteeNative(
    UvmCslContext *context, NV_CXLTEE_NATIVE_REQUEST *request,
    const NvU8 *page, NvU8 *record)
{
#if defined(CONFIG_X86_64) && defined(X86_FEATURE_TDX_GUEST)
    if (!boot_cpu_has(X86_FEATURE_TDX_GUEST))
        return NV_ERR_NOT_SUPPORTED;
#else
    return NV_ERR_NOT_SUPPORTED;
#endif
    if (!context || !context->ctx || !request ||
        (rm_is_altstack_in_use() && !context->nvidia_stack))
        return NV_ERR_INVALID_ARGUMENT;

    return rm_gpu_ops_cxltee_native(context->nvidia_stack, context->ctx,
                                    request, page, record);
}
EXPORT_SYMBOL(nvUvmInterfaceCxlteeNative);
