#include "sb_stage1.h"

#define SB_SIGNATURE_OFFSET 0x60u
#define SB_RESERVED_OFFSET  0xc0u

static const uint8_t signed_domain[] = "CXLTEE-RUNTIME-V1";

static uint16_t get_le16(const uint8_t *bytes)
{
    return (uint16_t)bytes[0] | ((uint16_t)bytes[1] << 8);
}

static uint32_t get_le32(const uint8_t *bytes)
{
    uint32_t value = 0;
    for (unsigned i = 0; i < 4; ++i)
        value |= (uint32_t)bytes[i] << (8u * i);
    return value;
}

static uint64_t get_le64(const uint8_t *bytes)
{
    uint64_t value = 0;
    for (unsigned i = 0; i < 8; ++i)
        value |= (uint64_t)bytes[i] << (8u * i);
    return value;
}

static void copy_bytes(uint8_t *dst, const uint8_t *src, size_t length)
{
    for (size_t i = 0; i < length; ++i)
        dst[i] = src[i];
}

static void secure_clear(void *memory, size_t length)
{
    volatile uint8_t *bytes = (volatile uint8_t *)memory;
    while (length-- != 0)
        *bytes++ = 0;
}

static int constant_time_equal(const uint8_t *a, const uint8_t *b,
                               size_t length)
{
    uint8_t difference = 0;
    for (size_t i = 0; i < length; ++i)
        difference |= a[i] ^ b[i];
    return difference == 0;
}

static int bytes_are_zero(const uint8_t *bytes, size_t length)
{
    uint8_t combined = 0;
    for (size_t i = 0; i < length; ++i)
        combined |= bytes[i];
    return combined == 0;
}

sb_status_t sb_manifest_parse(const uint8_t header[SB_MANIFEST_SIZE],
                              const sb_manifest_policy_t *policy,
                              sb_manifest_t *manifest)
{
    if (header == NULL || policy == NULL || manifest == NULL)
        return SB_ERR_ARGUMENT;
    if (header[0] != 'C' || header[1] != 'X' ||
        header[2] != 'L' || header[3] != 'T' ||
        get_le16(header + 0x04) != SB_MANIFEST_FORMAT_VERSION ||
        get_le16(header + 0x06) != SB_MANIFEST_SIZE)
        return SB_ERR_FORMAT;

    manifest->image_version = get_le32(header + 0x08);
    manifest->security_version = get_le32(header + 0x0c);
    manifest->image_size = get_le32(header + 0x10);
    manifest->image_offset = get_le32(header + 0x14);
    manifest->load_address = get_le64(header + 0x18);
    manifest->entry_point = get_le64(header + 0x20);
    manifest->algorithm_id = get_le16(header + 0x28);
    manifest->key_id = get_le16(header + 0x2a);

    if (manifest->security_version < policy->min_security_version)
        return SB_ERR_ROLLBACK;
    if (manifest->image_size == 0 || manifest->image_size > SB_RUNTIME_MAX_SIZE ||
        manifest->image_offset != SB_RUNTIME_IMAGE_OFFSET ||
        policy->slot_size < SB_MANIFEST_SIZE ||
        manifest->image_offset > policy->slot_size ||
        manifest->image_size > policy->slot_size - manifest->image_offset ||
        manifest->load_address != SB_RUNTIME_LOAD_ADDRESS ||
        (manifest->entry_point & UINT64_C(3)) != 0 ||
        manifest->entry_point < manifest->load_address ||
        manifest->entry_point - manifest->load_address >= manifest->image_size)
        return SB_ERR_BOUNDS;
    if (manifest->algorithm_id != SB_ALGORITHM_SHA384_ECDSA_P384)
        return SB_ERR_ALGORITHM;
    if (manifest->key_id >= 64u ||
        (policy->allowed_key_mask & (UINT64_C(1) << manifest->key_id)) == 0)
        return SB_ERR_KEY;
    if (get_le32(header + 0x2c) != 0 ||
        !bytes_are_zero(header + SB_RESERVED_OFFSET,
                        SB_MANIFEST_SIZE - SB_RESERVED_OFFSET))
        return SB_ERR_FORMAT;

    copy_bytes(manifest->image_digest, header + 0x30,
               SB_SHA384_DIGEST_SIZE);
    copy_bytes(manifest->signature, header + SB_SIGNATURE_OFFSET,
               SB_P384_SIGNATURE_SIZE);
    return SB_OK;
}

