/* SPDX-License-Identifier: MIT */
#ifndef CXLTEE_RM_PROVIDER_H
#define CXLTEE_RM_PROVIDER_H
#include "nvtypes.h"
#include "nvstatus.h"

#ifndef NV_CXLTEE_FIRMWARE_KEYS
#define NV_CXLTEE_FIRMWARE_KEYS 0
#endif

enum { CXLTEE_KEY_GLOBAL_GET=1,CXLTEE_KEY_GLOBAL_UPDATE,CXLTEE_KEY_CHANNEL_ALLOC,
       CXLTEE_KEY_CHANNEL_GET,CXLTEE_KEY_CHANNEL_ROTATE,CXLTEE_KEY_CHANNEL_RETIRE,CXLTEE_KEY_INFO };
enum { CXLTEE_SPDM_HEARTBEAT=1,CXLTEE_SPDM_MEASUREMENT,CXLTEE_SPDM_APPLICATION,CXLTEE_SPDM_KEY_UPDATE,
       CXLTEE_SPDM_AUTHORIZE };
typedef struct {
    NvU32 op,id;
    NvU64 cookie,generation,next_generation;
} CXLTEE_KEY_REQUEST;
typedef struct {
    NvU32 id;
    NvU64 cookie,generation;
    NvU8 keys[64];
} CXLTEE_KEY_REPLY;
typedef NV_STATUS (*CXLTEE_GPU_EXCHANGE)(void *,const NvU8 *,NvU32,NvU8 *,NvU32 *);
typedef struct {
    NV_STATUS (*open)(void *,CXLTEE_GPU_EXCHANGE,void *,NvU32,NvU32 *);
    NV_STATUS (*command)(void *,const CXLTEE_KEY_REQUEST *,CXLTEE_KEY_REPLY *);
    NV_STATUS (*spdm)(void *,NvU32,const NvU8 *,NvU32,NvU8 *,NvU32 *);
    void (*close)(void *);
} CXLTEE_PROVIDER_OPS;
enum { CXLTEE_PROVIDER_NATIVE_BIND=8,CXLTEE_PROVIDER_NATIVE_RESERVE=9,
       CXLTEE_PROVIDER_NATIVE_RESULT=10,CXLTEE_PROVIDER_NATIVE_ACK_RESULT=11 };
enum { CXLTEE_PROVIDER_NATIVE_QUEUED=1,CXLTEE_PROVIDER_NATIVE_PENDING=2,
       CXLTEE_PROVIDER_NATIVE_SUCCESS=3,CXLTEE_PROVIDER_NATIVE_ACKED=4 };
typedef struct {
    NvU64 reservation,input_address,cipher_address,tag_address;
    NvU32 length;
    NvU8 nonce[12],header[128];
} CXLTEE_NATIVE_DESCRIPTOR;
typedef struct {
    NvU64 reservation;
    NvU8 status,error,nonce[12];
} CXLTEE_NATIVE_REPLY;
/* Internal trusted-TD adapter. The caller's key is RM's live CE H2D copy;
 * the firmware independently compares it to its C-derived K2. RESERVE's IV
 * must come from RM's effective-IV allocator and uniqueness ledger, not from
 * this interface. Device-local addresses require separately verified mapping. */
typedef NV_STATUS (*CXLTEE_NATIVE_EXCHANGE)(void *,NvU32 op,NvU64 cookie,
    NvU64 generation,const CXLTEE_NATIVE_DESCRIPTOR *,const NvU8 key[32],
    CXLTEE_NATIVE_REPLY *);
/* TD-private producer callback. Only ciphertext leaves this interface; no K1
 * key/exporter is returned. Once sealing starts, the reservation is burned
 * even if cryptography fails; malformed/aliased arguments do not start it.
 * The caller separately reserves hardware, publishes the sealed record and
 * observes authenticated GPU completion before recycling any output slot. */
typedef NV_STATUS (*CXLTEE_INGRESS_SEAL)(void *,NvU64 reservation,
    const NvU8 header[128],const NvU8 plaintext[4096],NvU8 record[4352]);

