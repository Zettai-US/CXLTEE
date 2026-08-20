/* cc_spdm_msg.c — SPDM handshake message layout (see cc_spdm_msg.h).
 *
 * Two habits run through this file:
 *   - every parser validates lengths before reading, because responses arrive
 *     from an unauthenticated peer until FINISH completes;
 *   - every parser rejects selections we did not offer, so a responder cannot
 *     negotiate us down onto a suite we do not actually implement.
 */
#include "cc_spdm_msg.h"

static void put_le16(uint8_t *p, uint16_t v)
{
    p[0] = (uint8_t)(v & 0xFFu); p[1] = (uint8_t)(v >> 8);
}
static void put_le32(uint8_t *p, uint32_t v)
{
    p[0] = (uint8_t)(v & 0xFFu);        p[1] = (uint8_t)((v >> 8) & 0xFFu);
    p[2] = (uint8_t)((v >> 16) & 0xFFu); p[3] = (uint8_t)((v >> 24) & 0xFFu);
}
static uint16_t get_le16(const uint8_t *p)
{
    return (uint16_t)((uint16_t)p[0] | ((uint16_t)p[1] << 8));
}
static uint32_t get_le32(const uint8_t *p)
{
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) |
           ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}
static void cc_memcpy(uint8_t *d, const uint8_t *s, size_t n)
{
    for (size_t i = 0; i < n; i++) d[i] = s[i];
}
static void cc_memzero(uint8_t *p, size_t n)
{
    for (size_t i = 0; i < n; i++) p[i] = 0;
}

cc_status_t cc_hash_from_algo(uint32_t base_hash_algo, cc_hash_t *out)
{
    if (out == NULL) return CC_ERR_NULL;
    switch (base_hash_algo) {
    case CC_SPDM_HASH_SHA_256: *out = CC_HASH_SHA256; return CC_OK;
    case CC_SPDM_HASH_SHA_384: *out = CC_HASH_SHA384; return CC_OK;
    default: return CC_ERR_UNSUPPORTED;
    }
}

size_t cc_hash_size_of_algo(uint32_t base_hash_algo)
{
    cc_hash_t h;
    return (cc_hash_from_algo(base_hash_algo, &h) == CC_OK) ? cc_hash_size(h) : 0;
}

/* Write a 4-byte header; returns the bytes written. */
static size_t put_hdr(uint8_t *p, uint8_t ver, uint8_t code, uint8_t p1, uint8_t p2)
{
    p[0] = ver; p[1] = code; p[2] = p1; p[3] = p2;
    return CC_SPDM_HDR_LEN;
}

/* Common response preamble check: length, version, expected code. */
static cc_status_t check_rsp(const uint8_t *msg, size_t len, size_t min_len,
                             uint8_t version, uint8_t code)
{
    if (msg == NULL) return CC_ERR_NULL;
    if (len < CC_SPDM_HDR_LEN) return CC_ERR_SIZE;
    if (msg[1] == CC_SPDM_ERROR_CODE) return CC_ERR_SPDM_ERROR;
    if (len < min_len) return CC_ERR_SIZE;
    if (msg[0] != version) return CC_ERR_UNSUPPORTED;
    if (msg[1] != code) return CC_ERR_RESP_CODE;
    return CC_OK;
}

cc_status_t cc_spdm_parse_hdr(const uint8_t *msg, size_t len, cc_spdm_hdr_t *hdr)
{
    if (msg == NULL || hdr == NULL) return CC_ERR_NULL;
    if (len < CC_SPDM_HDR_LEN) return CC_ERR_SIZE;
    hdr->version = msg[0]; hdr->code = msg[1];
    hdr->param1 = msg[2];  hdr->param2 = msg[3];
    return (msg[1] == CC_SPDM_ERROR_CODE) ? CC_ERR_SPDM_ERROR : CC_OK;
}

/* ---- secured-message version negotiation -------------------------------- */

