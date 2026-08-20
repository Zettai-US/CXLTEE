/* cc_responder.c — SPDM Responder state machine (see cc_responder.h).
 *
 * Transcript ordering is the mirror of the requester's and just as
 * security-critical; it follows the same libspdm rules, now validated in both
 * directions by the interop harness.
 */
#include "cc_responder.h"
#include "cc_aead.h"
#include "bearssl_hmac.h"
#include "bearssl_hash.h"

#define RSP_SESSION_ID_BASE 0xFFFFu
#define P384_SIG_LEN        96

static void cc_memcpy(uint8_t *d, const uint8_t *s, size_t n)
{
    for (size_t i = 0; i < n; i++) d[i] = s[i];
}
static void cc_memzero(void *p, size_t n)
{
    volatile uint8_t *q = (volatile uint8_t *)p;
    for (size_t i = 0; i < n; i++) q[i] = 0;
}
static int ct_eq(const uint8_t *a, const uint8_t *b, size_t n)
{
    uint8_t d = 0;
    for (size_t i = 0; i < n; i++) d |= (uint8_t)(a[i] ^ b[i]);
    return d == 0;
}
static void put_le16(uint8_t *p, uint16_t v) { p[0]=(uint8_t)v; p[1]=(uint8_t)(v>>8); }
static void put_le32(uint8_t *p, uint32_t v)
{
    p[0]=(uint8_t)v; p[1]=(uint8_t)(v>>8); p[2]=(uint8_t)(v>>16); p[3]=(uint8_t)(v>>24);
}
static uint16_t get_le16(const uint8_t *p) { return (uint16_t)(p[0] | (p[1]<<8)); }

static const br_hash_class *hash_vt(cc_hash_t h)
{
    return (h == CC_HASH_SHA384) ? &br_sha384_vtable : &br_sha256_vtable;
}

static cc_status_t finished_hmac(const cc_responder_t *r, const uint8_t *secret,
                                 const uint8_t *th, uint8_t *out)
{
    uint8_t fk[CC_HASH_MAX_SIZE];
    cc_status_t st = cc_spdm_derive_finished_key(&r->secrets, secret, fk);
    if (st != CC_OK) return st;
    br_hmac_key_context kc; br_hmac_context hc;
    br_hmac_key_init(&kc, hash_vt(r->hash), fk, r->hash_len);
    br_hmac_init(&hc, &kc, 0);
    br_hmac_update(&hc, th, r->hash_len);
    br_hmac_out(&hc, out);
    cc_memzero(fk, sizeof fk);
    cc_memzero(&kc, sizeof kc);
    return CC_OK;
}

/* A well-formed SPDM ERROR. A responder that goes silent on a bad request is
 * indistinguishable from a dead one, which makes debugging far harder. */
static size_t error_response(const cc_responder_t *r, uint8_t code, uint8_t data,
                             uint8_t *out)
{
    out[0] = r->version; out[1] = CC_SPDM_ERROR_CODE; out[2] = code; out[3] = data;
    return 4;
}

cc_status_t cc_responder_init(cc_responder_t *r, const cc_platform_t *plat,
                              uint8_t spdm_version, uint32_t base_hash_algo,
                              const uint8_t *cert_chain, size_t cert_chain_len)
{
    if (r == NULL || plat == NULL || cert_chain == NULL) return CC_ERR_NULL;
    if (cert_chain_len == 0) return CC_ERR_SIZE;
    /* Being attested requires signing; a responder that cannot sign is useless. */
    if (plat->sign == NULL || plat->random == NULL) return CC_ERR_NULL;

    cc_hash_t h;
    cc_status_t st = cc_hash_from_algo(base_hash_algo, &h);
    if (st != CC_OK) return st;

    cc_memzero(r, sizeof(*r));
    r->plat = plat;
    r->version = spdm_version;
    r->hash = h;
    r->hash_len = cc_hash_size(h);
    r->spdm_version = (uint16_t)((uint16_t)spdm_version << 8);
    r->cert_chain = cert_chain;
    r->cert_chain_len = cert_chain_len;
    r->rsp_session_id = RSP_SESSION_ID_BASE;
    r->state = CC_RSP_RESET;
    return CC_OK;
}

cc_responder_state_t cc_responder_state(const cc_responder_t *r)
{
    return (r == NULL) ? CC_RSP_FAILED : r->state;
}

