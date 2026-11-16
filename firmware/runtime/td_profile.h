#ifndef CXLTEE_RUNTIME_TD_PROFILE_H
#define CXLTEE_RUNTIME_TD_PROFILE_H
#include "td_admission.h"
#include "signed_clock.h"
#include "cc_platform.h"
typedef struct {
    td_admission_policy_t policy;
    cxltee_time_config_t clock;
} cxltee_td_deployment_t;
extern const cxltee_td_deployment_t cxltee_td_deployment;
/* Deployment-owned, authenticated configuration and hardware/services.
 * Default implementations deny. Never populate policy from an untrusted host
 * verdict or clock from an unauthenticated timestamp. A clock provider must
 * preserve monotonicity/boot binding and trusted wall time across the lease. */
int cxltee_td_policy_load(td_admission_policy_t *policy);
int cxltee_runtime_trusted_clock(uint64_t *unix_seconds,uint64_t *monotonic_ticks);
int cxltee_runtime_clock_window(uint64_t *earliest,uint64_t *latest,uint64_t *ticks);
/* Called once before TD enrollment, after SDM entropy and the bounded mailbox
 * are initialized. Transport carries only nonce/bindings/public signatures. */
int cxltee_runtime_clock_start(const cc_platform_t *,const uint8_t runtime[48],
    int (*counter)(void *,uint64_t *),void *counter_ctx);
void cxltee_runtime_clock_close(void);
#endif
