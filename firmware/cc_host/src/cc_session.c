/* cc_session.c — the SPDM requester state machine (see cc_session.h).
 *
 * The transcript append order below is the security-critical part: session keys
 * are only as trustworthy as the transcript they are bound to, and a wrong
 * order yields keys that look fine locally and disagree with the peer. It
 * follows libspdm's requester exactly:
 *
 *   VCA:        GET_VERSION,VERSION,GET_CAPABILITIES,CAPABILITIES,
 *               NEGOTIATE_ALGORITHMS,ALGORITHMS
 *   then:       H(cert_chain)
 *   message_k:  KEY_EXCHANGE, KEY_EXCHANGE_RSP-up-to-Signature, Signature
 *               -> TH1 -> handshake keys -> verify ResponderVerifyData
 *               -> append ResponderVerifyData
 *   message_f:  FINISH-up-to-HMAC, RequesterVerifyData, FINISH_RSP-up-to-HMAC,
 *               ResponderVerifyData
 *               -> TH2 -> data keys + export master secret
 */
#include "cc_session.h"
#include "cc_attest.h"
#include "cc_aead.h"
#include "bearssl_hmac.h"
#include "bearssl_hash.h"
#include "bearssl_ec.h"

#define SPDM_CT_EXPONENT      0
#define SPDM_SESSION_POLICY   0
#define REQ_SESSION_ID        0xFFFEu   /* our half of the session id */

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

static const br_hash_class *hash_vt(cc_hash_t h)
{
    return (h == CC_HASH_SHA384) ? &br_sha384_vtable : &br_sha256_vtable;
}

/* HMAC(finished_key, transcript_hash) — the FINISH verify-data construction. */
static cc_status_t finished_hmac(const cc_session_t *s, const uint8_t *secret,
                                 const uint8_t *th, uint8_t *out)
{
    uint8_t fk[CC_HASH_MAX_SIZE];
    cc_status_t st = cc_spdm_derive_finished_key(&s->secrets, secret, fk);
    if (st != CC_OK) return st;

    br_hmac_key_context kc;
    br_hmac_context hc;
    br_hmac_key_init(&kc, hash_vt(s->hash), fk, s->hash_len);
    br_hmac_init(&hc, &kc, 0);
    br_hmac_update(&hc, th, s->hash_len);
    br_hmac_out(&hc, out);

    cc_memzero(fk, sizeof(fk));
    cc_memzero(&kc, sizeof(kc));
    return CC_OK;
}

/* Every failure path funnels here: no half-open sessions, no live keys. */
static cc_status_t fail(cc_session_t *s, cc_status_t st)
{
    cc_memzero(&s->rm, sizeof s->rm);
    cc_transcript_wipe(&s->transcript);
    cc_spdm_secrets_wipe(&s->secrets);
    cc_spdm_record_wipe(&s->records);
    cc_memzero(s->key_exchange_sig_hash, sizeof s->key_exchange_sig_hash);
    cc_memzero(s->key_exchange_signature, sizeof s->key_exchange_signature);
    s->key_exchange_sig_hash_len = 0;
    s->key_exchange_signature_len = 0;
    s->peer_authenticated = 0;
    s->state = CC_SESSION_FAILED;
    return st;
}

cc_status_t cc_session_set_spdm_transport(cc_session_t *s,
    cc_plat_spdm_send_recv_fn transport,void *context)
{
    if(s==NULL || transport==NULL)return CC_ERR_NULL;
    if(s->plat==NULL || s->state!=CC_SESSION_RESET)return CC_ERR_STATE;
    s->spdm_transport=transport;s->spdm_transport_ctx=context;return CC_OK;
}

/* Private synchronous transport selection; never guess a message type from
 * ciphertext or fall back after a typed callback has consumed a request. */
static cc_status_t transport(cc_session_t *s,cc_spdm_transport_type_t kind,
    const uint8_t *req,size_t req_len,uint8_t *rsp,size_t *rsp_len)
{
    size_t capacity=*rsp_len;
    cc_status_t st;
    if(s->spdm_transport){
        cc_spdm_transport_type_t returned=(cc_spdm_transport_type_t)UINT32_MAX;
        st=s->spdm_transport(s->spdm_transport_ctx,kind,req,req_len,rsp,rsp_len,&returned);
        if(st==CC_OK && returned!=kind)st=CC_ERR_AUTH;
    }else st=s->plat->send_recv(s->plat->ctx,req,req_len,rsp,rsp_len);
    if(st==CC_OK && (!*rsp_len || *rsp_len>capacity))st=CC_ERR_SIZE;
    if(st!=CC_OK){cc_memzero(rsp,capacity);*rsp_len=0;}
    return st;
}

/* One handshake round-trip, recording both messages in the transcript.
 * `rsp_transcript_len` limits how much of the response is appended (0 = all),
 * which is how KEY_EXCHANGE_RSP's signature/HMAC split is honoured. */
static cc_status_t round_trip(cc_session_t *s,
                              const uint8_t *req, size_t req_len,
                              uint8_t *rsp, size_t *rsp_len,
                              int append_req, size_t rsp_transcript_len)
{
    cc_status_t st = transport(s, CC_SPDM_TRANSPORT_NORMAL, req, req_len, rsp, rsp_len);
    if (st != CC_OK) return st;
    if (append_req) {
        st = cc_transcript_append(&s->transcript, req, req_len);
        if (st != CC_OK) return st;
        st = cc_transcript_append(&s->transcript, rsp,
                                  rsp_transcript_len ? rsp_transcript_len : *rsp_len);
        if (st != CC_OK) return st;
    }
    return CC_OK;
}