cc_status_t cc_spdm_build_opaque_version(uint8_t *out, size_t *out_len)
{
    if (out == NULL || out_len == NULL) return CC_ERR_NULL;
    if (*out_len < CC_SPDM_OPAQUE_VERSEL_LEN) {
        *out_len = CC_SPDM_OPAQUE_VERSEL_LEN;
        return CC_ERR_SIZE;
    }
    cc_memzero(out, CC_SPDM_OPAQUE_VERSEL_LEN);

    size_t n = 0;
    /* general opaque data table header (pre-1.2 form) */
    put_le32(out + n, CC_SPDM_OPAQUE_SPEC_ID); n += 4;
    out[n++] = CC_SPDM_OPAQUE_VERSION;
    out[n++] = 1;                                  /* total_elements */
    put_le16(out + n, 0); n += 2;                  /* reserved */

    /* element table header */
    out[n++] = CC_SPDM_REGISTRY_ID_DMTF;
    out[n++] = 0;                                  /* vendor_len */
    put_le16(out + n, 3 + 2); n += 2;              /* element data: hdr + 1 version */

    /* supported-version element */
    out[n++] = CC_SPDM_SMDATA_VERSION;
    out[n++] = CC_SPDM_SMDATA_ID_SUPPORTED;
    out[n++] = 1;                                  /* version_count */
    put_le16(out + n, CC_SPDM_SECURED_VERSION_10); n += 2;

    /* remainder is padding to the 4-byte boundary, already zeroed */
    *out_len = CC_SPDM_OPAQUE_VERSEL_LEN;
    return CC_OK;
}

/* ---- GET_VERSION / VERSION --------------------------------------------- */

cc_status_t cc_spdm_build_get_version(uint8_t *out, size_t *out_len)
{
    if (out == NULL || out_len == NULL) return CC_ERR_NULL;
    if (*out_len < CC_SPDM_HDR_LEN) { *out_len = CC_SPDM_HDR_LEN; return CC_ERR_SIZE; }
    /* GET_VERSION is always sent at version 0x10 — the version is what we are
     * about to negotiate, so it cannot depend on the outcome. */
    *out_len = put_hdr(out, 0x10, CC_SPDM_GET_VERSION, 0, 0);
    return CC_OK;
}

cc_status_t cc_spdm_parse_version(const uint8_t *msg, size_t len,
                                  uint8_t want_version, int *supported)
{
    if (supported == NULL) return CC_ERR_NULL;
    *supported = 0;
    cc_status_t st = check_rsp(msg, len, 6, 0x10, CC_SPDM_VERSION);
    if (st != CC_OK) return st;

    uint8_t count = msg[5];
    /* Each entry is 2 bytes: {alpha, update_ver}{minor, major}. */
    if (len < 6u + (size_t)count * 2u) return CC_ERR_SIZE;
    for (uint8_t i = 0; i < count; i++) {
        uint8_t vb = msg[6 + i * 2 + 1];    /* major<<4 | minor */
        if (vb == want_version) { *supported = 1; break; }
    }
    return CC_OK;
}

/* ---- GET_CAPABILITIES / CAPABILITIES ----------------------------------- */

/* DataTransferSize and MaxSPDMmsgSize were introduced in SPDM 1.2: a 1.1
 * message is 12 bytes, a 1.2+ message is 20. Emitting the 1.2 layout to a 1.1
 * peer puts eight bytes of garbage on the wire and mis-sizes the response — the
 * exact mismatch the libspdm interop harness caught. */
#define CAPS_LEN_11 12
#define CAPS_LEN_12 20

static size_t caps_len_for(uint8_t version)
{
    return (version >= 0x12) ? CAPS_LEN_12 : CAPS_LEN_11;
}

