#include "td_quote.h"
#include "bearssl.h"
#include <string.h>

static int verify(const uint8_t *message, size_t length,
                  const uint8_t signature[64], const uint8_t point[65])
{
    uint8_t digest[32];
    br_sha256_context hash;
    br_ec_public_key key;
    if (point[0] != 4) return 0;
    br_sha256_init(&hash);
    br_sha256_update(&hash, message, length);
    br_sha256_out(&hash, digest);
    key.curve = BR_EC_secp256r1;
    key.q = (unsigned char *)point; /* BearSSL does not mutate this input. */
    key.qlen = 65;
    return br_ecdsa_i31_vrfy_raw(&br_ec_prime_i31, digest, sizeof(digest),
                                &key, signature, 64) != 0;
}

td_quote_status_t td_quote_check_signature_links(const uint8_t *quote,
                                                size_t quote_len,
                                                const uint8_t pck_point[65])
{
    td_quote_view_t view;
    uint8_t digest[32], attestation_point[65];
    br_sha256_context hash;
    if (!quote || !pck_point) return TD_QUOTE_ERR_NULL;
    td_quote_status_t status = td_quote_parse(quote, quote_len, &view);
    if (status != TD_QUOTE_OK) return status;
    if (!verify(view.qe_report, 384, view.qe_report_signature, pck_point))
        return TD_QUOTE_ERR_SIGNATURE;
    br_sha256_init(&hash);
    br_sha256_update(&hash, view.attestation_key, 64);
    br_sha256_update(&hash, view.qe_auth_data, view.qe_auth_len);
    br_sha256_out(&hash, digest);
    unsigned mismatch = 0;
    for (size_t i = 0; i < sizeof(digest); ++i) {
        mismatch |= digest[i] ^ view.qe_report[320 + i];
        mismatch |= view.qe_report[352 + i];
    }
    if (mismatch) return TD_QUOTE_ERR_BINDING;
    attestation_point[0] = 4;
    memcpy(attestation_point + 1, view.attestation_key, 64);
    if (!verify(view.signed_data, view.signed_len, view.quote_signature,
                attestation_point)) return TD_QUOTE_ERR_SIGNATURE;
    return TD_QUOTE_OK;
}