void cc_responder_close(cc_responder_t *r)
{
    if (r == NULL) return;
    const cc_platform_t *plat = r->plat;
    cc_memzero(r, sizeof(*r));
    r->plat = plat;
    r->state = CC_RSP_RESET;
}

cc_status_t cc_responder_export_master_key(const cc_responder_t *r,
                                           uint8_t *out, size_t out_len)
{
    if (r == NULL || out == NULL) return CC_ERR_NULL;
    if (r->state != CC_RSP_ESTABLISHED) return CC_ERR_STATE;
    return cc_spdm_export_master_key(&r->secrets, out, out_len);
}

/* ---- individual responses ---------------------------------------------- */

static size_t rsp_version(cc_responder_t *r, uint8_t *out)
{
    out[0] = 0x10; out[1] = CC_SPDM_VERSION; out[2] = 0; out[3] = 0;
    out[4] = 0;                 /* Reserved */
    out[5] = 1;                 /* VersionNumberEntryCount */
    out[6] = 0;                 /* alpha / update */
    out[7] = r->version;
    return 8;
}

static size_t rsp_capabilities(cc_responder_t *r, uint8_t *out)
{
    uint32_t flags = CC_SPDM_CAP_CERT | CC_SPDM_CAP_ENCRYPT |
                     CC_SPDM_CAP_MAC | CC_SPDM_CAP_KEY_EX;
    out[0] = r->version; out[1] = CC_SPDM_CAPABILITIES; out[2] = 0; out[3] = 0;
    out[4] = 0; out[5] = 0; put_le16(out + 6, 0);
    put_le32(out + 8, flags);
    /* DataTransferSize/MaxSPDMmsgSize exist only from SPDM 1.2 on. */
    if (r->version >= 0x12) {
        put_le32(out + 12, CC_RESPONDER_MAX_MSG);
        put_le32(out + 16, CC_RESPONDER_MAX_MSG);
        return 20;
    }
    return 12;
}

static size_t rsp_algorithms(cc_responder_t *r, uint8_t *out)
{
    size_t total = 36 + 3 * 4;
    for (size_t i = 0; i < total; i++) out[i] = 0;
    out[0] = r->version; out[1] = CC_SPDM_ALGORITHMS; out[2] = 3; out[3] = 0;
    put_le16(out + 4, (uint16_t)total);
    out[6] = CC_SPDM_MEAS_SPEC_DMTF;
    put_le32(out + 8,  CC_SPDM_HASH_SHA_256);        /* MeasurementHashAlgo */
    put_le32(out + 12, CC_SPDM_ASYM_ECDSA_P384);
    put_le32(out + 16, (r->hash == CC_HASH_SHA384) ? CC_SPDM_HASH_SHA_384
                                                   : CC_SPDM_HASH_SHA_256);
    size_t n = 36;
    out[n]=CC_SPDM_ALG_TYPE_DHE;          out[n+1]=0x20; put_le16(out+n+2, CC_SPDM_DHE_SECP384R1);      n+=4;
    out[n]=CC_SPDM_ALG_TYPE_AEAD;         out[n+1]=0x20; put_le16(out+n+2, CC_SPDM_AEAD_AES_256_GCM);   n+=4;
    out[n]=CC_SPDM_ALG_TYPE_KEY_SCHEDULE; out[n+1]=0x20; put_le16(out+n+2, CC_SPDM_KEY_SCHEDULE_HMAC_HASH); n+=4;
    return n;
}

static size_t rsp_certificate(cc_responder_t *r, const uint8_t *req, uint8_t *out,
                              size_t out_cap)
{
    uint16_t want = get_le16(req + 6);
    size_t remaining = r->cert_chain_len - r->cert_sent;
    size_t portion = remaining < want ? remaining : want;
    if (portion > out_cap - 8) portion = out_cap - 8;

    out[0] = r->version; out[1] = CC_SPDM_CERTIFICATE; out[2] = 0; out[3] = 0;
    put_le16(out + 4, (uint16_t)portion);
    put_le16(out + 6, (uint16_t)(remaining - portion));
    cc_memcpy(out + 8, r->cert_chain + r->cert_sent, portion);
    r->cert_sent += portion;
    return 8 + portion;
}