cc_status_t cc_platform_check_firmware(const cc_platform_t *plat)
{
    if (plat == NULL) return CC_ERR_NULL;
    /* key_install is mandatory: data-path keys must reach the fabric, and there
     * is no supported mode where the Rocket holds them and does bulk crypto. */
    if (plat->send_recv == NULL || plat->random == NULL ||
        plat->key_install == NULL) return CC_ERR_NULL;
    /* A partial legacy KDF pair is a malformed platform table in either mode.
     * Firmware custody is explicitly selected, never inferred from omission. */
    if ((plat->kdf_seed == NULL) != (plat->kdf_derive == NULL))
        return CC_ERR_NULL;
    return CC_OK;
}

cc_status_t cc_platform_check(const cc_platform_t *plat)
{
    cc_status_t st = cc_platform_check_firmware(plat);
    if (st != CC_OK) return st;
#ifndef CC_ALLOW_SOFTWARE_RATCHET
    /* Preserve the legacy fabric initializer's custody contract. Production C
     * custody uses cc_session_init_firmware rather than this bring-up macro. */
    if (plat->kdf_seed == NULL) return CC_ERR_UNSUPPORTED;
#endif
    return CC_OK;
}

int cc_platform_has_fabric_kdf(const cc_platform_t *plat)
{
    return plat != NULL && plat->kdf_seed != NULL && plat->kdf_derive != NULL;
}

cc_status_t cc_session_init(cc_session_t *s, const cc_platform_t *plat)
{
    if (s == NULL) return CC_ERR_NULL;
    cc_status_t st = cc_platform_check(plat);
    if (st != CC_OK) return st;

    cc_memzero(s, sizeof(*s));
    s->plat = plat;
    s->state = CC_SESSION_RESET;
    return CC_OK;
}

cc_status_t cc_session_init_firmware(cc_session_t *s, const cc_platform_t *plat)
{
    if (s == NULL) return CC_ERR_NULL;
    cc_status_t st = cc_platform_check_firmware(plat);
    if (st != CC_OK) return st;
    cc_memzero(s, sizeof *s);
    s->plat = plat;
    s->custody = CC_CUSTODY_FIRMWARE;
    s->state = CC_SESSION_RESET;
    return CC_OK;
}

cc_session_state_t cc_session_state(const cc_session_t *s)
{
    return (s == NULL) ? CC_SESSION_FAILED : s->state;
}

void cc_session_close(cc_session_t *s)
{
    if (s == NULL) return;
    const cc_platform_t *plat = s->plat;
    cc_custody_t custody = s->custody;
    cc_memzero(s, sizeof(*s));
    s->plat = plat;
    s->custody = custody;
    s->state = CC_SESSION_RESET;
}

/* ---- phase 1: VCA (version, capabilities, algorithms) ------------------ */

static cc_status_t negotiate(cc_session_t *s, uint8_t version, uint32_t base_hash_algo)
{
    uint8_t *req = s->msgbuf, *rsp = s->rspbuf;
    const size_t req_cap = CC_SESSION_MAX_MSG, rsp_cap = CC_SESSION_MAX_MSG;
    size_t req_len, rsp_len;
    cc_status_t st;

    /* GET_VERSION is exchanged before any transcript hash exists, but it is
     * still part of VCA, so the transcript starts here. */
    st = cc_transcript_init(&s->transcript, s->hash);
    if (st != CC_OK) return st;

    req_len = req_cap;
    st = cc_spdm_build_get_version(req, &req_len);
    if (st != CC_OK) return st;
    rsp_len = rsp_cap;
    st = round_trip(s, req, req_len, rsp, &rsp_len, 1, 0);
    if (st != CC_OK) return st;

    int supported = 0;
    st = cc_spdm_parse_version(rsp, rsp_len, version, &supported);
    if (st != CC_OK) return st;
    if (!supported) return CC_ERR_UNSUPPORTED;

    req_len = req_cap;
    st = cc_spdm_build_get_capabilities(version, SPDM_CT_EXPONENT,
                                        CC_SPDM_CAP_CERT | CC_SPDM_CAP_ENCRYPT |
                                        CC_SPDM_CAP_MAC | CC_SPDM_CAP_KEY_EX |
                                        CC_SPDM_CAP_HBEAT | CC_SPDM_CAP_KEY_UPD,
                                        CC_SESSION_MAX_MSG, CC_SESSION_MAX_MSG,
                                        req, &req_len);
    if (st != CC_OK) return st;
    rsp_len = rsp_cap;
    st = round_trip(s, req, req_len, rsp, &rsp_len, 1, 0);
    if (st != CC_OK) return st;
    st = cc_spdm_parse_capabilities(rsp, rsp_len, version, &s->conn);
    if (st != CC_OK) return st;

    req_len = req_cap;
    st = cc_spdm_build_negotiate_algorithms(version, base_hash_algo, req, &req_len);
    if (st != CC_OK) return st;
    rsp_len = rsp_cap;
    st = round_trip(s, req, req_len, rsp, &rsp_len, 1, 0);
    if (st != CC_OK) return st;
    st = cc_spdm_parse_algorithms(rsp, rsp_len, version, &s->conn);
    if (st != CC_OK) return st;

    /* The responder must not move us off the hash we sized everything for. */
    if (s->conn.base_hash_algo != base_hash_algo) return CC_ERR_UNSUPPORTED;

    s->state = CC_SESSION_NEGOTIATED;
    return CC_OK;
}

