#include "sb_sdm_rng.h"

#include <stdio.h>
#include <string.h>

#define ARRAY_SIZE(a) (sizeof(a) / sizeof((a)[0]))

typedef struct {
    uint32_t response[64];
    uint8_t response_flags[64];
    size_t response_count;
    size_t response_index;
    unsigned command_space_delay;
    unsigned command_space_reads;
    uint32_t write_offset[8];
    uint32_t write_value[8];
    size_t write_count;
} fake_mailbox_t;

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
    for (size_t i = 0; i < length; i++) {
        if (bytes[i] != value)
            return 0;
    }
    return 1;
}

static uint32_t fake_read32(void *opaque, uint32_t offset)
{
    fake_mailbox_t *fake = opaque;

    if (offset == SB_SDM_MBOX_COMMAND_SPACE) {
        fake->command_space_reads++;
        return fake->command_space_reads > fake->command_space_delay ? 1u : 0u;
    }
    if (offset == SB_SDM_MBOX_RESPONSE_FILL) {
        size_t remaining;
        if (fake->response_index >= fake->response_count)
            return 0;
        remaining = fake->response_count - fake->response_index;
        return ((uint32_t)remaining << 2) |
               fake->response_flags[fake->response_index];
    }
    if (offset == SB_SDM_MBOX_RESPONSE_DATA) {
        if (fake->response_index >= fake->response_count)
            return 0;
        return fake->response[fake->response_index++];
    }
    return 0;
}

static void fake_write32(void *opaque, uint32_t offset, uint32_t value)
{
    fake_mailbox_t *fake = opaque;
    if (fake->write_count < ARRAY_SIZE(fake->write_value)) {
        fake->write_offset[fake->write_count] = offset;
        fake->write_value[fake->write_count] = value;
    }
    fake->write_count++;
}

static uint32_t response_header(uint8_t job_id, unsigned words,
                                unsigned error)
{
    return ((uint32_t)(job_id & 0x0fu) << 24) |
           ((uint32_t)(words & 0x7ffu) << 12) |
           (uint32_t)(error & 0x7ffu);
}

static void append_packet(fake_mailbox_t *fake, uint8_t job_id,
                          const uint32_t words[SB_SDM_RNG_WORDS])
{
    size_t base = fake->response_count;
    fake->response[base] = response_header(job_id, SB_SDM_RNG_WORDS, 0);
    fake->response_flags[base] = 1u; /* SOP */
    for (size_t i = 0; i < SB_SDM_RNG_WORDS; i++) {
        fake->response[base + 1u + i] = words[i];
        fake->response_flags[base + 1u + i] =
            i + 1u == SB_SDM_RNG_WORDS ? 2u : 0u; /* EOP only on last */
    }
    fake->response_count += 1u + SB_SDM_RNG_WORDS;
}

static void init_rng(sb_sdm_rng_t *rng, fake_mailbox_t *fake,
                     uint32_t max_polls)
{
    memset(fake, 0, sizeof *fake);
    sb_sdm_rng_init(rng, fake_read32, fake_write32, fake, max_polls, 0x0fu);
}

