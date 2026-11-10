#include "sb_entropy.h"

#include <stdio.h>
#include <string.h>

typedef struct {
    uint8_t bytes[64];
    size_t available;
    size_t reported;
    int return_code;
    unsigned calls;
} scripted_provider_t;

static int scripted_read(void *opaque, uint8_t *output, size_t requested,
                         size_t *produced)
{
    scripted_provider_t *script = (scripted_provider_t *)opaque;
    size_t copy_length = script->available < requested ?
                         script->available : requested;

    script->calls++;
    memcpy(output, script->bytes, copy_length);
    *produced = script->reported;
    return script->return_code;
}

static void require(int condition, const char *label)
{
    if (!condition) {
        fprintf(stderr, "FAIL: %s\n", label);
        __builtin_trap();
    }
    printf("PASS: %s\n", label);
}

static int all_bytes_are(const uint8_t *bytes, size_t length, uint8_t value)
{
    for (size_t i = 0; i < length; ++i) {
        if (bytes[i] != value)
            return 0;
    }
    return 1;
}

static void init_script(scripted_provider_t *script, const uint8_t *bytes,
                        size_t length)
{
    memset(script, 0, sizeof *script);
    memcpy(script->bytes, bytes, length);
    script->available = length;
    script->reported = length;
}

int main(void)
{
    static const uint8_t good_bytes[10] = {
        0x10, 0x11, 0x12, 0x13, 0x20,
        0x21, 0x22, 0x23, 0x30, 0x31
    };
    static const uint8_t repeated_words[8] = {
        0x01, 0x02, 0x03, 0x04, 0x01, 0x02, 0x03, 0x04
    };
    static const uint8_t different_word[4] = {0xa1, 0xb2, 0xc3, 0xd4};
    uint8_t output[16];
    scripted_provider_t script;
    sb_entropy_provider_t provider;
    sb_entropy_state_t state;
    sb_entropy_status_t status;

    memset(&state, 0, sizeof state);
    memset(output, 0xa5, sizeof output);
    status = sb_entropy_fill(NULL, &state, output, sizeof output);
    require(status == SB_ENTROPY_ERR_ARGUMENT,
            "missing provider fails closed");
    require(all_bytes_are(output, sizeof output, 0),
            "missing provider wipes the full output");

    init_script(&script, good_bytes, sizeof good_bytes);
    provider.read = scripted_read;
    provider.ctx = &script;
    memset(&state, 0, sizeof state);
    memset(output, 0xa5, sizeof output);
    status = sb_entropy_fill(&provider, &state, output, sizeof good_bytes);
    require(status == SB_ENTROPY_OK, "complete nonzero provider output passes");
    require(memcmp(output, good_bytes, sizeof good_bytes) == 0,
            "successful output is byte exact");
    require(script.calls == 1, "provider is called exactly once");

    init_script(&script, good_bytes, sizeof good_bytes);
    script.return_code = -1;
    memset(&state, 0, sizeof state);
    memset(output, 0xa5, sizeof output);
    status = sb_entropy_fill(&provider, &state, output, sizeof good_bytes);
    require(status == SB_ENTROPY_ERR_PROVIDER, "provider error is propagated");
    require(all_bytes_are(output, sizeof good_bytes, 0),
            "provider error wipes requested output");

    init_script(&script, good_bytes, sizeof good_bytes);
    script.reported = sizeof good_bytes - 1u;
    memset(&state, 0, sizeof state);
    memset(output, 0xa5, sizeof output);
    status = sb_entropy_fill(&provider, &state, output, sizeof good_bytes);
    require(status == SB_ENTROPY_ERR_SHORT_READ, "short output is rejected");
    require(all_bytes_are(output, sizeof good_bytes, 0),
            "short output is wiped");

    memset(script.bytes, 0, sizeof script.bytes);
    script.available = 8;
    script.reported = 8;
    script.return_code = 0;
    script.calls = 0;
    memset(&state, 0, sizeof state);
    memset(output, 0xa5, sizeof output);
    status = sb_entropy_fill(&provider, &state, output, 8);
    require(status == SB_ENTROPY_ERR_HEALTH, "all-zero output fails health check");
    require(state.health_failed && all_bytes_are(output, 8, 0),
            "health failure is sticky and wipes output");

    init_script(&script, repeated_words, sizeof repeated_words);
    memset(&state, 0, sizeof state);
    memset(output, 0xa5, sizeof output);
    status = sb_entropy_fill(&provider, &state, output,
                             sizeof repeated_words);
    require(status == SB_ENTROPY_ERR_HEALTH,
            "adjacent repeated 32-bit words fail health check");
    require(state.health_failed && all_bytes_are(output,
                                                  sizeof repeated_words, 0),
            "repetition failure latches and wipes output");

    init_script(&script, different_word, sizeof different_word);
    memset(&state, 0, sizeof state);
    status = sb_entropy_fill(&provider, &state, output,
                             sizeof different_word);
    require(status == SB_ENTROPY_OK, "first word primes continuous test");
    init_script(&script, different_word, sizeof different_word);
    memset(output, 0xa5, sizeof output);
    status = sb_entropy_fill(&provider, &state, output,
                             sizeof different_word);
    require(status == SB_ENTROPY_ERR_HEALTH,
            "repeated word across calls fails continuous test");
    require(state.health_failed && all_bytes_are(output,
                                                  sizeof different_word, 0),
            "cross-call health failure wipes and latches");

    init_script(&script, good_bytes, sizeof good_bytes);
    memset(output, 0xa5, sizeof output);
    status = sb_entropy_fill(&provider, &state, output, sizeof good_bytes);
    require(status == SB_ENTROPY_ERR_HEALTH && script.calls == 0,
            "latched health failure blocks provider reuse until reset");
    require(all_bytes_are(output, sizeof good_bytes, 0),
            "latched health failure keeps output clear");

    printf("ALL sb_entropy TESTS PASSED\n");
    return 0;
}
