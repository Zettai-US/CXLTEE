/* Modeled OS, RM and GPU boundaries. Tests control flow, not cryptography,
 * DMA coherence, hardware completion, clock calibration or physical faults. */
#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "probe_api.h"
#include "nv-cxltee-native.h"
#define RECORD_BYTES 4352
#define PAYLOAD_BYTES 4096
#define INPUT_DPA 2097152ULL
#define CIPHER_DPA 8388608ULL
#define TAG_DPA (CIPHER_DPA + 4096)
#define GFP_KERNEL 0
#define THIS_MODULE ((void *)1)
#define UVM_APERTURE_SYS 1
#define UVM_CHANNEL_TYPE_CPU_TO_GPU 1
#define UVM_CHANNEL_TYPE_GPU_TO_CPU 2
typedef NvU64 dma_addr_t;
typedef NvU8 UvmCslIv[13];
typedef struct { unsigned pool; } uvm_channel_t;
typedef struct { uvm_channel_t *channel, *launch_channel; } uvm_push_t;
typedef struct { unsigned pending; } uvm_tracker_t;
typedef struct { NvU64 address; bool is_virtual, is_unprotected; int aperture; } uvm_gpu_address_t;
typedef struct { NvU8 data[4096]; bool shared; } uvm_mem_t;
struct cxltee_source_mapping { dma_addr_t cipher_dma, tag_dma; };
typedef struct {
    void (*decrypt)(uvm_push_t *, uvm_gpu_address_t, uvm_gpu_address_t, NvU32, uvm_gpu_address_t);
    void (*encrypt)(uvm_push_t *, uvm_gpu_address_t, uvm_gpu_address_t, NvU32, uvm_gpu_address_t);
} ce_hal_t;
typedef struct { ce_hal_t *ce_hal; void *pci_dev; } parent_t;
typedef struct { parent_t *parent; void *channel_manager; } uvm_gpu_t;
enum { FAIL_NONE, FAIL_PUSH, FAIL_BIND, FAIL_PREPARE, FAIL_PUBLISH,
       FAIL_RESULT, FAIL_RESULT_TIMEOUT, FAIL_TRACK_H2D, FAIL_D2H_BEGIN,
       FAIL_TRACK_D2H, FAIL_GPU_WAIT, FAIL_GPU_AUTH, FAIL_COMPARE,
       FAIL_ACK_BEGIN, FAIL_ACK, FAIL_ROTATE, FAIL_SUBMIT_BEGIN, FAIL_KEY_VERSION };