static sb_status_t map_media_status(sb_media_status_t status)
{
    if (status == SB_MEDIA_SHORT_READ)
        return SB_ERR_SHORT_READ;
    if (status == SB_MEDIA_BOUNDS)
        return SB_ERR_BOUNDS;
    return SB_ERR_MEDIA;
}

static sb_status_t fail_and_clear(sb_status_t status, uint8_t *destination,
                                  uint32_t destination_capacity,
                                  sb_verify_workspace_t *workspace,
                                  sb_verify_result_t *result)
{
    secure_clear(destination, destination_capacity);
    secure_clear(workspace, sizeof *workspace);
    secure_clear(result, sizeof *result);
    return status;
}

sb_status_t sb_verify_runtime(const sb_boot_media_t *media,
                              const sb_manifest_policy_t *policy,
                              uint8_t *runtime_destination,
                              uint32_t destination_capacity,
                              const sb_signature_verifier_t *verifier,
                              sb_verify_workspace_t *workspace,
                              sb_verify_result_t *result)
{
    sb_manifest_t manifest;
    sb_media_status_t media_status;
    sb_status_t status;

    if (media == NULL || policy == NULL || runtime_destination == NULL ||
        workspace == NULL || result == NULL || media->read_exact == NULL)
        return SB_ERR_ARGUMENT;

    secure_clear(workspace, sizeof *workspace);
    secure_clear(result, sizeof *result);
    if (media->slot_size != policy->slot_size)
        return fail_and_clear(SB_ERR_BOUNDS, runtime_destination,
                              destination_capacity, workspace, result);

    media_status = media->read_exact(media->ctx, 0,
                                     workspace->canonical_header,
                                     SB_MANIFEST_SIZE);
    if (media_status != SB_MEDIA_OK)
        return fail_and_clear(map_media_status(media_status), runtime_destination,
                              destination_capacity, workspace, result);

    status = sb_manifest_parse(workspace->canonical_header, policy, &manifest);
    if (status != SB_OK)
        return fail_and_clear(status, runtime_destination, destination_capacity,
                              workspace, result);
    if (manifest.image_size > destination_capacity)
        return fail_and_clear(SB_ERR_BOUNDS, runtime_destination,
                              destination_capacity, workspace, result);

    media_status = media->read_exact(media->ctx, manifest.image_offset,
                                     runtime_destination, manifest.image_size);
    if (media_status != SB_MEDIA_OK)
        return fail_and_clear(map_media_status(media_status), runtime_destination,
                              destination_capacity, workspace, result);

    sb_sha384_init(&workspace->sha);
    sb_sha384_update(&workspace->sha, runtime_destination, manifest.image_size);
    sb_sha384_final(&workspace->sha, workspace->image_digest);
    if (!constant_time_equal(workspace->image_digest, manifest.image_digest,
                             SB_SHA384_DIGEST_SIZE))
        return fail_and_clear(SB_ERR_DIGEST, runtime_destination,
                              destination_capacity, workspace, result);

    for (unsigned i = 0; i < SB_P384_SIGNATURE_SIZE; ++i)
        workspace->canonical_header[SB_SIGNATURE_OFFSET + i] = 0;
    sb_sha384_init(&workspace->sha);
    sb_sha384_update(&workspace->sha, signed_domain, sizeof signed_domain - 1u);
    sb_sha384_update(&workspace->sha, workspace->canonical_header,
                     SB_MANIFEST_SIZE);
    sb_sha384_update(&workspace->sha, runtime_destination, manifest.image_size);
    sb_sha384_final(&workspace->sha, workspace->signed_digest);

    if (verifier == NULL || verifier->verify_p384 == NULL ||
        verifier->verify_p384(verifier->ctx, manifest.key_id,
                              workspace->signed_digest,
                              manifest.signature) != 1)
        return fail_and_clear(SB_ERR_SIGNATURE, runtime_destination,
                              destination_capacity, workspace, result);

    result->image_version = manifest.image_version;
    result->security_version = manifest.security_version;
    result->entry_point = manifest.entry_point;
    copy_bytes(result->measurement, manifest.image_digest,
               SB_SHA384_DIGEST_SIZE);
    secure_clear(workspace, sizeof *workspace);
    secure_clear(&manifest, sizeof manifest);
    return SB_OK;
}
