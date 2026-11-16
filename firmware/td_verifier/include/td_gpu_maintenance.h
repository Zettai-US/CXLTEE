#ifndef CXLTEE_TD_GPU_MAINTENANCE_H
#define CXLTEE_TD_GPU_MAINTENANCE_H
#include "td_gpu_bootstrap.h"

/* Bounded authenticated control requests. Large reports are returned in relay-
 * sized fragments. Application input is explicitly bounded, not truncated. */
#define TD_GPU_MAINT_INPUT_MAX 176u
#define TD_GPU_MAINT_REQUEST_BYTES (32u+TD_GPU_MAINT_INPUT_MAX+24u)
#define TD_GPU_MAINT_RESULT_MAX 8192u
enum { TD_GPU_MAINT_HEARTBEAT=1, TD_GPU_MAINT_MEASUREMENT,
       TD_GPU_MAINT_APPLICATION, TD_GPU_MAINT_KEY_UPDATE, TD_GPU_MAINT_AUTHORIZE };
#define TD_GPU_AUTH_RECEIPT "CTGA0001"
#define TD_GPU_AUTH_RECEIPT_BYTES 8u
/* Private runtime callback: verify fresh evidence and nonce, then commit the
 * hardware policy and complete_boot. Not a host callback or supplied verdict. */
typedef cc_status_t (*td_gpu_authorize_fn)(const uint8_t *,size_t,const uint8_t[32]);

typedef struct {
    td_rm_server_t *rm;
    td_gpu_relay_t *relay;
    uint8_t *result;
    size_t capacity, result_length, next_offset;
    uint64_t transaction,nested_transaction;
    uint32_t magic,phase,kind;
    unsigned nested_mask;
    td_gpu_authorize_fn authorize;
} td_gpu_maintenance_server_t;

typedef struct {
    td_rm_client_t *rm;
    td_gpu_peer_t *peer;
    const td_gpu_bootstrap_io_t *io;
    cc_plat_send_recv_fn gpu_backend;
    void *gpu_context;
    uint8_t *tx,*rx,binding[48];
    uint64_t transaction;
    uint32_t magic,phase;
} td_gpu_maintenance_client_t;

/* All contexts start zeroed, storage is private and disjoint, callers serialize
 * maintenance with all RM/native traffic. The only exception is the actual GPU
 * transport callback's nested GLOBAL_UPDATE for IDs 0 and 1, once each per
 * actual GPU transport exchange. No host verdict, plaintext key or drain assertion enters
 * this interface. Ordinary maintenance success is not GPU authorization. The
 * boot-only AUTHORIZE operation additionally requires the private runtime's
 * fresh report verification and policy commit before returning its receipt.
 *
 * Server init follows bootstrap HANDOFF. Workspace is independent of session,
 * relay and wire buffers, at least CC_SESSION_BUF_LEN+CC_ATTEST_REQ_LEN bytes.
 * It can reuse the no-longer-needed initial GPU evidence buffer. The server
 * clears it on completion/failure. No heap or permanent additional report copy.
 * Client wire buffers each hold TD_GPU_RECORD_CAPACITY bytes. All callbacks
 * must be bounded/cancelable. Parameter/alias errors do not modify state;
 * operational errors close the acquired sessions and require hardware revoke,
 * mapping quarantine and verified drain by the caller. No automatic retries. */
cc_status_t td_gpu_maintenance_server_init(td_gpu_maintenance_server_t *,
    td_rm_server_t *,td_gpu_relay_t *,uint8_t *workspace,size_t capacity);
cc_status_t td_gpu_maintenance_server_init_boot(td_gpu_maintenance_server_t *,
    td_rm_server_t *,td_gpu_relay_t *,uint8_t *,size_t,td_gpu_authorize_fn);
cc_status_t td_gpu_maintenance_handle(td_gpu_maintenance_server_t *,
    const uint8_t *request,size_t,uint8_t *reply,size_t *);
void td_gpu_maintenance_server_close(td_gpu_maintenance_server_t *);
/* Ordinary RM/native requests may be dispatched only while idle. The nested
 * locked-RPC callback above is the sole exception during a maintenance call. */
int td_gpu_maintenance_idle(const td_gpu_maintenance_server_t *);

cc_status_t td_gpu_maintenance_client_init(td_gpu_maintenance_client_t *,
    td_rm_client_t *,td_gpu_peer_t *,const td_gpu_bootstrap_io_t *,
    cc_plat_send_recv_fn gpu_backend,void *gpu_context,uint8_t *tx,uint8_t *rx);
cc_status_t td_gpu_maintenance_call(td_gpu_maintenance_client_t *,uint32_t operation,
    const uint8_t *input,size_t input_length,uint8_t *output,size_t *output_length);
void td_gpu_maintenance_client_close(td_gpu_maintenance_client_t *);
#endif
