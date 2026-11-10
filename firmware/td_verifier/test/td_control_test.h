#ifndef TD_CONTROL_TEST_H
#define TD_CONTROL_TEST_H
#include "td_control.h"
#include "td_admission_test.h"
#ifndef TD_CONTROL_TEST_ROOT
#error "Alternate control trust exists only in a separate test build"
#endif
td_admission_status_t td_control_test_finish(td_der_t root,td_admission_t *admission,
    const cc_responder_t *responder,const td_proof_input_t *proof,
    td_proof_workspace_t *workspace,const uint8_t signature[96]);
#endif
