#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "sb_cc_platform.h"

typedef struct {
    uint64_t attest_words[SB_ATTEST_MAX_MESSAGE / 8u];
    uint32_t attest_tx_len;
    int response_pending;
    uint32_t trust_words[8];
    uint32_t kdf_words[8];
    uint32_t key_status;
    uint32_t kdf_status;
    uint32_t generation;
    uint32_t last_key_command;
    uint8_t installed_key[32];
    uint8_t seeded_emk[32];
    uint64_t time_ms;
    uint32_t sdm_response[9];
    size_t sdm_response_index;
    uint32_t sdm_command;
} mock_t;

static uint64_t attest_read64(void *opaque, uint32_t offset)
{
    mock_t *mock = opaque;
    if (offset == SB_ATTEST_STATUS)
        return mock->response_pending ? SB_ATTEST_STATUS_H2D_PENDING : 0;
    if (offset == SB_ATTEST_RX_LEN)
        return 3;
    if (offset == SB_ATTEST_RX_OFFSET)
        return 0;
    if (offset == SB_ATTEST_RX_TOTAL)
        return 3;
    if (offset == SB_ATTEST_RX_FLAGS)
        return SB_ATTEST_FRAME_FIRST | SB_ATTEST_FRAME_LAST;
    if (offset == 0)
        return UINT64_C(0x0000000000ccbbaa);
    return 0;
}

static void attest_write64(void *opaque, uint32_t offset, uint64_t value)
{
    mock_t *mock = opaque;
    if (offset < SB_ATTEST_FRAME_BYTES)
        mock->attest_words[offset / 8u] = value;
    else if (offset == SB_ATTEST_TX_LEN)
        mock->attest_tx_len = (uint32_t)value;
    else if (offset == SB_ATTEST_TX_SUBMIT)
        mock->response_pending = 1;
    else if (offset == SB_ATTEST_RX_CONSUME)
        mock->response_pending = 0;
}

static uint32_t sdm_read32(void *opaque, uint32_t offset)
{
    mock_t *mock = opaque;
    if (offset == SB_SDM_MBOX_COMMAND_SPACE)
        return 1;
    if (offset == SB_SDM_MBOX_RESPONSE_FILL) {
        if (mock->sdm_response_index >= 9)
            return 0;
        return (uint32_t)(9 - mock->sdm_response_index) << 2 |
               (mock->sdm_response_index == 0 ? 1u : 0u) |
               (mock->sdm_response_index == 8 ? 2u : 0u);
    }
    if (offset == SB_SDM_MBOX_RESPONSE_DATA)
        return mock->sdm_response[mock->sdm_response_index++];
    return 0;
}

static void sdm_write32(void *opaque, uint32_t offset, uint32_t value)
{
    mock_t *mock = opaque;
    if (offset == SB_SDM_MBOX_COMMAND_EOP)
        mock->sdm_command = value;
}

static uint32_t trust_read32(void *opaque, uint32_t offset)
{
    mock_t *mock = opaque;
    if (offset == SB_TRUST_KEY_STATUS)
        return mock->key_status;
    if (offset == SB_TRUST_KDF_STATUS)
        return mock->kdf_status;
    if (offset == SB_TRUST_KDF_GENERATION)
        return mock->generation;
    return 0;
}

static void words_to_bytes(uint8_t output[32], const uint32_t words[8])
{
    for (unsigned i = 0; i < 8; i++) {
        output[i * 4u] = (uint8_t)(words[i] >> 24);
        output[i * 4u + 1u] = (uint8_t)(words[i] >> 16);
        output[i * 4u + 2u] = (uint8_t)(words[i] >> 8);
        output[i * 4u + 3u] = (uint8_t)words[i];
    }
}

static void trust_write32(void *opaque, uint32_t offset, uint32_t value)
{
    mock_t *mock = opaque;
    if (offset >= SB_TRUST_KEY_WORD0 &&
        offset < SB_TRUST_KEY_WORD0 + SB_TRUST_KEY_WORDS * 4u) {
        mock->trust_words[(offset - SB_TRUST_KEY_WORD0) / 4u] = value;
    } else if (offset == SB_TRUST_KEY_COMMAND) {
        mock->last_key_command = value;
        words_to_bytes(mock->installed_key, mock->trust_words);
        memset(mock->trust_words, 0, sizeof mock->trust_words);
        mock->key_status = SB_TRUST_KEY_STATUS_INSTALL_DONE;
    } else if (offset >= SB_TRUST_KDF_EMK_WORD0 &&
               offset < SB_TRUST_KDF_EMK_WORD0 +
                        SB_TRUST_KDF_EMK_WORDS * 4u) {
        mock->kdf_words[(offset - SB_TRUST_KDF_EMK_WORD0) / 4u] = value;
    } else if (offset == SB_TRUST_KDF_COMMAND) {
        if ((value & SB_TRUST_KDF_SEED) != 0u) {
            words_to_bytes(mock->seeded_emk, mock->kdf_words);
            memset(mock->kdf_words, 0, sizeof mock->kdf_words);
            mock->kdf_status = SB_TRUST_KDF_STATUS_SEEDED |
                               SB_TRUST_KDF_STATUS_DONE |
                               SB_TRUST_KDF_STATUS_SEED_DONE;
        } else if ((value & SB_TRUST_KDF_DERIVE) != 0u) {
            mock->generation++;
            mock->kdf_status = SB_TRUST_KDF_STATUS_SEEDED |
                               SB_TRUST_KDF_STATUS_DONE |
                               SB_TRUST_KDF_STATUS_DERIVE_DONE;
        } else if ((value & SB_TRUST_KDF_CLEAR_ERROR) != 0u) {
            mock->kdf_status &= ~SB_TRUST_KDF_STATUS_ERROR;
        }
    }
}

