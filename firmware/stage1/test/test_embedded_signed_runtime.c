#include "sb_embedded_media.h"
#include "bearssl.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static uint8_t slot[SB_EMBEDDED_SLOT_SIZE], output[0x40000], public_key[97];
static sb_verify_workspace_t workspace;
static int verify(void *ctx, uint16_t key_id, const uint8_t digest[48], const uint8_t signature[96])
{
    (void)ctx;
    br_ec_public_key key = {BR_EC_secp384r1, public_key, sizeof public_key};
    return key_id == 0 && br_ecdsa_i31_vrfy_raw(&br_ec_prime_i31, digest, 48, &key, signature, 96);
}
static void load(const char *path, uint8_t *data, size_t capacity)
{
    FILE *f = fopen(path, "rb");
    if (!f) { perror(path); exit(2); }
    size_t n = fread(data, 1, capacity, f);
    if (!n || fgetc(f) != EOF) exit(2);
    fclose(f);
}
int main(int argc, char **argv)
{
    if (argc != 3) return 2;
    memset(slot, 0xff, sizeof slot);
    load(argv[1], slot, sizeof slot); load(argv[2], public_key, sizeof public_key);
    sb_embedded_media_t source = {slot, sizeof slot};
    sb_boot_media_t media = {sb_embedded_read_exact, &source, sizeof slot};
    sb_manifest_policy_t policy = {sizeof slot, 1, 1};
    sb_signature_verifier_t verifier = {verify, NULL};
    sb_verify_result_t result;
    if (sb_verify_runtime(&media, &policy, output, sizeof output, &verifier, &workspace, &result) != SB_OK)
        return 3;
    puts("PASS: actual GPU-configured signed runtime through embedded adapter and Stage1 verifier");
    const unsigned mutations[] = {256 + 100, 0x60, 12};
    for (unsigned i = 0; i < sizeof mutations / sizeof mutations[0]; ++i) {
        slot[mutations[i]] ^= 1;
        if (sb_verify_runtime(&media, &policy, output, sizeof output, &verifier, &workspace, &result) == SB_OK)
            return 4;
        slot[mutations[i]] ^= 1;
    }
    policy.min_security_version = 2;
    if (sb_verify_runtime(&media, &policy, output, sizeof output, &verifier, &workspace, &result) == SB_OK)
        return 5;
    puts("PASS: modified payload/signature/SVN and signed rollback image rejected");
    memset(output, 0xaa, 16);
    if (sb_embedded_read_exact(&source, UINT32_MAX, output, 16) != SB_MEDIA_BOUNDS) return 6;
    for (unsigned i = 0; i < 16; ++i) if (output[i]) return 7;
    puts("PASS: overflowing media offset rejected and destination cleared");
    return 0;
}
