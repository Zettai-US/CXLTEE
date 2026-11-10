#include "td_x509_internal.h"
#include "bearssl.h"
#include <string.h>

extern const uint8_t td_intel_root_der[];
extern const size_t td_intel_root_der_len;

static int cn(const td_cert_t *c, const char *expected)
{
    return c->cn.len == strlen(expected) && !memcmp(c->cn.data, expected, c->cn.len);
}

static int ca_profile(const td_cert_t *c)
{
    return c->ca && c->key_usage == 6 && !c->sgx.len;
}

static int leaf_profile(const td_cert_t *c)
{
    return !c->ca && !c->has_path_len &&
           (c->key_usage == 0x80 || c->key_usage == 0xc0);
}

static td_x509_status_t root_profile(td_der_t der, uint64_t now, td_cert_t *root)
{
    if (!now) return TD_X509_ERR_TIME;
    if (!td_cert_parse(der, root) || !cn(root, "Intel SGX Root CA") ||
        !ca_profile(root) || !td_der_equal(root->subject, root->issuer) ||
        !td_der_equal(root->ski, root->aki)) return TD_X509_ERR_PROFILE;
    if (now < root->not_before || now > root->not_after) return TD_X509_ERR_TIME;
    if (!td_x509_signature(root->tbs, root->signature, root->point)) return TD_X509_ERR_SIGNATURE;
    return TD_X509_OK;
}

static td_x509_status_t chain(const td_cert_t *root, const td_der_t *certs,
                              size_t count, uint64_t now)
{
    br_x509_trust_anchor ta;
    ta.dn.data = (unsigned char *)root->subject.data;
    ta.dn.len = root->subject.len;
    ta.flags = BR_X509_TA_CA;
    ta.pkey.key_type = BR_KEYTYPE_EC;
    ta.pkey.key.ec = (br_ec_public_key){BR_EC_secp256r1,
                                     (unsigned char *)root->point.data, root->point.len};
    br_x509_minimal_context context;
    br_x509_minimal_init(&context, &br_sha256_vtable, &ta, 1);
    br_x509_minimal_set_hash(&context, br_sha256_ID, &br_sha256_vtable);
    br_x509_minimal_set_ecdsa(&context, &br_ec_prime_i31, &br_ecdsa_i31_vrfy_asn1);
    /* The caller already restricted now to the trusted root's validity range. */
    uint64_t days = now / 86400u + UINT64_C(719528);
    if (days > UINT32_MAX) return TD_X509_ERR_TIME;
    br_x509_minimal_set_time(&context, (uint32_t)days, (uint32_t)(now % 86400u));
    const br_x509_class **xc = &context.vtable;
    (*xc)->start_chain(xc, NULL);
    for (size_t i = 0; i < count; ++i) {
        (*xc)->start_cert(xc, (uint32_t)certs[i].len);
        (*xc)->append(xc, certs[i].data, certs[i].len);
        (*xc)->end_cert(xc);
    }
    return (*xc)->end_chain(xc) == 0 ? TD_X509_OK : TD_X509_ERR_CHAIN;
}

static td_x509_status_t ca_check(const td_cert_t *root, td_der_t der,
                                 td_der_t crl, uint64_t now, td_cert_t *ca,
                                 uint64_t *number)
{
    if (!td_cert_parse(der, ca) || !ca_profile(ca) ||
        (!cn(ca, "Intel SGX PCK Processor CA") && !cn(ca, "Intel SGX PCK Platform CA")) ||
        !td_der_equal(ca->issuer, root->subject) || !td_der_equal(ca->aki, root->ski) ||
        (root->has_path_len && root->path_len < 1)) return TD_X509_ERR_PROFILE;
    if (now < ca->not_before || now > ca->not_after) return TD_X509_ERR_TIME;
    td_x509_status_t s = chain(root, &der, 1, now);
    if (s != TD_X509_OK) return s;
    return td_crl_verify(crl, root, ca->serial, now, number);
}