/* ---- phase 2: certificate chain ---------------------------------------- */

static cc_status_t fetch_cert_chain(cc_session_t *s, uint8_t slot_id)
{
    uint8_t *req = s->msgbuf, *rsp = s->rspbuf;
    const size_t req_cap = CC_SESSION_MAX_MSG, rsp_cap = CC_SESSION_MAX_MSG;
    size_t req_len, rsp_len;
    cc_status_t st;
    uint16_t offset = 0, remainder = 0;

    s->cert_chain_len = 0;
    do {
        /* Ask for as much as our buffer can take this round. */
        size_t room = rsp_cap - 8;
        if (room > 0xFFFFu) room = 0xFFFFu;

        req_len = req_cap;
        st = cc_spdm_build_get_certificate(s->conn.version, slot_id, offset,
                                           (uint16_t)room, req, &req_len);
        if (st != CC_OK) return st;
        rsp_len = rsp_cap;
        /* CERTIFICATE exchanges are part of VCA-adjacent transcript state only
         * via the chain hash, so the messages themselves are not appended. */
        st = round_trip(s, req, req_len, rsp, &rsp_len, 0, 0);
        if (st != CC_OK) return st;

        const uint8_t *portion; uint16_t plen;
        st = cc_spdm_parse_certificate(rsp, rsp_len, s->conn.version, slot_id,
                                       &portion, &plen, &remainder);
        if (st != CC_OK) return st;
        if (plen == 0) return CC_ERR_SIZE;               /* no progress: refuse to loop */
        if (s->cert_chain_len + plen > sizeof s->cert_chain) return CC_ERR_SIZE;

        cc_memcpy(s->cert_chain + s->cert_chain_len, portion, plen);
        s->cert_chain_len += plen;
        offset = (uint16_t)(offset + plen);
    } while (remainder > 0);

    if (s->cert_chain_len == 0) return CC_ERR_SIZE;
    /* The chain enters the transcript hashed, not raw. */
    return cc_transcript_append_cert_chain(&s->transcript, s->cert_chain,
                                           s->cert_chain_len);
}

/* ---- phase 3: KEY_EXCHANGE -> handshake keys --------------------------- */

