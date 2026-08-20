#ifndef CXLTEE_SB_RUNTIME_ADMIT_H
#define CXLTEE_SB_RUNTIME_ADMIT_H

#include "sb_runtime_profile.h"

#include <stdint.h>

typedef enum {
    SB_RUNTIME_ADMIT_OK = 0,
    SB_RUNTIME_ADMIT_ARGUMENT,
    SB_RUNTIME_ADMIT_PROFILE,
    SB_RUNTIME_ADMIT_IOPMP,
    SB_RUNTIME_ADMIT_EVIDENCE,
    SB_RUNTIME_ADMIT_PMP
} sb_runtime_admit_status_t;

typedef struct {
    void (*write32)(void *ctx, uint32_t offset, uint32_t value);
    uint32_t (*read32)(void *ctx, uint32_t offset);
    void (*fence)(void *ctx);
    sb_pmp_status_t (*apply_pmp)(void *ctx, const sb_pmp_plan_t *plan);
    void *ctx;
} sb_runtime_admit_io_t;

/*
 * Commits I/O policy and measured runtime state, then installs locked hart PMP.
 * The caller may request RUNTIME_VERIFIED only after this returns OK.
 */
sb_runtime_admit_status_t sb_runtime_admit(
    const sb_runtime_profile_t *profile,
    const sb_verify_result_t *verified,
    const sb_runtime_admit_io_t *io);

#endif