static unsigned failure, alloc_failure, alloc_calls, allocations, frees;
static unsigned binds, reserves, publications, fpga_ready, gpu_decrypts, gpu_encrypts;
static unsigned tracks, completed, readbacks, acks, released, fatals, module_refs;
static unsigned held_push, held_reservation, submitted_pushes, locks_busy, bind_calls, reserve_calls;
static unsigned long jiffies;
static const void *ingress_owner, *source_owner;
static uvm_channel_t h2d, d2h;
static uvm_mem_t *memory[3];
static unsigned memories;
static NvU64 expected_id = 7;
static void *allocate(size_t size, bool zero) {
    if (++alloc_calls == alloc_failure) return NULL;
    void *p = zero ? calloc(1, size) : malloc(size);
    assert(p); ++allocations; return p;
}
static void *kzalloc(size_t size, int flags) { (void)flags; return allocate(size, true); }
static void *kmalloc(size_t size, int flags) { (void)flags; return allocate(size, false); }
static void kfree(void *p) { if (p) { ++frees; free(p); } }
#define kfree_sensitive kfree
static void memzero_explicit(void *p, size_t size) { memset(p, 0, size); }
static void get_random_bytes(void *p, size_t size) { memset(p, 0x63, size); }
static void __module_get(void *p) { assert(p == THIS_MODULE); ++module_refs; }
static void uvm_global_set_fatal_error(NV_STATUS status) { assert(status != NV_OK); ++fatals; }
#define pr_err(...) fprintf(stderr, __VA_ARGS__)
static NvU64 ktime_get_ns(void) { return ++jiffies * 1000; }
static unsigned long msecs_to_jiffies(unsigned ms) { return ms / 1000 + 1; }
static int time_after_eq(unsigned long now, unsigned long limit) { return now >= limit; }
static void msleep(unsigned ms) { (void)ms; ++jiffies; }
static void uvm_tracker_init(uvm_tracker_t *t) { t->pending = 0; }
static void uvm_tracker_deinit(uvm_tracker_t *t) { (void)t; }
static NV_STATUS uvm_tracker_add_push(uvm_tracker_t *t, uvm_push_t *p) {
    assert(!held_push && p->channel); ++tracks; t->pending = 1;
    if ((tracks == 1 && failure == FAIL_TRACK_H2D) ||
        (tracks == 2 && failure == FAIL_TRACK_D2H)) return NV_ERR_GENERIC;
    return NV_OK;
}
static bool uvm_tracker_is_completed(uvm_tracker_t *t) {
    if (failure == FAIL_GPU_WAIT) return false;
    t->pending = 0; ++completed; return true;
}
static NV_STATUS uvm_tracker_check_errors(uvm_tracker_t *t) { (void)t; return NV_OK; }
static NV_STATUS uvm_mem_alloc_sysmem_dma(NvU64 size, uvm_gpu_t *gpu, void *unused, uvm_mem_t **out) {
    assert(size == 4096 && gpu && !unused && memories < 3);
    *out = allocate(sizeof(**out), true);
    if (!*out) return NV_ERR_NO_MEMORY;
    (*out)->shared = true; memory[memories++] = *out; return NV_OK;
}
static NV_STATUS uvm_mem_alloc_vidmem(NvU64 size, uvm_gpu_t *gpu, uvm_mem_t **out) {
    NV_STATUS status = uvm_mem_alloc_sysmem_dma(size, gpu, NULL, out);
    if (status == NV_OK) (*out)->shared = false;
    return status;
}
static NV_STATUS uvm_mem_map_cpu_kernel(uvm_mem_t *m) { assert(m->shared); return NV_OK; }
static NV_STATUS uvm_mem_map_gpu_kernel(uvm_mem_t *m, uvm_gpu_t *gpu) { assert(m && gpu); return NV_OK; }
static void *uvm_mem_get_cpu_addr_kernel(uvm_mem_t *m) { assert(m->shared); return m->data; }
static void uvm_mem_free(uvm_mem_t *m) { kfree(m); }
static uvm_gpu_address_t uvm_mem_gpu_address_virtual_kernel(uvm_mem_t *m, uvm_gpu_t *gpu) {
    assert(m && gpu);
    return (uvm_gpu_address_t){.address=(NvU64)(size_t)m, .is_virtual=true, .is_unprotected=m->shared};
}
static uvm_gpu_address_t uvm_gpu_address_physical(int aperture, NvU64 pa) {
    return (uvm_gpu_address_t){.address=pa, .aperture=aperture};
}
static int cxltee_ingress_acquire(const void *owner) { assert(!ingress_owner); ingress_owner=owner; return 0; }
static int cxltee_source_acquire(const void *owner, void *gpu, NvU64 cipher, NvU64 tag,
                                struct cxltee_source_mapping *out) {
    assert(!source_owner && owner == ingress_owner && gpu && cipher == CIPHER_DPA && tag == TAG_DPA);
    source_owner=owner; *out=(struct cxltee_source_mapping){0x10000, 0x20000}; return 0;
}
static int cxltee_ingress_publish(const void *owner, NvU64 id, NvU64 dpa, const NvU8 *record) {
    assert(owner == ingress_owner && id == expected_id && dpa == INPUT_DPA && reserves == 1);
    assert(record[0] == 0xa5 && !gpu_decrypts); ++publications;
    return failure == FAIL_PUBLISH;
}
static void cxltee_source_release_drained(const void *owner) {
    assert(owner == source_owner);
    assert(!binds || (readbacks && acks && tracks == 2 && completed >= 1));
    source_owner=NULL; ++released;
}
static void cxltee_ingress_release(const void *owner) { assert(owner == ingress_owner); ingress_owner=NULL; }
static NV_STATUS uvm_channel_reserve_type(void *manager, int type, uvm_channel_t **channel) {
    (void)manager; assert(!held_push && !held_reservation && type == UVM_CHANNEL_TYPE_CPU_TO_GPU);
    if (failure == FAIL_PUSH) return NV_ERR_GENERIC;
    held_reservation=1; *channel=&h2d; return NV_OK;
}
static NV_STATUS uvm_conf_computing_maybe_rotate_channel_ivs(uvm_channel_t *channel) {
    assert(channel == &h2d && held_reservation && binds <= 1);
    return failure == FAIL_ROTATE ? NV_ERR_GENERIC : NV_OK;
}
static NV_STATUS uvm_push_begin_on_reserved_channel(uvm_channel_t *channel, uvm_push_t *push, const char *label) {
    (void)label; assert(channel == &h2d && held_reservation && !held_push && fpga_ready);
    if (failure == FAIL_SUBMIT_BEGIN) return NV_ERR_GENERIC;
    held_push=1; push->channel=channel; return NV_OK;
}
static NV_STATUS uvm_push_begin_acquire(void *manager, int type, uvm_tracker_t *tracker,
                                       uvm_push_t *push, const char *label) {
    (void)manager; (void)tracker; (void)label;
    assert(!held_push && !held_reservation && gpu_decrypts == 1 && tracks == 1 && type == UVM_CHANNEL_TYPE_GPU_TO_CPU);
    if (failure == FAIL_D2H_BEGIN) return NV_ERR_GENERIC;
    held_push=1; push->channel=&d2h; return NV_OK;
}
static NV_STATUS uvm_channel_reserve(uvm_channel_t *channel, unsigned count) {
    assert(count == 1 && !held_push && !held_reservation && channel == &h2d);
    assert((!reserves && binds == 1) || (readbacks && completed));
    if ((!reserves && failure == FAIL_PUSH) || (readbacks && failure == FAIL_ACK_BEGIN))
        return NV_ERR_GENERIC;
    held_reservation=1; return NV_OK;
}
static void uvm_channel_release(uvm_channel_t *channel, unsigned count) {
    assert(channel == &h2d && count == 1 && held_reservation && !held_push); held_reservation=0;
}
static void uvm_push_end(uvm_push_t *push) {
    assert(push->channel && held_push); held_push=0;
    if (push->channel == &h2d) { assert(held_reservation); held_reservation=0; }
    ++submitted_pushes;
}
static NvU32 uvm_channel_pool_key_version(unsigned pool) {
    (void)pool; return failure == FAIL_KEY_VERSION ? 2 : 1;
}
static NV_STATUS uvm_conf_computing_cxltee_native(uvm_channel_t *channel,
    NV_CXLTEE_NATIVE_REQUEST *q, const NvU8 *page, NvU8 *record) {
    assert(channel == &h2d && held_reservation && !held_push);
    q->iv_reserved=q->lock_busy=0;
    if (locks_busy) { --locks_busy; q->lock_busy=1; return NV_ERR_STATE_IN_USE; }
    if (q->op == NV_CXLTEE_BIND) {
        assert(!page && !record); ++bind_calls; ++binds;
        return failure == FAIL_BIND ? NV_ERR_GENERIC : NV_OK;
    }
    assert(q->reservation == expected_id);
    if (q->op == NV_CXLTEE_PREPARE) {
        assert(binds == 1 && !reserves && page && record && page[0] == 0x63);
        assert(q->input_dpa == INPUT_DPA && q->cipher_dpa == CIPHER_DPA && q->tag_dpa == TAG_DPA);
        assert(!memcmp(q->header,"CXLTC001",8) && q->header[47] == (NvU8)expected_id && q->header[58] == 0x10);
        ++reserve_calls; ++reserves; q->iv_reserved=1;
        memset(record,0xa5,4352); q->fpga_status=1;
        return failure == FAIL_PREPARE ? NV_ERR_GENERIC : NV_OK;
    }
    assert(!page && !record);
    if (q->op == NV_CXLTEE_RESULT) {
        assert(publications && !gpu_decrypts);
        if (failure == FAIL_RESULT) return NV_ERR_GENERIC;
        if (failure == FAIL_RESULT_TIMEOUT) { q->fpga_status=2; return NV_OK; }
        ++fpga_ready; q->fpga_status=3; return NV_OK;
    }
    assert(q->op == NV_CXLTEE_ACK && readbacks && completed && !released);
    ++acks; q->fpga_status=4; return failure == FAIL_ACK ? NV_ERR_GENERIC : NV_OK;
}
static void ce_decrypt(uvm_push_t *push, uvm_gpu_address_t dst, uvm_gpu_address_t src,
                        NvU32 size, uvm_gpu_address_t tag) {
    assert(push->channel == &h2d && held_push && fpga_ready && source_owner && ingress_owner);
    assert(size == 4096 && dst.is_virtual && !dst.is_unprotected);
    assert(!src.is_virtual && src.is_unprotected && src.address == 0x10000);
    assert(!tag.is_virtual && tag.is_unprotected && tag.address == 0x20000);
    ++gpu_decrypts;
}
static void ce_encrypt(uvm_push_t *push, uvm_gpu_address_t dst, uvm_gpu_address_t src,
                        NvU32 size, uvm_gpu_address_t tag) {
    assert(push->channel == &d2h && held_push && gpu_decrypts && size == 4096);
    assert(dst.is_unprotected && tag.is_unprotected && !src.is_unprotected); ++gpu_encrypts;
}
static void uvm_conf_computing_log_gpu_encryption(uvm_channel_t *channel, NvU32 size, UvmCslIv *iv) {
    assert(channel == &d2h && size == 4096); memset(iv,0,sizeof(*iv));
}
static NV_STATUS uvm_conf_computing_cpu_decrypt(uvm_channel_t *channel, void *out, void *cipher,
    UvmCslIv *iv, NvU32 version, NvU32 size, void *tag) {
    assert(channel == &d2h && completed && gpu_encrypts && version == 1 && size == 4096);
    assert(cipher && iv && tag);
    if (failure == FAIL_GPU_AUTH) return NV_ERR_GENERIC;
    memset(out, failure == FAIL_COMPARE ? 0x73 : 0x63, size);
    if (failure != FAIL_COMPARE) ++readbacks;
    return NV_OK;
}
