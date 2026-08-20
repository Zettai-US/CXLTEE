/* gv_x509.c — extract the leaf certificate's EC public key (BearSSL decoder). */
#include "gv_x509.h"
#include "bearssl.h"

#include <string.h>   /* memcpy — provided by the platform (host libc / rv64 shim) */

gv_status_t gv_x509_leaf_pubkey(const uint8_t *cert_der, size_t der_len,
                                gv_ec_pubkey_t *out)
{
    if (cert_der == NULL || out == NULL) return GV_ERR_NULL;

    br_x509_decoder_context dc;
    br_x509_decoder_init(&dc, NULL, NULL);          /* no DN callback */
    br_x509_decoder_push(&dc, cert_der, der_len);

    if (br_x509_decoder_last_error(&dc) != 0) return GV_ERR_CERT_DECODE;

    br_x509_pkey *pk = br_x509_decoder_get_pkey(&dc);
    if (pk == NULL) return GV_ERR_CERT_DECODE;
    if (pk->key_type != BR_KEYTYPE_EC) return GV_ERR_KEYTYPE;
    if (pk->key.ec.curve != BR_EC_secp384r1) return GV_ERR_CURVE;
    if (pk->key.ec.qlen == 0 || pk->key.ec.qlen > sizeof(out->q))
        return GV_ERR_CERT_DECODE;

    out->curve = pk->key.ec.curve;
    out->qlen  = pk->key.ec.qlen;
    memcpy(out->q, pk->key.ec.q, pk->key.ec.qlen);  /* copy out of decoder ctx */
    return GV_OK;
}

/* ---- trust anchor + chain validation ------------------------------------ */

/* Capture the subject DN emitted by the x509 decoder into a bounded buffer. */
struct dn_capture { unsigned char *buf; size_t len, cap; };
static void dn_append(void *vctx, const void *buf, size_t len)
{
    struct dn_capture *d = vctx;
    if (d->len <= d->cap && len <= d->cap - d->len)
        memcpy(d->buf + d->len, buf, len);
    d->len += len;   /* keep counting so overflow is detectable */
}

gv_status_t gv_x509_build_ta(const uint8_t *root_der, size_t der_len,
                             gv_trust_anchor_t *out)
{
    if (root_der == NULL || out == NULL) return GV_ERR_NULL;

    struct dn_capture dnc = { out->dn, 0, sizeof(out->dn) };
    br_x509_decoder_context dc;
    br_x509_decoder_init(&dc, dn_append, &dnc);
    br_x509_decoder_push(&dc, root_der, der_len);

    if (br_x509_decoder_last_error(&dc) != 0) return GV_ERR_CERT_DECODE;
    if (dnc.len > sizeof(out->dn)) return GV_ERR_CERT_DECODE;   /* DN overflowed */

    br_x509_pkey *pk = br_x509_decoder_get_pkey(&dc);
    if (pk == NULL) return GV_ERR_CERT_DECODE;
    if (pk->key_type != BR_KEYTYPE_EC) return GV_ERR_KEYTYPE;
    if (pk->key.ec.curve != BR_EC_secp384r1) return GV_ERR_CURVE;
    if (pk->key.ec.qlen == 0 || pk->key.ec.qlen > sizeof(out->q))
        return GV_ERR_CERT_DECODE;

    memcpy(out->q, pk->key.ec.q, pk->key.ec.qlen);
    out->ta.dn.data       = out->dn;
    out->ta.dn.len        = dnc.len;
    out->ta.flags         = BR_X509_TA_CA;
    out->ta.pkey.key_type = BR_KEYTYPE_EC;
    out->ta.pkey.key.ec.curve = pk->key.ec.curve;
    out->ta.pkey.key.ec.q     = out->q;
    out->ta.pkey.key.ec.qlen  = pk->key.ec.qlen;
    return GV_OK;
}

gv_status_t gv_x509_verify_chain(const uint8_t *const *certs, const size_t *lens,
                                 size_t n, const gv_trust_anchor_t *ta,
                                 uint32_t days, uint32_t seconds,
                                 gv_ec_pubkey_t *out_leaf)
{
    if (certs == NULL || lens == NULL || ta == NULL || out_leaf == NULL)
        return GV_ERR_NULL;
    if (n == 0) return GV_ERR_CERT_CHAIN;

    br_x509_minimal_context mc;
    br_x509_minimal_init(&mc, &br_sha256_vtable, &ta->ta, 1);
    br_x509_minimal_set_hash(&mc, br_sha256_ID, &br_sha256_vtable);
    br_x509_minimal_set_hash(&mc, br_sha384_ID, &br_sha384_vtable);
    br_x509_minimal_set_ecdsa(&mc, &br_ec_prime_i31, &br_ecdsa_i31_vrfy_asn1);
    br_x509_minimal_set_time(&mc, days, seconds);

    const br_x509_class **xc = &mc.vtable;
    (*xc)->start_chain(xc, NULL);
    for (size_t i = 0; i < n; i++) {
        (*xc)->start_cert(xc, (uint32_t)lens[i]);
        (*xc)->append(xc, certs[i], lens[i]);
        (*xc)->end_cert(xc);
    }
    unsigned err = (*xc)->end_chain(xc);
    if (err != 0) return GV_ERR_CERT_CHAIN;

    unsigned usages = 0;
    const br_x509_pkey *pk = (*xc)->get_pkey(xc, &usages);
    if (pk == NULL) return GV_ERR_CERT_CHAIN;
    if (pk->key_type != BR_KEYTYPE_EC) return GV_ERR_KEYTYPE;
    if (pk->key.ec.curve != BR_EC_secp384r1) return GV_ERR_CURVE;
    if (pk->key.ec.qlen == 0 || pk->key.ec.qlen > sizeof(out_leaf->q))
        return GV_ERR_CERT_DECODE;

    out_leaf->curve = pk->key.ec.curve;
    out_leaf->qlen  = pk->key.ec.qlen;
    memcpy(out_leaf->q, pk->key.ec.q, pk->key.ec.qlen);
    return GV_OK;
}

