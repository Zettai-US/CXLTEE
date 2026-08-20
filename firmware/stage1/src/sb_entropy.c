#include "sb_entropy.h"

static void secure_clear(void *memory, size_t length)
{
    volatile uint8_t *bytes = (volatile uint8_t *)memory;
    while (length-- != 0)
        *bytes++ = 0;
}

static uint32_t load_le32(const uint8_t *bytes)
{
    return (uint32_t)bytes[0] |
           ((uint32_t)bytes[1] << 8) |
           ((uint32_t)bytes[2] << 16) |
           ((uint32_t)bytes[3] << 24);
}

static int bytes_are_all_zero(const uint8_t *bytes, size_t length)
{
    uint8_t combined = 0;

    for (size_t i = 0; i < length; ++i)
        combined |= bytes[i];
    return combined == 0;
}

static sb_entropy_status_t fail_and_clear(sb_entropy_status_t status,
                                          uint8_t *output,
                                          size_t output_length)
{
    if (output != NULL)
        secure_clear(output, output_length);
    return status;
}

sb_entropy_status_t sb_entropy_fill(const sb_entropy_provider_t *provider,
                                    sb_entropy_state_t *state,
                                    uint8_t *output,
                                    size_t output_length)
{
    size_t produced = 0;
    size_t full_words;
    uint32_t previous_word;
    int previous_valid;

    if (output == NULL || output_length == 0 || state == NULL ||
        provider == NULL || provider->read == NULL)
        return fail_and_clear(SB_ENTROPY_ERR_ARGUMENT, output, output_length);
    if (state->health_failed)
        return fail_and_clear(SB_ENTROPY_ERR_HEALTH, output, output_length);

    if (provider->read(provider->ctx, output, output_length, &produced) != 0)
        return fail_and_clear(SB_ENTROPY_ERR_PROVIDER, output, output_length);
    if (produced != output_length)
        return fail_and_clear(SB_ENTROPY_ERR_SHORT_READ, output,
                              output_length);

    if (bytes_are_all_zero(output, output_length)) {
        state->health_failed = 1;
        return fail_and_clear(SB_ENTROPY_ERR_HEALTH, output, output_length);
    }

    previous_word = state->previous_word;
    previous_valid = state->previous_word_valid != 0;
    full_words = output_length / 4u;
    for (size_t i = 0; i < full_words; ++i) {
        uint32_t word = load_le32(output + i * 4u);
        if (previous_valid && word == previous_word) {
            state->health_failed = 1;
            return fail_and_clear(SB_ENTROPY_ERR_HEALTH, output,
                                  output_length);
        }
        previous_word = word;
        previous_valid = 1;
    }

    if (previous_valid) {
        state->previous_word = previous_word;
        state->previous_word_valid = 1;
    }
    return SB_ENTROPY_OK;
}