/* INTERNAL trusted-TD interface, never a host ioctl or a verification verdict.
 * owner is the exact private OBJGPU identity. A measured TD adapter must own
 * authenticated FPGA SPDM, full TD enrollment and the typed GPU relay. command
 * maps to td_rm_client_call; only FPGA firmware derives final GPU keys. open
 * drives firmware bootstrap through the supplied real GPU transport, and may
 * succeed only when firmware admits this TD and authorizes that GPU session.
 * No exporter/keyseed is accepted by this interface. No default backend exists.
 *
 * RM API/GPU locks serialize the complete preflight -> GSP -> commit interval.
 * Callbacks are synchronous and bounded/cancelable. open receives a wrapped
 * GPU exchange and private token, borrowed only for open/spdm execution. During
 * that exchange inside spdm, the locked GSP RPC pump may synchronously request
 * GLOBAL_UPDATE for IDs 0 and 1, once each per exchange, one command deep. The
 * command adapter must service the encrypted firmware reply before returning
 * to the GPU exchange. All other reentry is refused; there is no concurrent
 * record use, GPU transport recursion or local KDF fallback. During open no
 * nested key command is admitted. Borrowed context
 * allocations stay private and outside registry/output spans for their entire
 * lifetime. No other caller may advance the firmware RM state. Register before
 * SPDM startup; close/unregister only after requests have stopped. Callback
 * failure is terminal, with no local KDF fallback or retry. Abort/Close may be
 * requested by RM transport error handling during a callback: liveness is lost
 * immediately, while adapter close and unregister wait for callback return.
 * Caller separately
 * tears down RM key copies, hardware slots and GPU work; remote erasure cannot
 * be guaranteed by a local close after transport loss. */
NV_STATUS cxlteeProviderRegister(void *,const CXLTEE_PROVIDER_OPS *,void *);
NV_STATUS cxlteeProviderAttachNative(void *,CXLTEE_NATIVE_EXCHANGE);
NV_STATUS cxlteeProviderAttachIngress(void *,CXLTEE_INGRESS_SEAL);
NV_STATUS cxlteeProviderSealIngress(void *,NvU64 reservation,const NvU8 header[128],
    const NvU8 plaintext[4096],NvU8 record[4352]);
NV_STATUS cxlteeProviderOpen(void *,CXLTEE_GPU_EXCHANGE,void *,NvU32,NvU32 *);
/* Selected while BOUND, before opening. Boot permits global GSP control keys
 * only. Authorize must run after GSP RPC is ready and before user channels. */
NV_STATUS cxlteeProviderRequireGpuAuthorization(void *);
NV_STATUS cxlteeProviderAuthorizeGpu(void *);
NV_STATUS cxlteeProviderCheck(void *);
NvBool cxlteeProviderIsLive(void *);
NvBool cxlteeProviderIsControlLive(void *);
NvU64 cxlteeProviderEpoch(void *);
NvU64 cxlteeProviderControlEpoch(void *);
NV_STATUS cxlteeProviderGlobal(void *,NvU32,NvBool,NvU8 *,NvU32);
NV_STATUS cxlteeProviderPrepareChannel(void *,void *);
NV_STATUS cxlteeProviderPrepareRotation(void *,void *);
/* Call only after the corresponding successful GSP operation. If GSP fails or
 * its outcome is uncertain, Abort instead; do not consume/retry a ratchet step. */
NV_STATUS cxlteeProviderCommitChannel(void *,void *,NvU8 h2d[32],NvU8 d2h[32]);
/* Only after successful GPU free/drain and hardware revoke/unpin. */
NV_STATUS cxlteeProviderRetireChannel(void *,void *);
NV_STATUS cxlteeProviderBindNative(void *,void *identity,const NvU8 rmKeyOut[32]);
NV_STATUS cxlteeProviderReserveNative(void *,void *identity,
    const CXLTEE_NATIVE_DESCRIPTOR *,CXLTEE_NATIVE_REPLY *);
NV_STATUS cxlteeProviderResultNative(void *,void *identity,NvU64 reservation,
    CXLTEE_NATIVE_REPLY *);
NV_STATUS cxlteeProviderAckNative(void *,void *identity,NvU64 reservation,
    CXLTEE_NATIVE_REPLY *);
NV_STATUS cxlteeProviderSpdm(void *,NvU32,const NvU8 *,NvU32,NvU8 *,NvU32 *);
void cxlteeProviderAbort(void *);
void cxlteeProviderClose(void *);
#endif