static cc_status_t key_exchange(cc_session_t *s, uint8_t slot_id,
                                cc_ecdhe_keypair_t *kp)
{
    uint8_t *req = s->msgbuf, *rsp = s->rspbuf;
    const size_t req_cap = CC_SESSION_MAX_MSG, rsp_cap = CC_SESSION_MAX_MSG;
    size_t req_len, rsp_len;
    cc_status_t st;

    uint8_t entropy[CC_ECDHE_PRIVKEY_LEN + CC_SPDM_RANDOM_LEN];
    st = s->plat->random(s->plat->ctx, entropy, sizeof entropy);
    if (st != CC_OK) return st;

    st = cc_ecdhe_generate(kp, entropy, CC_ECDHE_PRIVKEY_LEN);
    if (st != CC_OK) { cc_memzero(entropy, sizeof entropy); return st; }
    const uint8_t *random = entropy + CC_ECDHE_PRIVKEY_LEN;

    /* Announce which SECURED message versions we speak. Without this the peer
     * never negotiates one, and every secured record afterwards is rejected. */
    uint8_t opaque[CC_SPDM_OPAQUE_VERSEL_LEN];
    size_t opaque_len = sizeof opaque;
    st = cc_spdm_build_opaque_version(opaque, &opaque_len);
    if (st != CC_OK) { cc_memzero(entropy, sizeof entropy); return st; }

    s->req_session_id = REQ_SESSION_ID;
    req_len = req_cap;
    st = cc_spdm_build_key_exchange(s->conn.version, CC_SPDM_KEX_NO_MEAS_SUMMARY,
                                    slot_id, s->req_session_id, SPDM_SESSION_POLICY,
                                    random, kp->pub, CC_ECDHE_PUBKEY_LEN,
                                    opaque, (uint16_t)opaque_len, req, &req_len);
    cc_memzero(entropy, sizeof entropy);
    if (st != CC_OK) return st;

    rsp_len = rsp_cap;
    /* Send first, then append in pieces — the signature covers only a prefix. */
    st = transport(s, CC_SPDM_TRANSPORT_NORMAL, req, req_len, rsp, &rsp_len);
    if (st != CC_OK) return st;

    cc_spdm_kex_rsp_t kex;
    st = cc_spdm_parse_key_exchange_rsp(rsp, rsp_len, &s->conn,
                                        CC_ECDHE_PUBKEY_LEN, 96 /* P-384 r‖s */,
                                        s->hash_len, 0, &kex);
    if (st != CC_OK) return st;
    /* We do not implement mutual auth; a responder demanding it is a mismatch
     * we must not paper over. */
    if (kex.mut_auth_requested) return CC_ERR_UNSUPPORTED;
    s->heartbeat_period = rsp[2];

    st = cc_transcript_append(&s->transcript, req, req_len);
    if (st != CC_OK) return st;
    st = cc_transcript_append(&s->transcript, rsp, kex.signed_len);
    if (st != CC_OK) return st;

    /* SPDM 1.1 signs the running transcript hash at this exact boundary. The
     * caller cannot supply the trust-validated leaf key until after the session
     * API returns, so preserve the digest and signature for explicit binding.
     * SPDM 1.2 adds a signing-context construction; reject it until that
     * distinct input is implemented instead of accidentally verifying 1.2 as
     * though it were 1.1. */
    if (s->conn.version != 0x11 || kex.sig_len != sizeof s->key_exchange_signature)
        return CC_ERR_UNSUPPORTED;
    st = cc_transcript_hash(&s->transcript, s->key_exchange_sig_hash);
    if (st != CC_OK) return st;
    s->key_exchange_sig_hash_len = s->hash_len;
    cc_memcpy(s->key_exchange_signature, kex.sig, kex.sig_len);
    s->key_exchange_signature_len = kex.sig_len;
    s->peer_authenticated = 0;

    st = cc_transcript_append(&s->transcript, kex.sig, kex.sig_len);
    if (st != CC_OK) return st;

    /* TH1 -> handshake secrets. */
    uint8_t dhe[CC_ECDHE_SECRET_LEN];
    st = cc_ecdhe_shared_secret(kp, kex.exchange_data, dhe);
    if (st != CC_OK) return st;

    uint8_t th1[CC_HASH_MAX_SIZE];
    st = cc_transcript_hash(&s->transcript, th1);
    if (st != CC_OK) { cc_memzero(dhe, sizeof dhe); return st; }

    st = cc_spdm_derive_handshake_secrets(&s->secrets, s->hash, s->spdm_version,
                                          dhe, sizeof dhe, th1, s->hash_len);
    cc_memzero(dhe, sizeof dhe);
    if (st != CC_OK) return st;

    /* ResponderVerifyData = HMAC(response finished key, TH1). This is what
     * proves the peer actually holds the DHE secret. */
    if (kex.verify_data == NULL) return CC_ERR_SIZE;
    uint8_t expect[CC_HASH_MAX_SIZE];
    st = finished_hmac(s, s->secrets.response_handshake_secret, th1, expect);
    if (st != CC_OK) return st;
    if (!ct_eq(expect, kex.verify_data, s->hash_len)) return CC_ERR_VERIFY;

    st = cc_transcript_append(&s->transcript, kex.verify_data, kex.verify_data_len);
    if (st != CC_OK) return st;

    s->session_id = ((uint32_t)kex.rsp_session_id << 16) | s->req_session_id;

    /* From here the handshake continues INSIDE the session. SPDM requires
     * FINISH/FINISH_RSP to be secured under the HANDSHAKE keys unless
     * HANDSHAKE_IN_THE_CLEAR was negotiated — which we do not request, and
     * which NVIDIA's CC session does not use. Sending FINISH in the clear gets
     * it rejected outright (the DMTF reference answers error 0x05, since it
     * never sees a session id on the request). */
    uint8_t hs_req_key[CC_AEAD_KEY_LEN], hs_req_salt[CC_SPDM_SALT_LEN];
    uint8_t hs_rsp_key[CC_AEAD_KEY_LEN], hs_rsp_salt[CC_SPDM_SALT_LEN];
    st = cc_spdm_derive_aead_key_iv(&s->secrets, s->secrets.request_handshake_secret,
                                    hs_req_key, sizeof hs_req_key,
                                    hs_req_salt, sizeof hs_req_salt);
    if (st == CC_OK)
        st = cc_spdm_derive_aead_key_iv(&s->secrets, s->secrets.response_handshake_secret,
                                        hs_rsp_key, sizeof hs_rsp_key,
                                        hs_rsp_salt, sizeof hs_rsp_salt);
    if (st == CC_OK)
        st = cc_spdm_record_init(&s->records, s->session_id, 0,
                                 hs_req_key, hs_req_salt, hs_rsp_key, hs_rsp_salt);
    cc_memzero(hs_req_key, sizeof hs_req_key); cc_memzero(hs_rsp_key, sizeof hs_rsp_key);
    cc_memzero(hs_req_salt, sizeof hs_req_salt); cc_memzero(hs_rsp_salt, sizeof hs_rsp_salt);
    if (st != CC_OK) return st;

    s->state = CC_SESSION_HANDSHAKING;
    return CC_OK;
}

/* ---- phase 4: FINISH -> data keys + export master secret --------------- */

