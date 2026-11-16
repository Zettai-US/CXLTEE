// SPDX-License-Identifier: MIT
/* Native qualification and bounded follow-on records, disabled by default,
 * TDX + CC-on only. Uses FPGA-produced
 * ciphertext/tag directly from the approved CXL view. Success requires native
 * GPU authenticated readback of a fresh TD-private random expected page.
 * This is a qualification probe, not a Qwen/ANN benchmark or KV cache. */
#include "uvm_channel.h"
#include "uvm_conf_computing.h"
#include "uvm_global.h"
#include "uvm_gpu.h"
#include "uvm_hal.h"
#include "uvm_mem.h"
#include "uvm_push.h"
#include "uvm_tracker.h"
#include "uvm_va_space.h"
#include "probe_api.h"
#include "stream_api.h"
#include "ingress_api.h"
#include "source_api.h"
#include <linux/capability.h>
#include <linux/delay.h>
#include <linux/jiffies.h>
#include <linux/random.h>
#include <linux/slab.h>
#ifdef CONFIG_X86_64
#include <asm/cpufeature.h>
#endif

#define RECORD_BYTES 4352
#define PAYLOAD_BYTES 4096
#define INPUT_DPA 2097152ULL
#define CIPHER_DPA 8388608ULL
#define TAG_DPA (CIPHER_DPA + PAYLOAD_BYTES)
static bool uvm_cxltee_native_probe;
module_param(uvm_cxltee_native_probe, bool, 0444);
MODULE_PARM_DESC(uvm_cxltee_native_probe,
                 "Enable one physical FPGA-to-GPU record qualification (default false)");
static bool uvm_cxltee_native_stream;
module_param(uvm_cxltee_native_stream, bool, 0444);
MODULE_PARM_DESC(uvm_cxltee_native_stream,
                 "Enable bounded records after successful native qualification (default false)");
static DEFINE_MUTEX(probe_mutex);
static bool probe_used;
static CXLTEE_NATIVE_PROBE_PARAMS saved_result;

typedef struct {
    uvm_gpu_t *gpu;
    uvm_mem_t *destination, *return_cipher, *return_tag;
    uvm_tracker_t tracker;
    struct cxltee_source_mapping source;
    bool ingress_acquired, source_acquired;
    uvm_channel_t *native_channel;
    NvU32 key_version;
    NvU64 last_reservation;
    bool reusable;
} probe_buffers_t;
/* A successful BIND pins a native key/channel for this firmware session.
 * Retain the GPU/module through VM teardown even after a successful probe.
 * On any post-bind failure also retain DMA mappings; an error is not drain. */
static probe_buffers_t *retained;

static NV_STATUS shared_alloc(uvm_gpu_t *gpu, uvm_mem_t **memory)
{
    NV_STATUS status = uvm_mem_alloc_sysmem_dma(PAYLOAD_BYTES, gpu, NULL, memory);
    if (status == NV_OK)
        status = uvm_mem_map_cpu_kernel(*memory);
    if (status == NV_OK)
        status = uvm_mem_map_gpu_kernel(*memory, gpu);
    return status;
}

static void buffers_free(probe_buffers_t *b)
{
    /* Only called before any native command can start DMA. */
    if (b->source_acquired)
        cxltee_source_release_drained(b);
    if (b->ingress_acquired)
        cxltee_ingress_release(b);
    uvm_tracker_deinit(&b->tracker);
    uvm_mem_free(b->return_tag);
    uvm_mem_free(b->return_cipher);
    uvm_mem_free(b->destination);
    kfree(b);
}

static NV_STATUS native_call(uvm_channel_t *channel, NV_CXLTEE_NATIVE_REQUEST *request,
                             const NvU8 *page, NvU8 *record)
{
    unsigned long deadline = jiffies + msecs_to_jiffies(1000);
    NV_STATUS status;
    do {
        request->lock_busy = 0;
        status = uvm_conf_computing_cxltee_native(channel, request, page, record);
        if (status == NV_OK || !request->lock_busy || request->iv_reserved)
            return status;
        if (time_after_eq(jiffies, deadline))
            return NV_ERR_TIMEOUT;
        msleep(1);
    } while (1);
}

