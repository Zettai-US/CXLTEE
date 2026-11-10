#ifndef CXLTEE_TD_PROOF_H
#define CXLTEE_TD_PROOF_H
#include "td_quote.h"
#include "td_collateral.h"

typedef struct {
    td_der_t quote, root_crl, pck_crl, tcb_info, qe_identity, tcb_signer, qe_signer;
} td_proof_input_t;
typedef struct {
    uint8_t der[TD_QUOTE_MAX_PCK_CHAIN_BYTES / 4u * 3u];
} td_proof_workspace_t;
typedef struct {
    uint16_t quote_version, body_type, report_len, reserved;
    uint8_t report[648]; /* Authenticated TD report bytes; unused tail is zero. */
    uint8_t fmspc[6], pce_id[2];
    uint64_t verified_at, valid_until; /* Exclusive full proof validity horizon. */
    uint64_t root_crl_number, pck_crl_number;
    td_collateral_result_t collateral; /* next_update is JSON-only. */
} td_proof_result_t;
typedef enum {
    TD_PROOF_OK=0, TD_PROOF_ERR_NULL, TD_PROOF_ERR_ALIAS, TD_PROOF_ERR_FORMAT,
    TD_PROOF_ERR_TIME, TD_PROOF_ERR_ROOT, TD_PROOF_ERR_PCK,
    TD_PROOF_ERR_QUOTE, TD_PROOF_ERR_COLLATERAL
} td_proof_status_t;

/* Verify embedded PCK chain, CRLs, quote signature links and signed TCB/QE
 * collateral against the compiled Intel production root. No caller-supplied
 * PCK identity, trust anchor or verification callback is accepted.
 * All descriptors and buffers must be IMMUTABLE PRIVATE firmware snapshots;
 * now/minimum_evaluation come from trusted local policy, never host authority.
 * workspace and out must be private, writable, and disjoint from every input
 * and each other. NULL out or aliases are rejected without writes; otherwise
 * a valid workspace is cleared on return and out is zero on failure.
 * Success authenticates report claims ONLY. It does not check TD DEBUG,
 * measurements, migration/service-TD policy, REPORTDATA freshness or endpoint
 * key possession. It creates no admission or key-release capability. No live
 * trusted time provider or runtime memory/stack qualification is supplied. */
td_proof_status_t td_proof_verify(const td_proof_input_t *input, uint64_t now,
    uint32_t minimum_evaluation, td_proof_workspace_t *workspace, td_proof_result_t *out);
#endif
