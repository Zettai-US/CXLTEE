/* SPDX-License-Identifier: MIT */
#include "td_adapter.h"
#include "cc_ingress.h"
#include <string.h>

typedef struct {
    const CXLTEE_TD_BINDING *binding;
    td_lab_bootstrap_t *state;
    CXLTEE_GPU_EXCHANGE gpu;
    void *gpu_context;
    NvBool acquired;
} adapter_t;

static void wipe(void *p, size_t n) {
    volatile uint8_t *b = p;
    while (n--) *b++ = 0;
}
static NV_STATUS status(cc_status_t result) {
    return result == CC_OK ? NV_OK : NV_ERR_INVALID_STATE;
}
static cc_status_t gpu_exchange(void *context, const uint8_t *in, size_t n,
                                uint8_t *out, size_t *length) {
    adapter_t *a = context;
    NvU32 received;
    if (!length || n > 4608 || *length > 8192 || !a->gpu) return CC_ERR_SIZE;
    received = (NvU32)*length;
    *length = 0;
    NV_STATUS result = a->gpu(a->gpu_context, in, (NvU32)n, out, &received);
    if (result != NV_OK) return CC_ERR_INTERNAL;
    *length = received;
    return CC_OK;
}
static NV_STATUS open_adapter(void *context, CXLTEE_GPU_EXCHANGE gpu, void *gpu_context,
                               NvU32 requester, NvU32 *session_id) {
    adapter_t *a = context;
    if (!session_id || requester != 2 || !gpu || !a->acquired || a->gpu)
        return NV_ERR_INVALID_ARGUMENT;
    a->gpu = gpu;
    a->gpu_context = gpu_context;
    cc_status_t result = td_lab_bootstrap_open_boot(a->state, a->binding->policy,
        a->binding->services, gpu_exchange, a, session_id);
    if (result != CC_OK && a->binding->failure)
        a->binding->failure(a->binding->context, a->state->step, result);
    return status(result);
}
static NV_STATUS command_adapter(void *context, const CXLTEE_KEY_REQUEST *request,
                                  CXLTEE_KEY_REPLY *reply) {
    adapter_t *a = context;
    if(a->state->phase!=TD_LAB_BOOTSTRAP_READY &&
       !(a->state->phase==TD_LAB_BOOTSTRAP_BOOT_KEYS &&
         (request->op==CXLTEE_KEY_GLOBAL_GET || request->op==CXLTEE_KEY_GLOBAL_UPDATE ||
          request->op==CXLTEE_KEY_INFO)))return NV_ERR_NOT_READY;
    td_rm_request_t q = {request->op, request->id, request->cookie,
                         request->generation, request->next_generation};
    td_rm_reply_t r = {0};
    cc_status_t result = td_rm_client_call(&a->state->rm, &q, &r);
    if (result == CC_OK) {
        reply->id = r.id;
        reply->cookie = r.cookie;
        reply->generation = r.generation;
        memcpy(reply->keys, r.keys, sizeof(reply->keys));
    }
    wipe(&r, sizeof(r));
    wipe(&q, sizeof(q));
    return status(result);
}
static NV_STATUS spdm_adapter(void *context, NvU32 operation, const NvU8 *input,
                               NvU32 input_length, NvU8 *output, NvU32 *output_length) {
    adapter_t *a = context;
    if (!output_length) return NV_ERR_INVALID_ARGUMENT;
    if(operation==CXLTEE_SPDM_AUTHORIZE){
        if(input_length || !output || *output_length<TD_GPU_AUTH_RECEIPT_BYTES)
            return NV_ERR_INVALID_ARGUMENT;
        *output_length=0;
        cc_status_t result=td_lab_bootstrap_authorize(a->state);
        if(result==CC_OK){memcpy(output,TD_GPU_AUTH_RECEIPT,TD_GPU_AUTH_RECEIPT_BYTES);
            *output_length=TD_GPU_AUTH_RECEIPT_BYTES;}
        return status(result);
    }
    if(a->state->phase!=TD_LAB_BOOTSTRAP_READY)return NV_ERR_NOT_READY;
    size_t n = *output_length;
    *output_length = 0;
    cc_status_t result = td_gpu_maintenance_call(&a->state->maintenance, operation,
                                                 input, input_length, output, &n);
    if (result == CC_OK) *output_length = (NvU32)n;
    return status(result);
}
static NV_STATUS native_adapter(void *context, NvU32 operation, NvU64 cookie,
                                 NvU64 generation, const CXLTEE_NATIVE_DESCRIPTOR *descriptor,
                                 const NvU8 key[32], CXLTEE_NATIVE_REPLY *reply) {
    adapter_t *a = context;
    if(a->state->phase!=TD_LAB_BOOTSTRAP_READY)return NV_ERR_NOT_READY;
    td_rm_native_reply_t r = {0};
    td_rm_native_reservation_t d = {0};
    cc_status_t result = CC_ERR_UNSUPPORTED;
    if (!reply) return NV_ERR_INVALID_ARGUMENT;
    switch (operation) {
    case CXLTEE_PROVIDER_NATIVE_BIND:
        result = td_rm_client_bind_native(&a->state->rm, cookie, generation, key);
        break;
    case CXLTEE_PROVIDER_NATIVE_RESERVE:
        if (!descriptor) break;
        d.reservation = descriptor->reservation;
        d.input_address = descriptor->input_address;
        d.cipher_address = descriptor->cipher_address;
        d.tag_address = descriptor->tag_address;
        d.length = descriptor->length;
        memcpy(d.nonce, descriptor->nonce, sizeof(d.nonce));
        memcpy(d.header, descriptor->header, sizeof(d.header));
        result = td_rm_client_reserve_native(&a->state->rm, cookie, generation, &d, &r);
        break;
    case CXLTEE_PROVIDER_NATIVE_RESULT:
        if (descriptor) result = td_rm_client_native_result(&a->state->rm, cookie, generation,
                                                             descriptor->reservation, &r);
        break;
    case CXLTEE_PROVIDER_NATIVE_ACK_RESULT:
        if (descriptor) result = td_rm_client_native_ack_result(&a->state->rm, cookie, generation,
                                                                 descriptor->reservation, &r);
        break;
    }
    if (result == CC_OK) {
        reply->reservation = r.reservation;
        reply->status = r.status;
        reply->error = r.error;
        memcpy(reply->nonce, r.nonce, sizeof(reply->nonce));
    }
    wipe(&d, sizeof(d));
    wipe(&r, sizeof(r));
    return status(result);
}
static void close_adapter(void *context) {
    adapter_t *a = context;
    const CXLTEE_TD_BINDING *binding = a->binding;
    td_lab_bootstrap_close(a->state);
    binding->free_private(a->state);
    if (a->acquired) binding->release(binding->context, a);
    wipe(a, sizeof(*a));
    binding->free_private(a);
}
static NV_STATUS seal_ingress(void *context, NvU64 reservation,
                               const NvU8 header[128], const NvU8 plaintext[4096],
                               NvU8 record[4352]) {
    adapter_t *a = context;
    if (a->state->phase != TD_LAB_BOOTSTRAP_READY)
        return NV_ERR_NOT_READY;
    return status(cc_session_seal_ingress(&a->state->session, reservation,
                                         header, plaintext, record));
}
static const CXLTEE_PROVIDER_OPS operations = {
    open_adapter, command_adapter, spdm_adapter, close_adapter,
};
static NV_STATUS register_adapter(void *owner, const CXLTEE_TD_BINDING *binding,
                                  NvBool prepare_identity) {
    adapter_t *a;
    NV_STATUS result;
    if (!owner || !binding || !binding->policy || !binding->services ||
        !binding->allocate_zero || !binding->free_private || !binding->acquire || !binding->release)
        return NV_ERR_INVALID_ARGUMENT;
    a = binding->allocate_zero(sizeof(*a));
    if (!a) return NV_ERR_NO_MEMORY;
    a->binding = binding;
    a->state = binding->allocate_zero(sizeof(*a->state));
    if (!a->state) { wipe(a, sizeof(*a)); binding->free_private(a); return NV_ERR_NO_MEMORY; }
    result = binding->acquire(binding->context, a);
    if (result != NV_OK) { close_adapter(a); return result; }
    a->acquired = NV_TRUE;
    if (prepare_identity) {
        cc_status_t prepared = td_lab_bootstrap_prepare(a->state, binding->policy,
                                                         binding->services);
        if (prepared != CC_OK) {
            if (binding->failure)
                binding->failure(binding->context, a->state->step, prepared);
            close_adapter(a);
            return status(prepared);
        }
    }
    result = cxlteeProviderRegister(owner, &operations, a);
    if (result != NV_OK) { close_adapter(a); return result; }
    result = cxlteeProviderRequireGpuAuthorization(owner);
    if(result==NV_OK)result = cxlteeProviderAttachNative(owner, native_adapter);
    if (result == NV_OK) result = cxlteeProviderAttachIngress(owner, seal_ingress);
    if (result != NV_OK) cxlteeProviderClose(owner);
    return result;
}
NV_STATUS cxlteeTdRegister(void *owner, const CXLTEE_TD_BINDING *binding) {
    return register_adapter(owner, binding, NV_FALSE);
}
NV_STATUS cxlteeTdRegisterPrepared(void *owner, const CXLTEE_TD_BINDING *binding) {
    return register_adapter(owner, binding, NV_TRUE);
}

/* Keep protocol mappings explicit at the vendor boundary. */
_Static_assert((unsigned)CXLTEE_KEY_GLOBAL_GET == (unsigned)TD_RM_GLOBAL_GET, "RM op");
_Static_assert((unsigned)CXLTEE_KEY_INFO == (unsigned)TD_RM_INFO, "RM op");
_Static_assert((unsigned)CXLTEE_SPDM_HEARTBEAT == (unsigned)TD_GPU_MAINT_HEARTBEAT, "SPDM op");
_Static_assert((unsigned)CXLTEE_SPDM_KEY_UPDATE == (unsigned)TD_GPU_MAINT_KEY_UPDATE, "SPDM op");
_Static_assert((unsigned)CXLTEE_PROVIDER_NATIVE_BIND == (unsigned)TD_RM_NATIVE_BIND, "native op");
_Static_assert((unsigned)CXLTEE_PROVIDER_NATIVE_ACK_RESULT == (unsigned)TD_RM_NATIVE_ACK_RESULT, "native op");
