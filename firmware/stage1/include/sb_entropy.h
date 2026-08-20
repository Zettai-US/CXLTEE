#ifndef CXLTEE_SB_ENTROPY_H
#define CXLTEE_SB_ENTROPY_H

#include <stddef.h>
#include <stdint.h>

typedef enum {
    SB_ENTROPY_OK = 0,
    SB_ENTROPY_ERR_ARGUMENT,
    SB_ENTROPY_ERR_PROVIDER,
    SB_ENTROPY_ERR_SHORT_READ,
    SB_ENTROPY_ERR_HEALTH
} sb_entropy_status_t;

typedef int (*sb_entropy_read_fn)(void *ctx, uint8_t *output,
                                  size_t requested, size_t *produced);

typedef struct {
    sb_entropy_read_fn read;
    void *ctx;
} sb_entropy_provider_t;

typedef struct {
    uint32_t previous_word;
    uint8_t previous_word_valid;
    uint8_t health_failed;
} sb_entropy_state_t;

/*
 * Obtain exactly output_length bytes or clear the complete destination.
 *
 * This adapter performs only generic all-zero and continuous repeated-word
 * checks. A production raw-entropy source still needs source-specific startup
 * and online health tests plus conditioning/DRBG construction.
 */
sb_entropy_status_t sb_entropy_fill(const sb_entropy_provider_t *provider,
                                    sb_entropy_state_t *state,
                                    uint8_t *output,
                                    size_t output_length);

#endif