static cc_status_t rsp_key_exchange(cc_responder_t *r, const uint8_t *req,
                                    size_t req_len, uint8_t *out, size_t *out_len)
{
    /* Layout mirrors cc_spdm_build_key_exchange on the requester side. */
    if (req_len < 4 + 4 + CC_SPDM_RANDOM_LEN + CC_ECDHE_PUBKEY_LEN + 2)
        return CC_ERR_SIZE;

    r->req_session_id = get_le16(req + 4);
    const uint8_t *peer_pub = req + 4 + 4 + CC_SPDM_RANDOM_LEN;

    uint8_t entropy[CC_ECDHE_PRIVKEY_LEN + CC_SPDM_RANDOM_LEN];
    cc_status_t st = r->plat->random(r->plat->ctx, entropy, sizeof entropy);
    if (st != CC_OK) return st;
    st = cc_ecdhe_generate(&r->kp, entropy, CC_ECDHE_PRIVKEY_LEN);
    if (st != CC_OK) { cc_memzero(entropy, sizeof entropy); return st; }

    size_t n = 0;
    out[n++] = r->version; out[n++] = CC_SPDM_KEY_EXCHANGE_RSP;
    out[n++] = 0; out[n++] = 0;
    put_le16(out + n, r->rsp_session_id); n += 2;
    out[n++] = 0;                                   /* MutAuthRequested: off */
    out[n++] = 0;                                   /* ReqSlotIDParam */
    cc_memcpy(out + n, entropy + CC_ECDHE_PRIVKEY_LEN, CC_SPDM_RANDOM_LEN);
    n += CC_SPDM_RANDOM_LEN;
    cc_memzero(entropy, sizeof entropy);
    cc_memcpy(out + n, r->kp.pub, CC_ECDHE_PUBKEY_LEN); n += CC_ECDHE_PUBKEY_LEN;
    put_le16(out + n, 0); n += 2;                   /* OpaqueDataLength */
    size_t signed_len = n;

    /* Transcript: VCA || H(cert_chain) || KEY_EXCHANGE || rsp-through-opaque. */
    st = cc_transcript_append_cert_chain(&r->transcript, r->cert_chain, r->cert_chain_len);
    if (st == CC_OK) st = cc_transcript_append(&r->transcript, req, req_len);
    if (st == CC_OK) st = cc_transcript_append(&r->transcript, out, signed_len);
    if (st != CC_OK) return st;

    /* Sign that transcript with the device identity key — held in hardware. */
    uint8_t th[CC_HASH_MAX_SIZE];
    st = cc_transcript_hash(&r->transcript, th);
    if (st != CC_OK) return st;
    size_t sig_len = P384_SIG_LEN;
    st = r->plat->sign(r->plat->ctx, th, r->hash_len, out + n, &sig_len);
    if (st != CC_OK) return st;
    if (sig_len != P384_SIG_LEN) return CC_ERR_SIZE;
    st = cc_transcript_append(&r->transcript, out + n, sig_len);
    if (st != CC_OK) return st;
    n += sig_len;

    /* TH1 -> handshake secrets. */
    uint8_t dhe[CC_ECDHE_SECRET_LEN];
    st = cc_ecdhe_shared_secret(&r->kp, peer_pub, dhe);
    if (st != CC_OK) return st;
    st = cc_transcript_hash(&r->transcript, th);
    if (st == CC_OK)
        st = cc_spdm_derive_handshake_secrets(&r->secrets, r->hash, r->spdm_version,
                                              dhe, sizeof dhe, th, r->hash_len);
    cc_memzero(dhe, sizeof dhe);
    if (st != CC_OK) return st;

    /* ResponderVerifyData over TH1 proves we hold the DHE secret. */
    uint8_t vd[CC_HASH_MAX_SIZE];
    st = finished_hmac(r, r->secrets.response_handshake_secret, th, vd);
    if (st != CC_OK) return st;
    cc_memcpy(out + n, vd, r->hash_len);
    st = cc_transcript_append(&r->transcript, out + n, r->hash_len);
    if (st != CC_OK) return st;
    n += r->hash_len;

    /* FINISH arrives secured under the HANDSHAKE keys — mirrored, since we are
     * the responder: we receive with request material and send with response. */
    r->session_id = ((uint32_t)r->rsp_session_id << 16) | r->req_session_id;
    uint8_t rk[CC_AEAD_KEY_LEN], rs[CC_SPDM_SALT_LEN];
    uint8_t sk[CC_AEAD_KEY_LEN], ss[CC_SPDM_SALT_LEN];
    st = cc_spdm_derive_aead_key_iv(&r->secrets, r->secrets.request_handshake_secret,
                                    rk, sizeof rk, rs, sizeof rs);
    if (st == CC_OK)
        st = cc_spdm_derive_aead_key_iv(&r->secrets, r->secrets.response_handshake_secret,
                                        sk, sizeof sk, ss, sizeof ss);
    if (st == CC_OK)
        st = cc_spdm_record_init(&r->records, r->session_id, 0, sk, ss, rk, rs);
    cc_memzero(rk, sizeof rk); cc_memzero(sk, sizeof sk);
    cc_memzero(rs, sizeof rs); cc_memzero(ss, sizeof ss);
    if (st != CC_OK) return st;

    r->state = CC_RSP_HANDSHAKING;
    *out_len = n;
    return CC_OK;
}

