#include "sb_sdm_rng.h"

static void secure_clear(void *memory, size_t length)
{
    volatile uint8_t *bytes = (volatile uint8_t *)memory;
    while (length-- != 0u)
        *bytes++ = 0;
}

static void store_le32(uint8_t *output, uint32_t word)
{
    output[0] = (uint8_t)word;
    output[1] = (uint8_t)(word >> 8);
    output[2] = (uint8_t)(word >> 16);
    output[3] = (uint8_t)(word >> 24);
}

static int fetch_random_block(sb_sdm_rng_t *rng,
                              uint8_t block[SB_SDM_RNG_BYTES])
{
    uint32_t words[SB_SDM_RNG_WORDS];
    size_t word_count = 0;
    sb_sdm_mailbox_status_t status;

    status = sb_sdm_mailbox_command(rng, SB_SDM_MBOX_FCS_RANDOM_GEN,
                                    NULL, 0, words, SB_SDM_RNG_WORDS,
                                    &word_count);
    if (status != SB_SDM_MAILBOX_OK || word_count != SB_SDM_RNG_WORDS) {
        secure_clear(words, sizeof words);
        return -1;
    }
    for (unsigned i = 0; i < SB_SDM_RNG_WORDS; i++)
        store_le32(block + i * 4u, words[i]);
    secure_clear(words, sizeof words);
    return 0;
}

void sb_sdm_rng_init(sb_sdm_rng_t *rng,
                     sb_sdm_rng_read32_fn read32,
                     sb_sdm_rng_write32_fn write32,
                     void *io_ctx,
                     uint32_t max_polls,
                     uint8_t first_job_id)
{
    sb_sdm_mailbox_init(rng, read32, write32, io_ctx, max_polls,
                        first_job_id);
}

int sb_sdm_rng_read(void *ctx, uint8_t *output, size_t requested,
                    size_t *produced)
{
    sb_sdm_rng_t *rng = (sb_sdm_rng_t *)ctx;
    uint8_t block[SB_SDM_RNG_BYTES];
    size_t offset = 0;

    if (produced != NULL)
        *produced = 0;
    if (output == NULL || produced == NULL || requested == 0u || rng == NULL ||
        rng->read32 == NULL || rng->write32 == NULL || rng->max_polls == 0u) {
        if (output != NULL)
            secure_clear(output, requested);
        return -1;
    }

    while (offset < requested) {
        size_t copy_length = requested - offset;
        if (copy_length > sizeof block)
            copy_length = sizeof block;

        if (fetch_random_block(rng, block) != 0) {
            secure_clear(block, sizeof block);
            secure_clear(output, requested);
            return -1;
        }
        for (size_t i = 0; i < copy_length; i++)
            output[offset + i] = block[i];
        secure_clear(block, sizeof block);
        offset += copy_length;
    }

    *produced = requested;
    return 0;
}
