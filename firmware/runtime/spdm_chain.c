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

int cxltee_spdm_chain_parse_sha256(const uint8_t *chain, size_t chain_len,
                                   const uint8_t *root_der,
                                   size_t root_der_len,
                                   cxltee_spdm_chain_t *parsed)
{
    const uint8_t *all_certs[CXLTEE_SPDM_CHAIN_MAX_CERTS + 1u];
    size_t all_lens[CXLTEE_SPDM_CHAIN_MAX_CERTS + 1u];
    size_t cert_count = 0u;
    size_t offset = 36u;
    uint8_t root_hash[32];
    br_sha256_context hash;

    clear_parsed(parsed);
    if (chain == NULL || root_der == NULL || root_der_len == 0u ||
        parsed == NULL || chain_len < 36u || chain_len > UINT16_MAX ||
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

    br_sha256_init(&hash);
    br_sha256_update(&hash, root_der, root_der_len);
    br_sha256_out(&hash, root_hash);
    if (!bytes_equal(chain + 4u, root_hash, sizeof root_hash))
        return 0;

    /* SPDM orders root-to-leaf, whereas BearSSL's streaming verifier is fed
     * EE-first in this project. The root itself is optional on wire because
     * RootHash supplies its binding; when present it must be byte-identical to
     * provisioning and is not passed as an untrusted chain element. */
    size_t first_peer = 0u;
    if (all_lens[0] == root_der_len &&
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