static cc_status_t rsp_finish(cc_responder_t *r, const uint8_t *req, size_t req_len,
                              uint8_t *out, size_t *out_len)
{
    /* FINISH: 4-byte header then RequesterVerifyData. */
    if (req_len != CC_SPDM_HDR_LEN + r->hash_len) return CC_ERR_SIZE;
    if (req[1] != CC_SPDM_FINISH) return CC_ERR_RESP_CODE;

    cc_status_t st = cc_transcript_append(&r->transcript, req, CC_SPDM_HDR_LEN);
    if (st != CC_OK) return st;

    uint8_t th[CC_HASH_MAX_SIZE], expect[CC_HASH_MAX_SIZE];
    st = cc_transcript_hash(&r->transcript, th);
    if (st == CC_OK)
        st = finished_hmac(r, r->secrets.request_handshake_secret, th, expect);
    if (st != CC_OK) return st;
    if (!ct_eq(expect, req + CC_SPDM_HDR_LEN, r->hash_len)) return CC_ERR_VERIFY;

    st = cc_transcript_append(&r->transcript, req + CC_SPDM_HDR_LEN, r->hash_len);
    if (st != CC_OK) return st;

    /* Encrypted handshake: FINISH_RSP is the bare header, no verify data. */
    out[0] = r->version; out[1] = CC_SPDM_FINISH_RSP; out[2] = 0; out[3] = 0;
    st = cc_transcript_append(&r->transcript, out, CC_SPDM_HDR_LEN);
    if (st != CC_OK) return st;
    *out_len = CC_SPDM_HDR_LEN;

    /* TH2 -> data secrets. Keep the handshake-keyed context: FINISH_RSP still
     * travels under it, even though we now hold the data keys. */
    uint8_t th2[CC_HASH_MAX_SIZE];
    st = cc_transcript_hash(&r->transcript, th2);
    if (st == CC_OK) st = cc_spdm_derive_data_secrets(&r->secrets, th2, r->hash_len);
    if (st != CC_OK) return st;

    r->hs_records = r->records;

    uint8_t rk[CC_AEAD_KEY_LEN], rs[CC_SPDM_SALT_LEN];
    uint8_t sk[CC_AEAD_KEY_LEN], ss[CC_SPDM_SALT_LEN];
    st = cc_spdm_derive_aead_key_iv(&r->secrets, r->secrets.request_data_secret,
                                    rk, sizeof rk, rs, sizeof rs);
    if (st == CC_OK)
        st = cc_spdm_derive_aead_key_iv(&r->secrets, r->secrets.response_data_secret,
                                        sk, sizeof sk, ss, sizeof ss);
    if (st == CC_OK)
        st = cc_spdm_record_init(&r->records, r->session_id, 0, sk, ss, rk, rs);
    cc_memzero(rk, sizeof rk); cc_memzero(sk, sizeof sk);
    cc_memzero(rs, sizeof rs); cc_memzero(ss, sizeof ss);
    if (st != CC_OK) return st;

    r->state = CC_RSP_ESTABLISHED;
    return CC_OK;
}

/* ---- the dispatcher ----------------------------------------------------- */

