#include "sb_runtime_profile.h"

#include "bearssl.h"

#include <stdint.h>
#include <stdio.h>
#include <string.h>

static unsigned tests;
static unsigned failures;

static void expect(int condition, const char *name)
{
    ++tests;
    if (condition)
        printf("PASS: %s\n", name);
    else {
        ++failures;
        fprintf(stderr, "FAIL: %s\n", name);
    }
}

static sb_runtime_profile_t valid_profile(void)
{
    sb_runtime_profile_t profile;
    memset(&profile, 0, sizeof profile);
    profile.flash_slot_base = UINT32_C(0x100000);
    profile.flash_chip_select = 0u;
    profile.signing_key_count = 1u;
    profile.iopmp_entry_count = 1u;
    profile.manifest.slot_size = UINT32_C(0x80000);
    profile.manifest.min_security_version = 7u;
    profile.manifest.allowed_key_mask = UINT64_C(1) << 3;
    profile.signing_keys[0].key_id = 3u;
    profile.signing_keys[0].public_key[0] = 0x04u;
    profile.pmp.runtime = (sb_pmp_region_t){
        UINT64_C(0x80040000), UINT64_C(0x40000), SB_PMP_RX
    };
    profile.pmp.workspace = (sb_pmp_region_t){
        UINT64_C(0x80080000), UINT64_C(0x10000), SB_PMP_RW
    };
    profile.pmp.shared_ciphertext = (sb_pmp_region_t){
        UINT64_C(0x100000000), UINT64_C(0x40000000), SB_PMP_RW
    };
    profile.pmp.safe_mmio = (sb_pmp_region_t){
        UINT64_C(0x47ffc0000), UINT64_C(0x40000), SB_PMP_RW
    };
    profile.iopmp[0].enable = 1u;
    profile.iopmp[0].allow_read = 1u;
    profile.iopmp[0].allow_write = 1u;
    profile.iopmp[0].source_mask = UINT16_C(0x0003);
    profile.iopmp[0].base = UINT64_C(0x100000000);
    profile.iopmp[0].limit = UINT64_C(0x13fffffff);
    return profile;
}

static void test_validation(void)
{
    sb_runtime_profile_t profile = valid_profile();
    expect(sb_runtime_profile_validate(&profile),
           "complete runtime profile validates");
    profile.media_kind = SB_RUNTIME_MEDIA_EMBEDDED_ROM;
    profile.flash_slot_base = UINT32_C(0x800a0000);
    profile.manifest.slot_size = UINT32_C(0x20000);
    expect(sb_runtime_profile_validate(&profile), "fixed embedded ROM profile validates");
    profile.flash_slot_base += 8;
    expect(!sb_runtime_profile_validate(&profile), "wrong embedded ROM address rejected");
    profile = valid_profile(); profile.media_kind = 2;
    expect(!sb_runtime_profile_validate(&profile), "unknown boot medium rejected");
    profile = valid_profile(); profile.flash_chip_select = 4;
    expect(!sb_runtime_profile_validate(&profile), "unsupported SDM chip select rejected");
    profile = valid_profile();
    profile.pmp.shared_ciphertext = (sb_pmp_region_t){UINT64_C(0x800a0000), UINT64_C(0x20000), SB_PMP_RW};
    expect(!sb_runtime_profile_validate(&profile), "boot ROM cannot be shared runtime memory");
    profile = valid_profile();
    profile.manifest.min_security_version = 0u;
    expect(!sb_runtime_profile_validate(&profile),
           "zero anti-rollback floor is rejected");
    profile = valid_profile(); profile.manifest.allowed_key_mask ^= 1u;
    expect(!sb_runtime_profile_validate(&profile),
           "key mask must exactly match provisioned keys");
    profile = valid_profile(); profile.signing_keys[0].public_key[0] = 0x03u;
    expect(!sb_runtime_profile_validate(&profile),
           "compressed or malformed P-384 key is rejected");
    profile = valid_profile(); profile.iopmp[0].source_mask = 0u;
    expect(!sb_runtime_profile_validate(&profile),
           "enabled IOPMP entry needs a source mask");
    profile = valid_profile(); profile.iopmp[0] =
        (sb_runtime_iopmp_entry_t){ 0 };
    expect(!sb_runtime_profile_validate(&profile),
           "declared IOPMP entries cannot be disabled placeholders");
    profile = valid_profile(); profile.pmp.runtime.permissions = SB_PMP_RWX;
    expect(!sb_runtime_profile_validate(&profile),
           "runtime PMP policy must preserve W xor X");
    profile = valid_profile(); profile.pmp.runtime.base = UINT64_C(0x80100000);
    expect(!sb_runtime_profile_validate(&profile),
           "runtime PMP region is pinned to private runtime RAM");
    profile = valid_profile(); profile.pmp.safe_mmio = (sb_pmp_region_t){ 0 };
    expect(!sb_runtime_profile_validate(&profile),
           "handoff policy must retain the fail-stop command path");
    profile = valid_profile(); profile.pmp.safe_mmio = (sb_pmp_region_t){
        UINT64_C(0x47ff80000), UINT64_C(0x80000), SB_PMP_RW
    };
    expect(!sb_runtime_profile_validate(&profile),
           "runtime MMIO authority cannot be widened");
    profile = valid_profile(); profile.pmp.safe_mmio = (sb_pmp_region_t){
        UINT64_C(0x47fff0000), UINT64_C(0x10000), SB_PMP_RW
    };
    expect(!sb_runtime_profile_validate(&profile),
           "runtime MMIO policy must include courier and SDM pages");
}

static void test_signature(void)
{
    sb_runtime_profile_t profile = valid_profile();
    uint8_t private_bytes[48] = { 0 };
    uint8_t digest[48];
    uint8_t signature[96];
    br_ec_private_key private_key;
    br_ec_public_key public_key;
    size_t public_length;
    size_t signature_length;

    private_bytes[47] = 1u;
    memset(digest, 0xa5, sizeof digest);
    private_key.curve = BR_EC_secp384r1;
    private_key.x = private_bytes;
    private_key.xlen = sizeof private_bytes;
    public_length = br_ec_compute_pub(&br_ec_prime_i31, &public_key,
                                      profile.signing_keys[0].public_key,
                                      &private_key);
    expect(public_length == SB_RUNTIME_P384_PUBLIC_KEY_SIZE,
           "test P-384 public key is uncompressed");
    signature_length = br_ecdsa_i31_sign_raw(
        &br_ec_prime_i31, &br_sha384_vtable, digest, &private_key, signature);
    expect(signature_length == SB_P384_SIGNATURE_SIZE,
           "test raw P-384 signature generated");
    expect(sb_runtime_verify_p384(&profile, 3u, digest, signature) == 1,
           "provisioned P-384 runtime signature verifies");
    signature[0] ^= 1u;
    expect(sb_runtime_verify_p384(&profile, 3u, digest, signature) == 0,
           "tampered runtime signature is rejected");
    signature[0] ^= 1u;
    expect(sb_runtime_verify_p384(&profile, 2u, digest, signature) == 0,
           "unknown runtime signing key is rejected");
}

int main(void)
{
    test_validation();
    test_signature();
    if (failures != 0u) {
        fprintf(stderr, "%u/%u runtime profile tests failed\n", failures, tests);
        return 1;
    }
    printf("ALL sb_runtime_profile TESTS PASSED (%u checks)\n", tests);
    return 0;
}
