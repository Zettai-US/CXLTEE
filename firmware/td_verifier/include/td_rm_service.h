#ifndef CXLTEE_TD_RM_SERVICE_H
#define CXLTEE_TD_RM_SERVICE_H
#include "td_control.h"
#include "cc_session.h"
#define TD_RM_REQUEST_RECORD_BYTES 88u
#define TD_RM_NATIVE_REQUEST_RECORD_BYTES 120u
#define TD_RM_RESERVE_REQUEST_RECORD_BYTES 264u
#define TD_RM_REPLY_RECORD_BYTES 152u
enum { TD_RM_GLOBAL_GET=1,TD_RM_GLOBAL_UPDATE,TD_RM_CHANNEL_ALLOC,
       TD_RM_CHANNEL_GET,TD_RM_CHANNEL_ROTATE,TD_RM_CHANNEL_RETIRE,TD_RM_INFO,
       TD_RM_NATIVE_BIND,TD_RM_NATIVE_RESERVE,TD_RM_NATIVE_RESULT,
       TD_RM_NATIVE_ACK_RESULT };
enum { TD_RM_NATIVE_QUEUED=1,TD_RM_NATIVE_PENDING,
       TD_RM_NATIVE_SUCCESS,TD_RM_NATIVE_ACKED };
enum { TD_RM_READY=1,TD_RM_BUSY,TD_RM_FAILED };
typedef cc_status_t (*td_rm_native_bind_fn)(void *,cc_session_t *,uint64_t,
    uint64_t,uint64_t,const uint8_t[32]);
typedef void (*td_rm_native_revoke_fn)(void *);
typedef struct {
    uint64_t reservation,input_address,cipher_address,tag_address;
    uint32_t length;
    uint8_t nonce[12],header[128];
} td_rm_native_reservation_t;
typedef struct {
    uint64_t reservation;
    uint8_t status,error,nonce[12];
} td_rm_native_reply_t;
typedef cc_status_t (*td_rm_native_reserve_fn)(void *,
    const td_rm_native_reservation_t *,uint64_t generation,uint64_t session);
typedef cc_status_t (*td_rm_native_result_fn)(void *,uint64_t reservation,
    uint8_t *ready,uint8_t *success,uint8_t *error);
typedef cc_status_t (*td_rm_native_ack_fn)(void *,uint64_t reservation);
typedef struct {
    uint32_t op,id;
    uint64_t cookie,generation,next_generation;
} td_rm_request_t;
/* PRIVATE TD output. keys: global32+zero32, H2D32+D2H32, or zero64.
 * INFO: id=free capacity, cookie=last allocated cookie, generation=ratchet.
 * Caller must erase this object after consuming the required RM copy. */
typedef struct {
    uint32_t id;
    uint64_t cookie,generation;
    uint8_t keys[64];
} td_rm_reply_t;
typedef struct {
    td_admission_t *admission;
    cc_responder_t *responder;
    cc_session_t *gpu;
    uint8_t td_binding[48],gpu_binding[48];
    uint64_t transaction;
    td_rm_native_bind_fn native_bind;
    td_rm_native_revoke_fn native_revoke;
    td_rm_native_reserve_fn native_reserve;
    td_rm_native_result_fn native_result;
    td_rm_native_ack_fn native_ack;
    void *native_ctx;
    uint64_t native_cookie,native_generation,native_id_floor,native_pending_id;
    uint8_t native_nonce[12],native_pending,native_result_ready;
    uint8_t native_bound,boot_only;
    uint32_t magic,phase;
} td_rm_server_t;
typedef struct {
    cc_session_t *session;
    cc_plat_send_recv_fn courier;
    void *courier_ctx;
    uint8_t binding[48];
    uint64_t transaction;
    uint32_t magic,phase;
} td_rm_client_t;

/* All-zero context, disjoint PRIVATE owned state; serialized, nonreentrant.
 * Caller must first approve the GPU certificate AND measurements, start its
 * firmware C RM state, and finish TD production admission. Init binds actual
 * sessions; no caller verdict, exporter or key input. Borrowed platform, cert,
 * callback and opaque context storage must be outside owned objects and outlive
 * them. Calls share record counters with the GPU relay; never run concurrently.
 * NULL/alias/nonzero-init errors are no-write. Active operational failures close
 * acquired sessions; server also revokes admission and erases GPU software keys.
 * Close/poll have the same private-object ownership precondition as init. */