cc_status_t cc_responder_handle(cc_responder_t *r,
                                const uint8_t *req, size_t req_len,
                                uint8_t *rsp, size_t *rsp_len)
{
    if (r == NULL || req == NULL || rsp == NULL || rsp_len == NULL) return CC_ERR_NULL;
    if (req_len < CC_SPDM_HDR_LEN) return CC_ERR_SIZE;
    if (r->state == CC_RSP_FAILED) return CC_ERR_STATE;

    size_t n = 0;
    cc_status_t st = CC_OK;

    /* Once keyed, FINISH and everything after arrive as secured records. */
    if (r->state == CC_RSP_HANDSHAKING || r->state == CC_RSP_ESTABLISHED) {
        size_t app_len = sizeof r->scratch;
        st = cc_spdm_record_decode(&r->records, req, req_len,
                                   r->scratch, &app_len);
        if (st != CC_OK) { r->state = CC_RSP_FAILED; return st; }

        size_t plain_len = 0;
        int handshaking = (r->state == CC_RSP_HANDSHAKING);

        if (handshaking) {
            /* rsp_finish consumes the request before emitting its four-byte
             * reply, so the responder scratch area is safe to reuse in place.
             * Keeping these records in the object avoids an 8 KiB stack frame
             * on the 16 KiB Rocket runtime stack. */
            st = rsp_finish(r, r->scratch, app_len,
                            r->scratch, &plain_len);
        } else {
            /* Established: application traffic. The DSM has no in-session
             * requests of its own yet, so anything here is a protocol error
             * rather than something to guess at. */
            st = CC_ERR_RESP_CODE;
        }
        if (st != CC_OK) { r->state = CC_RSP_FAILED; return st; }

        /* FINISH_RSP goes out under the HANDSHAKE keys even though we have
         * already moved to the data keys. */
        cc_spdm_record_ctx_t *tx = handshaking ? &r->hs_records : &r->records;
        size_t out_len = *rsp_len;
        st = cc_spdm_record_encode(tx, r->scratch, plain_len,
                                   NULL, 0, rsp, &out_len);
        if (st != CC_OK) { r->state = CC_RSP_FAILED; return st; }
        *rsp_len = out_len;
        return CC_OK;
    }

    /* Plain handshake messages. */
    switch (req[1]) {
    case CC_SPDM_GET_VERSION:
        st = cc_transcript_init(&r->transcript, r->hash);
        if (st == CC_OK) st = cc_transcript_append(&r->transcript, req, req_len);
        if (st != CC_OK) break;
        n = rsp_version(r, r->scratch);
        st = cc_transcript_append(&r->transcript, r->scratch, n);
        break;

    case CC_SPDM_GET_CAPABILITIES:
        st = cc_transcript_append(&r->transcript, req, req_len);
        if (st != CC_OK) break;
        n = rsp_capabilities(r, r->scratch);
        st = cc_transcript_append(&r->transcript, r->scratch, n);
        break;

    case CC_SPDM_NEGOTIATE_ALGORITHMS:
        st = cc_transcript_append(&r->transcript, req, req_len);
        if (st != CC_OK) break;
        n = rsp_algorithms(r, r->scratch);
        st = cc_transcript_append(&r->transcript, r->scratch, n);
        if (st == CC_OK) r->state = CC_RSP_NEGOTIATED;
        break;

    case CC_SPDM_GET_CERTIFICATE:
        if (req_len < 8) { st = CC_ERR_SIZE; break; }
        /* CERTIFICATE messages are not part of the transcript; the chain
         * contributes as a hash inside KEY_EXCHANGE instead. */
        n = rsp_certificate(r, req, r->scratch, sizeof r->scratch);
        break;

    case CC_SPDM_KEY_EXCHANGE:
        if (r->state != CC_RSP_NEGOTIATED) { st = CC_ERR_STATE; break; }
        st = rsp_key_exchange(r, req, req_len, r->scratch, &n);
        break;

    default:
        st = CC_ERR_RESP_CODE;
        break;
    }

    if (st != CC_OK) {
        /* Answer with a real SPDM ERROR: silence is indistinguishable from a
         * dead device and makes field debugging much harder. */
        n = error_response(r, (st == CC_ERR_STATE) ? 0x04 /* UnexpectedRequest */
                                                  : 0x01 /* InvalidRequest */, 0,
                           r->scratch);
        r->state = CC_RSP_FAILED;
    }

    if (n > *rsp_len) return CC_ERR_SIZE;
    cc_memcpy(rsp, r->scratch, n);
    *rsp_len = n;
    return st;
}