static td_x509_status_t pck(td_der_t root_der, td_der_t leaf_der, td_der_t ca_der,
                            td_der_t root_crl, td_der_t ca_crl, uint64_t now,
                            td_pck_identity_t *out)
{
    td_cert_t root, ca, leaf;
    td_pck_identity_t result = {0};
    if (!out) return TD_X509_ERR_NULL;
    const td_der_t all[] = {root_der, leaf_der, ca_der, root_crl, ca_crl};
    for (size_t i = 0; i < sizeof(all)/sizeof(all[0]); ++i)
        if (td_der_overlap(all[i], out, sizeof(*out))) return TD_X509_ERR_ALIAS;
    memset(out, 0, sizeof(*out));
    td_x509_status_t s = root_profile(root_der, now, &root);
    if (s != TD_X509_OK) return s;
    s = ca_check(&root, ca_der, root_crl, now, &ca, &result.root_crl_number);
    if (s != TD_X509_OK) return s;
    if (!td_cert_parse(leaf_der, &leaf) || !leaf_profile(&leaf) ||
        !cn(&leaf, "Intel SGX PCK Certificate") || !td_der_equal(leaf.issuer, ca.subject) ||
        !td_der_equal(leaf.aki, ca.ski) || !td_sgx_extension(leaf.sgx, &result) ||
        (result.sgx_type == 0) != cn(&ca, "Intel SGX PCK Processor CA")) return TD_X509_ERR_PROFILE;
    if (now < leaf.not_before || now > leaf.not_after) return TD_X509_ERR_TIME;
    td_der_t certs[] = {leaf_der, ca_der};
    s = chain(&root, certs, 2, now);
    if (s != TD_X509_OK) return s;
    s = td_crl_verify(ca_crl, &ca, leaf.serial, now, &result.pck_crl_number);
    if (s != TD_X509_OK) return s;
    memcpy(result.point, leaf.point.data, 65);
    *out = result;
    return TD_X509_OK;
}

static td_x509_status_t signer(td_der_t root_der, td_der_t leaf_der,
                               td_der_t crl, uint64_t now, uint8_t out[65])
{
    td_cert_t root, leaf;
    uint64_t number;
    if (!out) return TD_X509_ERR_NULL;
    if (td_der_overlap(root_der, out, 65) || td_der_overlap(leaf_der, out, 65) ||
        td_der_overlap(crl, out, 65)) return TD_X509_ERR_ALIAS;
    memset(out, 0, 65);
    td_x509_status_t s = root_profile(root_der, now, &root);
    if (s != TD_X509_OK) return s;
    if (!td_cert_parse(leaf_der, &leaf) || !leaf_profile(&leaf) || leaf.sgx.len ||
        !cn(&leaf, "Intel SGX TCB Signing") || !td_der_equal(leaf.issuer, root.subject) ||
        !td_der_equal(leaf.aki, root.ski)) return TD_X509_ERR_PROFILE;
    if (now < leaf.not_before || now > leaf.not_after) return TD_X509_ERR_TIME;
    s = chain(&root, &leaf_der, 1, now);
    if (s != TD_X509_OK) return s;
    s = td_crl_verify(crl, &root, leaf.serial, now, &number);
    if (s != TD_X509_OK) return s;
    memcpy(out, leaf.point.data, 65);
    return TD_X509_OK;
}

td_x509_status_t td_x509_verify_pck_ca(td_der_t ca, td_der_t root_crl,
                                      td_der_t pck_crl, uint64_t now)
{
    td_cert_t root, parsed_ca;
    uint64_t number;
    td_der_t root_der = {td_intel_root_der, td_intel_root_der_len};
    td_x509_status_t s = root_profile(root_der, now, &root);
    if (s != TD_X509_OK) return s;
    s = ca_check(&root, ca, root_crl, now, &parsed_ca, &number);
    if (s != TD_X509_OK) return s;
    return td_crl_verify(pck_crl, &parsed_ca, (td_der_t){0}, now, &number);
}

td_x509_status_t td_x509_verify_pck(td_der_t leaf, td_der_t ca,
                                   td_der_t root_crl, td_der_t pck_crl,
                                   uint64_t now, td_pck_identity_t *out)
{
    return pck((td_der_t){td_intel_root_der, td_intel_root_der_len}, leaf, ca,
                root_crl, pck_crl, now, out);
}

td_x509_status_t td_x509_verify_tcb_signer(td_der_t leaf, td_der_t crl,
                                          uint64_t now, uint8_t out[65])
{
    return signer((td_der_t){td_intel_root_der, td_intel_root_der_len}, leaf, crl, now, out);
}

#ifdef TD_X509_TEST_ROOT
/* Deliberately absent from normal firmware objects. */
td_x509_status_t td_x509_test_pck(td_der_t root, td_der_t leaf, td_der_t ca,
                                 td_der_t root_crl, td_der_t pck_crl,
                                 uint64_t now, td_pck_identity_t *out)
{
    return pck(root, leaf, ca, root_crl, pck_crl, now, out);
}
td_x509_status_t td_x509_test_signer(td_der_t root, td_der_t leaf, td_der_t crl,
                                    uint64_t now, uint8_t out[65])
{
    return signer(root, leaf, crl, now, out);
}
#endif