cc_status_t td_rm_server_init(td_rm_server_t *,td_admission_t *,cc_responder_t *,cc_session_t *gpu);
/* Certificate-authenticated GPU boot: global GSP keys and INFO only. Neither
 * channel nor native keys are available until the private runtime has verified
 * a fresh GPU report. There is no wire command accepting an authorization bit. */
cc_status_t td_rm_server_init_boot(td_rm_server_t *,td_admission_t *,cc_responder_t *,cc_session_t *);
cc_status_t td_rm_server_complete_boot(td_rm_server_t *);
/* Attach only a private runtime callback after admission. The callback must
 * compare the reported RM key with firmware C-derived H2D, pin that channel,
 * and install it into the native slot. On failure it must revoke the slot.
 * The service revokes a successfully bound slot on any later terminal error. */
cc_status_t td_rm_server_enable_native(td_rm_server_t *,td_rm_native_bind_fn,
    td_rm_native_revoke_fn,void *);
cc_status_t td_rm_server_enable_native_reservation(td_rm_server_t *,
    td_rm_native_reserve_fn,td_rm_native_result_fn,td_rm_native_ack_fn);
cc_status_t td_rm_client_init(td_rm_client_t *,cc_session_t *,cc_plat_send_recv_fn,void *);
cc_status_t td_rm_server_poll(td_rm_server_t *);
/* reply STORAGE must hold152 bytes even with smaller declared capacity. All
 * I/O/length objects are disjoint from one another and protected state. Success
 * publishes only encrypted bytes after a final fresh lease check. Caller must
 * revoke on send failure, never retry an ambiguously executed command. */
cc_status_t td_rm_server_handle(td_rm_server_t *,const uint8_t *,size_t,uint8_t *,size_t *);
/* Private GPU-maintenance hook only, after relay authenticated the TD record.
 * plaintext MUST be responder->scratch. Accepts GLOBAL_UPDATE for ID 0 or 1
 * only; *used_mask tracks one use each for the actual GPU transport exchange.
 * This is not a host-facing plaintext/key API. Caller holds exclusive record
 * ownership and invokes only from the actual GPU transport EXECUTE window. */
cc_status_t td_rm_server_nested_update(td_rm_server_t *,uint8_t *plaintext,
    size_t,uint8_t *encrypted_reply,size_t *,unsigned *used_mask);
/* Synchronous bounded/cancelable ciphertext-only courier. No automatic retry.
 * Both parameters are private/disjoint from client/session/borrowed state. On
 * any operational failure clear reply; NULL/alias errors leave it untouched.
 * Callback errors cannot erase an unreachable remote endpoint: runtime must
 * enforce independent lease/timeout revocation there. */
cc_status_t td_rm_client_call(td_rm_client_t *,const td_rm_request_t *,td_rm_reply_t *);
/* Trusted TD only: key must be the actual live RM CE keyOut. The 32-byte value
 * travels only inside the authenticated encrypted TD record. The server uses
 * its authenticated TD session ID; the request cannot name that identity. */
cc_status_t td_rm_client_bind_native(td_rm_client_t *,uint64_t cookie,
    uint64_t generation,const uint8_t rm_keyout[32]);
cc_status_t td_rm_client_reserve_native(td_rm_client_t *,uint64_t cookie,
    uint64_t generation,const td_rm_native_reservation_t *,td_rm_native_reply_t *);
cc_status_t td_rm_client_native_result(td_rm_client_t *,uint64_t cookie,
    uint64_t generation,uint64_t reservation,td_rm_native_reply_t *);
cc_status_t td_rm_client_native_ack_result(td_rm_client_t *,uint64_t cookie,
    uint64_t generation,uint64_t reservation,td_rm_native_reply_t *);
/* Software erasure only. Hardware slots, GPU DMA drain, remote RM copy erasure
 * and retired crypto stack scrubbing are runtime/RM responsibilities. No wire
 * command accepts unpin/drain/activation assertions. */
void td_rm_server_close(td_rm_server_t *);
void td_rm_client_close(td_rm_client_t *);
#endif
