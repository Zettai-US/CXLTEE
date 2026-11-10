#include "sb_sdm_mailbox.h"

#include <stdio.h>
#include <string.h>

#define ARRAY_SIZE(a) (sizeof(a) / sizeof((a)[0]))

typedef struct {
    uint32_t response[32];
    uint8_t flags[32];
    size_t response_count;
    size_t response_index;
    uint32_t writes[16];
    uint32_t write_offsets[16];
    size_t write_count;
    unsigned command_space_delay;
    unsigned command_space_reads;
} fake_mailbox_t;

static void require(int condition, const char *label)
{
    if (!condition) {
        fprintf(stderr, "FAIL: %s\n", label);
        __builtin_trap();
    }
    printf("PASS: %s\n", label);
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
        return ((uint32_t)remaining << 2) | fake->flags[fake->response_index];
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
    if (fake->write_count < ARRAY_SIZE(fake->writes)) {
        fake->write_offsets[fake->write_count] = offset;
        fake->writes[fake->write_count] = value;
    }
    fake->write_count++;
}

static uint32_t header(uint8_t job, unsigned words, unsigned error)
{
    return ((uint32_t)(job & 0x0fu) << 24) |
           ((uint32_t)(words & 0x7ffu) << 12) |
           (error & 0x7ffu);
}

static void response_packet(fake_mailbox_t *fake, uint8_t job,
                            const uint32_t *words, size_t count,
                            unsigned error)
{
    memset(fake, 0, sizeof *fake);
    fake->response[0] = header(job, (unsigned)count, error);
    fake->flags[0] = 1u | (count == 0 ? 2u : 0u);
    for (size_t i = 0; i < count; i++) {
        fake->response[i + 1u] = words[i];
        fake->flags[i + 1u] = i + 1u == count ? 2u : 0u;
    }
    fake->response_count = count + 1u;
}

static void init(sb_sdm_mailbox_t *mailbox, fake_mailbox_t *fake,
                 uint32_t max_polls)
{
    sb_sdm_mailbox_init(mailbox, fake_read32, fake_write32, fake,
                        max_polls, 0x0fu);
}

static int words_are(const uint32_t *words, size_t count, uint32_t value)
{
    for (size_t i = 0; i < count; i++) {
        if (words[i] != value)
            return 0;
    }
    return 1;
}

