#include "td_quote.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static unsigned char quote[TD_QUOTE_MAX_BYTES + 1];
static unsigned char copy[TD_QUOTE_MAX_BYTES + 1];
static unsigned char pk[65];

static size_t read_file(const char *name, void *dst, size_t capacity)
{
    FILE *f = fopen(name, "rb");
    assert(f);
    size_t n = fread(dst, 1, capacity, f);
    assert(!ferror(f) && fgetc(f) == EOF);
    assert(fclose(f) == 0);
    return n;
}

static void rejected(const unsigned char *p, size_t n)
{
    td_quote_view_t v;
    unsigned char zeros[sizeof(v)] = {0};
    memset(&v, 0xa5, sizeof(v));
    assert(td_quote_parse(p, n, &v) != TD_QUOTE_OK);
    assert(memcmp(&v, zeros, sizeof(v)) == 0);
}

int main(void)
{
    size_t n = read_file("test/fixtures/intel-tdx-quote.dat", quote, sizeof(quote));
    assert(read_file("test/fixtures/intel-test-pck-public.bin", pk, sizeof(pk) + 0u) == 65);
    td_quote_view_t v;
    assert(td_quote_parse(quote, n, &v) == TD_QUOTE_OK);
    assert(v.version == 4 && v.report_len == 584 && v.signed_len == 632);
    assert(v.report == quote + 48 && v.quote_signature == quote + 636);
    assert(td_quote_check_signature_links(quote, n, pk) == TD_QUOTE_OK);
    for (size_t len = 0; len < n; ++len) rejected(quote, len);
    rejected(NULL, 0);
    rejected(quote, TD_QUOTE_MAX_BYTES + 1);
    memcpy(copy, quote, n);
    copy[n] = 0;
    rejected(copy, n + 1);
    assert(td_quote_parse(quote, n, NULL) == TD_QUOTE_ERR_NULL);
    assert(td_quote_check_signature_links(NULL, n, pk) == TD_QUOTE_ERR_NULL);
    assert(td_quote_check_signature_links(quote, n, NULL) == TD_QUOTE_ERR_NULL);

    /* Every covered report/signature/key/auth byte must be authenticated. */
    const unsigned char *regions[] = {v.report, v.quote_signature,
        v.attestation_key, v.qe_report, v.qe_report_signature, v.qe_auth_data};
    const size_t sizes[] = {v.report_len, 64, 64, 384, 64, v.qe_auth_len};
    size_t flips = 0;
    for (size_t region = 0; region < sizeof(sizes)/sizeof(sizes[0]); ++region) {
        for (size_t i = 0; i < sizes[region]; ++i) {
            size_t at = (size_t)(regions[region] - quote) + i;
            memcpy(copy, quote, n);
            copy[at] ^= 1;
            assert(td_quote_check_signature_links(copy, n, pk) != TD_QUOTE_OK);
            ++flips;
        }
    }
    const size_t length_offsets[] = {632, 766, 1218, 1222};
    for (size_t i = 0; i < sizeof(length_offsets)/sizeof(length_offsets[0]); ++i) {
        memcpy(copy, quote, n);
        memset(copy + length_offsets[i], 0xff, i == 2 ? 2 : 4);
        rejected(copy, n);
    }
    const size_t header_offsets[] = {0, 2, 4, 8, 12, 764, 1220};
    for (size_t i = 0; i < sizeof(header_offsets)/sizeof(header_offsets[0]); ++i) {
        memcpy(copy, quote, n);
        copy[header_offsets[i]] ^= 1;
        rejected(copy, n);
    }
    /* Invalid destination aliases must leave both the wire and output intact. */
    memcpy(copy, quote, n);
    assert(td_quote_parse(copy, n, (td_quote_view_t *)(void *)copy) == TD_QUOTE_ERR_ALIAS);
    assert(memcmp(copy, quote, n) == 0);
    puts("Intel synthetic fixture only: not a production TD identity.");
    printf("quote KAT: %zu truncations, %zu authenticated-byte mutations PASS\n", n, flips);
    return 0;
}
