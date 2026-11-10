#include "spdm_chain.h"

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

static size_t build(uint8_t *chain, const uint8_t *root, size_t root_len,
                    const uint8_t *intermediate, size_t intermediate_len,
                    const uint8_t *leaf, size_t leaf_len, int include_root)
{
    br_sha256_context hash;
    size_t length = 36u + intermediate_len + leaf_len +
                    (include_root ? root_len : 0u);
    size_t offset = 36u;

    chain[0] = (uint8_t)length;
    chain[1] = (uint8_t)(length >> 8);
    chain[2] = 0u;
    chain[3] = 0u;
    br_sha256_init(&hash);
    br_sha256_update(&hash, root, root_len);
    br_sha256_out(&hash, chain + 4u);
    if (include_root) {
        memcpy(chain + offset, root, root_len);
        offset += root_len;
    }
    memcpy(chain + offset, intermediate, intermediate_len);
    offset += intermediate_len;
    memcpy(chain + offset, leaf, leaf_len);
    return length;
}

int main(void)
{
    static const uint8_t leaf[] = { 0x30, 0x03, 0x02, 0x01, 0x11 };
    static const uint8_t intermediate[] = { 0x30, 0x03, 0x02, 0x01, 0x19 };
    static const uint8_t root[] = { 0x30, 0x03, 0x02, 0x01, 0x22 };
    static const uint8_t other_root[] = { 0x30, 0x03, 0x02, 0x01, 0x23 };
    uint8_t chain[128];
    cxltee_spdm_chain_t parsed;
    size_t length = build(chain, root, sizeof root, intermediate,
                          sizeof intermediate, leaf, sizeof leaf, 1);

    expect(cxltee_spdm_chain_parse_sha256(chain, length, root, sizeof root,
                                           &parsed) == 1 &&
           parsed.n_certs == 2u &&
           parsed.certs[0] == chain + length - sizeof leaf &&
           parsed.certs[1] == chain + 36u + sizeof root &&
           parsed.cert_lens[0] == sizeof leaf,
           "root-first SPDM chain is reversed and drops provisioned root");

    length = build(chain, root, sizeof root, intermediate,
                   sizeof intermediate, leaf, sizeof leaf, 0);
    expect(cxltee_spdm_chain_parse_sha256(chain, length, root, sizeof root,
                                           &parsed) == 1 &&
           parsed.n_certs == 2u &&
           parsed.certs[0] == chain + length - sizeof leaf,
           "SPDM chain may omit root when RootHash matches provisioning");

    chain[0] ^= 1u;
    expect(!cxltee_spdm_chain_parse_sha256(chain, length, root, sizeof root,
                                            &parsed),
           "declared chain length mismatch is rejected");
    chain[0] ^= 1u;
    chain[2] = 1u;
    expect(!cxltee_spdm_chain_parse_sha256(chain, length, root, sizeof root,
                                            &parsed),
           "nonzero reserved field is rejected");
    chain[2] = 0u;
    chain[4] ^= 1u;
    expect(!cxltee_spdm_chain_parse_sha256(chain, length, root, sizeof root,
                                            &parsed),
           "forged root hash is rejected");
    chain[4] ^= 1u;
    expect(!cxltee_spdm_chain_parse_sha256(chain, length, other_root,
                                            sizeof other_root, &parsed),
           "RootHash must bind the provisioned root");
    chain[36] = 0x31u;
    expect(!cxltee_spdm_chain_parse_sha256(chain, length, root, sizeof root,
                                            &parsed),
           "non-certificate DER object is rejected");
    chain[36] = 0x30u;
    chain[37] = 0x80u;
    expect(!cxltee_spdm_chain_parse_sha256(chain, length, root, sizeof root,
                                            &parsed),
           "indefinite DER length is rejected");

    /* Same DER certificates, with NVIDIA's SHA-384 RootHash wire profile. */
    for (int include_root = 0; include_root <= 1; ++include_root) {
        length = build(chain, root, sizeof root, intermediate,
                       sizeof intermediate, leaf, sizeof leaf, include_root);
        memmove(chain + 52u, chain + 36u, length - 36u);
        length += 16u;
        chain[0] = (uint8_t)length; chain[1] = (uint8_t)(length >> 8);
        br_sha384_context hash;
        br_sha384_init(&hash);
        br_sha384_update(&hash, root, sizeof root);
        br_sha384_out(&hash, chain + 4u);
        expect(cxltee_spdm_chain_parse_sha384(chain, length, root, sizeof root,
                                               &parsed) && parsed.n_certs == 2u &&
               parsed.certs[0] == chain + length - sizeof leaf &&
               parsed.cert_lens[1] == sizeof intermediate,
               "SHA-384 chain binds root and returns leaf-first peers");
        expect(!cxltee_spdm_chain_parse_sha256(chain, length, root, sizeof root,
                                                &parsed),
               "SHA-384 chain is not accepted under the SHA-256 profile");
        chain[51] ^= 1u;
        expect(!cxltee_spdm_chain_parse_sha384(chain, length, root, sizeof root,
                                                &parsed) && parsed.n_certs == 0,
               "SHA-384 root hash validates all 48 bytes and clears output");
        chain[51] ^= 1u;
        expect(!cxltee_spdm_chain_parse_sha384(chain, length, other_root,
                                                sizeof other_root, &parsed),
               "SHA-384 root must match provisioning");
        chain[0] ^= 1u;
        expect(!cxltee_spdm_chain_parse_sha384(chain, length, root, sizeof root,
                                                &parsed),
               "SHA-384 declared length mismatch is rejected");
        chain[0] ^= 1u; chain[52] = 0x31u;
        expect(!cxltee_spdm_chain_parse_sha384(chain, length, root, sizeof root,
                                                &parsed),
               "SHA-384 malformed DER is rejected");
    }
    expect(!cxltee_spdm_chain_parse_sha384(chain, 51, root, sizeof root, &parsed),
           "truncated SHA-384 chain header is rejected");

    if (failures != 0u) {
        fprintf(stderr, "%u/%u SPDM chain tests failed\n", failures, tests);
        return 1;
    }
    printf("ALL cxltee_spdm_chain TESTS PASSED (%u checks)\n", tests);
    return 0;
}