/* ---- Blackwell DICE FWID extension (OID 2.23.133.5.4.1.1) ---------------- */

/* Read one definite-length DER TLV at *p (bounded by end). Returns the content
 * pointer, sets *tag and *clen, and advances *p past the whole TLV. NULL on any
 * malformation (indefinite length, overflow, truncation). */
static const uint8_t *der_tlv(const uint8_t **p, const uint8_t *end,
                              uint8_t *tag, size_t *clen)
{
    const uint8_t *q = *p;
    if (q >= end) return NULL;
    *tag = *q++;
    if (q >= end) return NULL;
    size_t l = *q++;
    if (l & 0x80) {
        int nb = (int)(l & 0x7f);
        if (nb < 1 || nb > 4 || q + nb > end) return NULL;
        l = 0;
        while (nb--) l = (l << 8) | *q++;
    }
    if (l > (size_t)(end - q)) return NULL;
    *clen = l;
    *p = q + l;
    return q;
}

gv_status_t gv_x509_dice_fwid(const uint8_t *cert_der, size_t der_len,
                              uint8_t out_fwid[48])
{
    if (cert_der == NULL || out_fwid == NULL) return GV_ERR_NULL;

    /* Locate the Blackwell FWID extension by its encoded OID:
     * 2.23.133.5.4.1.1 -> 06 07 67 81 05 05 04 01 01. The cert is already
     * chain-validated (NVIDIA-signed) before this runs, and the extracted value
     * is only *compared* to the (also-signed) report FWID, so an OID scan is
     * safe here — a mis-locate cannot forge a match. */
    static const uint8_t oid[] = {0x06,0x07,0x67,0x81,0x05,0x05,0x04,0x01,0x01};
    const uint8_t *end = cert_der + der_len, *after = NULL;
    if (der_len < sizeof(oid)) return GV_ERR_NOT_FOUND;
    for (size_t i = 0; i + sizeof(oid) <= der_len; i++) {
        if (memcmp(cert_der + i, oid, sizeof(oid)) == 0) { after = cert_der + i + sizeof(oid); break; }
    }
    if (after == NULL) return GV_ERR_NOT_FOUND;

    const uint8_t *p = after;
    uint8_t tag; size_t cl;
    const uint8_t *c = der_tlv(&p, end, &tag, &cl);
    if (c == NULL) return GV_ERR_CERT_DECODE;
    if (tag == 0x01) { c = der_tlv(&p, end, &tag, &cl); if (c == NULL) return GV_ERR_CERT_DECODE; } /* skip critical BOOLEAN */
    if (tag != 0x04) return GV_ERR_CERT_DECODE;      /* extnValue OCTET STRING */

    /* extnValue wraps the DiceTcbInfo SEQUENCE */
    const uint8_t *dp = c, *dend = c + cl;
    const uint8_t *seq = der_tlv(&dp, dend, &tag, &cl);
    if (seq == NULL || tag != 0x30) return GV_ERR_CERT_DECODE;

    /* walk DiceTcbInfo elements; find [6] IMPLICIT FwIds (0xA6) */
    const uint8_t *sp = seq, *send = seq + cl;
    while (sp < send) {
        const uint8_t *ec = der_tlv(&sp, send, &tag, &cl);
        if (ec == NULL) return GV_ERR_CERT_DECODE;
        if (tag != 0xA6) continue;

        /* FwIds content = SEQUENCE OF FWID; take the first FWID SEQUENCE */
        const uint8_t *fp = ec, *fend = ec + cl;
        const uint8_t *fw = der_tlv(&fp, fend, &tag, &cl);
        if (fw == NULL || tag != 0x30) return GV_ERR_CERT_DECODE;

        /* FWID ::= SEQUENCE { hashAlg OID, digest OCTET STRING } */
        const uint8_t *gp = fw, *gend = fw + cl;
        const uint8_t *alg = der_tlv(&gp, gend, &tag, &cl);
        if (alg == NULL || tag != 0x06) return GV_ERR_CERT_DECODE;
        const uint8_t *dig = der_tlv(&gp, gend, &tag, &cl);
        if (dig == NULL || tag != 0x04) return GV_ERR_CERT_DECODE;
        if (cl != 48) return GV_ERR_CERT_DECODE;

        memcpy(out_fwid, dig, 48);
        return GV_OK;
    }
    return GV_ERR_NOT_FOUND;
}
