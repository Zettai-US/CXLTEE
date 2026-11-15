#ifndef CXLTEE_TD_LAB_CLIENT_H
#define CXLTEE_TD_LAB_CLIENT_H
#include "td_lab_admission.h"
#include "cc_session.h"

#ifdef CXLTEE_OPERATOR_LAB_PROFILE
enum { TD_LAB_CLIENT_READY=1, TD_LAB_CLIENT_CHALLENGED,
       TD_LAB_CLIENT_ADMITTED, TD_LAB_CLIENT_FAILED };
typedef int (*td_lab_clock_fn)(void *,uint64_t *,uint64_t *);
typedef struct {
    td_admission_challenge_t challenge;
    uint8_t channel_binding[48],endpoint_public_key[97];
} td_lab_client_challenge_t;

/* Private TD state. Never deserialize, copy/restore or mutate this object.
 * One owner serializes enrollment and all later relay/RM record operations.
 * This is operator admission, not Intel attestation or GPU authorization. */
typedef struct {
    cc_session_t *session;
    cc_plat_send_recv_fn courier;
    void *courier_ctx;
    td_lab_clock_fn clock;
    void *clock_ctx;
    uint8_t binding[48],policy_digest[48],identity[48],endpoint[97];
    td_admission_challenge_t challenge;
    uint64_t epoch,challenge_ticks,lease_ticks,last_wall,last_ticks,deadline,valid_until;
    uint32_t magic,phase;
    uint8_t busy;
} td_lab_client_t;

/* All-zero client and an already authenticated FPGA SPDM requester session.
 * Policy, FPGA identity and endpoint public key are independently approved TD
 * inputs, not values learned from the enrollment challenge. The clock is a
 * trusted local service, with monotonic ticks in the policy's units; no
 * timestamp supplied by the courier is accepted.
 * Immutable operator root is linked in the separately compiled lab image.
 * Owned objects and all borrowed platforms/opaque context extents must be
 * private, disjoint, and live for the whole call sequence. Callbacks must be
 * bounded/cancelable and must not reenter or mutate state or I/O buffers.
 * NULL/alias/nonzero-init errors do not acquire ownership or write inputs.
 * After ownership is acquired, operational failure closes the SPDM session. */
cc_status_t td_lab_client_init(td_lab_client_t *,cc_session_t *,
    const td_admission_policy_t *,const uint8_t identity[48],const uint8_t endpoint[97],
    cc_plat_send_recv_fn,void *,td_lab_clock_fn,void *);
cc_status_t td_lab_client_begin(td_lab_client_t *,td_lab_client_challenge_t *);

/* Full 304-byte operator+endpoint token, created outside this C client by the
 * approved operator and TD endpoint signing tools. Both signatures and the
 * client's own channel/challenge/time are verified before any COMMIT send.
 * Require the exact authenticated COMMIT ACK; never retry an ambiguous send.
 * Success establishes only FPGA enrollment in this laboratory profile. */
cc_status_t td_lab_client_commit(td_lab_client_t *,const uint8_t *,size_t);

/* Check liveness, then release enrollment ownership without resetting the
 * authenticated session or its record counters. GPU bootstrap/verification,
 * RM registration, physical mapping and DMA drain are separate requirements.
 * Failure closes the local session; remote expiry/revocation remains required. */
cc_status_t td_lab_client_release(td_lab_client_t *);
void td_lab_client_close(td_lab_client_t *);
#endif
#endif
