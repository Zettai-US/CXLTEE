#ifndef CXLTEE_TD_FPGA_CLIENT_H
#define CXLTEE_TD_FPGA_CLIENT_H

#include "cc_session.h"

typedef struct {
    const uint8_t *root_der;
    size_t root_der_length;
    uint8_t leaf_sha256[32];
} td_fpga_identity_policy_t;

/* Return a trusted UTC interval, not a timestamp supplied by the mailbox.
 * Both ends of the interval must fit the certificate validity. */
typedef int (*td_fpga_time_fn)(void *, uint64_t *earliest, uint64_t *latest);

/* Authenticate an FPGA SPDM 1.1/SHA-384 endpoint against an independently
 * approved CA and exact leaf certificate. The policy must be a trusted TD
 * input; never learn it from the responding device. In the managed-cache
 * deployment it is regenerated after fresh physical device enrollment.
 *
 * session starts all zero. All objects, root bytes and opaque callback state
 * are private, disjoint, stable and exclusively owned for this call. Callbacks
 * must be bounded/cancelable and must not reenter or mutate these objects.
 * NULL/alias/nonzero-session errors perform no writes or I/O. After ownership
 * is acquired, failure erases session secrets and enters FAILED; no retries.
 * Success preserves the authenticated session and counters for enrollment.
 *
 * This proves possession of the approved certificate key. It does not prove
 * factory identity, TD admission, runtime measurement or GPU authorization.
 * Managed-cache identity additionally relies on the controlled board loader.
 */
cc_status_t td_fpga_client_open(cc_session_t *, const cc_platform_t *,
                                const td_fpga_identity_policy_t *, td_fpga_time_fn,
                                void *time_context);

#endif