static cc_status_t finish(cc_session_t *s, uint8_t slot_id)
{
    uint8_t *req = s->msgbuf, *rsp = s->rspbuf;
    size_t req_len = CC_SESSION_MAX_MSG, rsp_len, hmac_off;
    cc_status_t st;

    st = cc_spdm_build_finish(s->conn.version, 0 /* mut_auth off */, slot_id,
                              s->hash_len, req, &req_len, &hmac_off);
    if (st != CC_OK) return st;

    /* RequesterVerifyData is an HMAC over the transcript *including* the FINISH
     * header, so the header goes in first, then the HMAC is computed and both
     * the message and the transcript are completed with it. */
    st = cc_transcript_append(&s->transcript, req, hmac_off);
    if (st != CC_OK) return st;

    uint8_t th[CC_HASH_MAX_SIZE];
    st = cc_transcript_hash(&s->transcript, th);
    if (st != CC_OK) return st;
    st = finished_hmac(s, s->secrets.request_handshake_secret, th, req + hmac_off);
    if (st != CC_OK) return st;
    st = cc_transcript_append(&s->transcript, req + hmac_off, s->hash_len);
    if (st != CC_OK) return st;

    /* Seal FINISH into a record (rspbuf is free: the request is already in the
     * transcript), exchange, then open the reply back into msgbuf. */
    size_t rec_len = CC_SESSION_BUF_LEN;
    st = cc_spdm_record_encode(&s->records, req, req_len, NULL, 0, rsp, &rec_len);
    if (st != CC_OK) return st;

    size_t in_len = CC_SESSION_BUF_LEN;
    st = transport(s, CC_SPDM_TRANSPORT_SECURED, rsp, rec_len, req, &in_len);
    if (st != CC_OK) return st;

    rsp_len = CC_SESSION_BUF_LEN;
    st = cc_spdm_record_decode(&s->records, req, in_len, rsp, &rsp_len);
    if (st != CC_OK) return st;

    /* We negotiated an encrypted handshake, so FINISH_RSP carries NO
     * ResponderVerifyData: the record's AEAD tag already authenticated it, and
     * only a peer holding the response handshake key could have produced it.
     * Requiring the HMAC here made us reject the reference implementation's
     * (correct) 4-byte reply. */
    const uint8_t *rsp_verify; size_t rsp_hdr_len;
    st = cc_spdm_parse_finish_rsp(rsp, rsp_len, s->conn.version, 0,
                                  &rsp_verify, &rsp_hdr_len);
    if (st != CC_OK) return st;

    st = cc_transcript_append(&s->transcript, rsp, rsp_hdr_len);
    if (st != CC_OK) return st;

    /* TH2 -> data secrets + the export master secret the CC schedule needs. */
    uint8_t th2[CC_HASH_MAX_SIZE];
    st = cc_transcript_hash(&s->transcript, th2);
    if (st != CC_OK) return st;
    st = cc_spdm_derive_data_secrets(&s->secrets, th2, s->hash_len);
    if (st != CC_OK) return st;

    /* Re-key the record layer from handshake keys to DATA keys; the sequence
     * numbers restart, which is correct — they are per-key, not per-session. */
    uint8_t req_key[CC_AEAD_KEY_LEN], req_salt[CC_SPDM_SALT_LEN];
    uint8_t rsp_key[CC_AEAD_KEY_LEN], rsp_salt[CC_SPDM_SALT_LEN];
    st = cc_spdm_derive_aead_key_iv(&s->secrets, s->secrets.request_data_secret,
                                    req_key, sizeof req_key, req_salt, sizeof req_salt);
    if (st == CC_OK)
        st = cc_spdm_derive_aead_key_iv(&s->secrets, s->secrets.response_data_secret,
                                        rsp_key, sizeof rsp_key, rsp_salt, sizeof rsp_salt);
    if (st == CC_OK)
        st = cc_spdm_record_init(&s->records, s->session_id, 0,
                                 req_key, req_salt, rsp_key, rsp_salt);
    cc_memzero(req_key, sizeof req_key); cc_memzero(rsp_key, sizeof rsp_key);
    cc_memzero(req_salt, sizeof req_salt); cc_memzero(rsp_salt, sizeof rsp_salt);
    if (st != CC_OK) return st;

    s->state = CC_SESSION_ESTABLISHED;
    return CC_OK;
}

/* ---- the public entry points ------------------------------------------- */

static cc_status_t session_open(cc_session_t *s, uint8_t spdm_version,
    uint32_t base_hash_algo, uint8_t slot_id,
    cc_session_verify_chain_fn verify_chain, void *context)
{
    if (s == NULL) return CC_ERR_NULL;
    if (s->plat == NULL) return CC_ERR_STATE;
    if (s->state != CC_SESSION_RESET) return CC_ERR_STATE;

    cc_status_t st = cc_hash_from_algo(base_hash_algo, &s->hash);
    if (st != CC_OK) return fail(s, st);
    s->hash_len = cc_hash_size(s->hash);
    /* bin_str version form: 0x11 -> 0x1100. */
    s->spdm_version = (uint16_t)((uint16_t)spdm_version << 8);
    s->conn.version = spdm_version;

    st = negotiate(s, spdm_version, base_hash_algo);
    if (st != CC_OK) return fail(s, st);

    st = fetch_cert_chain(s, slot_id);
    if (st != CC_OK) return fail(s, st);

    uint8_t public_key[97] = {0};
    if (verify_chain) {
        st = verify_chain(context, s->cert_chain, s->cert_chain_len, public_key);
        if (st != CC_OK) {
            cc_memzero(public_key, sizeof public_key);
            return fail(s, st);
        }
    }
    cc_ecdhe_keypair_t kp;
    st = key_exchange(s, slot_id, &kp);
    cc_ecdhe_wipe(&kp);                       /* ephemeral: gone either way */
    if (st == CC_OK && verify_chain)
        st = cc_session_authenticate_peer_p384(s, public_key, sizeof public_key);
    cc_memzero(public_key, sizeof public_key);
    if (st != CC_OK) return fail(s, st);

    st = finish(s, slot_id);
    if (st != CC_OK) return fail(s, st);

    return CC_OK;
}

cc_status_t cc_session_open(cc_session_t *s, uint8_t version,
    uint32_t hash, uint8_t slot)
{
    return session_open(s, version, hash, slot, NULL, NULL);
}

cc_status_t cc_session_open_verified_p384(cc_session_t *s, uint8_t version,
    uint32_t hash, uint8_t slot, cc_session_verify_chain_fn verify, void *context)
{
    if (!s || !verify) return CC_ERR_NULL;
    return session_open(s, version, hash, slot, verify, context);
}

