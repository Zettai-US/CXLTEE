#include "sb_spdm_cert_chain.h"
#include "sb_stage1.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ROOT "gpu_verifier/third_party/BearSSL/test/x509/root-p384.crt"
#define ICA1 "gpu_verifier/third_party/BearSSL/test/x509/ica1-p384.crt"
#define ICA2 "gpu_verifier/third_party/BearSSL/test/x509/ica2-p384.crt"
#define LEAF "gpu_verifier/third_party/BearSSL/test/x509/ee-p384.crt"
#define WRONG_ROOT "gpu_verifier/third_party/BearSSL/test/x509/root-p256.crt"

static unsigned tests_run;
static unsigned tests_failed;

static void expect_status(sb_spdm_cert_status_t actual,
                          sb_spdm_cert_status_t expected,
                          const char *label)
{
    ++tests_run;
    if (actual != expected) {
        ++tests_failed;
        fprintf(stderr, "FAIL: %s (status %d, expected %d)\n",
                label, (int)actual, (int)expected);
    } else {
        printf("PASS: %s\n", label);
    }
}

static uint8_t *load_file(const char *path, size_t *length)
{
    FILE *file = fopen(path, "rb");
    uint8_t *bytes;
    long size;
    if (file == NULL || fseek(file, 0, SEEK_END) != 0 ||
        (size = ftell(file)) <= 0 || fseek(file, 0, SEEK_SET) != 0)
        abort();
    bytes = malloc((size_t)size);
    if (bytes == NULL || fread(bytes, 1, (size_t)size, file) != (size_t)size)
        abort();
    fclose(file);
    *length = (size_t)size;
    return bytes;
}

static void put_le16(uint8_t *bytes, uint16_t value)
{
    bytes[0] = (uint8_t)value;
    bytes[1] = (uint8_t)(value >> 8);
}

static int bytes_are_zero(const uint8_t *bytes, size_t length)
{
    for (size_t i = 0; i < length; ++i) {
        if (bytes[i] != 0u)
            return 0;
    }
    return 1;
}

int main(void)
{
    const char *paths[] = {ROOT, ICA1, ICA2, LEAF};
    uint8_t *certs[4];
    size_t lengths[4];
    size_t root_length;
    uint8_t *root = load_file(ROOT, &root_length);
    size_t wrong_root_length;
    uint8_t *wrong_root = load_file(WRONG_ROOT, &wrong_root_length);
    size_t chain_length = 4u + 48u;
    uint8_t digest[48];
    sb_sha384_ctx_t sha;
    uint8_t public_key[97];

    for (size_t i = 0; i < 4; ++i) {
        certs[i] = load_file(paths[i], &lengths[i]);
        chain_length += lengths[i];
    }
    uint8_t *chain = calloc(1, chain_length);
    if (chain == NULL)
        abort();
    put_le16(chain, (uint16_t)chain_length);
    sb_sha384_init(&sha);
    sb_sha384_update(&sha, root, root_length);
    sb_sha384_final(&sha, digest);
    memcpy(chain + 4, digest, sizeof digest);
    size_t offset = 52;
    for (size_t i = 0; i < 4; ++i) {
        memcpy(chain + offset, certs[i], lengths[i]);
        offset += lengths[i];
    }

    memset(public_key, 0xa5, sizeof public_key);
    expect_status(sb_spdm_cert_chain_verify(
                      chain, chain_length, root, root_length,
                      739768u, 0u, public_key),
                  SB_SPDM_CERT_OK,
                  "SPDM P-384 chain validates to provisioned root");
    expect_status(public_key[0] == 0x04 &&
                      !bytes_are_zero(public_key + 1, sizeof public_key - 1)
                      ? SB_SPDM_CERT_OK : SB_SPDM_CERT_KEY,
                  SB_SPDM_CERT_OK,
                  "validated leaf P-384 public key extracted");

    chain[4] ^= 1u;
    memset(public_key, 0xa5, sizeof public_key);
    expect_status(sb_spdm_cert_chain_verify(
                      chain, chain_length, root, root_length,
                      739768u, 0u, public_key),
                  SB_SPDM_CERT_ROOT_HASH,
                  "tampered SPDM root hash rejected");
    expect_status(bytes_are_zero(public_key, sizeof public_key)
                      ? SB_SPDM_CERT_OK : SB_SPDM_CERT_KEY,
                  SB_SPDM_CERT_OK,
                  "failed chain clears leaf key output");
    chain[4] ^= 1u;

    chain[2] = 1;
    expect_status(sb_spdm_cert_chain_verify(
                      chain, chain_length, root, root_length,
                      739768u, 0u, public_key),
                  SB_SPDM_CERT_FORMAT,
                  "nonzero SPDM certificate reserved field rejected");
    chain[2] = 0;

    put_le16(chain, (uint16_t)(chain_length - 1));
    expect_status(sb_spdm_cert_chain_verify(
                      chain, chain_length, root, root_length,
                      739768u, 0u, public_key),
                  SB_SPDM_CERT_FORMAT,
                  "certificate total length mismatch rejected");
    put_le16(chain, (uint16_t)chain_length);

    expect_status(sb_spdm_cert_chain_verify(
                      chain, chain_length - 1, root, root_length,
                      739768u, 0u, public_key),
                  SB_SPDM_CERT_FORMAT,
                  "truncated DER chain rejected");
    expect_status(sb_spdm_cert_chain_verify(
                      chain, chain_length, wrong_root, wrong_root_length,
                      739768u, 0u, public_key),
                  SB_SPDM_CERT_ROOT_HASH,
                  "wrong provisioned root rejected before X.509 validation");

    uint8_t saved = chain[52];
    chain[52] = 0x31;
    expect_status(sb_spdm_cert_chain_verify(
                      chain, chain_length, root, root_length,
                      739768u, 0u, public_key),
                  SB_SPDM_CERT_DER,
                  "non-SEQUENCE certificate rejected");
    chain[52] = saved;

    for (size_t i = 0; i < 4; ++i)
        free(certs[i]);
    free(root);
    free(wrong_root);
    free(chain);

    if (tests_failed != 0) {
        fprintf(stderr, "%u/%u tests failed\n", tests_failed, tests_run);
        return 1;
    }
    printf("ALL sb_spdm_cert_chain TESTS PASSED (%u checks)\n", tests_run);
    return 0;
}