static uint64_t now_ms(void *opaque)
{
    mock_t *mock = opaque;
    return ++mock->time_ms;
}

static int bytes_equal(const uint8_t *a, const uint8_t *b, size_t length)
{
    return memcmp(a, b, length) == 0;
}

int main(void)
{
    mock_t mock;
    sb_attestation_transport_t transport;
    sb_cc_platform_ctx_t ctx;
    cc_platform_t platform;
    uint8_t expected[32];
    memset(&mock, 0, sizeof mock);
    memset(&transport, 0, sizeof transport);
    memset(&ctx, 0, sizeof ctx);
    memset(&platform, 0, sizeof platform);
    for (unsigned i = 0; i < sizeof expected; i++) expected[i] = (uint8_t)i;

    transport.read64 = attest_read64;
    transport.write64 = attest_write64;
    transport.ctx = &mock;
    transport.max_polls = 8;
    ctx.attestation = &transport;
    mock.sdm_response[0] = 0x0f008000u;
    for (unsigned i = 0; i < 8; i++)
        mock.sdm_response[i + 1u] = 0x04030201u + 0x04040404u * i;
    sb_cc_platform_set_sdm_rng(&ctx, sdm_read32, sdm_write32, &mock, 8);
    ctx.trust_read32 = trust_read32;
    ctx.trust_write32 = trust_write32;
    ctx.trust_ctx = &mock;
    ctx.max_polls = 8;
    ctx.now_ms = now_ms;
    ctx.now_ctx = &mock;

    if (sb_cc_platform_bind(&platform, &ctx) != CC_OK)
        return 1;
    if (platform.send_recv == NULL || platform.random == NULL ||
        platform.key_install == NULL || platform.kdf_seed == NULL ||
        platform.kdf_derive == NULL || platform.now_ms == NULL ||
        platform.sign != NULL || platform.ctx != &ctx)
        return 2;

    {
        const uint8_t request[] = {1, 2, 3, 4, 5};
        uint8_t response[4096];
        size_t response_len = sizeof response;
        if (platform.send_recv(platform.ctx, request, sizeof request,
                               response, &response_len) != CC_OK ||
            response_len != 3 || response[0] != 0xaa ||
            response[1] != 0xbb || response[2] != 0xcc ||
            mock.attest_tx_len != sizeof request)
            return 3;
    }

    {
        uint8_t random[16];
        if (platform.random(platform.ctx, random, sizeof random) != CC_OK ||
            random[0] != 1 || random[15] != 16 ||
            mock.sdm_command != 0x0f000080u)
            return 4;
    }

    if (platform.key_install(platform.ctx, SB_CC_SLOT_H2D_ACTIVE,
                             expected, sizeof expected) != CC_OK ||
        !bytes_equal(mock.installed_key, expected, sizeof expected) ||
        mock.last_key_command != SB_TRUST_KEY_INSTALL)
        return 5;
    if (platform.key_install(platform.ctx, SB_CC_SLOT_D2H_NEXT,
                             expected, sizeof expected) != CC_OK ||
        mock.last_key_command != (SB_TRUST_KEY_INSTALL |
                                  SB_TRUST_KEY_DIRECTION_RX |
                                  SB_TRUST_KEY_NEXT))
        return 6;
    if (platform.key_install(platform.ctx, SB_CC_SLOT_PRODUCER_ACTIVE,
                             expected, sizeof expected) != CC_OK ||
        mock.last_key_command != (SB_TRUST_KEY_INSTALL |
                                  SB_TRUST_KEY_PRODUCER_DOMAIN))
        return 7;
    if (platform.key_install(platform.ctx, SB_CC_SLOT_PRODUCER_NEXT,
                             expected, sizeof expected) != CC_OK ||
        mock.last_key_command != (SB_TRUST_KEY_INSTALL |
                                  SB_TRUST_KEY_PRODUCER_DOMAIN |
                                  SB_TRUST_KEY_NEXT))
        return 8;
    if (platform.key_install(platform.ctx, 6, expected,
                             sizeof expected) != CC_ERR_UNSUPPORTED)
        return 9;

    if (platform.kdf_seed(platform.ctx, expected, sizeof expected) != CC_OK ||
        !bytes_equal(mock.seeded_emk, expected, sizeof expected))
        return 10;
    {
        uint32_t generation = 0;
        if (platform.kdf_derive(platform.ctx,
                                SB_CC_SLOT_H2D_ACTIVE,
                                SB_CC_SLOT_D2H_ACTIVE,
                                &generation) != CC_OK || generation != 1)
            return 11;
    }
    if (platform.kdf_derive(platform.ctx, 4, 5, NULL) != CC_ERR_UNSUPPORTED)
        return 12;
    if (platform.now_ms(platform.ctx) != 1)
        return 13;

    mock.kdf_status = SB_TRUST_KDF_STATUS_ERROR;
    if (platform.kdf_seed(platform.ctx, expected, sizeof expected) !=
        CC_ERR_INTERNAL)
        return 14;

    memset(&platform, 0xa5, sizeof platform);
    ctx.max_polls = 0;
    if (sb_cc_platform_bind(&platform, &ctx) != CC_ERR_NULL ||
        platform.send_recv != NULL || platform.ctx != NULL)
        return 15;

    return 0;
}