cc_status_t cc_spdm_build_get_capabilities(uint8_t version, uint8_t ct_exponent,
                                           uint32_t flags, uint32_t data_transfer_size,
                                           uint32_t max_msg_size,
                                           uint8_t *out, size_t *out_len)
{
    if (out == NULL || out_len == NULL) return CC_ERR_NULL;
    const size_t need = caps_len_for(version);
    if (*out_len < need) { *out_len = need; return CC_ERR_SIZE; }

    size_t n = put_hdr(out, version, CC_SPDM_GET_CAPABILITIES, 0, 0);
    out[n++] = 0;                 /* Reserved */
    out[n++] = ct_exponent;
    put_le16(out + n, 0); n += 2; /* Reserved2 */
    put_le32(out + n, flags); n += 4;
    if (need == CAPS_LEN_12) {
        put_le32(out + n, data_transfer_size); n += 4;
        put_le32(out + n, max_msg_size); n += 4;
    }
    *out_len = n;
    return CC_OK;
}

cc_status_t cc_spdm_parse_capabilities(const uint8_t *msg, size_t len,
                                       uint8_t version, cc_spdm_conn_t *conn)
{
    if (conn == NULL) return CC_ERR_NULL;
    cc_status_t st = check_rsp(msg, len, caps_len_for(version), version,
                               CC_SPDM_CAPABILITIES);
    if (st != CC_OK) return st;

    conn->responder_flags = get_le32(msg + 8);
    /* A session needs key exchange plus encryption and authentication. */
    if ((conn->responder_flags & CC_SPDM_CAP_KEY_EX) == 0) return CC_ERR_UNSUPPORTED;
    if ((conn->responder_flags & (CC_SPDM_CAP_ENCRYPT | CC_SPDM_CAP_MAC)) !=
        (CC_SPDM_CAP_ENCRYPT | CC_SPDM_CAP_MAC)) return CC_ERR_UNSUPPORTED;
    return CC_OK;
}

/* ---- NEGOTIATE_ALGORITHMS / ALGORITHMS --------------------------------- */

/* Fixed part (32 bytes) + 4 AlgStructures of 4 bytes each. */
#define NEGOTIATE_FIXED_LEN 32
#define ALG_STRUCT_LEN       4
/* Three AlgStructures: DHE, AEAD, KeySchedule. ReqBaseAsymAlg is deliberately
 * NOT advertised — we run with mutual auth off, and announcing a structure
 * with zero supported algorithms is malformed (the DMTF reference responder
 * answers InvalidRequest to it). */
#define NEGOTIATE_N_STRUCTS  3
#define NEGOTIATE_TOTAL_LEN (NEGOTIATE_FIXED_LEN + NEGOTIATE_N_STRUCTS * ALG_STRUCT_LEN)

static size_t put_alg_struct(uint8_t *p, uint8_t type, uint16_t supported)
{
    p[0] = type;
    p[1] = 0x20;                    /* AlgCount: 2 fixed bytes, 0 external */
    put_le16(p + 2, supported);
    return ALG_STRUCT_LEN;
}

cc_status_t cc_spdm_build_negotiate_algorithms(uint8_t version, uint32_t base_hash_algo,
                                               uint8_t *out, size_t *out_len)
{
    if (out == NULL || out_len == NULL) return CC_ERR_NULL;
    if (base_hash_algo != CC_SPDM_HASH_SHA_256 && base_hash_algo != CC_SPDM_HASH_SHA_384)
        return CC_ERR_UNSUPPORTED;
    if (*out_len < NEGOTIATE_TOTAL_LEN) { *out_len = NEGOTIATE_TOTAL_LEN; return CC_ERR_SIZE; }

    size_t n = put_hdr(out, version, CC_SPDM_NEGOTIATE_ALGORITHMS,
                       NEGOTIATE_N_STRUCTS /* Param1: number of AlgStructures */, 0);
    put_le16(out + n, NEGOTIATE_TOTAL_LEN); n += 2;
    out[n++] = CC_SPDM_MEAS_SPEC_DMTF;
    out[n++] = 0;                             /* OtherParamsSupport */
    put_le32(out + n, CC_SPDM_ASYM_ECDSA_P384); n += 4;
    put_le32(out + n, base_hash_algo); n += 4;
    cc_memzero(out + n, 12); n += 12;         /* Reserved2 */
    out[n++] = 0;                             /* ExtAsymCount */
    out[n++] = 0;                             /* ExtHashCount */
    out[n++] = 0;                             /* Reserved3 */
    out[n++] = 0;                             /* MELspecification */

    n += put_alg_struct(out + n, CC_SPDM_ALG_TYPE_DHE,           CC_SPDM_DHE_SECP384R1);
    n += put_alg_struct(out + n, CC_SPDM_ALG_TYPE_AEAD,          CC_SPDM_AEAD_AES_256_GCM);
    n += put_alg_struct(out + n, CC_SPDM_ALG_TYPE_KEY_SCHEDULE,  CC_SPDM_KEY_SCHEDULE_HMAC_HASH);

    *out_len = n;
    return CC_OK;
}

