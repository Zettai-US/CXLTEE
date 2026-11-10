#ifndef CXLTEE_TD_ADMISSION_TEST_H
#define CXLTEE_TD_ADMISSION_TEST_H
#include "td_admission.h"
#include "td_proof_test.h"
#ifndef TD_ADMISSION_TEST_ROOT
#error "Synthetic admission requires a separate test-root build"
#endif
td_admission_status_t td_admission_test_finish(td_der_t root,td_admission_t *state,
    const uint8_t channel[48],const td_proof_input_t *input,
    td_proof_workspace_t *workspace,const uint8_t signature[96]);
#endif
