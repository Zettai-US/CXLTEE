#ifndef CXLTEE_TD_COLLATERAL_H
#define CXLTEE_TD_COLLATERAL_H
#include "td_x509.h"
#define TD_COLLATERAL_MAX_JSON 32768u
#define TD_COLLATERAL_MAX_LEVELS 64u
#define TD_COLLATERAL_MAX_MODULES 32u

typedef enum {
    TD_COLLATERAL_OK = 0, TD_COLLATERAL_ERR_NULL, TD_COLLATERAL_ERR_ALIAS,
    TD_COLLATERAL_ERR_FORMAT, TD_COLLATERAL_ERR_SIGNER, TD_COLLATERAL_ERR_SIGNATURE,
    TD_COLLATERAL_ERR_TIME, TD_COLLATERAL_ERR_POLICY, TD_COLLATERAL_ERR_IDENTITY,
    TD_COLLATERAL_ERR_TCB
} td_collateral_status_t;
typedef struct {
    uint32_t tcb_evaluation_number, qe_evaluation_number;
    uint64_t next_update; /* JSON deadline only, not certificate/CRL lifetime. */
} td_collateral_result_t;

/* Authenticate production-signed TDX v3 TCBInfo + v2 TD_QE Identity and evaluate
 * them against PCK/quote claims. ALL selected statuses must be UpToDate.
 * PCK identity and quote authenticity must be established separately; this
 * function parses the quote but DOES NOT verify its signature or PCK binding.
 * No TD measurement/session policy or admission capability is created here.
 * Inputs must remain IMMUTABLE PRIVATE snapshots. now and minimum_evaluation
 * are local trusted-policy inputs, never host-authoritative values. A trusted
 * time provider and production runtime integration remain unavailable.
 * Output is zero on failure except NULL/overlapping output is not written. */
td_collateral_status_t td_collateral_verify(td_der_t tcb_json, td_der_t qe_json,
    td_der_t tcb_signer_der, td_der_t qe_signer_der, td_der_t root_crl,
    uint64_t now, uint32_t minimum_evaluation,
    const td_pck_identity_t *pck, const uint8_t *quote, size_t quote_len,
    td_collateral_result_t *out);
#endif
