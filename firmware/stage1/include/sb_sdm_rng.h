#ifndef CXLTEE_SB_SDM_RNG_H
#define CXLTEE_SB_SDM_RNG_H

#include <stddef.h>
#include <stdint.h>

#include "sb_sdm_mailbox.h"

#define SB_SDM_MBOX_FCS_RANDOM_GEN 0x080u
#define SB_SDM_RNG_WORDS           8u
#define SB_SDM_RNG_BYTES           (SB_SDM_RNG_WORDS * 4u)

typedef sb_sdm_mailbox_read32_fn sb_sdm_rng_read32_fn;
typedef sb_sdm_mailbox_write32_fn sb_sdm_rng_write32_fn;
typedef sb_sdm_mailbox_t sb_sdm_rng_t;

void sb_sdm_rng_init(sb_sdm_rng_t *rng,
                     sb_sdm_rng_read32_fn read32,
                     sb_sdm_rng_write32_fn write32,
                     void *io_ctx,
                     uint32_t max_polls,
                     uint8_t first_job_id);

/* sb_entropy_provider_t-compatible, exact-length, all-or-failure source. */
int sb_sdm_rng_read(void *ctx, uint8_t *output, size_t requested,
                    size_t *produced);

#endif
