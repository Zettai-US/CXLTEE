#ifndef CXLTEE_RUNTIME_TD_PROFILE_H
#define CXLTEE_RUNTIME_TD_PROFILE_H
#include "td_admission.h"
/* Deployment-owned, authenticated configuration and hardware/services.
 * Default implementations deny. Never populate policy from an untrusted host
 * verdict or clock from an unauthenticated timestamp. A clock provider must
 * preserve monotonicity/boot binding and trusted wall time across the lease. */
int cxltee_td_policy_load(td_admission_policy_t *policy);
int cxltee_runtime_trusted_clock(uint64_t *unix_seconds,uint64_t *monotonic_ticks);
#endif