static NV_STATUS wait_gpu(uvm_tracker_t *tracker)
{
    unsigned long deadline = jiffies + msecs_to_jiffies(10000);
    while (!uvm_tracker_is_completed(tracker)) {
        NV_STATUS status = uvm_tracker_check_errors(tracker);
        if (status != NV_OK)
            return status;
        if (time_after_eq(jiffies, deadline))
            return NV_ERR_TIMEOUT;
        msleep(1);
    }
    return uvm_tracker_check_errors(tracker);
}

static uvm_gpu_address_t source_address(dma_addr_t dma)
{
    uvm_gpu_address_t address = uvm_gpu_address_physical(UVM_APERTURE_SYS, dma);
    address.is_unprotected = true;
    return address;
}

static NV_STATUS transfer_record(uvm_gpu_t *gpu, CXLTEE_NATIVE_PROBE_PARAMS *result,
                                 bool reuse, const NvU8 *expected_page)
{
    probe_buffers_t *b = reuse ? retained : kzalloc(sizeof(*b), GFP_KERNEL);
    NV_CXLTEE_NATIVE_REQUEST request = {0};
    UvmCslIv return_iv = {0};
    uvm_push_t push = {0};
    uvm_channel_t *native_channel = NULL;
    NvU8 *plain = NULL, *record = NULL, *returned = NULL;
    NvU32 key_version, return_version;
    unsigned long deadline;
    bool channel_reserved = false, bound_attempted = reuse;
    NV_STATUS status = NV_ERR_NO_MEMORY;
    if (!b)
        return status;
    if (reuse && (!b->reusable || b->gpu != gpu || !b->native_channel ||
                  !result->request_id || result->request_id <= b->last_reservation))
        return NV_ERR_INVALID_STATE;
    b->reusable = false;
    b->last_reservation = result->request_id;
    if (!reuse) {
        b->gpu = gpu;
        uvm_tracker_init(&b->tracker);
    }
    plain = kmalloc(PAYLOAD_BYTES, GFP_KERNEL);
    record = kmalloc(RECORD_BYTES, GFP_KERNEL);
    returned = kmalloc(PAYLOAD_BYTES, GFP_KERNEL);
    if (!plain || !record || !returned)
        goto out;
    if (expected_page)
        memcpy(plain, expected_page, PAYLOAD_BYTES);
    else
        get_random_bytes(plain, PAYLOAD_BYTES);
    if (!reuse) {
        status = shared_alloc(gpu, &b->return_cipher);
        if (status != NV_OK)
            goto out;
        status = shared_alloc(gpu, &b->return_tag);
        if (status != NV_OK)
            goto out;
        status = uvm_mem_alloc_vidmem(PAYLOAD_BYTES, gpu, &b->destination);
        if (status != NV_OK)
            goto out;
        status = uvm_mem_map_gpu_kernel(b->destination, gpu);
        if (status != NV_OK)
            goto out;
    }
    if (cxltee_ingress_acquire(b)) {
        status = NV_ERR_INVALID_STATE;
        goto out;
    }
    b->ingress_acquired = true;
    if (cxltee_source_acquire(b, gpu->parent->pci_dev, CIPHER_DPA, TAG_DPA, &b->source)) {
        status = NV_ERR_INVALID_STATE;
        goto out;
    }
    b->source_acquired = true;
    result->stage = CXLTEE_PROBE_ALLOCATED;

    /* Reserve channel ownership without starting a GPU command. Firmware
     * failures can close the provider; ending even an empty push afterwards
     * would still encrypt and launch work through that closed provider. */
    if (reuse) {
        native_channel = b->native_channel;
        status = uvm_channel_reserve(native_channel, 1);
    } else
        status = uvm_channel_reserve_type(gpu->channel_manager, UVM_CHANNEL_TYPE_CPU_TO_GPU,
                                          &native_channel);
    if (status != NV_OK)
        goto out;
    channel_reserved = true;
    status = uvm_conf_computing_maybe_rotate_channel_ivs(native_channel);
    if (status != NV_OK)
        goto out;
    key_version = uvm_channel_pool_key_version(native_channel->pool);
    if (reuse) {
        if (key_version != b->key_version) {
            status = NV_ERR_INVALID_STATE;
            goto out;
        }
    } else {
        request.op = NV_CXLTEE_BIND;
        bound_attempted = true; /* Ambiguous BIND must not lose channel ownership. */
        status = native_call(native_channel, &request, NULL, NULL);
        if (status != NV_OK)
            goto out;
        b->native_channel = native_channel;
        b->key_version = key_version;
    }
    result->stage = CXLTEE_PROBE_BOUND;
    request.op = NV_CXLTEE_PREPARE;
    request.reservation = result->request_id;
    request.input_dpa = INPUT_DPA;
    request.cipher_dpa = CIPHER_DPA;
    request.tag_dpa = TAG_DPA;
    memcpy(request.header, "CXLTC001", 8);
    get_random_bytes(request.header + 8, 32); /* Private object catalog digest. */
    for (unsigned i = 0; i < 8; ++i)
        request.header[47 - i] = (NvU8)(request.reservation >> (8 * i));
    request.header[58] = 0x10;
    memcpy(request.header + 60, "CXLS", 4);
    result->observed_ns[0] = ktime_get_ns();
    status = native_call(native_channel, &request, plain, record);
    result->iv_reserved = request.iv_reserved;
    if (status != NV_OK)
        goto out;
    result->observed_ns[1] = ktime_get_ns();
    result->stage = CXLTEE_PROBE_RESERVED;
    if (request.fpga_status != 1 ||
        key_version != uvm_channel_pool_key_version(native_channel->pool)) {
        status = NV_ERR_INVALID_STATE;
        goto out;
    }
    /* RTL collects writes only while an authenticated reservation is active. */
    if (cxltee_ingress_publish(b, request.reservation, INPUT_DPA, record)) {
        status = NV_ERR_INVALID_STATE;
        goto out;
    }
    memzero_explicit(record, RECORD_BYTES);
    result->stage = CXLTEE_PROBE_PUBLISHED;
    result->observed_ns[2] = ktime_get_ns();
    request.op = NV_CXLTEE_RESULT;
    deadline = jiffies + msecs_to_jiffies(10000);
    do {
        status = native_call(native_channel, &request, NULL, NULL);
        if (status != NV_OK)
            goto out;
        if (request.fpga_status == 3)
            break;
        if (request.fpga_status != 2) {
            status = NV_ERR_INVALID_STATE;
            goto out;
        }
        if (time_after_eq(jiffies, deadline)) {
            status = NV_ERR_TIMEOUT;
            goto out;
        }
        msleep(1);
    } while (1);
    result->stage = CXLTEE_PROBE_FPGA_READY;
    result->observed_ns[3] = ktime_get_ns();
    status = uvm_push_begin_on_reserved_channel(native_channel, &push, "CXLTEE FPGA record");
    if (status != NV_OK) {
        /* begin may reserve a launch channel before failing to allocate a
         * pushbuffer. Neither reservation is submitted on this error path. */
        if (push.launch_channel)
            uvm_channel_release(push.launch_channel, 1);
        goto out;
    }
    gpu->parent->ce_hal->decrypt(&push, uvm_mem_gpu_address_virtual_kernel(b->destination, gpu),
                                 source_address(b->source.cipher_dma), PAYLOAD_BYTES,
                                 source_address(b->source.tag_dma));
    uvm_push_end(&push);
    channel_reserved = false;
    result->gpu_submissions = 1;
    result->stage = CXLTEE_PROBE_GPU_SUBMITTED;
    result->observed_ns[4] = ktime_get_ns();
    status = uvm_tracker_add_push(&b->tracker, &push);
    if (status != NV_OK)
        goto out;

    /* Protected D2H output is produced by the GPU after its CE dependency.
     * A forged completion/host flag cannot supply the authenticated plaintext. */
    status = uvm_push_begin_acquire(gpu->channel_manager, UVM_CHANNEL_TYPE_GPU_TO_CPU, &b->tracker,
                                    &push, "CXLTEE authenticated readback");
    if (status != NV_OK)
        goto out;
    uvm_conf_computing_log_gpu_encryption(push.channel, PAYLOAD_BYTES, &return_iv);
    return_version = uvm_channel_pool_key_version(push.channel->pool);
    gpu->parent->ce_hal->encrypt(&push, uvm_mem_gpu_address_virtual_kernel(b->return_cipher, gpu),
                                 uvm_mem_gpu_address_virtual_kernel(b->destination, gpu),
                                 PAYLOAD_BYTES,
                                 uvm_mem_gpu_address_virtual_kernel(b->return_tag, gpu));
    uvm_push_end(&push);
    status = uvm_tracker_add_push(&b->tracker, &push);
    if (status != NV_OK)
        goto out;
    status = wait_gpu(&b->tracker);
    if (status != NV_OK)
        goto out;
    status = uvm_conf_computing_cpu_decrypt(
        push.channel, returned, uvm_mem_get_cpu_addr_kernel(b->return_cipher), &return_iv,
        return_version, PAYLOAD_BYTES, uvm_mem_get_cpu_addr_kernel(b->return_tag));
    if (status != NV_OK)
        goto out;
    if (memcmp(returned, plain, PAYLOAD_BYTES)) {
        status = NV_ERR_INVALID_STATE;
        goto out;
    }
    result->stage = CXLTEE_PROBE_GPU_VERIFIED;
    result->observed_ns[5] = ktime_get_ns();

    status = uvm_channel_reserve(native_channel, 1);
    if (status != NV_OK)
        goto out;
    channel_reserved = true;
    request.op = NV_CXLTEE_ACK;
    status = native_call(native_channel, &request, NULL, NULL);
    if (status != NV_OK)
        goto out;
    if (request.fpga_status != 4) {
        status = NV_ERR_INVALID_STATE;
        goto out;
    }
    /* Both DMA pushes already drained before authenticated readback and ACK.
     * Releasing this CPU reservation neither launches nor claims extra DMA. */
    uvm_channel_release(native_channel, 1);
    channel_reserved = false;
    result->observed_ns[6] = ktime_get_ns();
    result->stage = CXLTEE_PROBE_ACKED;
    result->verified = 1;
    cxltee_source_release_drained(b);
    b->source_acquired = false;
    cxltee_ingress_release(b);
    b->ingress_acquired = false;
    b->reusable = true; /* Only authenticated readback, drain and ACK reach here. */
out:
    if (status != NV_OK)
        pr_err("CXLTEE native probe: stage=%u op=%u status=0x%x fpga=%u iv_reserved=%u gpu_submissions=%u\n",
               result->stage, request.op, status, request.fpga_status,
               result->iv_reserved, result->gpu_submissions);
    if (channel_reserved)
        uvm_channel_release(native_channel, 1);
    memzero_explicit(&request, sizeof(request));
    memzero_explicit(&return_iv, sizeof(return_iv));
    kfree_sensitive(returned);
    kfree_sensitive(record);
    kfree_sensitive(plain);
    if (bound_attempted) {
        retained = b;
        if (!reuse)
            __module_get(THIS_MODULE);
        if (status != NV_OK) {
            result->stage = CXLTEE_PROBE_QUARANTINED;
            result->verified = 0;
            uvm_global_set_fatal_error(status);
        }
    } else
        buffers_free(b);
    return status;
}

