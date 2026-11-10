#ifndef CXLTEE_TD_ENROLL_H
#define CXLTEE_TD_ENROLL_H
#include "td_control.h"

#define TD_ENROLL_FIELDS 7
#define TD_ENROLL_DATA_MAX 2048
#define TD_ENROLL_REPLY_CAPACITY 232
#define TD_ENROLL_MAX_BYTES (TD_QUOTE_MAX_BYTES+2u*TD_X509_MAX_CRL_BYTES+2u*TD_COLLATERAL_MAX_JSON+2u*TD_X509_MAX_CERT_BYTES)
enum { TD_ENROLL_BEGIN=1,TD_ENROLL_PREPARE,TD_ENROLL_DATA,TD_ENROLL_COMMIT,TD_ENROLL_CHECK };
typedef enum {
    TD_ENROLL_OK=0,TD_ENROLL_ERR_NULL,TD_ENROLL_ERR_ALIAS,TD_ENROLL_ERR_CONFIG,
    TD_ENROLL_ERR_STATE,TD_ENROLL_ERR_TRANSPORT,TD_ENROLL_ERR_FORMAT,
    TD_ENROLL_ERR_SIZE,TD_ENROLL_ERR_ORDER,TD_ENROLL_ERR_ADMISSION
} td_enroll_status_t;
enum { TD_ENROLL_READY=1,TD_ENROLL_CHALLENGED,TD_ENROLL_UPLOADING,TD_ENROLL_ADMITTED,TD_ENROLL_FAILED };

/* PRIVATE firmware storage, never a host/DMA-populated or serialized object.
 * Public layout permits static allocation. Only these APIs may mutate it. */
typedef struct {
    td_admission_t admission;
    cc_responder_t *responder;
    uint8_t *arena;
    size_t capacity;
    td_proof_workspace_t *workspace;
    uint8_t binding[48],signature[96];
    uint32_t lengths[TD_ENROLL_FIELDS],received,total;
    uint64_t generation;
    uint32_t magic,phase;
} td_enroll_t;

/* Context must be ALL ZERO or explicitly closed first. Reinitializing a
 * nonzero context returns STATE without writes. Validated policy/services and
 * identity have the same trusted-local requirements as td_admission_init.
 * Responder must already be established; success acquires exclusive use of
 * its application record/scratch state, private arena and DER workspace until
 * close. Arena capacity is bounded, not allocated; deployer must prove all
 * buffers fit in actual protected memory and are inaccessible to host DMA.
 * All buffers/state/borrowed platform and certificate inputs must be disjoint.
 * Callbacks/context remain private and serialized; no reentry or mutation of
 * enrollment/transport/buffers during calls. No time/entropy provider is added.
 * Init failure leaves arena/workspace/responder untouched and a previously
 * zero context zero. NULL, alias and nonzero-context errors are no-write. */
td_enroll_status_t td_enroll_init(td_enroll_t *context,cc_responder_t *responder,
    const td_admission_policy_t *policy,const td_admission_services_t *services,
    const uint8_t identity[48],uint8_t *private_arena,size_t capacity,
    td_proof_workspace_t *workspace);

/* Process one immutable PRIVATE incoming SPDM data record. Responses are also
 * SPDM records. Header: "CTDE", version=1, opcode, reserved16=0, generation64LE.
 * See the enrollment plan for exact BEGIN/PREPARE/DATA/COMMIT/CHECK payloads.
 * response_capacity in *response_len must be >=232; output storage must be
 * disjoint from request, state and all owned/borrowed inputs. On success output
 * length is exact. On failure length is zero and up to min(input capacity,232)
 * response bytes are cleared; for an initialized active context, all private
 * proof/admission and responder keys are erased and the responder enters
 * FAILED. An uninitialized context returns STATE without ownership cleanup;
 * an already failed context remains failed. NULL context/output/length and
 * alias errors are no-write exceptions; callers must honor them, not continue.
 * No plaintext application entry point, verdict callback or key-release API.
 * Runtime must scrub retired crypto stack and perform hardware/RM teardown
 * on errors. A sealed response that later fails delivery also requires close. */
td_enroll_status_t td_enroll_handle(td_enroll_t *context,const uint8_t *record,size_t record_len,
    uint8_t *response,size_t *response_len);

/* Poll periodically even without traffic: checks current session and pending
 * challenge/admitted lease liveness, revoking on failure. OK in READY/PENDING
 * is not authorization. Only ADMITTED plus a current successful authorization
 * check permits a subsequent key operation; no such operation exists here. */
td_enroll_status_t td_enroll_poll(td_enroll_t *context);
/* Move a freshly checked ADMITTED state into disjoint private storage. This
 * releases and erases the enrollment context, proof arena and workspace while
 * preserving the responder and its record counters. The caller takes exclusive
 * ownership of the admission/responder pair and must stop enrollment traffic.
 * Borrowed service/platform/chain storage and callback contexts must outlive
 * that pair and must not reside in the released enrollment/proof storage.
 * Output must hold sizeof(td_admission_t), even on failure. NULL arguments and
 * aliases are no-write; other failures clear output and active enrollment.
 * No snapshot, serialization, host-provided authorization or key release. */
td_enroll_status_t td_enroll_take_admission(td_enroll_t *context,td_admission_t *out);
/* Explicit local abort/close clears proof, admission, SPDM keys and context. */
void td_enroll_close(td_enroll_t *context);
#endif
