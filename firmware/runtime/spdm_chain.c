#include "spdm_chain.h"

#include "bearssl.h"

static void clear_parsed(cxltee_spdm_chain_t *parsed)
{
    if (parsed == NULL)
        return;
    for (size_t i = 0u; i < CXLTEE_SPDM_CHAIN_MAX_CERTS; ++i) {
        parsed->certs[i] = NULL;
        parsed->cert_lens[i] = 0u;
    }
    parsed->n_certs = 0u;
}

static int bytes_equal(const uint8_t *left, const uint8_t *right, size_t length)
{
    uint8_t different = 0u;
    for (size_t i = 0u; i < length; ++i)
        different |= left[i] ^ right[i];
    return different == 0u;
}

static int der_certificate_size(const uint8_t *der, size_t available,
                                size_t *certificate_size)
{
    size_t content_length;
    size_t header_length = 2u;
    uint8_t first;

    if (der == NULL || certificate_size == NULL || available < 2u ||
        der[0] != 0x30u)
        return 0;
    first = der[1];
    if ((first & 0x80u) == 0u) {
        content_length = first;
    } else {
        unsigned count = first & 0x7fu;
        if (count == 0u || count > sizeof(size_t) ||
            available < 2u + count || der[2] == 0u)
            return 0;
        content_length = 0u;
        for (unsigned i = 0u; i < count; ++i) {
            if (content_length > (SIZE_MAX >> 8))
                return 0;
            content_length = (content_length << 8) | der[2u + i];
        }
        if (content_length < 128u)
            return 0;
        header_length += count;
    }
    if (content_length > available - header_length)
        return 0;
    *certificate_size = header_length + content_length;
    return 1;
}

static int parse_chain(const uint8_t *chain, size_t chain_len,
                                   const uint8_t *root_der,
                                   size_t root_der_len,
                                   cxltee_spdm_chain_t *parsed,
                                   const br_hash_class *hash_impl,
                                   size_t hash_len, int nvidia_partial)
{
    const uint8_t *all_certs[CXLTEE_SPDM_CHAIN_MAX_CERTS + 1u];
    size_t all_lens[CXLTEE_SPDM_CHAIN_MAX_CERTS + 1u];
    size_t cert_count = 0u;
    size_t offset = 4u + hash_len;
    uint8_t root_hash[48];
    br_hash_compat_context hash;

    clear_parsed(parsed);
    if (chain == NULL || (!nvidia_partial &&
        (root_der == NULL || root_der_len == 0u)) ||
        parsed == NULL || chain_len < offset || chain_len > UINT16_MAX ||
        ((size_t)chain[0] | ((size_t)chain[1] << 8)) != chain_len ||
        chain[2] != 0u || chain[3] != 0u)
        return 0;

    while (offset < chain_len) {
        size_t cert_len;
        if (cert_count >= CXLTEE_SPDM_CHAIN_MAX_CERTS + 1u ||
            !der_certificate_size(chain + offset, chain_len - offset,
                                  &cert_len))
            return 0;
        all_certs[cert_count] = chain + offset;
        all_lens[cert_count] = cert_len;
        ++cert_count;
        offset += cert_len;
    }
    if (offset != chain_len || cert_count == 0u)
        return 0;

    /* NVIDIA's wire object starts at IK, and its RootHash is H(IK), not
     * H(L1). IK is still UNTRUSTED: retain it for full validation through
     * provisioned L3/L2 to L1. Never promote this hash to a trust anchor. */
    if (nvidia_partial) {
        root_der = all_certs[0];
        root_der_len = all_lens[0];
    }

    hash_impl->init(&hash.vtable);
    hash_impl->update(&hash.vtable, root_der, root_der_len);
    hash_impl->out(&hash.vtable, root_hash);
    if (!bytes_equal(chain + 4u, root_hash, hash_len))
        return 0;

    /* SPDM orders root-to-leaf, whereas BearSSL's streaming verifier is fed
     * EE-first in this project. The root itself is optional on wire because
     * RootHash supplies its binding; when present it must be byte-identical to
     * provisioning and is not passed as an untrusted chain element. */
    size_t first_peer = 0u;
    if (!nvidia_partial && all_lens[0] == root_der_len &&
        bytes_equal(all_certs[0], root_der, root_der_len))
        first_peer = 1u;
    if (cert_count - first_peer == 0u ||
        cert_count - first_peer > CXLTEE_SPDM_CHAIN_MAX_CERTS)
        return 0;
    parsed->n_certs = cert_count - first_peer;
    for (size_t i = 0u; i < parsed->n_certs; ++i) {
        size_t source = cert_count - 1u - i;
        parsed->certs[i] = all_certs[source];
        parsed->cert_lens[i] = all_lens[source];
    }
    return 1;
}