static cc_status_t exchange_kind(cc_session_t *s,cc_spdm_transport_type_t kind,
                                const uint8_t *req, size_t req_len,
                                uint8_t *resp, size_t *resp_len)
{
    if (s == NULL || req == NULL || resp == NULL || resp_len == NULL) return CC_ERR_NULL;
    if (s->state != CC_SESSION_ESTABLISHED || !s->peer_authenticated)
        return CC_ERR_STATE;

    uint8_t *rec = s->msgbuf;
    size_t capacity = *resp_len;
    size_t rec_len = CC_SESSION_BUF_LEN;
    cc_status_t st = cc_spdm_record_encode(&s->records, req, req_len, NULL, 0,
                                           rec, &rec_len);
    if (st == CC_OK) {
        uint8_t *in = s->rspbuf;
        size_t in_len = CC_SESSION_BUF_LEN;
        st = transport(s, kind, rec, rec_len, in, &in_len);
        if (st == CC_OK)
            st = cc_spdm_record_decode(&s->records, in, in_len, resp, resp_len);
    }
    if (st != CC_OK) {
        /* The peer may have consumed this sequence: no retry on uncertainty. */
        cc_memzero(resp, capacity);
        *resp_len = 0;
        return fail(s, st);
    }
    return CC_OK;
}

cc_status_t cc_session_exchange(cc_session_t *s,
    const uint8_t *req,size_t req_len,uint8_t *resp,size_t *resp_len)
{ return exchange_kind(s,CC_SPDM_TRANSPORT_APPLICATION,req,req_len,resp,resp_len); }

static cc_status_t maintenance_ready(cc_session_t *s, uint32_t capability)
{
    if (!s) return CC_ERR_NULL;
    if (s->state != CC_SESSION_ESTABLISHED || !s->peer_authenticated)
        return CC_ERR_STATE;
    if (s->conn.version != 0x11 || !(s->conn.responder_flags & capability))
        return CC_ERR_UNSUPPORTED;
    return CC_OK;
}

static cc_status_t maintenance_exchange(cc_session_t *s, uint8_t code,
                                       uint8_t operation, uint8_t tag)
{
    uint8_t req[4] = {s->conn.version, code, operation, tag};
    uint8_t rsp[4] = {0};
    size_t n = sizeof rsp;
    cc_status_t st = exchange_kind(s, CC_SPDM_TRANSPORT_SECURED,
                                   req, sizeof req, rsp, &n);
    if (st == CC_OK && (n != sizeof rsp || rsp[0] != req[0] ||
        rsp[1] != (uint8_t)(code & 0x7f) || rsp[2] != operation || rsp[3] != tag))
        st = fail(s, CC_ERR_AUTH);
    cc_memzero(rsp, sizeof rsp);
    return st;
}

cc_status_t cc_session_heartbeat(cc_session_t *s)
{
    cc_status_t st = maintenance_ready(s, CC_SPDM_CAP_HBEAT);
    if (st != CC_OK) return st;
    if (!s->heartbeat_period) return CC_ERR_STATE;
    return maintenance_exchange(s, CC_SPDM_HEARTBEAT, 0, 0);
}

static cc_status_t next_direction(const cc_spdm_secrets_t *secrets,
    const uint8_t *old_secret, uint8_t next[CC_HASH_MAX_SIZE], cc_spdm_dir_t *dir)
{
    cc_status_t st = cc_spdm_next_traffic_secret(secrets, old_secret, next);
    if (st == CC_OK) st = cc_spdm_derive_aead_key_iv(secrets, next,
                         dir->key, sizeof dir->key, dir->salt, sizeof dir->salt);
    dir->sequence_number = 0;
    return st;
}

cc_status_t cc_session_key_update(cc_session_t *s, int both_directions)
{
    cc_status_t st = maintenance_ready(s, CC_SPDM_CAP_KEY_UPD);
    if (st != CC_OK) return st;
    if (both_directions != 0 && both_directions != 1) return CC_ERR_UNSUPPORTED;
    uint8_t tags[2] = {0}, tx_secret[CC_HASH_MAX_SIZE] = {0};
    uint8_t rx_secret[CC_HASH_MAX_SIZE] = {0};
    cc_spdm_dir_t tx = {0}, rx = {0};
    st = s->plat->random(s->plat->ctx, tags, sizeof tags);
    if (st == CC_OK) st = next_direction(&s->secrets,
                            s->secrets.request_data_secret, tx_secret, &tx);
    if (st == CC_OK && both_directions) st = next_direction(&s->secrets,
                            s->secrets.response_data_secret, rx_secret, &rx);
    if (st != CC_OK) goto done;

    /* DSP0274 1.1 section 10.21: UPDATE_ALL_KEYS is sent with the OLD TX
     * key, but its ACK uses the NEW RX key at sequence zero. Serialization is
     * mandatory; neither direction can carry unrelated traffic mid-update. */
    if (both_directions) s->records.rx = rx;
    st = maintenance_exchange(s, CC_SPDM_KEY_UPDATE,
                               both_directions ? 2 : 1, tags[0]);
    if (st != CC_OK) goto done;
    s->records.tx = tx;
    cc_memcpy(s->secrets.request_data_secret, tx_secret, sizeof tx_secret);
    if (both_directions)
        cc_memcpy(s->secrets.response_data_secret, rx_secret, sizeof rx_secret);
    st = maintenance_exchange(s, CC_SPDM_KEY_UPDATE, 3, tags[1]);
done:
    cc_memzero(tags, sizeof tags);
    cc_memzero(tx_secret, sizeof tx_secret); cc_memzero(rx_secret, sizeof rx_secret);
    cc_memzero(&tx, sizeof tx); cc_memzero(&rx, sizeof rx);
    if (st != CC_OK) return fail(s, st);
    return CC_OK;
}

