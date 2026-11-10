#include "sb_sdm_flash.h"

#include <stdint.h>
#include <stdio.h>
#include <string.h>

typedef struct {
    unsigned call;
    unsigned fail_call;
    uint16_t commands[8];
    uint32_t arguments[8][2];
    size_t argument_counts[8];
} fake_t;

static fake_t fake;
static unsigned tests_run;
static unsigned tests_failed;

static void expect(int condition, const char *label)
{
    ++tests_run;
    if (!condition) {
        ++tests_failed;
        fprintf(stderr, "FAIL: %s\n", label);
    } else {
        printf("PASS: %s\n", label);
    }
}

static int zero_bytes(const void *memory, size_t length)
{
    const uint8_t *bytes = memory;
    uint8_t combined = 0;
    for (size_t i = 0; i < length; ++i)
        combined |= bytes[i];
    return combined == 0;
}

sb_sdm_mailbox_status_t sb_sdm_mailbox_command(
    sb_sdm_mailbox_t *mailbox, uint16_t command,
    const uint32_t *request_words, size_t request_word_count,
    uint32_t *response_words, size_t response_capacity_words,
    size_t *response_word_count)
{
    unsigned call = fake.call++;
    (void)mailbox;
    fake.commands[call] = command;
    fake.argument_counts[call] = request_word_count;
    for (size_t i = 0; i < request_word_count && i < 2; ++i)
        fake.arguments[call][i] = request_words[i];
    if (response_word_count != NULL)
        *response_word_count = 0;
    if (fake.fail_call != 0 && fake.call == fake.fail_call)
        return SB_SDM_MAILBOX_RESPONSE_ERROR;
    if (command == SB_SDM_QSPI_READ) {
        size_t count = request_words[1];
        if (count > response_capacity_words)
            return SB_SDM_MAILBOX_CAPACITY;
        for (size_t word = 0; word < count; ++word) {
            uint32_t address = request_words[0] + (uint32_t)(word * 4u);
            response_words[word] = address ^ UINT32_C(0xa5a5a5a5);
        }
        *response_word_count = count;
    }
    return SB_SDM_MAILBOX_OK;
}

static void reset_fake(void)
{
    memset(&fake, 0, sizeof fake);
}

int main(void)
{
    sb_sdm_mailbox_t mailbox;
    sb_sdm_flash_t flash;
    uint8_t output[4101];

    memset(&mailbox, 0, sizeof mailbox);
    reset_fake();
    sb_sdm_flash_init(&flash, &mailbox, UINT32_C(0x00100000), 8192u, 0u);
    expect(sb_sdm_flash_open(&flash) == SB_SDM_FLASH_OK && flash.open,
           "QSPI ownership and chip select open successfully");
    expect(fake.call == 2 && fake.commands[0] == SB_SDM_QSPI_OPEN &&
               fake.argument_counts[0] == 0 &&
               fake.commands[1] == SB_SDM_QSPI_SET_CS &&
               fake.argument_counts[1] == 1 && fake.arguments[1][0] == 0,
           "open sequence is byte-exact for chip select zero");

    memset(output, 0, sizeof output);
    expect(sb_sdm_flash_read_exact(&flash, 0, output, sizeof output) ==
               SB_MEDIA_OK,
           "read_exact spans the 4 KiB SDM transfer boundary");
    expect(fake.call == 4 && fake.commands[2] == SB_SDM_QSPI_READ &&
               fake.arguments[2][0] == UINT32_C(0x00100000) &&
               fake.arguments[2][1] == 1024u &&
               fake.commands[3] == SB_SDM_QSPI_READ &&
               fake.arguments[3][0] == UINT32_C(0x00101000) &&
               fake.arguments[3][1] == 2u,
           "read commands carry exact byte address and word count");
    {
        uint32_t first = UINT32_C(0x00100000) ^ UINT32_C(0xa5a5a5a5);
        uint32_t tail0 = UINT32_C(0x00101000) ^ UINT32_C(0xa5a5a5a5);
        uint32_t tail1 = UINT32_C(0x00101004) ^ UINT32_C(0xa5a5a5a5);
        expect(output[0] == (uint8_t)first &&
                   output[4096] == (uint8_t)tail0 &&
                   output[4097] == (uint8_t)(tail0 >> 8) &&
                   output[4098] == (uint8_t)(tail0 >> 16) &&
                   output[4099] == (uint8_t)(tail0 >> 24) &&
                   output[4100] == (uint8_t)tail1,
               "word responses are copied little-endian without overrun");
    }
    expect(sb_sdm_flash_close(&flash) == SB_SDM_FLASH_OK && !flash.open &&
               fake.commands[4] == SB_SDM_QSPI_CLOSE,
           "close relinquishes QSPI ownership");

    memset(output, 0xa5, 16);
    expect(sb_sdm_flash_read_exact(&flash, 0, output, 16) == SB_MEDIA_IO &&
               zero_bytes(output, 16),
           "read while closed fails and wipes destination");
    expect(sb_sdm_flash_open(&flash) == SB_SDM_FLASH_OK,
           "flash can be reopened after a clean close");
    memset(output, 0xa5, 16);
    expect(sb_sdm_flash_read_exact(&flash, 1, output, 16) ==
               SB_MEDIA_BOUNDS && zero_bytes(output, 16),
           "unaligned flash offset is rejected and wiped");
    memset(output, 0xa5, 16);
    expect(sb_sdm_flash_read_exact(&flash, 8184, output, 16) ==
               SB_MEDIA_BOUNDS && zero_bytes(output, 16),
           "slot overflow is rejected before mailbox access");

    reset_fake();
    fake.fail_call = 2;
    sb_sdm_flash_init(&flash, &mailbox, UINT32_C(0x00100000), 8192u, 1u);
    expect(sb_sdm_flash_open(&flash) == SB_SDM_FLASH_MAILBOX && !flash.open &&
               fake.call == 3 && fake.commands[2] == SB_SDM_QSPI_CLOSE,
           "failed chip select rolls back QSPI ownership");

    reset_fake();
    sb_sdm_flash_init(&flash, &mailbox, UINT32_C(0x00100000), 8192u, 0u);
    expect(sb_sdm_flash_open(&flash) == SB_SDM_FLASH_OK,
           "failure-injection flash opens");
    fake.fail_call = 3;
    memset(output, 0xa5, 16);
    expect(sb_sdm_flash_read_exact(&flash, 0, output, 16) == SB_MEDIA_IO &&
               zero_bytes(output, 16) && zero_bytes(flash.scratch,
                                                    sizeof flash.scratch),
           "mailbox read failure atomically wipes output and scratch");

    if (tests_failed != 0) {
        fprintf(stderr, "%u/%u tests failed\n", tests_failed, tests_run);
        return 1;
    }
    printf("ALL sb_sdm_flash TESTS PASSED (%u checks)\n", tests_run);
    return 0;
}
