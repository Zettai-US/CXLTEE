#ifndef TD_ENROLL_TEST_H
#define TD_ENROLL_TEST_H
#include "td_enroll.h"
#include "td_control_test.h"
#ifndef TD_ENROLL_TEST_ROOT
#error "Alternate enrollment root is only available in separate test builds"
#endif
td_enroll_status_t td_enroll_test_handle(td_der_t root,td_enroll_t *context,
    const uint8_t *record,size_t record_len,uint8_t *response,size_t *response_len);
#endif
