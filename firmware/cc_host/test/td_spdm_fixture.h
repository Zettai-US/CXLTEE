#ifndef TD_SPDM_TEST_FIXTURE_H
#define TD_SPDM_TEST_FIXTURE_H
/* Hosted TEST identities/entropy only. Never link this fixture into firmware. */
#include "cc_session.h"
#include "cc_responder.h"
cc_status_t td_test_open(int authenticate,int corrupt_finish);
cc_status_t td_test_authenticate(void);
cc_session_t *td_test_requester(void);
cc_responder_t *td_test_responder(void);
void td_test_close(void);
unsigned td_test_key_installs(void);
cc_status_t td_test_export_inputs(uint8_t exporter[48],uint8_t th2[48],uint32_t *session_id);
#endif