cc_status_t cc_spdm_parse_algorithms(const uint8_t *msg, size_t len,
                                     uint8_t version, cc_spdm_conn_t *conn)
{
    if (conn == NULL) return CC_ERR_NULL;
    cc_status_t st = check_rsp(msg, len, 36, version, CC_SPDM_ALGORITHMS);
    if (st != CC_OK) return st;

    uint16_t total = get_le16(msg + 4);
    if (total > len) return CC_ERR_SIZE;

    conn->meas_spec       = msg[6];
    conn->base_asym_algo  = get_le32(msg + 12);
    conn->base_hash_algo  = get_le32(msg + 16);

    /* Only accept what we offered. A responder selecting anything else is
     * either broken or trying to downgrade us. */
    if (conn->base_asym_algo != CC_SPDM_ASYM_ECDSA_P384) return CC_ERR_UNSUPPORTED;
    if (conn->base_hash_algo != CC_SPDM_HASH_SHA_256 &&
        conn->base_hash_algo != CC_SPDM_HASH_SHA_384) return CC_ERR_UNSUPPORTED;

    /* Walk the AlgStructures that follow the 36-byte fixed part. */
    conn->dhe_group = 0; conn->aead_suite = 0; conn->key_schedule = 0;
    uint8_t n_structs = msg[2];
    size_t off = 36;
    for (uint8_t i = 0; i < n_structs; i++) {
        if (off + ALG_STRUCT_LEN > total) return CC_ERR_SIZE;
        uint8_t type  = msg[off];
        uint8_t count = msg[off + 1];
        uint16_t sel  = get_le16(msg + off + 2);
        /* AlgCount low nibble counts external algorithms, 4 bytes each. */
        size_t ext = (size_t)(count & 0x0Fu) * 4u;
        if (off + ALG_STRUCT_LEN + ext > total) return CC_ERR_SIZE;

        switch (type) {
        case CC_SPDM_ALG_TYPE_DHE:          conn->dhe_group    = sel; break;
        case CC_SPDM_ALG_TYPE_AEAD:         conn->aead_suite   = sel; break;
        case CC_SPDM_ALG_TYPE_KEY_SCHEDULE: conn->key_schedule = sel; break;
        default: break;                      /* REQ_BASE_ASYM: unused, mut_auth off */
        }
        off += ALG_STRUCT_LEN + ext;
    }

    if (conn->dhe_group    != CC_SPDM_DHE_SECP384R1)      return CC_ERR_UNSUPPORTED;
    if (conn->aead_suite   != CC_SPDM_AEAD_AES_256_GCM)   return CC_ERR_UNSUPPORTED;
    if (conn->key_schedule != CC_SPDM_KEY_SCHEDULE_HMAC_HASH) return CC_ERR_UNSUPPORTED;

    conn->version = version;
    return CC_OK;
}

/* ---- GET_CERTIFICATE / CERTIFICATE ------------------------------------- */