int main(void)
{
    static const uint32_t words_a[SB_SDM_RNG_WORDS] = {
        0x03020100u, 0x07060504u, 0x0b0a0908u, 0x0f0e0d0cu,
        0x13121110u, 0x17161514u, 0x1b1a1918u, 0x1f1e1d1cu
    };
    static const uint32_t words_b[SB_SDM_RNG_WORDS] = {
        0x83828180u, 0x87868584u, 0x8b8a8988u, 0x8f8e8d8cu,
        0x93929190u, 0x97969594u, 0x9b9a9998u, 0x9f9e9d9cu
    };
    sb_sdm_rng_t rng;
    fake_mailbox_t fake;
    uint8_t output[48];
    size_t produced;
    int rc;

    init_rng(&rng, &fake, 8);
    fake.command_space_delay = 2;
    append_packet(&fake, 0x0f, words_a);
    memset(output, 0xa5, sizeof output);
    produced = 99;
    rc = sb_sdm_rng_read(&rng, output, 32, &produced);
    require(rc == 0 && produced == 32, "exact 32-byte SDM RNG response passes");
    {
        int bytes_match = 1;
        for (size_t i = 0; i < 32; i++)
            bytes_match &= output[i] == (uint8_t)i;
        require(bytes_match, "SDM words are emitted little-endian");
    }
    require(fake.write_count == 1 &&
            fake.write_offset[0] == SB_SDM_MBOX_COMMAND_EOP,
            "zero-argument command is a single EOP write");
    require(fake.write_value[0] == 0x0f000080u,
            "FCS random command header is byte exact");
    require(fake.command_space_reads == 3,
            "command-space polling waits until capacity exists");

    init_rng(&rng, &fake, 8);
    append_packet(&fake, 0x0f, words_a);
    append_packet(&fake, 0x01, words_b);
    memset(output, 0xa5, sizeof output);
    rc = sb_sdm_rng_read(&rng, output, 40, &produced);
    require(rc == 0 && produced == 40, "requests larger than one response are chunked");
    require(output[0] == 0x00 && output[31] == 0x1f &&
            output[32] == 0x80 && output[39] == 0x87,
            "chunked output is byte exact without exposing surplus bytes");
    require(fake.write_count == 2 && fake.write_value[0] == 0x0f000080u &&
            fake.write_value[1] == 0x01000080u,
            "job IDs roll from fifteen to one across commands");

    init_rng(&rng, &fake, 3);
    fake.command_space_delay = 4;
    memset(output, 0xa5, 16);
    produced = 99;
    rc = sb_sdm_rng_read(&rng, output, 16, &produced);
    require(rc != 0 && produced == 0 && all_bytes_are(output, 16, 0),
            "command-space timeout fails atomically");
    require(fake.write_count == 0, "timeout never submits a command");

    init_rng(&rng, &fake, 3);
    memset(output, 0xa5, 16);
    produced = 99;
    rc = sb_sdm_rng_read(&rng, output, 16, &produced);
    require(rc != 0 && produced == 0 && all_bytes_are(output, 16, 0),
            "response timeout fails atomically");

    init_rng(&rng, &fake, 8);
    fake.response[0] = response_header(0x0f, 0, 5);
    fake.response_flags[0] = 3u;
    fake.response_count = 1;
    memset(output, 0xa5, 16);
    rc = sb_sdm_rng_read(&rng, output, 16, &produced);
    require(rc != 0 && produced == 0 && all_bytes_are(output, 16, 0),
            "SDM error response is rejected and wiped");

    init_rng(&rng, &fake, 8);
    append_packet(&fake, 0x0e, words_a);
    memset(output, 0xa5, 16);
    rc = sb_sdm_rng_read(&rng, output, 16, &produced);
    require(rc != 0 && produced == 0 && all_bytes_are(output, 16, 0),
            "mismatched response job ID is rejected");

    init_rng(&rng, &fake, 8);
    append_packet(&fake, 0x0f, words_a);
    fake.response[0] = response_header(0x0f, 7, 0);
    memset(output, 0xa5, 16);
    rc = sb_sdm_rng_read(&rng, output, 16, &produced);
    require(rc != 0 && produced == 0 && all_bytes_are(output, 16, 0),
            "short random response length is rejected");

    init_rng(&rng, &fake, 8);
    append_packet(&fake, 0x0f, words_a);
    fake.response_flags[0] = 0u;
    memset(output, 0xa5, 16);
    rc = sb_sdm_rng_read(&rng, output, 16, &produced);
    require(rc != 0 && produced == 0 && all_bytes_are(output, 16, 0),
            "response missing SOP is rejected");

    init_rng(&rng, &fake, 8);
    append_packet(&fake, 0x0f, words_a);
    fake.response_flags[4] = 2u;
    memset(output, 0xa5, 16);
    rc = sb_sdm_rng_read(&rng, output, 16, &produced);
    require(rc != 0 && produced == 0 && all_bytes_are(output, 16, 0),
            "early response EOP is rejected");

    init_rng(&rng, &fake, 8);
    append_packet(&fake, 0x0f, words_a);
    fake.response_flags[8] = 0u;
    memset(output, 0xa5, 16);
    rc = sb_sdm_rng_read(&rng, output, 16, &produced);
    require(rc != 0 && produced == 0 && all_bytes_are(output, 16, 0),
            "missing final response EOP is rejected");

    printf("ALL sb_sdm_rng TESTS PASSED\n");
    return 0;
}
