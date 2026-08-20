#include "sb_cc_platform.h"

#include <stddef.h>
#include <stdint.h>

static void clear_platform(cc_platform_t *platform)
{
    if (platform == NULL)
        return;
    platform->send_recv = NULL;
    platform->random = NULL;
    platform->key_install = NULL;
    platform->sign = NULL;
    platform->kdf_seed = NULL;
    platform->kdf_derive = NULL;
    platform->now_ms = NULL;
    platform->ctx = NULL;
}

static void secure_clear(void *memory, size_t length)
{
    volatile uint8_t *bytes = memory;
    while (length-- != 0u)
        *bytes++ = 0;
}

static void io_fence(void)
{
#if defined(__riscv)
    __asm__ volatile("fence iorw, iorw" ::: "memory");
#else
    __asm__ volatile("" ::: "memory");
#endif
}

static uint32_t direct_read32(void *opaque, uint32_t offset)
{
    volatile uint32_t *reg =
        (volatile uint32_t *)((uintptr_t)opaque + (uintptr_t)offset);
    uint32_t value = *reg;
    io_fence();
    return value;
}

static void direct_write32(void *opaque, uint32_t offset, uint32_t value)
{
    volatile uint32_t *reg =
        (volatile uint32_t *)((uintptr_t)opaque + (uintptr_t)offset);
    *reg = value;
    io_fence();
}

void sb_cc_platform_set_trust_mmio(sb_cc_platform_ctx_t *ctx,
                                   uintptr_t trust_base,
                                   uint32_t max_polls)
{
    if (ctx == NULL)
        return;
    ctx->trust_read32 = direct_read32;
    ctx->trust_write32 = direct_write32;
    ctx->trust_ctx = (void *)trust_base;
    ctx->max_polls = max_polls;
}

void sb_cc_platform_set_sdm_rng(sb_cc_platform_ctx_t *ctx,
                                sb_sdm_rng_read32_fn read32,
                                sb_sdm_rng_write32_fn write32,
                                void *io_ctx,
                                uint32_t max_polls)
{
    if (ctx == NULL)
        return;

    ctx->entropy_provider.read = NULL;
    ctx->entropy_provider.ctx = NULL;
    ctx->entropy_state = (sb_entropy_state_t){0};
    sb_sdm_rng_init(&ctx->sdm_rng, read32, write32, io_ctx, max_polls, 0x0fu);
    if (read32 == NULL || write32 == NULL || max_polls == 0u)
        return;
    ctx->entropy_provider.read = sb_sdm_rng_read;
    ctx->entropy_provider.ctx = &ctx->sdm_rng;
}

void sb_cc_platform_set_sdm_rng_mmio(sb_cc_platform_ctx_t *ctx,
                                     uintptr_t mailbox_base,
                                     uint32_t max_polls)
{
    sb_cc_platform_set_sdm_rng(ctx, direct_read32, direct_write32,
                               (void *)mailbox_base, max_polls);
}

cc_status_t sb_cc_platform_open_device_signer(
    sb_cc_platform_ctx_t *ctx,
    const uint8_t *wrapped_key_object,
    size_t wrapped_key_object_len,
    uint32_t key_uid,
    uint32_t first_context_id,
    const uint8_t leaf_public_key[SB_SDM_SIGNER_P384_PUBLIC_BYTES],
    size_t leaf_public_key_len)
{
    cc_status_t status;

    if (ctx == NULL || wrapped_key_object == NULL || leaf_public_key == NULL)
        return CC_ERR_NULL;
    status = sb_sdm_signer_open(&ctx->signer, &ctx->sdm_rng,
                                wrapped_key_object, wrapped_key_object_len,
                                key_uid, first_context_id);
    if (status == CC_OK)
        status = sb_sdm_signer_verify_identity(&ctx->signer,
                                                leaf_public_key,
                                                leaf_public_key_len);
    if (status != CC_OK)
        (void)sb_sdm_signer_close(&ctx->signer);
    return status;
}

cc_status_t sb_cc_platform_close_device_signer(sb_cc_platform_ctx_t *ctx)
{
    if (ctx == NULL)
        return CC_ERR_NULL;
    return sb_sdm_signer_close(&ctx->signer);
}

static cc_status_t platform_sign(void *opaque,
                                 const uint8_t *tbs, size_t tbs_len,
                                 uint8_t *sig, size_t *sig_len)
{
    sb_cc_platform_ctx_t *ctx = opaque;
    if (ctx == NULL)
        return CC_ERR_NULL;
    return sb_sdm_signer_sign(&ctx->signer, tbs, tbs_len, sig, sig_len);
}

