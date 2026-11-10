#ifndef CXLTEE_SB_RUNTIME_PROFILE_H
#define CXLTEE_SB_RUNTIME_PROFILE_H

#include "sb_pmp.h"
#include "sb_stage1.h"

#include <stdint.h>

#define SB_RUNTIME_MEDIA_SDM_QSPI 0u
#define SB_RUNTIME_MEDIA_EMBEDDED_ROM 1u

#define SB_RUNTIME_PROFILE_KEY_COUNT 4u
#define SB_RUNTIME_P384_PUBLIC_KEY_SIZE 97u
#define SB_RUNTIME_IOPMP_ENTRY_COUNT 4u

typedef struct {
    uint16_t key_id;
    uint8_t public_key[SB_RUNTIME_P384_PUBLIC_KEY_SIZE];
} sb_runtime_signing_key_t;

typedef struct {
    uint8_t enable;
    uint8_t allow_read;
    uint8_t allow_write;
    uint16_t source_mask;
    uint64_t base;
    uint64_t limit;
} sb_runtime_iopmp_entry_t;

typedef struct {
    uint8_t media_kind;
    /* Legacy field name; ROM profiles carry the private source address here. */
    uint32_t flash_slot_base;
    uint8_t flash_chip_select;
    uint8_t signing_key_count;
    uint8_t iopmp_entry_count;
    sb_manifest_policy_t manifest;
    sb_pmp_policy_t pmp;
    sb_runtime_signing_key_t signing_keys[SB_RUNTIME_PROFILE_KEY_COUNT];
    sb_runtime_iopmp_entry_t iopmp[SB_RUNTIME_IOPMP_ENTRY_COUNT];
} sb_runtime_profile_t;

/* Strong generated implementation returns one only for audited provisioning. */
int sb_runtime_load_profile(sb_runtime_profile_t *profile);

int sb_runtime_profile_validate(const sb_runtime_profile_t *profile);

/* sb_signature_verifier_t-compatible raw ECDSA-P384 verifier. */
int sb_runtime_verify_p384(
    void *ctx, uint16_t key_id,
    const uint8_t digest[SB_SHA384_DIGEST_SIZE],
    const uint8_t signature[SB_P384_SIGNATURE_SIZE]);

#endif