cc_status_t cc_session_attest(cc_session_t *s, uint8_t slot_id,
                              uint8_t nonce_out[CC_ATTEST_NONCE_LEN],
                              uint8_t *evidence, size_t *evidence_len)
{
    if (s == NULL || nonce_out == NULL || evidence == NULL || evidence_len == NULL)
        return CC_ERR_NULL;
    if (s->state != CC_SESSION_ESTABLISHED || !s->peer_authenticated)
        return CC_ERR_STATE;

    /* A fresh nonce per attestation: this is what makes the report non-replayable. */
    cc_status_t st = s->plat->random(s->plat->ctx, nonce_out, CC_ATTEST_NONCE_LEN);
    if (st != CC_OK) return st;

    return cc_session_attest_nonce(s, slot_id, nonce_out, evidence, evidence_len);
}

cc_status_t cc_session_attest_nonce(cc_session_t *s, uint8_t slot_id,
    const uint8_t nonce[CC_ATTEST_NONCE_LEN], uint8_t *evidence, size_t *evidence_len)
{
    if (!s || !nonce || !evidence || !evidence_len) return CC_ERR_NULL;
    if (s->state != CC_SESSION_ESTABLISHED || !s->peer_authenticated)
        return CC_ERR_STATE;

    uint8_t req[CC_ATTEST_REQ_LEN];
    cc_status_t st = cc_attest_build_request(s->conn.version, slot_id, nonce, req);
    if (st != CC_OK) return st;

    /* Decode the response directly into its final place in the evidence blob,
     * then prepend the request — no scratch buffer, no copy. */
    if (*evidence_len <= CC_ATTEST_REQ_LEN) return CC_ERR_SIZE;
    size_t rsp_len = *evidence_len - CC_ATTEST_REQ_LEN;
    st = exchange_kind(s, CC_SPDM_TRANSPORT_SECURED, req, sizeof req,
                             evidence + CC_ATTEST_REQ_LEN, &rsp_len);
    if (st != CC_OK) return st;

    st = cc_attest_check_response(evidence + CC_ATTEST_REQ_LEN, rsp_len,
                                  s->conn.version);
    if (st != CC_OK) return st;

    cc_memcpy(evidence, req, CC_ATTEST_REQ_LEN);
    *evidence_len = CC_ATTEST_REQ_LEN + rsp_len;
    return CC_OK;
}

cc_status_t cc_session_cert_chain(const cc_session_t *s,
                                  const uint8_t **chain, size_t *len)
{
    if (s == NULL || chain == NULL || len == NULL) return CC_ERR_NULL;
    if (s->cert_chain_len == 0) return CC_ERR_STATE;
    *chain = s->cert_chain;
    *len = s->cert_chain_len;
    return CC_OK;
}

cc_status_t cc_session_authenticate_peer_p384(cc_session_t *s,
                                              const uint8_t *public_key,
                                              size_t public_key_len)
{
    if (s == NULL || public_key == NULL) return CC_ERR_NULL;
    if ((s->state != CC_SESSION_HANDSHAKING &&
         s->state != CC_SESSION_ESTABLISHED) || s->peer_authenticated)
        return CC_ERR_STATE;
    if (s->conn.version != 0x11 ||
        s->key_exchange_sig_hash_len != s->hash_len ||
        s->key_exchange_signature_len != 96)
        return fail(s, CC_ERR_UNSUPPORTED);
    if (public_key_len != 97 || public_key[0] != 0x04)
        return fail(s, CC_ERR_VERIFY);

    br_ec_public_key pk;
    pk.curve = BR_EC_secp384r1;
    pk.q = (unsigned char *)public_key; /* BearSSL does not mutate it. */
    pk.qlen = public_key_len;
    uint32_t ok = br_ecdsa_i31_vrfy_raw(&br_ec_prime_i31,
                                        s->key_exchange_sig_hash,
                                        s->key_exchange_sig_hash_len,
                                        &pk,
                                        s->key_exchange_signature,
                                        s->key_exchange_signature_len);
    if (!ok) return fail(s, CC_ERR_VERIFY);

    s->peer_authenticated = 1;
    cc_memzero(s->key_exchange_sig_hash, sizeof s->key_exchange_sig_hash);
    cc_memzero(s->key_exchange_signature, sizeof s->key_exchange_signature);
    s->key_exchange_sig_hash_len = 0;
    s->key_exchange_signature_len = 0;
    return CC_OK;
}