static int bytes_all_zero(const uint8_t *bytes, size_t length)
{
    uint8_t combined = 0;
    for (size_t i = 0; i < length; i++)
        combined |= bytes[i];
    return combined == 0;
}

static uint32_t load_be32(const uint8_t *bytes)
{
    return ((uint32_t)bytes[0] << 24) |
           ((uint32_t)bytes[1] << 16) |
           ((uint32_t)bytes[2] << 8) |
           (uint32_t)bytes[3];
}

static cc_status_t platform_send_recv(void *opaque,
                                      const uint8_t *request,
                                      size_t request_len,
                                      uint8_t *response,
                                      size_t *response_len)
{
    sb_cc_platform_ctx_t *ctx = opaque;
    uint32_t length;
    size_t capacity;
    sb_attestation_result_t result;

    if (response_len == NULL)
        return CC_ERR_NULL;
    if (ctx == NULL || request == NULL || response == NULL)
        return CC_ERR_NULL;
    capacity = *response_len;
    if (request_len == 0 || request_len > SB_ATTEST_MAX_MESSAGE ||
        capacity == 0) {
        *response_len = 0;
        return CC_ERR_SIZE;
    }

    secure_clear(response, capacity);
    length = capacity > SB_ATTEST_MAX_MESSAGE ?
             SB_ATTEST_MAX_MESSAGE : (uint32_t)capacity;
    result = sb_attestation_send_recv(ctx->attestation,
                                      request, (uint32_t)request_len,
                                      response, &length);
    *response_len = length;
    if (result == SB_ATTEST_OK)
        return CC_OK;
    if (result == SB_ATTEST_RESPONSE_SIZE)
        return CC_ERR_SIZE;
    if (result == SB_ATTEST_BUSY)
        return CC_ERR_STATE;
    if (result == SB_ATTEST_ARGUMENT)
        return CC_ERR_NULL;
    return CC_ERR_INTERNAL;
}

static cc_status_t platform_random(void *opaque, uint8_t *output, size_t length)
{
    sb_cc_platform_ctx_t *ctx = opaque;
    if (ctx == NULL || output == NULL)
        return CC_ERR_NULL;
    if (length == 0)
        return CC_ERR_SIZE;
    return sb_entropy_fill(&ctx->entropy_provider, &ctx->entropy_state,
                           output, length) == SB_ENTROPY_OK ?
           CC_OK : CC_ERR_INTERNAL;
}

static cc_status_t poll_key_install(sb_cc_platform_ctx_t *ctx)
{
    for (uint32_t poll = 0; poll < ctx->max_polls; poll++) {
        uint32_t status = ctx->trust_read32(ctx->trust_ctx,
                                            SB_TRUST_KEY_STATUS);
        if ((status & SB_TRUST_KEY_STATUS_ERROR) != 0u)
            return CC_ERR_INTERNAL;
        if ((status & SB_TRUST_KEY_STATUS_INSTALL_DONE) != 0u)
            return CC_OK;
    }
    return CC_ERR_INTERNAL;
}

static cc_status_t platform_key_install(void *opaque, unsigned slot,
                                        const uint8_t *key, size_t key_len)
{
    sb_cc_platform_ctx_t *ctx = opaque;
    uint32_t command;

    if (ctx == NULL || key == NULL)
        return CC_ERR_NULL;
    if (key_len != 32u)
        return CC_ERR_SIZE;
    if (slot > SB_CC_SLOT_PRODUCER_NEXT)
        return CC_ERR_UNSUPPORTED;
    if (bytes_all_zero(key, key_len))
        return CC_ERR_WEAK_KEY;

    for (unsigned i = 0; i < SB_TRUST_KEY_WORDS; i++)
        ctx->trust_write32(ctx->trust_ctx, SB_TRUST_KEY_WORD0 + i * 4u,
                           load_be32(key + i * 4u));

    command = SB_TRUST_KEY_INSTALL;
    if (slot >= SB_CC_SLOT_PRODUCER_ACTIVE)
        command |= SB_TRUST_KEY_PRODUCER_DOMAIN;
    else if ((slot & 1u) != 0u)
        command |= SB_TRUST_KEY_DIRECTION_RX;
    if (slot == SB_CC_SLOT_H2D_NEXT || slot == SB_CC_SLOT_D2H_NEXT ||
        slot == SB_CC_SLOT_PRODUCER_NEXT)
        command |= SB_TRUST_KEY_NEXT;
    ctx->trust_write32(ctx->trust_ctx, SB_TRUST_KEY_COMMAND, command);
    return poll_key_install(ctx);
}