cc_status_t cc_spdm_build_get_certificate(uint8_t version, uint8_t slot_id,
                                          uint16_t offset, uint16_t length,
                                          uint8_t *out, size_t *out_len)
{
    if (out == NULL || out_len == NULL) return CC_ERR_NULL;
    if (slot_id > 7) return CC_ERR_UNSUPPORTED;
    const size_t need = 8;
    if (*out_len < need) { *out_len = need; return CC_ERR_SIZE; }

    size_t n = put_hdr(out, version, CC_SPDM_GET_CERTIFICATE, slot_id, 0);
    put_le16(out + n, offset); n += 2;
    put_le16(out + n, length); n += 2;
    *out_len = n;
    return CC_OK;
}

cc_status_t cc_spdm_parse_certificate(const uint8_t *msg, size_t len,
                                      uint8_t version, uint8_t slot_id,
                                      const uint8_t **portion, uint16_t *portion_len,
                                      uint16_t *remainder_len)
{
    if (portion == NULL || portion_len == NULL || remainder_len == NULL) return CC_ERR_NULL;
    cc_status_t st = check_rsp(msg, len, 8, version, CC_SPDM_CERTIFICATE);
    if (st != CC_OK) return st;
    if ((msg[2] & 0x0Fu) != slot_id) return CC_ERR_RESP_CODE;   /* wrong slot */

    uint16_t plen = get_le16(msg + 4);
    uint16_t rlen = get_le16(msg + 6);
    if ((size_t)plen + 8u > len) return CC_ERR_SIZE;

    *portion = msg + 8;
    *portion_len = plen;
    *remainder_len = rlen;
    return CC_OK;
}

/* ---- KEY_EXCHANGE / KEY_EXCHANGE_RSP ----------------------------------- */

cc_status_t cc_spdm_build_key_exchange(uint8_t version, uint8_t meas_summary,
                                       uint8_t slot_id, uint16_t req_session_id,
                                       uint8_t session_policy,
                                       const uint8_t random[CC_SPDM_RANDOM_LEN],
                                       const uint8_t *exchange_data, size_t exchange_len,
                                       const uint8_t *opaque, uint16_t opaque_len,
                                       uint8_t *out, size_t *out_len)
{
    if (out == NULL || out_len == NULL || random == NULL || exchange_data == NULL)
        return CC_ERR_NULL;
    if (opaque == NULL && opaque_len) return CC_ERR_NULL;
    if (slot_id > 7) return CC_ERR_UNSUPPORTED;
    if (exchange_len == 0) return CC_ERR_SIZE;

    size_t need = CC_SPDM_HDR_LEN + 4 + CC_SPDM_RANDOM_LEN + exchange_len + 2 + opaque_len;
    if (*out_len < need) { *out_len = need; return CC_ERR_SIZE; }

    size_t n = put_hdr(out, version, CC_SPDM_KEY_EXCHANGE, meas_summary, slot_id);
    put_le16(out + n, req_session_id); n += 2;
    out[n++] = session_policy;
    out[n++] = 0;                                     /* Reserved */
    cc_memcpy(out + n, random, CC_SPDM_RANDOM_LEN); n += CC_SPDM_RANDOM_LEN;
    cc_memcpy(out + n, exchange_data, exchange_len); n += exchange_len;
    put_le16(out + n, opaque_len); n += 2;
    if (opaque_len) { cc_memcpy(out + n, opaque, opaque_len); n += opaque_len; }

    *out_len = n;
    return CC_OK;
}

