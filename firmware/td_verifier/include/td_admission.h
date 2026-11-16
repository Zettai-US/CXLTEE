#ifndef CXLTEE_TD_ADMISSION_H
#define CXLTEE_TD_ADMISSION_H
#include "td_proof.h"

typedef enum {
    TD_ADMISSION_OK=0,TD_ADMISSION_ERR_NULL,TD_ADMISSION_ERR_ALIAS,
    TD_ADMISSION_ERR_POLICY,TD_ADMISSION_ERR_STATE,TD_ADMISSION_ERR_CLOCK,
    TD_ADMISSION_ERR_RANDOM,TD_ADMISSION_ERR_TIMEOUT,TD_ADMISSION_ERR_BINDING,
    TD_ADMISSION_ERR_PROOF,TD_ADMISSION_ERR_MEASUREMENT,TD_ADMISSION_ERR_POSSESSION,
    TD_ADMISSION_ERR_OVERFLOW,TD_ADMISSION_ERR_TRANSPORT
} td_admission_status_t;
typedef struct {
    uint32_t version,minimum_evaluation,quote_versions,reserved;
    uint64_t epoch,challenge_ticks,lease_ticks;
    uint8_t tdinfo[400]; /* Exact quote report bytes 120..519; no masks/wildcards. */
} td_admission_policy_t;
typedef struct {
    int (*random)(void *ctx,uint8_t *out,size_t len); /* Complete CSPRNG fill; 1 success. */
    int (*clock)(void *ctx,uint64_t *unix_seconds,uint64_t *monotonic_ticks); /* 1 success. */
    void *ctx;
    /* Optional bounded UTC provider. If installed, clock is not called.
     * Both endpoints must lie within credential validity; no midpoint guess. */
    int (*clock_window)(void *ctx,uint64_t *earliest,uint64_t *latest,uint64_t *ticks);
} td_admission_services_t;
typedef struct {
    uint64_t generation;
    uint8_t nonce[32],policy_digest[48],fpga_identity[48],reportdata[64];
} td_admission_challenge_t;

/* PRIVATE firmware state, never a wire object or a host-populated structure.
 * Public layout permits static allocation; only these functions may mutate it.
 * No concurrency/reentrancy: callbacks must not enter or modify this object. */
typedef struct {
    td_admission_policy_t policy;
    td_admission_services_t services;
    uint8_t fpga_identity[48],policy_digest[48],channel[48],endpoint[97];
    uint8_t nonce[32],reportdata[64];
    uint64_t generation,issued_unix,issued_ticks,last_unix,last_ticks,deadline_ticks,valid_until;
    uint64_t last_unix_upper;
    uint32_t magic,state;
} td_admission_t;

/* Policy/services/FPGA identity must come from trusted local verified config.
 * No production config/time/entropy provider is installed by this component.
 * Policy version 1 supports exact TDINFO, quotes v4/v5, no DEBUG/migration/
 * profiling/unknown attributes, and no service TD. Empty policy denies. */
td_admission_status_t td_admission_init(td_admission_t *state,const td_admission_policy_t *policy,
    const td_admission_services_t *services,const uint8_t fpga_identity[48]);
td_admission_status_t td_admission_policy_digest(const td_admission_policy_t *policy,uint8_t out[48]);

/* Pure canonical binding helpers shared with the trusted TD endpoint. The TD
 * must obtain channel from its OWN authenticated SPDM exporter, not quote an
 * arbitrary host/FW-supplied REPORTDATA. All fields have fixed sizes; labels
 * include their terminal NUL; generation is LE64. */
td_admission_status_t td_admission_reportdata(const uint8_t policy_digest[48],
    const uint8_t fpga_identity[48],const uint8_t channel[48],const uint8_t nonce[32],
    uint64_t generation,const uint8_t endpoint[97],uint8_t out[64]);
td_admission_status_t td_admission_possession_digest(const uint8_t reportdata[64],
    td_der_t quote,uint8_t out[48]);

/* channel is derived by trusted local transport code from the actual live
 * SPDM session. Endpoint is a validated uncompressed P-384 signing point.
 * Begin revokes earlier authorization. Finish consumes every non-alias attempt,
 * calls the complete production proof verifier internally and verifies raw
 * ECDSA-P384 r||s possession. Policy/REPORTDATA alone cannot authorize a caller.
 * All input buffers/descriptors must be immutable private snapshots. NULL
 * state, NULL challenge output and aliases are no-write exceptions. Other
 * operation failures revoke pending/authorized state. Use check before every
 * key-delivery operation, with the CURRENT private channel binding. Close or
 * revoke on transport/boot epoch changes; runtime hardware/key teardown must
 * be integrated separately. No driver, slot or plaintext key is touched here. */
td_admission_status_t td_admission_begin(td_admission_t *state,const uint8_t channel[48],
    const uint8_t endpoint[97],td_admission_challenge_t *out);
td_admission_status_t td_admission_finish(td_admission_t *state,const uint8_t channel[48],
    const td_proof_input_t *input,td_proof_workspace_t *workspace,const uint8_t signature[96]);
td_admission_status_t td_admission_check(td_admission_t *state,const uint8_t channel[48]);
/* Pending challenge liveness only; success is NOT authorization. Invalid
 * channel/clocks/timeout revoke, with check()'s NULL/alias exceptions. */
td_admission_status_t td_admission_check_pending(td_admission_t *state,const uint8_t channel[48]);
void td_admission_revoke(td_admission_t *state);
void td_admission_close(td_admission_t *state);
#endif
