/* gv_crypto.c — ECDSA-P384/SHA-384 verification of the attestation report. */
#include "gv_crypto.h"
#include "bearssl.h"

void gv_sha384(const uint8_t *data, size_t len, uint8_t out[48])
{
    br_sha384_context ctx;
    br_sha384_init(&ctx);
    br_sha384_update(&ctx, data, len);
    br_sha384_out(&ctx, out);
}

gv_status_t gv_verify_report_signature(const gv_report_t *rep,
                                       const gv_ec_pubkey_t *leaf)
{
    if (rep == NULL || leaf == NULL) return GV_ERR_NULL;
    if (rep->signed_data == NULL || rep->signature == NULL) return GV_ERR_NULL;
    if (leaf->curve != BR_EC_secp384r1) return GV_ERR_CURVE;

    uint8_t hash[48];
    gv_sha384(rep->signed_data, rep->signed_len, hash);

    br_ec_public_key pk;
    pk.curve = leaf->curve;
    pk.q     = (unsigned char *)leaf->q;   /* BearSSL takes non-const; not mutated */
    pk.qlen  = leaf->qlen;

    /* raw r||s verification (48+48 for P-384) with the constant-time i31 impl */
    uint32_t ok = br_ecdsa_i31_vrfy_raw(&br_ec_prime_i31,
                                        hash, sizeof(hash),
                                        &pk,
                                        rep->signature, rep->signature_len);
    return ok ? GV_OK : GV_ERR_SIG_VERIFY;
}
