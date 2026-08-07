#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "sb_stage1.h"

static unsigned tests_run;
static unsigned tests_failed;

static const uint8_t expected_image_digest[SB_SHA384_DIGEST_SIZE] = {
    0xca,0x23,0x85,0x77,0x33,0x19,0x12,0x45,0x34,0x11,0x1a,0x36,
    0xd0,0x58,0x1f,0xc3,0xf0,0x08,0x15,0xe9,0x07,0x03,0x4b,0x90,
    0xcf,0xf9,0xc3,0xa8,0x61,0xe1,0x26,0xa7,0x41,0xd5,0xdf,0xcf,
    0xf6,0x5a,0x41,0x7b,0x6d,0x72,0x96,0x86,0x3a,0xc0,0xec,0x17
};

static const uint8_t expected_signed_digest[SB_SHA384_DIGEST_SIZE] = {
    0x6f,0x19,0xf8,0xc3,0x6d,0x9b,0x7e,0x05,0xc5,0x9d,0xd5,0x1b,
    0xab,0x82,0xf3,0xf7,0xff,0x9e,0xac,0x83,0x0d,0x60,0x4b,0xe4,
    0x42,0x46,0xa3,0xc3,0xd4,0x63,0xce,0x54,0x0c,0x73,0xf9,0x79,
    0xb9,0x9b,0x04,0x68,0x95,0x4a,0x5c,0xb1,0x4e,0x44,0x41,0x16
};

static void expect_true(int condition, const char *name)
{
    ++tests_run;
    if (!condition) {
        ++tests_failed;
        fprintf(stderr, "FAIL: %s\n", name);
    } else {
        printf("PASS: %s\n", name);
    }
}

static void put_le16(uint8_t *p, uint16_t value)
{
    p[0] = (uint8_t)value;
    p[1] = (uint8_t)(value >> 8);
}

static void put_le32(uint8_t *p, uint32_t value)
{
    for (unsigned i = 0; i < 4; ++i)
        p[i] = (uint8_t)(value >> (8u * i));
}

static void put_le64(uint8_t *p, uint64_t value)
{
    for (unsigned i = 0; i < 8; ++i)
        p[i] = (uint8_t)(value >> (8u * i));
}

static void build_valid_header(uint8_t header[SB_MANIFEST_SIZE])
{
    memset(header, 0, SB_MANIFEST_SIZE);
    memcpy(header + 0x00, "CXLT", 4);
    put_le16(header + 0x04, SB_MANIFEST_FORMAT_VERSION);
    put_le16(header + 0x06, SB_MANIFEST_SIZE);
    put_le32(header + 0x08, 7);
    put_le32(header + 0x0c, 5);
    put_le32(header + 0x10, 128);
    put_le32(header + 0x14, SB_RUNTIME_IMAGE_OFFSET);
    put_le64(header + 0x18, SB_RUNTIME_LOAD_ADDRESS);
    put_le64(header + 0x20, SB_RUNTIME_LOAD_ADDRESS + 4);
    put_le16(header + 0x28, SB_ALGORITHM_SHA384_ECDSA_P384);
    put_le16(header + 0x2a, 1);
    put_le32(header + 0x2c, 0);
    memcpy(header + 0x30, expected_image_digest, sizeof expected_image_digest);
    memset(header + 0x60, 0xa5, SB_P384_SIGNATURE_SIZE);
}

static sb_manifest_policy_t test_policy(void)
{
    sb_manifest_policy_t policy;
    policy.slot_size = 4096;
    policy.min_security_version = 5;
    policy.allowed_key_mask = UINT64_C(1) << 1;
    return policy;
}

static void expect_parse_error(uint8_t header[SB_MANIFEST_SIZE],
                               sb_status_t expected, const char *name)
{
    sb_manifest_t manifest;
    const sb_manifest_policy_t policy = test_policy();
    expect_true(sb_manifest_parse(header, &policy, &manifest) == expected, name);
}

static void test_sha384_kats(void)
{
    static const uint8_t empty_digest[48] = {
        0x38,0xb0,0x60,0xa7,0x51,0xac,0x96,0x38,0x4c,0xd9,0x32,0x7e,
        0xb1,0xb1,0xe3,0x6a,0x21,0xfd,0xb7,0x11,0x14,0xbe,0x07,0x43,
        0x4c,0x0c,0xc7,0xbf,0x63,0xf6,0xe1,0xda,0x27,0x4e,0xde,0xbf,
        0xe7,0x6f,0x65,0xfb,0xd5,0x1a,0xd2,0xf1,0x48,0x98,0xb9,0x5b
    };
    static const uint8_t abc_digest[48] = {
        0xcb,0x00,0x75,0x3f,0x45,0xa3,0x5e,0x8b,0xb5,0xa0,0x3d,0x69,
        0x9a,0xc6,0x50,0x07,0x27,0x2c,0x32,0xab,0x0e,0xde,0xd1,0x63,
        0x1a,0x8b,0x60,0x5a,0x43,0xff,0x5b,0xed,0x80,0x86,0x07,0x2b,
        0xa1,0xe7,0xcc,0x23,0x58,0xba,0xec,0xa1,0x34,0xc8,0x25,0xa7
    };
    uint8_t digest[48];
    sb_sha384_ctx_t ctx;

    sb_sha384_init(&ctx);
    sb_sha384_final(&ctx, digest);
    expect_true(memcmp(digest, empty_digest, 48) == 0, "SHA-384 empty KAT");

    sb_sha384_init(&ctx);
    sb_sha384_update(&ctx, (const uint8_t *)"a", 1);
    sb_sha384_update(&ctx, (const uint8_t *)"bc", 2);
    sb_sha384_final(&ctx, digest);
    expect_true(memcmp(digest, abc_digest, 48) == 0,
                "SHA-384 streaming abc KAT");
}

