/* Worker control-flow test, NOT crypto or native GPU interoperability proof. */
#include "uvm_cxlcc_p1_lease.h"
#define P1_SIZE 4096
#define GFP_KERNEL 0
#define CRYPTO_ALG_ASYNC 1
#define THIS_MODULE ((void *)1)
#define IS_ERR(x) (!(x))
#define UVM_ASSERT(x) assert(x)
#define UVM_CHANNEL_TYPE_CPU_TO_GPU 1
#define UVM_CHANNEL_TYPE_GPU_TO_CPU 2
enum { FAIL_NONE, FAIL_PUSH, FAIL_IV, FAIL_GENERATION, FAIL_KEY, FAIL_CRYPT,
       FAIL_TRACK_H2D, FAIL_ACQUIRE, FAIL_TRACK_D2H, FAIL_WAIT, FAIL_READBACK, FAIL_COMPARE };
static unsigned worker_fail, reservations, submissions, returns, ended, tracks, module_refs, fatals, generations;
static bool verified_readback;
typedef struct { int pool; } channel_t;
typedef struct { channel_t *channel; } uvm_push_t;
typedef struct { int token; } uvm_tracker_t;
typedef NvU8 UvmCslIv[12];
typedef struct {
    void (*decrypt)(uvm_push_t *, uvm_gpu_address_t, uvm_gpu_address_t, NvU64, uvm_gpu_address_t);
    void (*encrypt)(uvm_push_t *, uvm_gpu_address_t, uvm_gpu_address_t, NvU64, uvm_gpu_address_t);
} ce_t;
typedef struct { ce_t *ce_hal; } parent_t;
struct uvm_gpu_struct { parent_t *parent; void *channel_manager; };
static channel_t channel;
static void *kzalloc(size_t size, int flags) { (void)flags; return calloc(1, size); }
static void *kmalloc(size_t size, int flags) { (void)flags; return malloc(size); }
#define kfree free
#define kfree_sensitive free
static void memzero_explicit(void *p, size_t size) { memset(p, 0, size); }
static void get_random_bytes(void *p, size_t size) { memset(p, 0x39, size); }
static void __module_get(void *module) { assert(module == THIS_MODULE); module_refs++; }
static void uvm_global_set_fatal_error(NV_STATUS status) { assert(status != NV_OK); fatals++; }
static void uvm_tracker_init(uvm_tracker_t *tracker) { tracker->token = 1; }
static void uvm_tracker_deinit(uvm_tracker_t *tracker) { assert(tracker->token == 1); }
static NV_STATUS uvm_tracker_add_push(uvm_tracker_t *tracker, uvm_push_t *push)
{
    (void)tracker; (void)push; tracks++;
    return (tracks == 1 && worker_fail == FAIL_TRACK_H2D) ||
           (tracks == 2 && worker_fail == FAIL_TRACK_D2H) ? NV_ERR_GENERIC : NV_OK;
}
static NV_STATUS p1_wait(uvm_tracker_t *tracker)
{
    (void)tracker; return worker_fail == FAIL_WAIT ? NV_ERR_TIMEOUT : NV_OK;
}
static NV_STATUS uvm_mem_alloc_vidmem(NvU64 size, uvm_gpu_t *gpu, uvm_mem_t **out)
{
    NV_STATUS status = uvm_mem_alloc_sysmem_dma(size, gpu, NULL, out);
    if (status == NV_OK) (*out)->shared = false;
    return status;
}
static NV_STATUS uvm_push_begin(void *manager, int type, uvm_push_t *push, const char *label)
{
    (void)manager; (void)label; assert(type == UVM_CHANNEL_TYPE_CPU_TO_GPU);
    push->channel = &channel; return worker_fail == FAIL_PUSH ? NV_ERR_GENERIC : NV_OK;
}
static NV_STATUS uvm_push_begin_acquire(void *manager, int type, uvm_tracker_t *tracker,
                                       uvm_push_t *push, const char *label)
{
    (void)manager; (void)tracker; (void)label; assert(type == UVM_CHANNEL_TYPE_GPU_TO_CPU);
    push->channel = &channel; return worker_fail == FAIL_ACQUIRE ? NV_ERR_GENERIC : NV_OK;
}
static void uvm_push_end(uvm_push_t *push) { assert(push->channel); ended++; }
static NvU32 uvm_channel_pool_key_version(int pool)
{
    (void)pool; return worker_fail == FAIL_GENERATION ? ++generations : 5;
}
static NV_STATUS uvm_conf_computing_cxlcc_reserve(channel_t *ch, NvU8 *key, NvU8 *nonce, NvBool *reserved)
{
    (void)ch;
    assert(p1_source_scope.active && p1_source_scope.active->reserved);
    assert(p1_source_scope.active->state == CXLCC_BUFFER_MAPPED);
    if (worker_fail == FAIL_IV) return NV_ERR_GENERIC; /* zero IV consumption, still quarantine */
    reservations++; *reserved = NV_TRUE; memset(key, 0x5a, 32); memset(nonce, 0x73, 12); return NV_OK;
}
static void uvm_conf_computing_log_gpu_encryption(channel_t *ch, NvU64 size, UvmCslIv *iv)
{
    (void)ch; assert(size == 4096); memset(iv, 0, sizeof(*iv));
}
static NV_STATUS uvm_conf_computing_cpu_decrypt(channel_t *ch, void *out, void *cipher,
                                              UvmCslIv *iv, NvU32 generation, NvU64 size, void *tag)
{
    (void)ch; (void)cipher; (void)iv; (void)generation; (void)tag;
    assert(p1_source_scope.active->state == CXLCC_BUFFER_IN_FLIGHT);
    if (worker_fail == FAIL_READBACK) return NV_ERR_GENERIC;
    memset(out, worker_fail == FAIL_COMPARE ? 0x40 : 0x39, size);
    verified_readback = worker_fail != FAIL_COMPARE; return NV_OK;
}
struct crypto_aead { int token; };
struct scatterlist { void *data; size_t size; };
struct aead_request { struct scatterlist *src, *dst; };
static struct crypto_aead *crypto_alloc_aead(const char *name, int flags, int mask)
{
    (void)name; (void)flags; (void)mask; return calloc(1, sizeof(struct crypto_aead));
}
static int crypto_aead_ivsize(struct crypto_aead *tfm) { (void)tfm; return 12; }
static int crypto_aead_setauthsize(struct crypto_aead *tfm, int size) { (void)tfm; assert(size == 16); return 0; }
static int crypto_aead_setkey(struct crypto_aead *tfm, NvU8 *key, size_t size)
{
    (void)tfm; (void)key; assert(size == 32); return worker_fail == FAIL_KEY;
}
#define crypto_free_aead free
static struct aead_request *aead_request_alloc(struct crypto_aead *tfm, int flags)
{
    (void)tfm; (void)flags; return calloc(1, sizeof(struct aead_request));
}
#define aead_request_free free
static void sg_init_one(struct scatterlist *sg, void *data, size_t size) { sg->data = data; sg->size = size; }
static void aead_request_set_callback(struct aead_request *req, int flags, void *cb, void *arg)
{
    (void)req; assert(!flags && !cb && !arg);
}
static void aead_request_set_ad(struct aead_request *req, int size) { (void)req; assert(!size); }
static void aead_request_set_crypt(struct aead_request *req, struct scatterlist *src,
                                   struct scatterlist *dst, int size, NvU8 *nonce)
{
    assert(size == 4096 && nonce); req->src = src; req->dst = dst;
}
static int crypto_aead_encrypt(struct aead_request *req)
{
    if (worker_fail == FAIL_CRYPT) return 1;
    memset(req->dst->data, 0x95, 4096); memset((NvU8 *)req->dst->data + 4096, 0xe3, 16); return 0;
}
static void ce_decrypt(uvm_push_t *push, uvm_gpu_address_t dst, uvm_gpu_address_t src,
                       NvU64 length, uvm_gpu_address_t tag)
{
    cxlcc_buffer_provider_t *p = p1_source_scope.active;
    (void)push;
    assert(p && p->state == CXLCC_BUFFER_IN_FLIGHT && p->reserved && barriers == 2);
    assert(length == 4096 && dst.is_virtual && !dst.is_unprotected);
    assert(src.is_virtual && src.is_unprotected && src.address == 0x10000);
    assert(tag.is_virtual && tag.is_unprotected && tag.address == 0x20000);
    assert(allocations[0]->gpu && allocations[1]->gpu && !frees);
    submissions++;
}
static void ce_encrypt(uvm_push_t *push, uvm_gpu_address_t dst, uvm_gpu_address_t src,
                       NvU64 length, uvm_gpu_address_t tag)
{
    (void)push; (void)dst; (void)src; (void)tag; assert(length == 4096); returns++;
}
