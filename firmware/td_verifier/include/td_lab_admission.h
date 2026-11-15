#ifndef CXLTEE_TD_LAB_ADMISSION_H
#define CXLTEE_TD_LAB_ADMISSION_H
#include "td_admission.h"
#if defined(CXLTEE_OPERATOR_LAB_PROFILE) && CXLTEE_OPERATOR_LAB_PROFILE != 1
#error "Define CXLTEE_OPERATOR_LAB_PROFILE as 1 only for an explicit laboratory build"
#endif

/* Distinct, opt-in trust profile. This is operator authorization, never an
 * Intel quote, measured-TD attestation, or a manufacturer identity. Ordinary
 * builds neither accept policy version 2 nor contain the LAB_COMMIT handler. */
#define TD_LAB_POLICY_VERSION 2u
#define TD_LAB_BODY_BYTES 112u
#define TD_LAB_AUTHORIZATION_BYTES (TD_LAB_BODY_BYTES + 96u)
#define TD_LAB_COMMIT_BYTES (TD_LAB_AUTHORIZATION_BYTES + 96u)
#define TD_LAB_MAX_VALIDITY_SECONDS UINT64_C(3600)
#define TD_ENROLL_LAB_COMMIT 6u

#ifdef CXLTEE_OPERATOR_LAB_PROFILE
/* Immutable P-384 public point supplied by the separately signed lab runtime.
 * No default key, wire key replacement, or runtime profile switch exists. */
extern const uint8_t td_lab_operator_public_key[97];

/* Body: CTLAB001[8], generation LE64, challenge REPORTDATA[64], not-before
 * LE64, exclusive not-after LE64, policy epoch LE64, reserved zero[8].
 * Append operator signature r||s[96], then endpoint possession r||s[96].
 * Domain-separated SHA-384 signatures; see operator-lab-profile.md.
 * Inputs are immutable private snapshots. Existing trusted clock/entropy,
 * channel binding, expiry and teardown requirements continue to apply. */
td_admission_status_t td_admission_finish_lab(td_admission_t *,
    const uint8_t channel[48], const uint8_t commit[TD_LAB_COMMIT_BYTES]);
#endif
#endif