static void test_manifest_policy(void)
{
    uint8_t header[SB_MANIFEST_SIZE];
    sb_manifest_t manifest;
    sb_manifest_policy_t policy = test_policy();

    build_valid_header(header);
    expect_true(sb_manifest_parse(header, &policy, &manifest) == SB_OK,
                "valid manifest accepted");
    expect_true(manifest.image_size == 128 &&
                manifest.load_address == SB_RUNTIME_LOAD_ADDRESS,
                "manifest fields decoded");

    build_valid_header(header); header[0] = 'T';
    expect_parse_error(header, SB_ERR_FORMAT, "bad magic rejected");
    build_valid_header(header); put_le16(header + 0x04, 2);
    expect_parse_error(header, SB_ERR_FORMAT, "unknown format rejected");
    build_valid_header(header); put_le16(header + 0x06, 255);
    expect_parse_error(header, SB_ERR_FORMAT, "wrong header size rejected");
    build_valid_header(header); put_le32(header + 0x0c, 4);
    expect_parse_error(header, SB_ERR_ROLLBACK, "rollback rejected");
    build_valid_header(header); put_le32(header + 0x10, 0);
    expect_parse_error(header, SB_ERR_BOUNDS, "zero image rejected");
    build_valid_header(header); put_le32(header + 0x10, SB_RUNTIME_MAX_SIZE + 1);
    expect_parse_error(header, SB_ERR_BOUNDS, "oversize image rejected");
    build_valid_header(header); put_le32(header + 0x14, 320);
    expect_parse_error(header, SB_ERR_BOUNDS, "non-fixed payload offset rejected");
    build_valid_header(header); put_le64(header + 0x18, SB_RUNTIME_LOAD_ADDRESS + 4);
    expect_parse_error(header, SB_ERR_BOUNDS, "non-fixed load address rejected");
    build_valid_header(header); put_le64(header + 0x20, SB_RUNTIME_LOAD_ADDRESS + 2);
    expect_parse_error(header, SB_ERR_BOUNDS, "unaligned entry rejected");
    build_valid_header(header); put_le64(header + 0x20, SB_RUNTIME_LOAD_ADDRESS + 128);
    expect_parse_error(header, SB_ERR_BOUNDS, "entry at image end rejected");
    build_valid_header(header); put_le16(header + 0x28, 2);
    expect_parse_error(header, SB_ERR_ALGORITHM, "algorithm downgrade rejected");
    build_valid_header(header); put_le16(header + 0x2a, 3);
    expect_parse_error(header, SB_ERR_KEY, "non-allowlisted key rejected");
    build_valid_header(header); put_le32(header + 0x2c, 1);
    expect_parse_error(header, SB_ERR_FORMAT, "unknown flags rejected");
    build_valid_header(header); header[0xc0] = 1;
    expect_parse_error(header, SB_ERR_FORMAT, "nonzero reserved byte rejected");
    build_valid_header(header); put_le32(header + 0x10, 4096);
    expect_parse_error(header, SB_ERR_BOUNDS, "slot overflow rejected");

    build_valid_header(header);
    policy.min_security_version = 5;
    expect_true(sb_manifest_parse(header, &policy, &manifest) == SB_OK,
                "rollback equality accepted");
}

typedef struct {
    uint8_t slot[4096];
    sb_media_status_t forced_status;
    int mutate_source_after_image_read;
} memory_media_t;

static sb_media_status_t memory_read_exact(void *opaque, uint32_t offset,
                                           void *dst, uint32_t length)
{
    memory_media_t *media = (memory_media_t *)opaque;
    if (media->forced_status != SB_MEDIA_OK)
        return media->forced_status;
    if (offset > sizeof media->slot || length > sizeof media->slot - offset)
        return SB_MEDIA_BOUNDS;
    memcpy(dst, media->slot + offset, length);
    if (media->mutate_source_after_image_read && offset == SB_RUNTIME_IMAGE_OFFSET)
        media->slot[offset] ^= 0xff;
    return SB_MEDIA_OK;
}

typedef struct {
    int accept;
    unsigned calls;
} signature_ctx_t;

