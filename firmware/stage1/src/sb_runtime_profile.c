#include "sb_runtime_profile.h"
#include "sb_embedded_media.h"

#include "bearssl.h"

#include <stddef.h>

#define SB_RUNTIME_RAM_SIZE UINT64_C(0x40000)
#define SB_WORKSPACE_BASE   UINT64_C(0x80080000)
#define SB_WORKSPACE_SIZE   UINT64_C(0x10000)
#define SB_SAFE_MMIO_BASE UINT64_C(0x47ffc0000)
#define SB_SAFE_MMIO_SIZE UINT64_C(0x40000)

static int valid_iopmp_entry(const sb_runtime_iopmp_entry_t *entry)
{
    if (!entry->enable)
        return entry->allow_read == 0u && entry->allow_write == 0u &&
               entry->source_mask == 0u && entry->base == 0u &&
               entry->limit == 0u;
    return (entry->allow_read || entry->allow_write) &&
           entry->source_mask != 0u && entry->base <= entry->limit;
}

int sb_runtime_profile_validate(const sb_runtime_profile_t *profile)
{
    sb_pmp_plan_t plan;
    uint64_t key_mask = 0u;

    if (profile == NULL || profile->manifest.slot_size < SB_MANIFEST_SIZE ||
        profile->manifest.slot_size > UINT32_MAX - profile->flash_slot_base ||
        (profile->flash_slot_base & 3u) != 0u ||
        profile->flash_chip_select > 3u ||
        (profile->media_kind != SB_RUNTIME_MEDIA_SDM_QSPI &&
         profile->media_kind != SB_RUNTIME_MEDIA_EMBEDDED_ROM) ||
        (profile->media_kind == SB_RUNTIME_MEDIA_EMBEDDED_ROM &&
         (profile->flash_slot_base != SB_EMBEDDED_SLOT_BASE ||
          profile->manifest.slot_size != SB_EMBEDDED_SLOT_SIZE ||
          profile->flash_chip_select != 0u)) ||
        profile->signing_key_count == 0u ||
        profile->signing_key_count > SB_RUNTIME_PROFILE_KEY_COUNT ||
        profile->iopmp_entry_count == 0u ||
        profile->iopmp_entry_count > SB_RUNTIME_IOPMP_ENTRY_COUNT ||
        profile->manifest.min_security_version == 0u ||
        profile->manifest.allowed_key_mask == 0u ||
        profile->pmp.runtime.base != SB_RUNTIME_LOAD_ADDRESS ||
        profile->pmp.runtime.size != SB_RUNTIME_RAM_SIZE ||
        profile->pmp.workspace.base != SB_WORKSPACE_BASE ||
        profile->pmp.workspace.size != SB_WORKSPACE_SIZE ||
        profile->pmp.safe_mmio.base != SB_SAFE_MMIO_BASE ||
        profile->pmp.safe_mmio.size != SB_SAFE_MMIO_SIZE ||
        sb_pmp_build_plan(&profile->pmp, &plan) != SB_PMP_OK)
        return 0;

    /* Runtime S-mode must not receive the private boot source as shared RAM. */
    if (profile->pmp.shared_ciphertext.base < SB_EMBEDDED_SLOT_BASE + SB_EMBEDDED_SLOT_SIZE &&
        profile->pmp.shared_ciphertext.size > SB_EMBEDDED_SLOT_BASE -
            (profile->pmp.shared_ciphertext.base < SB_EMBEDDED_SLOT_BASE ?
             profile->pmp.shared_ciphertext.base : SB_EMBEDDED_SLOT_BASE))
        return 0;

    for (uint8_t index = 0u; index < profile->signing_key_count; ++index) {
        const sb_runtime_signing_key_t *key = &profile->signing_keys[index];
        if (key->key_id >= 64u || key->public_key[0] != 0x04u ||
            (key_mask & (UINT64_C(1) << key->key_id)) != 0u)
            return 0;
        key_mask |= UINT64_C(1) << key->key_id;
    }
    if (key_mask != profile->manifest.allowed_key_mask)
        return 0;

    for (uint8_t index = 0u; index < SB_RUNTIME_IOPMP_ENTRY_COUNT; ++index) {
        if (index >= profile->iopmp_entry_count) {
            if (profile->iopmp[index].enable != 0u ||
                !valid_iopmp_entry(&profile->iopmp[index]))
                return 0;
        } else if (!profile->iopmp[index].enable ||
                   !valid_iopmp_entry(&profile->iopmp[index])) {
            return 0;
        }
    }
    return 1;
}

int sb_runtime_verify_p384(
    void *ctx, uint16_t key_id,
    const uint8_t digest[SB_SHA384_DIGEST_SIZE],
    const uint8_t signature[SB_P384_SIGNATURE_SIZE])
{
    const sb_runtime_profile_t *profile = ctx;
    br_ec_public_key public_key;

    if (profile == NULL || digest == NULL || signature == NULL ||
        !sb_runtime_profile_validate(profile))
        return 0;
    for (uint8_t index = 0u; index < profile->signing_key_count; ++index) {
        if (profile->signing_keys[index].key_id != key_id)
            continue;
        public_key.curve = BR_EC_secp384r1;
        public_key.q = (unsigned char *)
            profile->signing_keys[index].public_key;
        public_key.qlen = SB_RUNTIME_P384_PUBLIC_KEY_SIZE;
        return br_ecdsa_i31_vrfy_raw(
                   &br_ec_prime_i31, digest, SB_SHA384_DIGEST_SIZE,
                   &public_key, signature, SB_P384_SIGNATURE_SIZE) == 1u;
    }
    return 0;
}