int main(void)
{
    static const uint32_t request[2] = {0x04030201u, 0x08070605u};
    static const uint32_t response[3] = {
        0x44332211u, 0x88776655u, 0xccbbaa99u
    };
    sb_sdm_mailbox_t mailbox;
    fake_mailbox_t fake;
    uint32_t output[4];
    size_t output_count;
    sb_sdm_mailbox_status_t status;

    response_packet(&fake, 0x0f, response, ARRAY_SIZE(response), 0);
    init(&mailbox, &fake, 8);
    memset(output, 0xa5, sizeof output);
    output_count = 99;
    status = sb_sdm_mailbox_command(&mailbox, 0x194, request, 2,
                                    output, ARRAY_SIZE(output), &output_count);
    require(status == SB_SDM_MAILBOX_OK && output_count == 3,
            "direct command returns its exact response length");
    require(memcmp(output, response, sizeof response) == 0,
            "direct command response is word exact");
    require(fake.write_count == 3 &&
            fake.write_offsets[0] == SB_SDM_MBOX_COMMAND_DATA &&
            fake.write_offsets[1] == SB_SDM_MBOX_COMMAND_DATA &&
            fake.write_offsets[2] == SB_SDM_MBOX_COMMAND_EOP,
            "header and non-final arguments use DATA; final argument uses EOP");
    require(fake.writes[0] == 0x0f002194u &&
            fake.writes[1] == request[0] && fake.writes[2] == request[1],
            "MCTP command header and arguments are byte exact");

    response_packet(&fake, 0x0f, NULL, 0, 0);
    init(&mailbox, &fake, 8);
    status = sb_sdm_mailbox_command_mode(
        &mailbox, 0x0a5u, SB_SDM_MAILBOX_INDIRECT,
        request, ARRAY_SIZE(request), NULL, 0u, &output_count);
    require(status == SB_SDM_MAILBOX_OK && output_count == 0u &&
            fake.writes[0] == 0x0f0028a5u,
            "indirect command sets exactly header bit 11");

    response_packet(&fake, 0x0f, NULL, 0, 0);
    init(&mailbox, &fake, 8);
    status = sb_sdm_mailbox_command_mode(
        &mailbox, 0x0a5u, (sb_sdm_mailbox_mode_t)2,
        request, ARRAY_SIZE(request), NULL, 0u, &output_count);
    require(status == SB_SDM_MAILBOX_ARGUMENT && fake.write_count == 0u,
            "unknown mailbox mode fails before command submission");

    response_packet(&fake, 0x0f, NULL, 0, 7);
    init(&mailbox, &fake, 8);
    memset(output, 0xa5, sizeof output);
    output_count = 99;
    status = sb_sdm_mailbox_command(&mailbox, 0x194, NULL, 0,
                                    output, ARRAY_SIZE(output), &output_count);
    require(status == SB_SDM_MAILBOX_RESPONSE_ERROR && output_count == 0 &&
            words_are(output, ARRAY_SIZE(output), 0),
            "SDM error response fails closed and clears output");
    require(fake.write_count == 1 &&
            fake.write_offsets[0] == SB_SDM_MBOX_COMMAND_EOP,
            "zero-argument header is submitted through EOP");

    response_packet(&fake, 0x0e, response, ARRAY_SIZE(response), 0);
    init(&mailbox, &fake, 8);
    memset(output, 0xa5, sizeof output);
    status = sb_sdm_mailbox_command(&mailbox, 0x194, NULL, 0,
                                    output, ARRAY_SIZE(output), &output_count);
    require(status == SB_SDM_MAILBOX_WRONG_JOB && output_count == 0 &&
            fake.response_index == fake.response_count,
            "wrong-job response is drained and rejected");

    response_packet(&fake, 0x0f, response, ARRAY_SIZE(response), 0);
    init(&mailbox, &fake, 8);
    memset(output, 0xa5, sizeof output);
    status = sb_sdm_mailbox_command(&mailbox, 0x194, NULL, 0,
                                    output, 2, &output_count);
    require(status == SB_SDM_MAILBOX_CAPACITY && output_count == 0 &&
            output[0] == 0 && output[1] == 0 &&
            fake.response_index == fake.response_count,
            "oversized response is drained without partial delivery");

    memset(&fake, 0, sizeof fake);
    fake.command_space_delay = 4;
    init(&mailbox, &fake, 3);
    memset(output, 0xa5, sizeof output);
    status = sb_sdm_mailbox_command(&mailbox, 0x194, NULL, 0,
                                    output, ARRAY_SIZE(output), &output_count);
    require(status == SB_SDM_MAILBOX_TIMEOUT && output_count == 0 &&
            fake.write_count == 0 && words_are(output, ARRAY_SIZE(output), 0),
            "command-space timeout submits nothing and clears output");

    response_packet(&fake, 0x0f, response, ARRAY_SIZE(response), 0);
    fake.flags[2] = 2u;
    init(&mailbox, &fake, 8);
    memset(output, 0xa5, sizeof output);
    status = sb_sdm_mailbox_command(&mailbox, 0x194, NULL, 0,
                                    output, ARRAY_SIZE(output), &output_count);
    require(status == SB_SDM_MAILBOX_FRAMING && output_count == 0 &&
            words_are(output, ARRAY_SIZE(output), 0),
            "early EOP is rejected without partial delivery");

    status = sb_sdm_mailbox_command(&mailbox, 0x800, NULL, 0,
                                    output, ARRAY_SIZE(output), &output_count);
    require(status == SB_SDM_MAILBOX_ARGUMENT,
            "command outside the 11-bit mailbox field is rejected");

    response_packet(&fake, 0x0f, NULL, 0, 0x85);
    init(&mailbox, &fake, 8);
    status = sb_sdm_mailbox_command(&mailbox, 0x194, NULL, 0,
                                    output, ARRAY_SIZE(output), &output_count);
    require(status == SB_SDM_MAILBOX_RESPONSE_ERROR &&
            mailbox.first_error_code == 0x85 &&
            mailbox.first_error_command == 0x194,
            "matched SDM error records public code and command only");
    response_packet(&fake, 1, NULL, 0, 0);
    status = sb_sdm_mailbox_command(&mailbox, 0xa1, NULL, 0,
                                    output, ARRAY_SIZE(output), &output_count);
    require(status == SB_SDM_MAILBOX_OK && mailbox.last_command == 0xa1 &&
            mailbox.first_error_code == 0x85 && mailbox.first_error_command == 0x194,
            "cleanup command cannot erase first SDM error");
    response_packet(&fake, 0xe, NULL, 0, 0x500);
    init(&mailbox, &fake, 8);
    (void)sb_sdm_mailbox_command(&mailbox, 0x181, NULL, 0,
                                output, ARRAY_SIZE(output), &output_count);
    require(mailbox.first_error_code == 0 && mailbox.first_error_command == 0,
            "unrelated-job error is not attributed to requested command");
    response_packet(&fake, 0xf, NULL, 0, 0x500);
    fake.flags[0] = 2;
    init(&mailbox, &fake, 8);
    (void)sb_sdm_mailbox_command(&mailbox, 0x181, NULL, 0,
                                output, ARRAY_SIZE(output), &output_count);
    require(mailbox.first_error_code == 0,
            "malformed response cannot supply an SDM diagnostic code");

    printf("ALL sb_sdm_mailbox TESTS PASSED\n");
    return 0;
}