static int verify_signature(void *opaque, uint16_t key_id,
                            const uint8_t digest[SB_SHA384_DIGEST_SIZE],
                            const uint8_t signature[SB_P384_SIGNATURE_SIZE])
{
    signature_ctx_t *ctx = (signature_ctx_t *)opaque;
    ++ctx->calls;
    if (!ctx->accept || key_id != 1 ||
        memcmp(digest, expected_signed_digest, SB_SHA384_DIGEST_SIZE) != 0)
        return 0;
    for (unsigned i = 0; i < SB_P384_SIGNATURE_SIZE; ++i)
        if (signature[i] != 0xa5)
            return 0;
    return 1;
}

static int workspace_is_zero(const sb_verify_workspace_t *workspace)
{
    const uint8_t *bytes = (const uint8_t *)workspace;
    for (unsigned i = 0; i < sizeof *workspace; ++i)
        if (bytes[i] != 0)
            return 0;
    return 1;
}

static void init_media(memory_media_t *media)
{
    uint8_t header[SB_MANIFEST_SIZE];
    memset(media, 0, sizeof *media);
    build_valid_header(header);
    memcpy(media->slot, header, sizeof header);
    for (unsigned i = 0; i < 128; ++i)
        media->slot[SB_RUNTIME_IMAGE_OFFSET + i] = (uint8_t)i;
}

static sb_status_t run_verify(memory_media_t *memory, uint8_t *runtime,
                              signature_ctx_t *sig_ctx,
                              sb_verify_workspace_t *workspace,
                              const sb_signature_verifier_t *override_verifier)
{
    const sb_boot_media_t media = {
        .read_exact = memory_read_exact,
        .ctx = memory,
        .slot_size = sizeof memory->slot
    };
    const sb_signature_verifier_t verifier = {
        .verify_p384 = verify_signature,
        .ctx = sig_ctx
    };
    const sb_manifest_policy_t policy = test_policy();
    sb_verify_result_t result;
    return sb_verify_runtime(&media, &policy, runtime, SB_RUNTIME_MAX_SIZE,
                             override_verifier ? override_verifier : &verifier,
                             workspace, &result);
}

static void test_verify_engine(void)
{
    memory_media_t media;
    uint8_t runtime[SB_RUNTIME_MAX_SIZE];
    sb_verify_workspace_t workspace;
    signature_ctx_t sig_ctx = { .accept = 1, .calls = 0 };

    init_media(&media);
    memset(&workspace, 0xcc, sizeof workspace);
    expect_true(run_verify(&media, runtime, &sig_ctx, &workspace, NULL) == SB_OK,
                "valid destination copy verifies");
    expect_true(sig_ctx.calls == 1, "signature backend called exactly once");
    expect_true(memcmp(runtime, media.slot + SB_RUNTIME_IMAGE_OFFSET, 128) == 0,
                "runtime destination contains exact image");
    expect_true(workspace_is_zero(&workspace), "workspace clears on success");

    init_media(&media);
    media.mutate_source_after_image_read = 1;
    sig_ctx.calls = 0;
    expect_true(run_verify(&media, runtime, &sig_ctx, &workspace, NULL) == SB_OK,
                "source mutation after copy cannot change verified destination");

    init_media(&media); media.slot[SB_RUNTIME_IMAGE_OFFSET + 7] ^= 1;
    sig_ctx.calls = 0;
    expect_true(run_verify(&media, runtime, &sig_ctx, &workspace, NULL) == SB_ERR_DIGEST,
                "destination image mutation rejected before signature");
    expect_true(sig_ctx.calls == 0, "bad measurement does not reach signature backend");
    expect_true(workspace_is_zero(&workspace), "workspace clears on digest failure");

    init_media(&media); media.slot[0x60] ^= 1;
    sig_ctx.calls = 0;
    expect_true(run_verify(&media, runtime, &sig_ctx, &workspace, NULL) == SB_ERR_SIGNATURE,
                "bad signature rejected");
    expect_true(sig_ctx.calls == 1, "bad signature checked once");

    init_media(&media); media.forced_status = SB_MEDIA_SHORT_READ;
    expect_true(run_verify(&media, runtime, &sig_ctx, &workspace, NULL) == SB_ERR_SHORT_READ,
                "short media read fails closed");

    init_media(&media); media.forced_status = SB_MEDIA_IO;
    expect_true(run_verify(&media, runtime, &sig_ctx, &workspace, NULL) == SB_ERR_MEDIA,
                "media I/O failure fails closed");

    init_media(&media);
    const sb_signature_verifier_t missing = { 0 };
    expect_true(run_verify(&media, runtime, &sig_ctx, &workspace, &missing) == SB_ERR_SIGNATURE,
                "missing production signature backend fails closed");
}

int main(void)
{
    test_sha384_kats();
    test_manifest_policy();
    test_verify_engine();
    if (tests_failed != 0) {
        fprintf(stderr, "%u/%u Stage 1 tests failed\n", tests_failed, tests_run);
        return 1;
    }
    printf("ALL %u STAGE1 TESTS PASSED\n", tests_run);
    return 0;
}
