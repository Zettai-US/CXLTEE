#include "td_x509.h"
#include "td_x509_test.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

static unsigned char storage[8][TD_X509_MAX_CRL_BYTES];
static td_der_t input[8];

static td_der_t load(unsigned i, const char *name)
{
    char path[256];
    assert(snprintf(path, sizeof(path), "test/fixtures/certs/%s", name) > 0);
    FILE *f = fopen(path, "rb");
    assert(f);
    size_t n = fread(storage[i], 1, sizeof(storage[i]), f);
    assert(n && !ferror(f) && fgetc(f) == EOF);
    assert(fclose(f) == 0);
    input[i] = (td_der_t){storage[i], n};
    return input[i];
}

int main(void)
{
    const uint64_t now = UINT64_C(1792990800); /* Test date, not trusted hardware time. */
    td_der_t ca = load(0, "production-platform-ca.der");
    td_der_t root_crl = load(1, "production-root-crl.der");
    td_der_t ca_crl = load(2, "production-platform-crl.der");
    assert(td_x509_verify_pck_ca(ca, root_crl, ca_crl, now) == TD_X509_OK);
    assert(td_x509_verify_pck_ca(ca, root_crl, ca_crl, 0) == TD_X509_ERR_TIME);
    assert(td_x509_verify_pck_ca(ca, root_crl, ca_crl, UINT64_MAX) == TD_X509_ERR_TIME);
    assert(td_x509_verify_pck_ca(ca, root_crl, ca_crl, now + 60u*86400u) != TD_X509_OK);
    for (size_t i = 0; i < ca_crl.len; ++i)
        assert(td_x509_verify_pck_ca(ca, root_crl,
               (td_der_t){ca_crl.data, i}, now) != TD_X509_OK);

    td_der_t signing = load(3, "production-tcb-signer.der");
    uint8_t signing_point[65];
    assert(td_x509_verify_tcb_signer(signing, root_crl, now, signing_point) == TD_X509_OK);
    assert(signing_point[0] == 4);

    td_der_t leaf = load(3, "intel-test-pck.der");
    td_der_t test_ca = load(4, "intel-test-ca.der");
    td_der_t test_root = load(5, "intel-test-root.der");
    td_der_t test_root_crl = load(6, "intel-test-root-crl.der");
    td_der_t test_ca_crl = load(7, "intel-test-ca-crl.der");
    td_pck_identity_t identity;
    const unsigned char zero[sizeof(identity)] = {0};
    memset(&identity, 0xa5, sizeof(identity));
    assert(td_x509_verify_pck(leaf, test_ca, test_root_crl, test_ca_crl,
                              now, &identity) != TD_X509_OK);
    assert(memcmp(&identity, zero, sizeof(identity)) == 0);
    assert(td_x509_test_pck(test_root, leaf, test_ca, test_root_crl, test_ca_crl,
                            now, &identity) == TD_X509_OK);
    assert(identity.point[0] == 4);
    unsigned char old = storage[7][test_ca_crl.len - 1];
    storage[7][test_ca_crl.len - 1] ^= 1;
    assert(td_x509_test_pck(test_root, leaf, test_ca, test_root_crl, test_ca_crl,
                            now, &identity) != TD_X509_OK);
    assert(memcmp(&identity, zero, sizeof(identity)) == 0);
    storage[7][test_ca_crl.len - 1] = old;
    puts("X509 KAT: Intel production CA/CRLs/TCB signer and TEST-root PCK checks PASS");
    puts("No production PCK identity or complete TD proof tested.");
    return 0;
}
