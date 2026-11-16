#ifndef CXLTEE_RUNTIME_CONTROL_STATE_H
#define CXLTEE_RUNTIME_CONTROL_STATE_H
#include "td_enroll.h"
#include "td_gpu_relay.h"
#include "td_rm_service.h"
#include "td_gpu_maintenance.h"
#define CXLTEE_CONTROL_PROOF_CAPACITY 20480u
#define CXLTEE_CONTROL_EVIDENCE_CAPACITY 8192u
enum { CXLTEE_CONTROL_HANDSHAKE=1,CXLTEE_CONTROL_ENROLLMENT,CXLTEE_CONTROL_GPU,CXLTEE_CONTROL_FAILED,CXLTEE_CONTROL_RM };

/* Private static storage, never serialized or host/DMA writable. The TD
 * responder and admitted lease survive the phase union's complete erasure. */
typedef struct {
    cc_responder_t responder;
    td_admission_t admission;
    union {
        struct {
            td_enroll_t context;
            td_proof_workspace_t proof;
            uint8_t proof_bytes[CXLTEE_CONTROL_PROOF_CAPACITY];
            uint8_t input[TD_GPU_RECORD_CAPACITY],output[CC_RESPONDER_BUF_LEN];
        } enroll;
        struct {
            cc_session_t requester;
            td_gpu_relay_t relay;
            td_rm_server_t rm_service;
            td_gpu_maintenance_server_t maintenance;
            uint8_t evidence[CXLTEE_CONTROL_EVIDENCE_CAPACITY];
            uint8_t tx[TD_GPU_RECORD_CAPACITY],rx[TD_GPU_RECORD_CAPACITY];
        } gpu;
    } storage;
    uint32_t magic,phase;
} cxltee_control_state_t;

/* All-zero context required. Borrowed platform/chain/policy/services and their
 * opaque contexts must remain private, immutable/serialized, and outside this
 * entire object; they must outlive it. NULL/alias/nonzero-init errors are
 * no-write. The init operation owns the responder on success. */
cc_status_t cxltee_control_init(cxltee_control_state_t *state,const cc_platform_t *platform,
    const uint8_t *chain,size_t chain_len);
/* Only after the private responder handshake has actually established keys. */
cc_status_t cxltee_control_begin_enrollment(cxltee_control_state_t *state,
    const td_admission_policy_t *policy,const td_admission_services_t *services,const uint8_t identity[48]);
/* Only after a successful complete proof AND delivery of its encrypted ACK.
 * Checks admission again, erases all phase storage, initializes the GPU
 * requester and selects the typed TD relay. No GPU exchange or key install
 * happens here. GPU phase is transport readiness, NOT GPU evidence approval. */
cc_status_t cxltee_control_enter_gpu(cxltee_control_state_t *state,const cc_platform_t *platform,
    cc_plat_send_recv_fn courier,void *courier_ctx);
/* Caller must approve GPU certificate/measurements and start C RM state first.
 * Binds both sessions; starts key service without installing hardware slots. */
cc_status_t cxltee_control_start_rm(cxltee_control_state_t *state);
cc_status_t cxltee_control_start_rm_boot(cxltee_control_state_t *state);
/* Poll even without traffic. HANDSHAKE/ENROLLMENT success is not admission;
 * GPU phase checks current TD authorization. Any active failure erases all
 * session/proof/key state. Callers separately revoke slots/RM and drain work. */
cc_status_t cxltee_control_poll(cxltee_control_state_t *state);
void cxltee_control_close(cxltee_control_state_t *state);
#endif