int cxltee_spdm_chain_parse_sha256(const uint8_t *chain, size_t chain_len,
                                   const uint8_t *root_der,
                                   size_t root_der_len,
                                   cxltee_spdm_chain_t *parsed)
{
    return parse_chain(chain, chain_len, root_der, root_der_len, parsed,
                       &br_sha256_vtable, 32u, 0);
}

int cxltee_spdm_chain_parse_sha384(const uint8_t *chain, size_t chain_len,
                                   const uint8_t *root_der,
                                   size_t root_der_len,
                                   cxltee_spdm_chain_t *parsed)
{
    return parse_chain(chain, chain_len, root_der, root_der_len, parsed,
                       &br_sha384_vtable, 48u, 0);
}

int cxltee_spdm_chain_parse_nvidia_sha384(const uint8_t *chain, size_t chain_len,
                                         cxltee_spdm_chain_t *parsed)
{
    return parse_chain(chain, chain_len, NULL, 0u, parsed,
                       &br_sha384_vtable, 48u, 1);
}

int cxltee_spdm_chain_add_issuers(cxltee_spdm_chain_t *parsed,
    const uint8_t *const *issuers, const size_t *issuer_lens, size_t count)
{
    size_t overlap = 0u;
    if (parsed == NULL) return 0;
    if (parsed->n_certs == 0u || parsed->n_certs > CXLTEE_SPDM_CHAIN_MAX_CERTS ||
        count > CXLTEE_SPDM_CHAIN_MAX_CERTS ||
        (count && (issuers == NULL || issuer_lens == NULL))) goto reject;
    for (size_t i = 0u; i < count; ++i) {
        size_t length;
        if (!der_certificate_size(issuers[i], issuer_lens[i], &length) ||
            length != issuer_lens[i]) goto reject;
    }
    /* If any supplied issuer already occurs on wire, require the entire
     * remaining wire suffix to equal the prefix of the provisioned list. */
    for (size_t i = 0u; i < parsed->n_certs; ++i) {
        for (size_t j = 0u; j < count; ++j) {
            if (parsed->cert_lens[i] != issuer_lens[j] ||
                !bytes_equal(parsed->certs[i], issuers[j], issuer_lens[j]))
                continue;
            if (j != overlap || i + count - j < parsed->n_certs) goto reject;
            ++overlap;
            if (i + 1u < parsed->n_certs &&
                (j + 1u >= count || parsed->cert_lens[i+1u] != issuer_lens[j+1u] ||
                 !bytes_equal(parsed->certs[i+1u], issuers[j+1u], issuer_lens[j+1u])))
                goto reject;
            break;
        }
    }
    if (count - overlap > CXLTEE_SPDM_CHAIN_MAX_CERTS - parsed->n_certs)
        goto reject;
    for (size_t i = overlap; i < count; ++i) {
        parsed->certs[parsed->n_certs] = issuers[i];
        parsed->cert_lens[parsed->n_certs++] = issuer_lens[i];
    }
    return 1;
reject:
    clear_parsed(parsed);
    return 0;
}
