#include "sb_spdm_cert_chain.h"

#include "sb_stage1.h"
#include "sb_dice_policy.h"
#include "bearssl.h"

#include <stddef.h>
#include <stdint.h>

#define SPDM_CERT_HEADER_SIZE 4u
#define SPDM_ROOT_HASH_SIZE 48u
#define SPDM_MAX_CERTIFICATES 8u
#define ROOT_DN_CAPACITY 300u

typedef struct {
    const uint8_t *data;
    size_t length;
} cert_view_t;

typedef struct {
    unsigned char bytes[ROOT_DN_CAPACITY];
    size_t length;
    int overflow;
} dn_capture_t;

typedef struct {
    br_x509_trust_anchor anchor;
    unsigned char dn[ROOT_DN_CAPACITY];
    unsigned char public_key[SB_SPDM_CERT_P384_PUBLIC_KEY_SIZE];
} trust_anchor_t;

static void secure_clear(void *memory, size_t length)
{
    volatile uint8_t *bytes = (volatile uint8_t *)memory;
    while (length-- != 0u)
        *bytes++ = 0u;
}

static uint16_t load_le16(const uint8_t *bytes)
{
    return (uint16_t)bytes[0] | ((uint16_t)bytes[1] << 8);
}

static int constant_time_equal(const uint8_t *left, const uint8_t *right,
                               size_t length)
{
    uint8_t difference = 0;
    for (size_t i = 0; i < length; ++i)
        difference |= left[i] ^ right[i];
    return difference == 0u;
}

static int der_total_length(const uint8_t *der, size_t available,
                            size_t *total_length)
{
    size_t content_length;
    size_t header_length = 2u;
    uint8_t length_byte;

    if (available < 2u || der[0] != 0x30u)
        return 0;
    length_byte = der[1];
    if ((length_byte & 0x80u) == 0u) {
        content_length = length_byte;
    } else {
        size_t length_octets = length_byte & 0x7fu;
        if (length_octets == 0u || length_octets > sizeof(size_t) ||
            length_octets > available - 2u || der[2] == 0u)
            return 0;
        content_length = 0u;
        header_length += length_octets;
        for (size_t byte = 0; byte < length_octets; ++byte) {
            if (content_length > (SIZE_MAX >> 8))
                return 0;
            content_length = (content_length << 8) | der[2u + byte];
        }
        if (content_length < 128u)
            return 0;
    }
    if (content_length > available - header_length)
        return 0;
    *total_length = header_length + content_length;
    return 1;
}

static void capture_dn(void *opaque, const void *data, size_t length)
{
    dn_capture_t *capture = (dn_capture_t *)opaque;
    const uint8_t *bytes = (const uint8_t *)data;

    if (length > ROOT_DN_CAPACITY - capture->length) {
        capture->overflow = 1;
        return;
    }
    for (size_t byte = 0; byte < length; ++byte)
        capture->bytes[capture->length + byte] = bytes[byte];
    capture->length += length;
}

static sb_spdm_cert_status_t build_trust_anchor(const uint8_t *root_der,
                                                 size_t root_der_length,
                                                 trust_anchor_t *trust)
{
    dn_capture_t capture = {{0}, 0u, 0};
    br_x509_decoder_context decoder;
    br_x509_pkey *public_key;

    secure_clear(trust, sizeof *trust);
    br_x509_decoder_init(&decoder, capture_dn, &capture);
    br_x509_decoder_push(&decoder, root_der, root_der_length);
    if (br_x509_decoder_last_error(&decoder) != 0 || capture.overflow)
        return SB_SPDM_CERT_DER;
    public_key = br_x509_decoder_get_pkey(&decoder);
    if (public_key == NULL || public_key->key_type != BR_KEYTYPE_EC ||
        public_key->key.ec.curve != BR_EC_secp384r1 ||
        public_key->key.ec.qlen != sizeof trust->public_key ||
        public_key->key.ec.q[0] != 0x04u)
        return SB_SPDM_CERT_KEY;

    for (size_t byte = 0; byte < capture.length; ++byte)
        trust->dn[byte] = capture.bytes[byte];
    for (size_t byte = 0; byte < sizeof trust->public_key; ++byte)
        trust->public_key[byte] = public_key->key.ec.q[byte];
    trust->anchor.dn.data = trust->dn;
    trust->anchor.dn.len = capture.length;
    trust->anchor.flags = BR_X509_TA_CA;
    trust->anchor.pkey.key_type = BR_KEYTYPE_EC;
    trust->anchor.pkey.key.ec.curve = BR_EC_secp384r1;
    trust->anchor.pkey.key.ec.q = trust->public_key;
    trust->anchor.pkey.key.ec.qlen = sizeof trust->public_key;
    secure_clear(&decoder, sizeof decoder);
    secure_clear(&capture, sizeof capture);
    return SB_SPDM_CERT_OK;
}