static cc_status_t poll_kdf(sb_cc_platform_ctx_t *ctx,
                            uint32_t expected_completion)
{
    for (uint32_t poll = 0; poll < ctx->max_polls; poll++) {
        uint32_t status = ctx->trust_read32(ctx->trust_ctx,
                                            SB_TRUST_KDF_STATUS);
        if ((status & SB_TRUST_KDF_STATUS_ERROR) != 0u)
            return CC_ERR_INTERNAL;
        if ((status & SB_TRUST_KDF_STATUS_DONE) != 0u) {
            if ((status & expected_completion) == 0u)
                return CC_ERR_VERIFY;
            return CC_OK;
        }
    }
    return CC_ERR_INTERNAL;
}

static cc_status_t platform_kdf_seed(void *opaque,
                                     const uint8_t *emk, size_t emk_len)
{
    sb_cc_platform_ctx_t *ctx = opaque;
    if (ctx == NULL || emk == NULL)
        return CC_ERR_NULL;
    if (emk_len != 32u)
        return CC_ERR_SIZE;
    if (bytes_all_zero(emk, emk_len))
        return CC_ERR_WEAK_KEY;
    if ((ctx->trust_read32(ctx->trust_ctx, SB_TRUST_KDF_STATUS) &
         SB_TRUST_KDF_STATUS_ERROR) != 0u)
        return CC_ERR_INTERNAL;

    for (unsigned i = 0; i < SB_TRUST_KDF_EMK_WORDS; i++)
        ctx->trust_write32(ctx->trust_ctx,
                           SB_TRUST_KDF_EMK_WORD0 + i * 4u,
                           load_be32(emk + i * 4u));
    ctx->trust_write32(ctx->trust_ctx, SB_TRUST_KDF_COMMAND,
                       SB_TRUST_KDF_SEED);
    return poll_kdf(ctx, SB_TRUST_KDF_STATUS_SEED_DONE);
}

static cc_status_t platform_kdf_derive(void *opaque,
                                       unsigned h2d_slot,
                                       unsigned d2h_slot,
                                       uint32_t *generation)
{
    sb_cc_platform_ctx_t *ctx = opaque;
    cc_status_t status;
    if (ctx == NULL)
        return CC_ERR_NULL;
    if (h2d_slot != SB_CC_SLOT_H2D_ACTIVE ||
        d2h_slot != SB_CC_SLOT_D2H_ACTIVE)
        return CC_ERR_UNSUPPORTED;
    if ((ctx->trust_read32(ctx->trust_ctx, SB_TRUST_KDF_STATUS) &
         SB_TRUST_KDF_STATUS_ERROR) != 0u)
        return CC_ERR_INTERNAL;

    ctx->trust_write32(ctx->trust_ctx, SB_TRUST_KDF_COMMAND,
                       SB_TRUST_KDF_DERIVE);
    status = poll_kdf(ctx, SB_TRUST_KDF_STATUS_DERIVE_DONE);
    if (status != CC_OK)
        return status;
    if (generation != NULL)
        *generation = ctx->trust_read32(ctx->trust_ctx,
                                        SB_TRUST_KDF_GENERATION);
    return CC_OK;
}

static uint64_t platform_now_ms(void *opaque)
{
    sb_cc_platform_ctx_t *ctx = opaque;
    return ctx->now_ms(ctx->now_ctx);
}

cc_status_t sb_cc_platform_bind(cc_platform_t *platform,
                                sb_cc_platform_ctx_t *ctx)
{
    clear_platform(platform);
    if (platform == NULL || ctx == NULL || ctx->attestation == NULL ||
        ctx->attestation->read64 == NULL ||
        ctx->attestation->write64 == NULL ||
        ctx->attestation->max_polls == 0u ||
        ctx->entropy_provider.read == NULL ||
        ctx->trust_read32 == NULL || ctx->trust_write32 == NULL ||
        ctx->max_polls == 0u)
        return CC_ERR_NULL;

    platform->send_recv = platform_send_recv;
    platform->random = platform_random;
    platform->key_install = platform_key_install;
    platform->sign = ctx->signer.ready ? platform_sign : NULL;
    platform->kdf_seed = platform_kdf_seed;
    platform->kdf_derive = platform_kdf_derive;
    platform->now_ms = ctx->now_ms != NULL ? platform_now_ms : NULL;
    platform->ctx = ctx;
    return CC_OK;
}
