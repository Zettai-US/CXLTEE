/* Public certificate fixtures from separate resets of the same physical GPU.
 * Pin matching is deliberately NOT sufficient to accept a current chain. */
#include "gv_x509.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define REQUIRE(x) do { if (!(x)) { fprintf(stderr, "FAIL line %d\n", __LINE__); return 1; } } while (0)
static unsigned char certs[6][8192];
static size_t sizes[6];

int main(int argc, char **argv)
{
    REQUIRE(argc == 8);
    for (unsigned i = 0; i < 6; ++i) {
        FILE *file = fopen(argv[i + 1], "rb");
        REQUIRE(file);
        sizes[i] = fread(certs[i], 1, sizeof certs[i], file);
        REQUIRE(sizes[i] && sizes[i] < sizeof certs[i] && !ferror(file));
        fclose(file);
    }
    const uint8_t *chain[] = {certs[0], certs[1], certs[2], certs[3]};
    size_t lengths[] = {sizes[0], sizes[1], sizes[2], sizes[3]};
    uint32_t days = (uint32_t)strtoul(argv[7], NULL, 10);
    gv_trust_anchor_t anchor;
    gv_ec_pubkey_t pin, actual, decoded;
    REQUIRE(gv_x509_build_ta(certs[4], sizes[4], &anchor) == GV_OK);
    REQUIRE(gv_x509_verify_chain(chain, lengths, 4, &anchor, days, 0, &pin) == GV_OK);
    REQUIRE(pin.qlen == 97);
    REQUIRE(gv_x509_verify_chain(chain, lengths, 4, &anchor, 1, 0, &actual) != GV_OK);
    chain[0] = certs[5]; lengths[0] = sizes[5];
    REQUIRE(gv_x509_verify_chain(chain, lengths, 4, &anchor, days, 0, &actual) == GV_OK);
    REQUIRE(actual.qlen == pin.qlen && !memcmp(actual.q, pin.q, pin.qlen));
    /* A malformed fresh signature still exposes the same parsed public key.
     * Full current-chain validation MUST reject it before the data gate. */
    certs[5][sizes[5] - 1] ^= 1;
    REQUIRE(gv_x509_leaf_pubkey(certs[5], sizes[5], &decoded) == GV_OK);
    REQUIRE(decoded.qlen == pin.qlen && !memcmp(decoded.q, pin.q, pin.qlen));
    REQUIRE(gv_x509_verify_chain(chain, lengths, 4, &anchor, days, 0, &actual) != GV_OK);
    chain[0] = certs[0]; lengths[0] = sizes[0];
    certs[0][sizes[0] - 1] ^= 1;
    REQUIRE(gv_x509_verify_chain(chain, lengths, 4, &anchor, days, 0, &actual) != GV_OK);
    puts("GPU BOOT IDENTITY TEST PASSED: real reset fixtures, pin continuity, date and signature rejection");
    return 0;
}
