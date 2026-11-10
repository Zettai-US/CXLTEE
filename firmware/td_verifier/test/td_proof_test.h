#ifndef CXLTEE_TD_PROOF_TEST_H
#define CXLTEE_TD_PROOF_TEST_H
#include "td_proof.h"
#include "td_x509_test.h"
#if !defined(TD_PROOF_TEST_ROOT) || !defined(TD_COLLATERAL_TEST_KEY)
#error "Complete synthetic proofs require a separate test-root build"
#endif
td_proof_status_t td_proof_test_verify(td_der_t root, const td_proof_input_t *input,
    uint64_t now, uint32_t minimum, td_proof_workspace_t *workspace, td_proof_result_t *out);
td_collateral_status_t td_collateral_test_verify(td_der_t tcb, td_der_t qe,
    const uint8_t tcb_point[65], const uint8_t qe_point[65], uint64_t now, uint32_t minimum,
    const td_pck_identity_t *pck, const uint8_t *quote, size_t quote_len, td_collateral_result_t *out);
#endif
