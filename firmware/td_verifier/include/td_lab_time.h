/* SPDX-License-Identifier: MIT */
#ifndef CXLTEE_TD_LAB_TIME_H
#define CXLTEE_TD_LAB_TIME_H
#include <stddef.h>
#include <stdint.h>
#ifndef CXLTEE_OPERATOR_LAB_PROFILE
#error "Operator-controlled VM time is permitted only in the explicit lab profile"
#endif

/* This is NOT a production trusted clock. The operator explicitly trusts the
 * VM monotonic clock configuration/rate and excludes malicious VM time changes
 * or suspension during a session. UTC comes only from the independent signed
 * authority. FPGA admission/expiry still uses its separate private hardware
 * counter. These assumptions must be recorded with every deployment/result. */
typedef struct {
    uint8_t authority[97];
    uint64_t minimum_hz, maximum_hz; /* Bounds on guest monotonic nanosecond units. */
    uint64_t admission_tick_hz;     /* Units of the signed admission policy. */
    uint32_t max_roundtrip_ms, max_age_seconds;
    uint32_t operator_controls_vm_clock; /* Exactly 1, independently approved. */
} td_lab_time_policy_t;
typedef int (*td_lab_monotonic_fn)(void *, uint64_t *);
typedef struct {
    td_lab_time_policy_t policy;
    td_lab_monotonic_fn counter;
    void *context;
    uint8_t request[136];
    uint64_t sent, received, issued, last;
    uint32_t phase;
} td_lab_time_t;

/* Private zeroed state and disjoint inputs, serialized and nonreentrant.
 * One signed anchor per session. Timeout, bad signature, counter rollback or
 * excessive age is terminal; caller closes the entire authenticated session. */
int td_lab_time_begin(td_lab_time_t *, const td_lab_time_policy_t *,
                      td_lab_monotonic_fn, void *, const uint8_t request[136]);
int td_lab_time_accept(td_lab_time_t *, const uint8_t response[240]);
/* Callback forms accepted by td_lab_bootstrap_services_t. */
int td_lab_time_certificate(void *, uint64_t *earliest, uint64_t *latest);
int td_lab_time_admission(void *, uint64_t *unix_upper, uint64_t *ticks);
void td_lab_time_close(td_lab_time_t *);
#endif
