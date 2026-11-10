#ifndef TD_RV64_TEST_FIXTURE_H
#define TD_RV64_TEST_FIXTURE_H
/* Explicit TEST identity/clock/entropy. Never a production platform provider. */
#include "td_enroll.h"
int rv_fixture_reset(const uint8_t *root,size_t root_len,int production);
int rv_fixture_exchange(const uint8_t *request,size_t len,uint8_t *response,size_t *response_len);
unsigned rv_fixture_phase(void);
int rv_fixture_clean_proof(void);
int rv_fixture_erased(void);
int rv_fixture_expire(void);
int rv_fixture_alias(void);
void rv_fixture_close(void);
cc_responder_t *rv_fixture_responder(void);
td_enroll_t *rv_fixture_enrollment(void);
void rv_fixture_set_clock(uint64_t unix_seconds,uint64_t monotonic_ticks);
void rv_fixture_expire_after(unsigned clock_reads);
#ifdef TD_RUNTIME_TEST_STORAGE
#include "control_state.h"
cxltee_control_state_t *rv_fixture_control(void);
#endif
#endif