static NV_STATUS transfer(uvm_gpu_t *gpu, CXLTEE_NATIVE_PROBE_PARAMS *result)
{
    return transfer_record(gpu, result, false, NULL);
}

long uvm_cxltee_native_probe_ioctl(struct file *filp, unsigned long argument)
{
    CXLTEE_NATIVE_PROBE_PARAMS params;
    uvm_gpu_t *gpu = NULL;
    if (!capable(CAP_SYS_ADMIN) || !uvm_cxltee_native_probe ||
        !g_uvm_global.conf_computing_enabled || !uvm_fd_va_space(filp))
        return -EPERM;
#if defined(CONFIG_X86_64) && defined(X86_FEATURE_TDX_GUEST)
    if (!boot_cpu_has(X86_FEATURE_TDX_GUEST))
        return -EPERM;
#else
    return -EPERM;
#endif
    BUILD_BUG_ON(sizeof(params) != 104);
    if (copy_from_user(&params, (void __user *)argument, sizeof(params)))
        return -EFAULT;
    if (!params.request_id || params.reserved)
        return -EINVAL;
    if (!mutex_trylock(&probe_mutex))
        return -EBUSY;
    if (probe_used) {
        if (params.request_id != saved_result.request_id ||
            memcmp(&params.gpu_uuid, &saved_result.gpu_uuid, sizeof(params.gpu_uuid))) {
            mutex_unlock(&probe_mutex);
            return -EALREADY;
        }
        params = saved_result; /* Read-only repeat, never repeat a submission. */
        goto copy_out;
    }
    probe_used = true;
    memset((NvU8 *)&params + offsetof(CXLTEE_NATIVE_PROBE_PARAMS, stage), 0,
           sizeof(params) - offsetof(CXLTEE_NATIVE_PROBE_PARAMS, stage));
    params.rmStatus = uvm_global_get_status();
    if (params.rmStatus != NV_OK)
        goto finish;
    uvm_mutex_lock(&g_uvm_global.global_lock);
    gpu = uvm_gpu_get_by_uuid(&params.gpu_uuid);
    if (gpu)
        uvm_gpu_retain(gpu);
    uvm_mutex_unlock(&g_uvm_global.global_lock);
    params.rmStatus = gpu ? transfer(gpu, &params) : NV_ERR_INVALID_DEVICE;
    if (gpu && !retained)
        uvm_gpu_release(gpu);
finish:
    saved_result = params;
copy_out:
    mutex_unlock(&probe_mutex);
    if (copy_to_user((void __user *)argument, &params, sizeof(params)))
        return -EFAULT;
    return 0;
}

