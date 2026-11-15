#ifndef CXLTEE_TD_CONTROL_H
#define CXLTEE_TD_CONTROL_H
#include "td_admission.h"
#include "cc_responder.h"
#include "td_lab_admission.h"

/* FPGA-side adapters: derive the current binding from PRIVATE responder state
 * on every operation; callers cannot supply a channel hash or success verdict.
 * Serialized calls, immutable private proof snapshots, and trusted policy/time/
 * entropy remain required. A successful SPDM handshake alone never admits a TD.
 *
 * Transport derivation failure consumes/revokes admission and clears challenge
 * output or proof workspace, through the same failure paths as td_admission.
 * NULL context, NULL challenge output and aliases remain no-write exceptions.
 * Writable objects also must not overlap responder/platform/certificate state.
 * The compiled Intel root remains protected even on transport failure.
 *
 * These functions do not dispatch records or deliver keys. Runtime must call
 * check for each key operation, then couple failed authorization/closed or
 * replaced transport to hardware/RM key revocation and DMA drain. Scrub retired
 * cryptographic stack frames after returning. Runtime enrollment, GPU relay
 * and RM key service call these adapters; physical deployment is unqualified. */
td_admission_status_t td_control_begin(td_admission_t *admission,const cc_responder_t *responder,
    const uint8_t endpoint[97],td_admission_challenge_t *out);
td_admission_status_t td_control_finish(td_admission_t *admission,const cc_responder_t *responder,
    const td_proof_input_t *proof,td_proof_workspace_t *workspace,const uint8_t signature[96]);
td_admission_status_t td_control_check(td_admission_t *admission,const cc_responder_t *responder);
/* Pending challenge liveness only; never an authorization check. */
td_admission_status_t td_control_check_pending(td_admission_t *admission,const cc_responder_t *responder);
#ifdef CXLTEE_OPERATOR_LAB_PROFILE
td_admission_status_t td_control_finish_lab(td_admission_t *,const cc_responder_t *,
    const uint8_t commit[TD_LAB_COMMIT_BYTES]);
#endif
#endif