cc_status_t cc_spdm_parse_key_exchange_rsp(const uint8_t *msg, size_t len,
                                           const cc_spdm_conn_t *conn,
                                           size_t exchange_len, size_t sig_len,
                                           size_t hmac_len, int want_meas_summary,
                                           cc_spdm_kex_rsp_t *out)
{
    if (conn == NULL || out == NULL) return CC_ERR_NULL;
    cc_status_t st = check_rsp(msg, len, 8 + CC_SPDM_RANDOM_LEN,
                               conn->version, CC_SPDM_KEY_EXCHANGE_RSP);
    if (st != CC_OK) return st;
    if (exchange_len == 0 || sig_len == 0) return CC_ERR_SIZE;

    /* The measurement summary hash is present only if we asked for one. */
    size_t meas_len = want_meas_summary ? cc_hash_size_of_algo(conn->base_hash_algo) : 0;
    if (want_meas_summary && meas_len == 0) return CC_ERR_UNSUPPORTED;

    size_t off = 4;
    out->rsp_session_id     = get_le16(msg + off); off += 2;
    out->mut_auth_requested = msg[off++];
    out->req_slot_id_param  = msg[off++];

    if (off + CC_SPDM_RANDOM_LEN > len) return CC_ERR_SIZE;
    out->random = msg + off; off += CC_SPDM_RANDOM_LEN;

    if (off + exchange_len > len) return CC_ERR_SIZE;
    out->exchange_data = msg + off; out->exchange_len = exchange_len;
    off += exchange_len;

    if (off + meas_len > len) return CC_ERR_SIZE;
    out->meas_summary = meas_len ? msg + off : NULL;
    out->meas_summary_len = meas_len;
    off += meas_len;

    if (off + 2 > len) return CC_ERR_SIZE;
    out->opaque_len = get_le16(msg + off); off += 2;
    if (off + out->opaque_len > len) return CC_ERR_SIZE;
    out->opaque = out->opaque_len ? msg + off : NULL;
    off += out->opaque_len;

    /* Everything up to here is what the signature covers. */
    out->signed_len = off;

    if (off + sig_len > len) return CC_ERR_SIZE;
    out->sig = msg + off; out->sig_len = sig_len;
    off += sig_len;

    if (hmac_len) {
        if (off + hmac_len > len) return CC_ERR_SIZE;
        out->verify_data = msg + off; out->verify_data_len = hmac_len;
        off += hmac_len;
    } else {
        out->verify_data = NULL; out->verify_data_len = 0;
    }

    /* Trailing bytes mean we misparsed or the peer is malformed; either way,
     * refuse rather than proceed on a guess. */
    if (off != len) return CC_ERR_TRAILING;
    return CC_OK;
}

/* ---- FINISH / FINISH_RSP ------------------------------------------------ */

cc_status_t cc_spdm_build_finish(uint8_t version, int mut_auth, uint8_t slot_id,
                                 size_t hmac_len,
                                 uint8_t *out, size_t *out_len, size_t *hmac_off)
{
    if (out == NULL || out_len == NULL || hmac_off == NULL) return CC_ERR_NULL;
    if (hmac_len == 0) return CC_ERR_SIZE;
    /* Mutual auth would add a requester signature here; this stack runs with
     * mut_auth off (as NVIDIA's CC session does), so it is not implemented. */
    if (mut_auth) return CC_ERR_UNSUPPORTED;

    size_t need = CC_SPDM_HDR_LEN + hmac_len;
    if (*out_len < need) { *out_len = need; return CC_ERR_SIZE; }

    size_t n = put_hdr(out, version, CC_SPDM_FINISH, 0 /* no mut_auth */, slot_id);
    *hmac_off = n;
    cc_memzero(out + n, hmac_len);      /* caller fills after transcript update */
    n += hmac_len;
    *out_len = n;
    return CC_OK;
}

cc_status_t cc_spdm_parse_finish_rsp(const uint8_t *msg, size_t len,
                                     uint8_t version, size_t hmac_len,
                                     const uint8_t **verify_data, size_t *header_len)
{
    if (verify_data == NULL || header_len == NULL) return CC_ERR_NULL;
    cc_status_t st = check_rsp(msg, len, CC_SPDM_HDR_LEN + hmac_len,
                               version, CC_SPDM_FINISH_RSP);
    if (st != CC_OK) return st;

    *header_len = CC_SPDM_HDR_LEN;
    *verify_data = hmac_len ? msg + CC_SPDM_HDR_LEN : NULL;
    if (CC_SPDM_HDR_LEN + hmac_len != len) return CC_ERR_TRAILING;
    return CC_OK;
}
