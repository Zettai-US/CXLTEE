#include "sb_sdm_spdm_transport.h"

#include <stdio.h>
#include <string.h>

#define ARRAY_SIZE(a) (sizeof(a) / sizeof((a)[0]))

typedef struct {
    uint32_t response[256];
    uint8_t flags[256];
    size_t response_count;
    size_t response_index;
    uint32_t writes[256];
    uint32_t write_offsets[256];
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

static uint32_t fake_read32(void *opaque, uint32_t offset)
{
    fake_mailbox_t *fake = opaque;

    if (offset == SB_SDM_MBOX_COMMAND_SPACE)
        return 1u;
    if (offset == SB_SDM_MBOX_RESPONSE_FILL) {
        size_t remaining;
        if (fake->response_index >= fake->response_count)
            return 0u;
        remaining = fake->response_count - fake->response_index;
        return ((uint32_t)remaining << 2) |
               fake->flags[fake->response_index];
    }
    if (offset == SB_SDM_MBOX_RESPONSE_DATA) {
        if (fake->response_index >= fake->response_count)
            return 0u;
        return fake->response[fake->response_index++];
    }
    return 0u;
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

static uint32_t response_header(uint8_t job, size_t words, unsigned error)
{
    return ((uint32_t)(job & 0x0fu) << 24) |
           ((uint32_t)(words & 0x7ffu) << 12) |
           (error & 0x7ffu);
}

static void set_response(fake_mailbox_t *fake, const uint8_t *bytes,
                         size_t byte_count, unsigned error)
{
    size_t words = byte_count / 4u;

    memset(fake, 0, sizeof *fake);
    require(byte_count % 4u == 0u, "test response is word aligned");
    fake->response[0] = response_header(0x0fu, words, error);
    fake->flags[0] = 1u | (words == 0u ? 2u : 0u);
    for (size_t i = 0; i < words; i++) {
        size_t base = i * 4u;
        fake->response[i + 1u] = (uint32_t)bytes[base] |
                                 ((uint32_t)bytes[base + 1u] << 8) |
                                 ((uint32_t)bytes[base + 2u] << 16) |
                                 ((uint32_t)bytes[base + 3u] << 24);
        fake->flags[i + 1u] = i + 1u == words ? 2u : 0u;
    }
    fake->response_count = words + 1u;
}

static int bytes_are(const uint8_t *bytes, size_t count, uint8_t value)
{
    for (size_t i = 0; i < count; i++) {
        if (bytes[i] != value)
            return 0;
    }
    return 1;
}

static void prepend_busy(fake_mailbox_t *fake, unsigned count)
{
    memmove(fake->response + count, fake->response,
            fake->response_count * sizeof fake->response[0]);
    memmove(fake->flags + count, fake->flags, fake->response_count);
    for (unsigned i = 0; i < count; ++i) {
        fake->response[i] = response_header((uint8_t)((14u + i) % 15u + 1u), 0u, 0x1ffu);
        fake->flags[i] = 3u;
    }
    if (fake->response_count)
        fake->response[count] = (fake->response[count] & 0x00ffffffu) |
            ((uint32_t)((14u + count) % 15u + 1u) << 24);
    fake->response_count += count;
}

static int cancel_after_rejection(void *opaque)
{
    return ((fake_mailbox_t *)opaque)->response_index != 0u;
}

int main(void)
{
    static const uint8_t get_version[] = {0x10, 0x84, 0x00, 0x00};
    static const uint8_t version_response[] = {
        0x00, 0x01, 0x03, 0x05, 0x10, 0x04, 0x00, 0x00
    };
    static const uint8_t padded_response[] = {
        0x00, 0x01, 0x03, 0x05,
        0x12, 0x61, 0x00, 0x00, 0xaa, 0x00, 0x00, 0x00
    };
    static const uint8_t wrong_type_response[] = {
        0x00, 0x01, 0x03, 0x06, 0x10, 0x04, 0x00, 0x00
    };
    sb_sdm_spdm_transport_t transport;
    sb_sdm_mailbox_t mailbox;
    fake_mailbox_t fake;
    uint8_t output[16];
    size_t output_length;
    sb_sdm_spdm_status_t status;

    set_response(&fake, version_response, sizeof version_response, 0u);
    sb_sdm_mailbox_init(&mailbox, fake_read32, fake_write32, &fake,
                        8u, 0x0fu);
    sb_sdm_spdm_transport_init(&transport, &mailbox);
    memset(output, 0xa5, sizeof output);
    output_length = sizeof output;
    status = sb_sdm_spdm_send_recv(&transport, get_version,
                                   sizeof get_version, output,
                                   &output_length);
    require(status == SB_SDM_SPDM_OK && output_length == 4u,
            "GET_VERSION response is unwrapped");
    require(memcmp(output, version_response + 4u, output_length) == 0,
            "raw SPDM response is byte exact");
    require(fake.write_count == 3u &&
            fake.write_offsets[0] == SB_SDM_MBOX_COMMAND_DATA &&
            fake.write_offsets[1] == SB_SDM_MBOX_COMMAND_DATA &&
            fake.write_offsets[2] == SB_SDM_MBOX_COMMAND_EOP,
            "MCTP request is a two-word command 0x194 payload");
    require(fake.writes[0] == 0x0f002194u &&
            fake.writes[1] == 0x05130100u &&
            fake.writes[2] == 0x00008410u,
            "outbound GET_VERSION matches the official Altera fixture");

    set_response(&fake, padded_response, sizeof padded_response, 0u);
    sb_sdm_mailbox_init(&mailbox, fake_read32, fake_write32, &fake,
                        8u, 0x0fu);
    sb_sdm_spdm_transport_init(&transport, &mailbox);
    memset(output, 0xa5, sizeof output);
    output_length = sizeof output;
    status = sb_sdm_spdm_send_recv(&transport, get_version,
                                   sizeof get_version, output,
                                   &output_length);
    require(status == SB_SDM_SPDM_OK && output_length == 8u &&
            memcmp(output, padded_response + 4u, 8u) == 0,
            "word-rounded SDM padding is preserved for the SPDM parser");

    set_response(&fake, wrong_type_response,
                 sizeof wrong_type_response, 0u);
    sb_sdm_mailbox_init(&mailbox, fake_read32, fake_write32, &fake,
                        8u, 0x0fu);
    sb_sdm_spdm_transport_init(&transport, &mailbox);
    memset(output, 0xa5, sizeof output);
    output_length = sizeof output;
    status = sb_sdm_spdm_send_recv(&transport, get_version,
                                   sizeof get_version, output,
                                   &output_length);
    require(status == SB_SDM_SPDM_FRAMING && output_length == 0u &&
            bytes_are(output, sizeof output, 0u),
            "secure-MCTP response on the unsecured transport fails closed");

    set_response(&fake, version_response, sizeof version_response, 7u);
    sb_sdm_mailbox_init(&mailbox, fake_read32, fake_write32, &fake,
                        8u, 0x0fu);
    sb_sdm_spdm_transport_init(&transport, &mailbox);
    memset(output, 0xa5, sizeof output);
    output_length = sizeof output;
    status = sb_sdm_spdm_send_recv(&transport, get_version,
                                   sizeof get_version, output,
                                   &output_length);
    require(status == SB_SDM_SPDM_MAILBOX && output_length == 0u &&
            bytes_are(output, sizeof output, 0u),
            "SDM command error is not exposed as an SPDM response");

    set_response(&fake, version_response, sizeof version_response, 0u);
    sb_sdm_mailbox_init(&mailbox, fake_read32, fake_write32, &fake,
                        8u, 0x0fu);
    sb_sdm_spdm_transport_init(&transport, &mailbox);
    memset(output, 0xa5, sizeof output);
    output_length = 2u;
    status = sb_sdm_spdm_send_recv(&transport, get_version,
                                   sizeof get_version, output,
                                   &output_length);
    require(status == SB_SDM_SPDM_CAPACITY && output_length == 0u &&
            output[0] == 0u && output[1] == 0u,
            "short response buffer fails closed");

    output_length = sizeof output;
    status = sb_sdm_spdm_send_recv(&transport, NULL, 0u, output,
                                   &output_length);
    require(status == SB_SDM_SPDM_ARGUMENT && output_length == 0u,
            "empty SPDM request is rejected");

    for (unsigned busy = 1; busy <= 63; busy += 62) {
        set_response(&fake, version_response, sizeof version_response, 0u);
        prepend_busy(&fake, busy);
        sb_sdm_mailbox_init(&mailbox, fake_read32, fake_write32, &fake, 8u, 0x0fu);
        sb_sdm_spdm_transport_init(&transport, &mailbox);
        output_length = sizeof output;
        status = sb_sdm_spdm_send_recv(&transport, get_version, sizeof get_version,
                                       output, &output_length);
        require(status == SB_SDM_SPDM_OK && output_length == 4u &&
                !memcmp(output, version_response + 4u, 4u) &&
                fake.write_count == 3u * (busy + 1u),
                "complete empty busy rejection retries with fresh job IDs, including wrap");
        require(mailbox.first_error_code == 0u && mailbox.first_error_command == 0u,
                "recovered busy does not leave a false fatal diagnostic");
    }

    memset(&fake, 0, sizeof fake);
    prepend_busy(&fake, 64u);
    sb_sdm_mailbox_init(&mailbox, fake_read32, fake_write32, &fake, 8u, 0x0fu);
    sb_sdm_spdm_transport_init(&transport, &mailbox);
    memset(output, 0xa5, sizeof output);output_length = sizeof output;
    status = sb_sdm_spdm_send_recv(&transport, get_version, sizeof get_version, output, &output_length);
    require(status == SB_SDM_SPDM_MAILBOX && output_length == 0u &&
            bytes_are(output, sizeof output, 0u) && fake.write_count == 192u &&
            mailbox.first_error_command == 0x194u && mailbox.first_error_code == 0x1ffu,
            "permanent busy is bounded and preserves the failing command");

    for (unsigned failure = 0; failure < 5; ++failure) {
        set_response(&fake, version_response, sizeof version_response, 0x1ffu);
        if (failure != 0u) {
            memset(&fake, 0, sizeof fake);prepend_busy(&fake, 1u);
            if (failure == 1u) fake.response[0] = response_header(14u, 0u, 0x1ffu);
            if (failure == 2u) fake.flags[0] = 2u;
            if (failure == 3u) fake.response_count = 0u;
        }
        sb_sdm_mailbox_init(&mailbox, fake_read32, fake_write32, &fake, 8u, 0x0fu);
        if (failure == 4u) sb_sdm_mailbox_set_cancel(&mailbox, cancel_after_rejection, &fake);
        sb_sdm_spdm_transport_init(&transport, &mailbox);
        memset(output, 0xa5, sizeof output);output_length = sizeof output;
        status = sb_sdm_spdm_send_recv(&transport, get_version, sizeof get_version, output, &output_length);
        require(status == SB_SDM_SPDM_MAILBOX && output_length == 0u &&
                bytes_are(output, sizeof output, 0u) && fake.write_count == 3u,
                "data-bearing busy, wrong job, malformed frame, timeout and cancellation never resubmit");
    }

    printf("ALL sb_sdm_spdm_transport TESTS PASSED\n");
    return 0;
}