static int processed_dice_extension(void *ctx, const unsigned char *oid, size_t n)
{
    const sb_dice_policy_t *policy = ctx;
    return policy->present && sb_dice_extension_oid(oid, n);
}

static sb_spdm_cert_status_t verify_chain(
    const uint8_t *chain,
    size_t chain_length,
    const uint8_t *root_der,
    size_t root_der_length,
    uint32_t validation_days,
    uint32_t validation_seconds,
    uint8_t leaf_public_key[SB_SPDM_CERT_P384_PUBLIC_KEY_SIZE], int require_sdm)
{
    cert_view_t certificates[SPDM_MAX_CERTIFICATES];
    sb_dice_policy_t dice[SPDM_MAX_CERTIFICATES];
    unsigned layers = 0, previous_layer = 0, firmware_count = 0;
    size_t certificate_count = 0u;
    size_t offset = SPDM_CERT_HEADER_SIZE + SPDM_ROOT_HASH_SIZE;
    uint8_t root_digest[SPDM_ROOT_HASH_SIZE];
    sb_sha384_ctx_t sha;
    trust_anchor_t trust;
    sb_spdm_cert_status_t status;
    br_x509_minimal_context validator;
    const br_x509_class **x509;
    const br_x509_pkey *validated_key;
    unsigned usages = 0u;
    unsigned validation_error;
    size_t first_to_feed;

    if (leaf_public_key != NULL)
        secure_clear(leaf_public_key, SB_SPDM_CERT_P384_PUBLIC_KEY_SIZE);
    if (chain == NULL || root_der == NULL || root_der_length == 0u ||
        leaf_public_key == NULL)
        return SB_SPDM_CERT_ARGUMENT;
    if (chain_length <= offset || chain_length > UINT16_MAX ||
        load_le16(chain) != chain_length || chain[2] != 0u || chain[3] != 0u)
        return SB_SPDM_CERT_FORMAT;

    sb_sha384_init(&sha);
    sb_sha384_update(&sha, root_der, root_der_length);
    sb_sha384_final(&sha, root_digest);
    secure_clear(&sha, sizeof sha);
    if (!constant_time_equal(root_digest, chain + SPDM_CERT_HEADER_SIZE,
                             sizeof root_digest)) {
        secure_clear(root_digest, sizeof root_digest);
        return SB_SPDM_CERT_ROOT_HASH;
    }
    secure_clear(root_digest, sizeof root_digest);

    while (offset < chain_length) {
        size_t der_length;
        if (certificate_count == SPDM_MAX_CERTIFICATES ||
            !der_total_length(chain + offset, chain_length - offset,
                              &der_length))
            return SB_SPDM_CERT_DER;
        certificates[certificate_count].data = chain + offset;
        certificates[certificate_count].length = der_length;
        certificate_count++;
        offset += der_length;
    }
    if (certificate_count == 0u || offset != chain_length)
        return SB_SPDM_CERT_DER;

    for (size_t i = 0; i < certificate_count; ++i) {
        if (!sb_dice_certificate_parse(certificates[i].data,
                                      certificates[i].length, &dice[i]))
            return SB_SPDM_CERT_POLICY;
        if (require_sdm) {
            if (!dice[i].present) {
                if (layers != 0u) return SB_SPDM_CERT_POLICY;
                continue;
            }
            if ((layers == 0u && dice[i].layer != 0u) ||
                dice[i].layer < previous_layer ||
                dice[i].layer > previous_layer + 1u)
                return SB_SPDM_CERT_POLICY;
            layers |= 1u << dice[i].layer;
            previous_layer = dice[i].layer;
            if (dice[i].layer == 1u &&
                (++firmware_count != 1u || !dice[i].firmware_flags_present ||
                 dice[i].operational_flags != 0u))
                return SB_SPDM_CERT_POLICY;
            if (dice[i].layer == 2u && i + 1u != certificate_count)
                return SB_SPDM_CERT_POLICY;
        }
    }
    if (require_sdm && (layers != 7u || firmware_count != 1u))
        return SB_SPDM_CERT_POLICY;

    status = build_trust_anchor(root_der, root_der_length, &trust);
    if (status != SB_SPDM_CERT_OK) {
        secure_clear(&trust, sizeof trust);
        return status;
    }

    first_to_feed = 0u;
    if (certificates[0].length == root_der_length &&
        constant_time_equal(certificates[0].data, root_der, root_der_length))
        first_to_feed = 1u;
    if (first_to_feed == certificate_count) {
        secure_clear(&trust, sizeof trust);
        return SB_SPDM_CERT_CHAIN;
    }

    br_x509_minimal_init(&validator, &br_sha256_vtable, &trust.anchor, 1u);
    br_x509_minimal_set_hash(&validator, br_sha256_ID, &br_sha256_vtable);
    br_x509_minimal_set_hash(&validator, br_sha384_ID, &br_sha384_vtable);
    br_x509_minimal_set_ecdsa(&validator, &br_ec_prime_i31,
                              &br_ecdsa_i31_vrfy_asn1);
    br_x509_minimal_set_time(&validator, validation_days,
                             validation_seconds);
    x509 = &validator.vtable;
    (*x509)->start_chain(x509, NULL);
    for (size_t index = certificate_count; index-- > first_to_feed;) {
        validator.processed_extension = processed_dice_extension;
        validator.processed_extension_ctx = &dice[index];
        (*x509)->start_cert(x509, (uint32_t)certificates[index].length);
        (*x509)->append(x509, certificates[index].data,
                        certificates[index].length);
        (*x509)->end_cert(x509);
    }
    validation_error = (*x509)->end_chain(x509);
    if (validation_error != 0u) {
        secure_clear(&validator, sizeof validator);
        secure_clear(&trust, sizeof trust);
        return SB_SPDM_CERT_CHAIN;
    }
    validated_key = (*x509)->get_pkey(x509, &usages);
    if (validated_key == NULL || (usages & BR_KEYTYPE_SIGN) == 0u ||
        validated_key->key_type != BR_KEYTYPE_EC ||
        validated_key->key.ec.curve != BR_EC_secp384r1 ||
        validated_key->key.ec.qlen != SB_SPDM_CERT_P384_PUBLIC_KEY_SIZE ||
        validated_key->key.ec.q[0] != 0x04u) {
        secure_clear(&validator, sizeof validator);
        secure_clear(&trust, sizeof trust);
        return SB_SPDM_CERT_KEY;
    }
    for (size_t byte = 0; byte < SB_SPDM_CERT_P384_PUBLIC_KEY_SIZE; ++byte)
        leaf_public_key[byte] = validated_key->key.ec.q[byte];
    secure_clear(&validator, sizeof validator);
    secure_clear(&trust, sizeof trust);
    secure_clear(certificates, sizeof certificates);
    return SB_SPDM_CERT_OK;
}

sb_spdm_cert_status_t sb_spdm_cert_chain_verify(
    const uint8_t *chain, size_t chain_length,
    const uint8_t *root_der, size_t root_der_length,
    uint32_t validation_days, uint32_t validation_seconds,
    uint8_t leaf_public_key[SB_SPDM_CERT_P384_PUBLIC_KEY_SIZE])
{
    return verify_chain(chain, chain_length, root_der, root_der_length,
                        validation_days, validation_seconds, leaf_public_key, 0);
}

sb_spdm_cert_status_t sb_spdm_cert_chain_verify_sdm(
    const uint8_t *chain, size_t chain_length,
    const uint8_t *root_der, size_t root_der_length,
    uint32_t validation_days, uint32_t validation_seconds,
    uint8_t leaf_public_key[SB_SPDM_CERT_P384_PUBLIC_KEY_SIZE])
{
    return verify_chain(chain, chain_length, root_der, root_der_length,
                        validation_days, validation_seconds, leaf_public_key, 1);
}