long uvm_cxltee_native_stream_ioctl(struct file *filp, unsigned long argument)
{
    CXLTEE_NATIVE_STREAM_PARAMS params;
    CXLTEE_NATIVE_PROBE_PARAMS *samples;
    NvU8 *input_page;
    long error = 0;
    if (!capable(CAP_SYS_ADMIN) || !uvm_cxltee_native_stream ||
        !uvm_cxltee_native_probe || !g_uvm_global.conf_computing_enabled ||
        !uvm_fd_va_space(filp))
        return -EPERM;
#if defined(CONFIG_X86_64) && defined(X86_FEATURE_TDX_GUEST)
    if (!boot_cpu_has(X86_FEATURE_TDX_GUEST))
        return -EPERM;
#else
    return -EPERM;
#endif
    BUILD_BUG_ON(sizeof(params) != 64);
    if (copy_from_user(&params, (void __user *)argument, sizeof(params)))
        return -EFAULT;
    if (!params.records || params.records > CXLTEE_STREAM_MAX_RECORDS ||
        !params.samples_ptr || !params.input_page_ptr || (params.samples_ptr & 7) || params.batch_id ||
        params.observed_records || params.completed_records || params.rmStatus || params.reserved)
        return -EINVAL;
    if (!access_ok((void __user *)(unsigned long)params.samples_ptr,
                   params.records * sizeof(*samples)))
        return -EFAULT;
    samples = kvcalloc(params.records, sizeof(*samples), GFP_KERNEL);
    if (!samples)
        return -ENOMEM;
    input_page = kmalloc(PAYLOAD_BYTES, GFP_KERNEL);
    if (!input_page) {
        kvfree(samples);
        return -ENOMEM;
    }
    if (copy_from_user(input_page, (void __user *)(unsigned long)params.input_page_ptr,
                       PAYLOAD_BYTES)) {
        kfree_sensitive(input_page);
        kvfree(samples);
        return -EFAULT;
    }
    /* Concurrent callers queue at the interface. The physical backend has
     * one live slot. This does not assert multiple outstanding GPU commands. */
    if (mutex_lock_interruptible(&probe_mutex)) {
        kfree_sensitive(input_page);
        kvfree(samples);
        return -EINTR;
    }
    if (!probe_used || !saved_result.verified || !retained || !retained->reusable ||
        memcmp(&params.gpu_uuid, &saved_result.gpu_uuid, sizeof(params.gpu_uuid))) {
        error = -EACCES;
        goto out;
    }
    if (retained->last_reservation > ~(NvU64)0 - params.records) {
        error = -EOVERFLOW;
        goto out;
    }
    params.rmStatus = uvm_global_get_status();
    if (params.rmStatus != NV_OK)
        goto out;
    params.batch_id = retained->last_reservation + 1;
    for (NvU32 i = 0; i < params.records; ++i) {
        CXLTEE_NATIVE_PROBE_PARAMS *sample = samples + i;
        sample->gpu_uuid = params.gpu_uuid;
        sample->request_id = retained->last_reservation + 1;
        sample->rmStatus = transfer_record(retained->gpu, sample, true, input_page);
        params.observed_records++;
        params.rmStatus = sample->rmStatus;
        if (sample->rmStatus != NV_OK || !sample->verified)
            break; /* No retry and no slot reuse after ambiguous work. */
        params.completed_records++;
    }
out:
    mutex_unlock(&probe_mutex);
    if (copy_to_user((void __user *)(unsigned long)params.samples_ptr, samples,
                     params.observed_records * sizeof(*samples)) ||
        copy_to_user((void __user *)argument, &params, sizeof(params)))
        error = -EFAULT;
    kfree_sensitive(input_page);
    kvfree(samples);
    return error;
}
