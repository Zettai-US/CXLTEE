#include "td_x509_internal.h"
#include <assert.h>
#include <stdio.h>

static uint8_t ca_bytes[TD_X509_MAX_CERT_BYTES];
static uint8_t root_bytes[TD_X509_MAX_CERT_BYTES];
static td_cert_t ca, root;

static void load(const char *name, uint8_t *buf, td_cert_t *certificate)
{
    FILE *f = fopen(name, "rb");
    assert(f);
    size_t n = fread(buf, 1, TD_X509_MAX_CERT_BYTES, f);
    assert(!ferror(f) && fgetc(f) == EOF);
    assert(fclose(f) == 0);
    assert(td_cert_parse((td_der_t){buf, n}, certificate));
}

int LLVMFuzzerInitialize(int *argc, char ***argv)
{
    (void)argc; (void)argv;
    load("test/fixtures/certs/production-platform-ca.der", ca_bytes, &ca);
    load("test/fixtures/certs/intel-test-root.der", root_bytes, &root);
    return 0;
}

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    td_der_t der = {data, size};
    td_cert_t certificate;
    td_pck_identity_t identity = {0};
    uint64_t number;
    (void)td_cert_parse(der, &certificate);
    (void)td_sgx_extension(der, &identity);
    (void)td_crl_verify(der, &ca, (td_der_t){0}, UINT64_C(1792990800), &number);
    (void)td_crl_verify(der, &root, (td_der_t){0}, UINT64_C(1792990800), &number);
    (void)td_der_time(&der, &number);
    return 0;
}