cc_status_t cc_session_cc_keys(cc_session_t *s,
                               cc_keyseed_t *ratchet,
                               unsigned h2d_slot, unsigned d2h_slot)
{
    if (s == NULL) return CC_ERR_NULL;
    if (s->state != CC_SESSION_ESTABLISHED || !s->peer_authenticated ||
        s->firmware_keys_attempted || s->custody == CC_CUSTODY_FIRMWARE)
        return CC_ERR_STATE;

    cc_status_t st;

    /* --- hardened path: the ratchet lives in fabric --------------------
     * Firmware hands the export master secret over once and thereafter only
     * commands "advance and derive". It holds no resident channel seed or AES
     * key, but its SPDM secrets can still regenerate them. `ratchet` is unused and
     * may be NULL; if the caller passed one we still refuse to touch it, so no
     * seed material can accumulate in firmware memory by accident. */
    if (cc_platform_has_fabric_kdf(s->plat)) {
        if (!s->fabric_kdf_seeded) {
            uint8_t emk[CC_MASTER_KEY_LEN];
            st = cc_spdm_export_nvidia_master_key(&s->secrets, emk, sizeof emk);
            if (st != CC_OK) return st;
            st = s->plat->kdf_seed(s->plat->ctx, emk, sizeof emk);
            cc_memzero(emk, sizeof emk);   /* wiped on success AND failure */
            if (st != CC_OK) return st;
            s->fabric_kdf_seeded = 1;
        }
        uint32_t gen = 0;
        st = s->plat->kdf_derive(s->plat->ctx, h2d_slot, d2h_slot, &gen);
        if (st != CC_OK) return st;
        /* The generation must advance every call. A fabric that returns a stale
         * generation is reusing a key, which with GCM risks IV/key reuse — fail
         * closed rather than trust it. First call is generation 1. */
        if (gen != s->fabric_kdf_generation + 1) return CC_ERR_VERIFY;
        s->fabric_kdf_generation = gen;
        return CC_OK;
    }

#ifndef CC_ALLOW_SOFTWARE_RATCHET
    /* Unreachable in a normal build: cc_platform_check rejected any table
     * without the fabric pair, so cc_session_init could not have succeeded.
     * Kept as a belt-and-braces refusal in case the table is mutated after
     * init — never silently derive in firmware. */
    (void)ratchet;
    return CC_ERR_UNSUPPORTED;
#else
    /* --- software path: the ratchet lives here — BRING-UP ONLY ----------
     * Weaker, and deliberately documented as such: `*ratchet` holds seed_n for
     * the session's lifetime, and seed_n yields every FUTURE h2d/d2h key. The
     * forward ratchet protects past keys only. This branch exists solely so the
     * firmware can be exercised before the fabric HKDF RTL lands; it must be
     * compiled out at acceptance (HW-HANDOFF.md §5.3). */
    if (ratchet == NULL) return CC_ERR_NULL;

    uint8_t h2d[CC_KEY_LEN], d2h[CC_KEY_LEN];
    if (ratchet->seed[0] == 0 && ratchet->generation == 0) {
        uint8_t emk[CC_MASTER_KEY_LEN];
        st = cc_spdm_export_nvidia_master_key(&s->secrets, emk, sizeof emk);
        if (st != CC_OK) return st;
        st = cc_keyseed_init(emk, ratchet);
        cc_memzero(emk, sizeof emk);
        if (st != CC_OK) return st;
    }

    st = cc_keyseed_next(ratchet, h2d, d2h);
    if (st != CC_OK) return st;

    /* The only exit for a data-path key is into a fabric slot. It is never
     * returned to the caller, so firmware holds it for exactly as long as this
     * function runs. */
    st = s->plat->key_install(s->plat->ctx, h2d_slot, h2d, CC_KEY_LEN);
    if (st == CC_OK)
        st = s->plat->key_install(s->plat->ctx, d2h_slot, d2h, CC_KEY_LEN);

    cc_memzero(h2d, sizeof h2d);
    cc_memzero(d2h, sizeof d2h);
    return st;
#endif /* CC_ALLOW_SOFTWARE_RATCHET */
}

cc_status_t __attribute__((noinline)) cc_session_install_initial_keys_in_firmware(
    cc_session_t *s, unsigned h2d_slot, unsigned d2h_slot,
    uint32_t *generation)
{
    if (generation == NULL) return CC_ERR_NULL;
    *generation = 0;
    if (s == NULL || s->plat == NULL || s->plat->key_install == NULL)
        return CC_ERR_NULL;
    if (s->state != CC_SESSION_ESTABLISHED || !s->peer_authenticated ||
        s->firmware_keys_attempted || s->fabric_kdf_seeded ||
        s->fabric_kdf_generation != 0)
        return CC_ERR_STATE;
    if (h2d_slot == d2h_slot) return CC_ERR_UNSUPPORTED;

    uint8_t emk[CC_MASTER_KEY_LEN] = {0};
    uint8_t h2d[CC_KEY_LEN] = {0}, d2h[CC_KEY_LEN] = {0};
    cc_keyseed_t ratchet = {0};
    s->firmware_keys_attempted = 1;
    cc_status_t st = cc_spdm_export_nvidia_master_key(&s->secrets,
                                                     emk, sizeof emk);
    if (st == CC_OK) st = cc_keyseed_init(emk, &ratchet);
    if (st == CC_OK) st = cc_keyseed_next(&ratchet, h2d, d2h);
    if (st == CC_OK)
        st = s->plat->key_install(s->plat->ctx, h2d_slot, h2d, sizeof h2d);
    if (st == CC_OK)
        st = s->plat->key_install(s->plat->ctx, d2h_slot, d2h, sizeof d2h);
    if (st == CC_OK) *generation = ratchet.generation;
    cc_memzero(emk, sizeof emk);
    cc_memzero(h2d, sizeof h2d);
    cc_memzero(d2h, sizeof d2h);
    cc_keyseed_wipe(&ratchet);
    return st == CC_OK ? CC_OK : fail(s, st);
}
