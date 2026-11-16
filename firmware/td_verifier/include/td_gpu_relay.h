#ifndef CXLTEE_TD_GPU_RELAY_H
#define CXLTEE_TD_GPU_RELAY_H
#include "td_control.h"
#include "cc_session.h"
#include "cc_nv_spdm_transport.h"

#define TD_GPU_PAYLOAD_MAX CC_SESSION_BUF_LEN
#define TD_GPU_FRAGMENT_MAX 2048u
#define TD_GPU_RECORD_CAPACITY (32u+TD_GPU_FRAGMENT_MAX+24u)
enum { TD_GPU_READY=1,TD_GPU_BUSY,TD_GPU_UPLOADING,TD_GPU_RESPONDING,TD_GPU_FAILED,TD_GPU_HANDED_OFF };
/* Private maintenance-only hook. Input is already authenticated TD plaintext
 * in responder scratch; output is an encrypted reply. The hook must accept
 * only one rotation of each locked-RPC global (0 and 1), never channel/native
 * commands. It runs only while the actual GPU EXECUTE callback is pending. */
typedef cc_status_t (*td_gpu_nested_fn)(void *,uint8_t *,size_t,uint8_t *,size_t *);

/* PRIVATE, nonserialized state. API users must not mutate fields. No heap. */
typedef struct {
    td_admission_t *admission;
    cc_responder_t *responder;
    cc_plat_send_recv_fn courier;
    void *courier_ctx;
    uint8_t *tx,*rx,binding[48];
    uint64_t transaction;
    uint32_t magic,phase;
    td_gpu_nested_fn nested;
    void *nested_ctx;
    unsigned nested_calls;
} td_gpu_relay_t;
typedef struct {
    cc_session_t *session;
    cc_plat_send_recv_fn backend;
    void *backend_ctx;
    uint8_t binding[48],request[CC_NV_SPDM_MAX_FRAME],response[CC_NV_SPDM_MAX_FRAME];
    uint64_t transaction;
    uint32_t total,received,response_total,sent,kind,magic,phase;
    uint8_t boot_handoff;
} td_gpu_peer_t;

/* Init requires an all-zero context, disjoint private state and buffers, and
 * exclusive record ownership (after td_enroll_take_admission on FPGA). TD
 * session must already authenticate the FPGA identity; only the FPGA checks TD
 * production admission. No host verdict is accepted. tx/rx each hold2104 bytes.
 * Callbacks are synchronous, bounded/cancelable, nonreentrant, honor capacity,
 * and must not mutate owned state. backend runs in the measured trusted TD,
 * takes/returns complete NVIDIA descriptors, and MUST NOT retry GPU operations.
 * NULL/alias/nonzero-context errors are no-write. Once parameter validation
 * succeeds, failed authentication terminally wipes acquired session state. */
cc_status_t td_gpu_relay_init(td_gpu_relay_t *relay,td_admission_t *admission,
    cc_responder_t *responder,cc_plat_send_recv_fn courier,void *courier_ctx,uint8_t *tx,uint8_t *rx);
cc_status_t td_gpu_peer_init(td_gpu_peer_t *peer,cc_session_t *session,
    cc_plat_send_recv_fn backend,void *backend_ctx);

/* Typed GPU transport callback. req is immutable/private; response STORAGE
 * must hold TD_GPU_PAYLOAD_MAX bytes, even when *response_len declares a smaller
 * capacity. It may be the GPU requester's own rspbuf. Outputs/input must be
 * disjoint from relay, TD admission/session, tx/rx, platform/chain/root inputs
 * and each other. On failure clear min(capacity,PAYLOAD_MAX) bytes and length;
 * NULL context/output/length/type and aliases (UNSUPPORTED) are no-write.
 * Other active-operation failures revoke TD admission and close the transport.
 * Response kind/length publish only after the final authenticated FINISH ACK.
 * No retries, and no raw-key interface. */
cc_status_t td_gpu_relay_exchange(void *relay,cc_spdm_transport_type_t kind,
    const uint8_t *request,size_t request_len,uint8_t *response,size_t *response_len,
    cc_spdm_transport_type_t *response_kind);

/* TD record dispatcher. response STORAGE must hold RECORD_CAPACITY bytes even
 * when declared capacity is smaller; all inputs/outputs must be private and
 * disjoint from peer/session/platform/root and each other. Same no-write
 * exceptions and terminal-failure policy as exchange. Dispatches backend once
 * only after the complete request; rejects replay/order/type/length errors. */
cc_status_t td_gpu_peer_handle(td_gpu_peer_t *peer,const uint8_t *record,size_t record_len,
    uint8_t *response,size_t *response_len);
/* Firmware calls only after verifying GPU evidence and starting RM. Sends an
 * authenticated terminal relay record; waits for its exact ACK, never retries.
 * TD releases only after delivering that ACK. Release preserves the TD SPDM
 * session and record counters for td_rm_client_init. No inferred last RPC. */
cc_status_t td_gpu_relay_handoff(td_gpu_relay_t *);
/* Distinct authenticated handoff: certificate checked, measurements pending.
 * Authorizes only the restricted boot RM service, never application data. */
cc_status_t td_gpu_relay_handoff_boot(td_gpu_relay_t *);
/* Private owner transition after an authenticated maintenance request. Keeps
 * TD SPDM record counters and binding intact; starts a new relay transcript.
 * The TD must create a fresh peer before sending that maintenance request.
 * Every maintenance operation must hand ownership back with HANDOFF again. */
cc_status_t td_gpu_relay_resume(td_gpu_relay_t *);
cc_status_t td_gpu_relay_set_nested(td_gpu_relay_t *,td_gpu_nested_fn,void *);
cc_status_t td_gpu_peer_release(td_gpu_peer_t *);
/* Software erasure only. Runtime must revoke slots/RM, drain pending work,
 * scrub retired crypto stack, and close BOTH endpoints after timeout/loss.
 * An unreachable endpoint cannot be erased by this protocol. */
void td_gpu_relay_close(td_gpu_relay_t *relay);
void td_gpu_peer_close(td_gpu_peer_t *peer);
#endif
