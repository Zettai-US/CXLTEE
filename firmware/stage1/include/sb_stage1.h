#ifndef CXLTEE_SB_STAGE1_H
#define CXLTEE_SB_STAGE1_H

#include <stddef.h>
#include <stdint.h>

#define SB_MANIFEST_SIZE                    256u
#define SB_MANIFEST_FORMAT_VERSION          1u
#define SB_RUNTIME_IMAGE_OFFSET             256u
#define SB_RUNTIME_LOAD_ADDRESS             UINT64_C(0x80040000)
#define SB_RUNTIME_MAX_SIZE                 (256u * 1024u)
#define SB_ALGORITHM_SHA384_ECDSA_P384      1u
#define SB_SHA384_DIGEST_SIZE               48u
#define SB_P384_SIGNATURE_SIZE              96u

typedef enum {
    SB_OK = 0,
    SB_ERR_ARGUMENT,
    SB_ERR_FORMAT,
    SB_ERR_BOUNDS,
    SB_ERR_ROLLBACK,
    SB_ERR_ALGORITHM,
    SB_ERR_KEY,
    SB_ERR_MEDIA,
    SB_ERR_SHORT_READ,
    SB_ERR_DIGEST,
    SB_ERR_SIGNATURE
} sb_status_t;

typedef enum {
    SB_MEDIA_OK = 0,
    SB_MEDIA_IO,
    SB_MEDIA_BOUNDS,
    SB_MEDIA_SHORT_READ
} sb_media_status_t;

typedef struct {
    uint64_t state[8];
    uint64_t total_bytes;
    uint32_t block_used;
    uint8_t block[128];
} sb_sha384_ctx_t;

typedef struct {
    uint32_t image_version;
    uint32_t security_version;
    uint32_t image_size;
    uint32_t image_offset;
    uint64_t load_address;
    uint64_t entry_point;
    uint16_t algorithm_id;
    uint16_t key_id;
    uint8_t image_digest[SB_SHA384_DIGEST_SIZE];
    uint8_t signature[SB_P384_SIGNATURE_SIZE];
} sb_manifest_t;

typedef struct {
    uint32_t slot_size;
    uint32_t min_security_version;
    uint64_t allowed_key_mask;
} sb_manifest_policy_t;

typedef struct {
    sb_media_status_t (*read_exact)(void *ctx, uint32_t slot_offset,
                                    void *dst, uint32_t length);
    void *ctx;
    uint32_t slot_size;
} sb_boot_media_t;

typedef struct {
    int (*verify_p384)(void *ctx, uint16_t key_id,
                       const uint8_t digest[SB_SHA384_DIGEST_SIZE],
                       const uint8_t signature[SB_P384_SIGNATURE_SIZE]);
    void *ctx;
} sb_signature_verifier_t;

typedef struct {
    uint8_t canonical_header[SB_MANIFEST_SIZE];
    uint8_t image_digest[SB_SHA384_DIGEST_SIZE];
    uint8_t signed_digest[SB_SHA384_DIGEST_SIZE];
    sb_sha384_ctx_t sha;
} sb_verify_workspace_t;

typedef struct {
    uint32_t image_version;
    uint32_t security_version;
    uint64_t entry_point;
    uint8_t measurement[SB_SHA384_DIGEST_SIZE];
} sb_verify_result_t;

void sb_sha384_init(sb_sha384_ctx_t *ctx);
void sb_sha384_update(sb_sha384_ctx_t *ctx, const uint8_t *data, size_t length);
void sb_sha384_final(sb_sha384_ctx_t *ctx,
                     uint8_t digest[SB_SHA384_DIGEST_SIZE]);

sb_status_t sb_manifest_parse(const uint8_t header[SB_MANIFEST_SIZE],
                              const sb_manifest_policy_t *policy,
                              sb_manifest_t *manifest);

sb_status_t sb_verify_runtime(const sb_boot_media_t *media,
                              const sb_manifest_policy_t *policy,
                              uint8_t *runtime_destination,
                              uint32_t destination_capacity,
                              const sb_signature_verifier_t *verifier,
                              sb_verify_workspace_t *workspace,
                              sb_verify_result_t *result);

#endif
