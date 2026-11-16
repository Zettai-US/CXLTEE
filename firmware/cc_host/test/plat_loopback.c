/* plat_loopback.c — the responder half of the handshake, in process.
 *
 * Mirrors the requester exactly: same transcript rules, same key schedule, but
 * with request/response secrets swapped. Where it deviates, it deviates on
 * purpose (lb_fault_t).
 */
#include <string.h>
#include "plat_loopback.h"
#include "cc_spdm_msg.h"
#include "cc_aead.h"
#include "cc_kdf.h"     /* the modelled fabric ratchet runs the same schedule */
#include "bearssl_hmac.h"
#include "bearssl_hash.h"
#include "bearssl_ec.h"

#define RSP_SESSION_ID 0xABCDu

static void put_le16(uint8_t *p, uint16_t v) { p[0] = (uint8_t)v; p[1] = (uint8_t)(v >> 8); }
static void put_le32(uint8_t *p, uint32_t v)
{
    p[0] = (uint8_t)v; p[1] = (uint8_t)(v >> 8);
    p[2] = (uint8_t)(v >> 16); p[3] = (uint8_t)(v >> 24);
}
static uint16_t get_le16(const uint8_t *p) { return (uint16_t)(p[0] | (p[1] << 8)); }

/* Deterministic PRNG: tests must be reproducible, and this is not a secret. */
static cc_status_t lb_random(void *ctx, uint8_t *out, size_t len)
{
    lb_ctx_t *lb = ctx;
    /* Replaying a captured report requires its original nonce: the signature
     * covers it, so a fresh one would (correctly) fail verification. */
    if (lb->pin_nonce != NULL && len == 32 && lb->established) {
        memcpy(out, lb->pin_nonce, 32);
        return CC_OK;
    }
    for (size_t i = 0; i < len; i++) {
        lb->rng_state = lb->rng_state * 1664525u + 1013904223u;
        out[i] = (uint8_t)(lb->rng_state >> 24);
    }
    return CC_OK;
}

static const br_hash_class *hash_vt(cc_hash_t h)
{
    return (h == CC_HASH_SHA384) ? &br_sha384_vtable : &br_sha256_vtable;
}

static cc_status_t finished_hmac(lb_ctx_t *lb, const uint8_t *secret,
                                 const uint8_t *th, uint8_t *out)
{
    uint8_t fk[CC_HASH_MAX_SIZE];
    cc_status_t st = cc_spdm_derive_finished_key(&lb->secrets, secret, fk);
    if (st != CC_OK) return st;
    br_hmac_key_context kc; br_hmac_context hc;
    br_hmac_key_init(&kc, hash_vt(lb->hash), fk, lb->hash_len);
    br_hmac_init(&hc, &kc, 0);
    br_hmac_update(&hc, th, lb->hash_len);
    br_hmac_out(&hc, out);
    memset(fk, 0, sizeof fk);
    return CC_OK;
}

/* ---- individual responses ---------------------------------------------- */

static size_t rsp_version(lb_ctx_t *lb, uint8_t *out)
{
    out[0] = 0x10; out[1] = CC_SPDM_VERSION; out[2] = 0; out[3] = 0;
    out[4] = 0;                      /* Reserved */
    out[5] = 1;                      /* VersionNumberEntryCount */
    out[6] = 0;                      /* alpha / update version */
    out[7] = (lb->fault == LB_FAULT_BAD_VERSION) ? 0x12 : lb->version;
    return 8;
}

static size_t rsp_capabilities(lb_ctx_t *lb, uint8_t *out)
{
    uint32_t flags = CC_SPDM_CAP_CERT | CC_SPDM_CAP_ENCRYPT |
                     CC_SPDM_CAP_MAC | CC_SPDM_CAP_KEY_EX;
    if (lb->maintenance_period) flags |= 0x6000u; /* DSP0274 HBEAT/KEY_UPD */
    if (lb->fault == LB_FAULT_NO_KEY_EX_CAP) flags &= ~(uint32_t)CC_SPDM_CAP_KEY_EX;

    out[0] = lb->version; out[1] = CC_SPDM_CAPABILITIES; out[2] = 0; out[3] = 0;
    out[4] = 0; out[5] = 0; put_le16(out + 6, 0);
    put_le32(out + 8, flags);
    if (lb->version >= 0x12) {          /* DataTransferSize/MaxSPDMmsgSize are 1.2+ */
        put_le32(out + 12, 4096);
        put_le32(out + 16, 4096);
        return 20;
    }
    return 12;
}

static size_t rsp_algorithms(lb_ctx_t *lb, uint8_t *out)
{
    uint32_t hash_sel = (lb->fault == LB_FAULT_DOWNGRADE_HASH)
                        ? 0x00000004u /* SHA-512: never offered */
                        : ((lb->hash == CC_HASH_SHA384) ? CC_SPDM_HASH_SHA_384
                                                        : CC_SPDM_HASH_SHA_256);
    uint16_t aead_sel = (lb->fault == LB_FAULT_DOWNGRADE_AEAD)
                        ? 0x0001u /* AES-128-GCM: never offered */
                        : CC_SPDM_AEAD_AES_256_GCM;

    size_t total = 36 + 4 * 4;
    memset(out, 0, total);
    out[0] = lb->version; out[1] = CC_SPDM_ALGORITHMS; out[2] = 4; out[3] = 0;
    put_le16(out + 4, (uint16_t)total);
    out[6] = CC_SPDM_MEAS_SPEC_DMTF;
    put_le32(out + 8,  CC_SPDM_HASH_SHA_256);      /* MeasurementHashAlgo */
    put_le32(out + 12, CC_SPDM_ASYM_ECDSA_P384);
    put_le32(out + 16, hash_sel);

    size_t n = 36;
    out[n] = CC_SPDM_ALG_TYPE_DHE;   out[n+1] = 0x20; put_le16(out + n + 2, CC_SPDM_DHE_SECP384R1); n += 4;
    out[n] = CC_SPDM_ALG_TYPE_AEAD;  out[n+1] = 0x20; put_le16(out + n + 2, aead_sel); n += 4;
    out[n] = CC_SPDM_ALG_TYPE_REQ_BASE_ASYM; out[n+1] = 0x20; put_le16(out + n + 2, 0); n += 4;
    out[n] = CC_SPDM_ALG_TYPE_KEY_SCHEDULE;  out[n+1] = 0x20;
    put_le16(out + n + 2, CC_SPDM_KEY_SCHEDULE_HMAC_HASH); n += 4;
    return n;
}

static size_t rsp_certificate(lb_ctx_t *lb, const uint8_t *req, uint8_t *out)
{
    uint16_t want = get_le16(req + 6);
    size_t remaining = lb->cert_chain_len - lb->cert_sent;
    size_t portion = remaining < want ? remaining : want;

    /* Truncation fault: keep claiming there is more but never send it. */
    if (lb->fault == LB_FAULT_TRUNCATED_CERT && portion > 16) portion = 16;

    out[0] = lb->version; out[1] = CC_SPDM_CERTIFICATE; out[2] = 0; out[3] = 0;
    put_le16(out + 4, (uint16_t)portion);
    size_t rem_after = remaining - portion;
    if (lb->fault == LB_FAULT_TRUNCATED_CERT) rem_after = 1024;   /* always "more" */
    put_le16(out + 6, (uint16_t)rem_after);
    memcpy(out + 8, lb->cert_chain + lb->cert_sent, portion);
    lb->cert_sent += portion;
    return 8 + portion;
}

static size_t rsp_key_exchange(lb_ctx_t *lb, const uint8_t *req, size_t req_len,
                               uint8_t *out)
{
    if (lb->fault == LB_FAULT_SPDM_ERROR) {
        out[0] = lb->version; out[1] = CC_SPDM_ERROR_CODE;
        out[2] = 0x03 /* UnsupportedRequest */; out[3] = 0;
        return 4;
    }

    lb->req_session_id = get_le16(req + 4);   /* the requester's half of the id */

    /* Our ephemeral key. */
    uint8_t entropy[CC_ECDHE_PRIVKEY_LEN];
    lb_random(lb, entropy, sizeof entropy);
    cc_ecdhe_generate(&lb->kp, entropy, sizeof entropy);

    uint8_t random[CC_SPDM_RANDOM_LEN];
    lb_random(lb, random, sizeof random);

    size_t n = 0;
    out[n++] = lb->version; out[n++] = CC_SPDM_KEY_EXCHANGE_RSP;
    out[n++] = lb->maintenance_period; out[n++] = 0;
    put_le16(out + n, RSP_SESSION_ID); n += 2;
    out[n++] = (lb->fault == LB_FAULT_MUT_AUTH) ? 1 : 0;   /* MutAuthRequested */
    out[n++] = 0;                                          /* ReqSlotIDParam */
    memcpy(out + n, random, CC_SPDM_RANDOM_LEN); n += CC_SPDM_RANDOM_LEN;
    memcpy(out + n, lb->kp.pub, CC_ECDHE_PUBKEY_LEN); n += CC_ECDHE_PUBKEY_LEN;
    put_le16(out + n, 0); n += 2;                          /* OpaqueDataLength */
    size_t signed_len = n;

    /* Transcript: VCA || H(cert_chain) || KEY_EXCHANGE || rsp-prefix. SPDM 1.1
     * signs its hash with the responder identity key, raw P-384 r||s. */
    cc_transcript_append_cert_chain(&lb->transcript, lb->cert_chain, lb->cert_chain_len);
    cc_transcript_append(&lb->transcript, req, req_len);
    cc_transcript_append(&lb->transcript, out, signed_len);
    uint8_t sig_hash[CC_HASH_MAX_SIZE];
    cc_transcript_hash(&lb->transcript, sig_hash);
    br_ec_private_key identity = {
        BR_EC_secp384r1, lb->identity_priv, sizeof lb->identity_priv
    };
    size_t sig_len = br_ecdsa_i31_sign_raw(&br_ec_prime_i31, hash_vt(lb->hash),
                                           sig_hash, &identity, out + n);
    if (sig_len != 96) return 0;
    if (lb->fault == LB_FAULT_BAD_KEY_EX_SIGNATURE) out[n] ^= 0x01;
    cc_transcript_append(&lb->transcript, out + n, sig_len);
    n += sig_len;

    /* TH1 -> handshake secrets (requester's DHE pubkey is in the request). */
    const uint8_t *peer_pub = req + 4 + 4 + CC_SPDM_RANDOM_LEN;
    uint8_t dhe[CC_ECDHE_SECRET_LEN];
    cc_ecdhe_shared_secret(&lb->kp, peer_pub, dhe);

    uint8_t th1[CC_HASH_MAX_SIZE];
    cc_transcript_hash(&lb->transcript, th1);
    cc_spdm_derive_handshake_secrets(&lb->secrets, lb->hash, lb->spdm_version,
                                     dhe, sizeof dhe, th1, lb->hash_len);
    memset(dhe, 0, sizeof dhe);

    /* ResponderVerifyData over TH1. */
    uint8_t vd[CC_HASH_MAX_SIZE];
    finished_hmac(lb, lb->secrets.response_handshake_secret, th1, vd);
    if (lb->fault == LB_FAULT_BAD_VERIFY_DATA) vd[0] ^= 0x01;
    memcpy(out + n, vd, lb->hash_len);
    cc_transcript_append(&lb->transcript, out + n, lb->hash_len);
    n += lb->hash_len;

    /* FINISH arrives secured under the HANDSHAKE keys, so key the record layer
     * now — mirrored, since we are the responder. */
    uint8_t hrk[CC_AEAD_KEY_LEN], hrs[CC_SPDM_SALT_LEN];
    uint8_t hsk[CC_AEAD_KEY_LEN], hss[CC_SPDM_SALT_LEN];
    cc_spdm_derive_aead_key_iv(&lb->secrets, lb->secrets.request_handshake_secret,
                               hrk, 32, hrs, 12);
    cc_spdm_derive_aead_key_iv(&lb->secrets, lb->secrets.response_handshake_secret,
                               hsk, 32, hss, 12);
    uint32_t sid = ((uint32_t)RSP_SESSION_ID << 16) | lb->req_session_id;
    cc_spdm_record_init(&lb->records, sid, 0, hsk, hss, hrk, hrs);
    lb->handshaking = 1;

    return n;
}

static size_t rsp_finish(lb_ctx_t *lb, const uint8_t *req, size_t req_len, uint8_t *out)
{
    /* Requester's FINISH: header then RequesterVerifyData. Verify it, then
     * mirror with our own. */
    size_t hdr = CC_SPDM_HDR_LEN;
    cc_transcript_append(&lb->transcript, req, hdr);
    uint8_t th[CC_HASH_MAX_SIZE];
    cc_transcript_hash(&lb->transcript, th);
    uint8_t expect[CC_HASH_MAX_SIZE];
    finished_hmac(lb, lb->secrets.request_handshake_secret, th, expect);
    if (req_len != hdr + lb->hash_len || memcmp(expect, req + hdr, lb->hash_len) != 0) {
        out[0] = lb->version; out[1] = CC_SPDM_ERROR_CODE; out[2] = 0x04; out[3] = 0;
        return 4;                                    /* InvalidRequest */
    }
    cc_transcript_append(&lb->transcript, req + hdr, lb->hash_len);

    /* Encrypted handshake: FINISH_RSP is the bare header, no ResponderVerifyData. */
    out[0] = lb->version; out[1] = CC_SPDM_FINISH_RSP; out[2] = 0; out[3] = 0;
    cc_transcript_append(&lb->transcript, out, CC_SPDM_HDR_LEN);

    /* Preserve the handshake-keyed context: FINISH_RSP still travels under it. */
    lb->hs_records = lb->records;

    /* TH2 -> data keys; key our record layer as the mirror of the requester. */
    uint8_t th2[CC_HASH_MAX_SIZE];
    cc_transcript_hash(&lb->transcript, th2);
    cc_spdm_derive_data_secrets(&lb->secrets, th2, lb->hash_len);

    uint8_t rk[CC_AEAD_KEY_LEN], rs[CC_SPDM_SALT_LEN];
    uint8_t sk[CC_AEAD_KEY_LEN], ss[CC_SPDM_SALT_LEN];
    cc_spdm_derive_aead_key_iv(&lb->secrets, lb->secrets.request_data_secret, rk, 32, rs, 12);
    cc_spdm_derive_aead_key_iv(&lb->secrets, lb->secrets.response_data_secret, sk, 32, ss, 12);
    uint32_t sid = ((uint32_t)RSP_SESSION_ID << 16) | lb->req_session_id;
    cc_spdm_record_init(&lb->records, sid, 0, sk, ss, rk, rs);   /* mirrored */
    lb->established = 1;
    lb->handshaking = 0;

    return CC_SPDM_HDR_LEN;
}

/* ---- the transport ------------------------------------------------------ */

static cc_status_t lb_send_recv(void *ctx, const uint8_t *req, size_t req_len,
                                uint8_t *resp, size_t *resp_len)
{
    lb_ctx_t *lb = ctx;
    static uint8_t scratch[8192];
    size_t n = 0;
    lb->messages_handled++;

    if (req_len < 4) return CC_ERR_SIZE;

    /* While handshaking, FINISH is a secured record under the handshake keys. */
    if (lb->handshaking && !lb->established) {
        uint8_t app[1024];
        size_t app_len = sizeof app;
        cc_status_t st = cc_spdm_record_decode(&lb->records, req, req_len, app, &app_len);
        if (st != CC_OK) return st;
        if (app_len < 2 || app[1] != CC_SPDM_FINISH) return CC_ERR_RESP_CODE;

        n = rsp_finish(lb, app, app_len, scratch);
        /* rsp_finish re-keys to data keys and clears handshaking; the FINISH_RSP
         * itself must still go out under the HANDSHAKE keys. */
        cc_spdm_record_ctx_t hs_ctx = lb->hs_records;
        uint8_t out_rec[1024];
        size_t out_len = sizeof out_rec;
        st = cc_spdm_record_encode(&hs_ctx, scratch, n, NULL, 0, out_rec, &out_len);
        if (st != CC_OK) return st;
        /* With the handshake encrypted, FINISH_RSP has no ResponderVerifyData —
         * the record's AEAD tag is what authenticates it. So a forged reply
         * means a corrupted RECORD, not a corrupted HMAC field. */
        if (lb->fault == LB_FAULT_BAD_FINISH_HMAC && out_len > 8) out_rec[7] ^= 0x01;
        if (out_len > *resp_len) return CC_ERR_SIZE;
        memcpy(resp, out_rec, out_len);
        *resp_len = out_len;
        return CC_OK;
    }

    /* Once established, everything is a secured record. */
    if (lb->established) {
        uint8_t app[8192];
        size_t app_len = sizeof app;
        cc_status_t st = cc_spdm_record_decode(&lb->records, req, req_len, app, &app_len);
        if (st != CC_OK) return st;

        /* The only in-session request this responder serves is
         * GET_MEASUREMENTS; it replays a captured signed report. */
        if (app_len < 4 || app[1] != 0xE0) return CC_ERR_RESP_CODE;
        size_t out_len = sizeof scratch;
        st = cc_spdm_record_encode(&lb->records, lb->meas_response,
                                   lb->meas_response_len, NULL, 0, scratch, &out_len);
        if (st != CC_OK) return st;
        if (out_len > *resp_len) return CC_ERR_SIZE;
        memcpy(resp, scratch, out_len);
        *resp_len = out_len;
        return CC_OK;
    }

    switch (req[1]) {
    case CC_SPDM_GET_VERSION:
        /* The transcript starts fresh with the first message of VCA. */
        cc_transcript_init(&lb->transcript, lb->hash);
        cc_transcript_append(&lb->transcript, req, req_len);
        n = rsp_version(lb, scratch);
        cc_transcript_append(&lb->transcript, scratch, n);
        break;
    case CC_SPDM_GET_CAPABILITIES:
        cc_transcript_append(&lb->transcript, req, req_len);
        n = rsp_capabilities(lb, scratch);
        cc_transcript_append(&lb->transcript, scratch, n);
        break;
    case CC_SPDM_NEGOTIATE_ALGORITHMS:
        cc_transcript_append(&lb->transcript, req, req_len);
        n = rsp_algorithms(lb, scratch);
        cc_transcript_append(&lb->transcript, scratch, n);
        break;
    case CC_SPDM_GET_CERTIFICATE:
        n = rsp_certificate(lb, req, scratch);     /* not part of the transcript */
        break;
    case CC_SPDM_KEY_EXCHANGE:
        n = rsp_key_exchange(lb, req, req_len, scratch);
        break;
    case CC_SPDM_FINISH:
        n = rsp_finish(lb, req, req_len, scratch);
        break;
    default:
        return CC_ERR_RESP_CODE;
    }

    if (n > *resp_len) return CC_ERR_SIZE;
    memcpy(resp, scratch, n);
    *resp_len = n;
    return CC_OK;
}

/* Stand-in for a fabric key slot: accepts the key and forgets it, exactly as
 * the real slot does from firmware's point of view. */
static cc_status_t lb_key_install(void *ctx, unsigned slot,
                                  const uint8_t *key, size_t key_len)
{
    lb_ctx_t *lb = ctx;
    if (key == NULL) return CC_ERR_NULL;
    if (key_len != CC_AEAD_KEY_LEN) return CC_ERR_SIZE;
    lb->slot_writes++;
    lb->last_slot = slot;
    lb->last_key_len = key_len;
    return CC_OK;
}

/* --- modelled fabric-side ratchet ---------------------------------------
 * Stands in for RTL that runs HKDF itself. The point of the hardened path is
 * that firmware hands over the export master secret once and never sees a seed
 * or a key again, so everything below lives on the "fabric" side of the
 * boundary. It deliberately runs the SAME cc_keyseed_* schedule as the software
 * path — kat_fabric_kdf proves the two produce identical keys, because a fabric
 * that derived anything else would silently break interop with the GPU. */
static cc_status_t lb_kdf_seed(void *ctx, const uint8_t *emk, size_t emk_len)
{
    lb_ctx_t *lb = ctx;
    if (emk == NULL) return CC_ERR_NULL;
    if (emk_len != CC_MASTER_KEY_LEN) return CC_ERR_SIZE;

    cc_keyseed_t ks;
    cc_status_t st = cc_keyseed_init(emk, &ks);
    if (st != CC_OK) return st;
    memcpy(lb->fab_seed, ks.seed, sizeof lb->fab_seed);
    lb->fab_generation = ks.generation;
    lb->fab_seeded = 1;
    memset(&ks, 0, sizeof ks);
    return CC_OK;
}

static cc_status_t lb_kdf_derive(void *ctx, unsigned h2d_slot, unsigned d2h_slot,
                                 uint32_t *generation)
{
    lb_ctx_t *lb = ctx;
    if (!lb->fab_seeded) return CC_ERR_STATE;

    cc_keyseed_t ks;
    memset(&ks, 0, sizeof ks);
    memcpy(ks.seed, lb->fab_seed, sizeof ks.seed);
    ks.generation = lb->fab_generation;

    cc_status_t st = cc_keyseed_next(&ks, lb->fab_h2d, lb->fab_d2h);
    if (st != CC_OK) { memset(&ks, 0, sizeof ks); return st; }

    memcpy(lb->fab_seed, ks.seed, sizeof lb->fab_seed);
    lb->fab_generation = ks.generation;
    memset(&ks, 0, sizeof ks);

    /* the keys land in slots exactly as in the software path */
    lb->slot_writes += 2;
    lb->last_slot = d2h_slot;
    lb->last_key_len = CC_KEY_LEN;
    (void)h2d_slot;

    if (generation) *generation = lb->fab_generation;
    return CC_OK;
}

void lb_enable_fabric_kdf(lb_ctx_t *lb, cc_platform_t *plat)
{
    lb->fab_seeded = 0;
    lb->fab_generation = 0;
    plat->kdf_seed = lb_kdf_seed;
    plat->kdf_derive = lb_kdf_derive;
}

/* Model a platform whose fabric cannot derive — i.e. the bring-up scaffold.
 * Only kat_fabric_kdf uses this, and only in a CC_ALLOW_SOFTWARE_RATCHET build;
 * in a normal build cc_platform_check will (correctly) refuse such a table. */
void lb_disable_fabric_kdf(cc_platform_t *plat)
{
    plat->kdf_seed = NULL;
    plat->kdf_derive = NULL;
}

void lb_init(lb_ctx_t *lb, cc_platform_t *plat,
             const uint8_t *cert_chain, size_t cert_chain_len,
             const uint8_t *meas_response, size_t meas_response_len)
{
    lb_fault_t keep = lb->fault;
    memset(lb, 0, sizeof(*lb));
    lb->fault = keep;
    lb->version = 0x11;
    lb->hash = CC_HASH_SHA256;
    lb->hash_len = 32;
    lb->spdm_version = 0x1100;
    lb->cert_chain = cert_chain;
    lb->cert_chain_len = cert_chain_len;
    lb->meas_response = meas_response;
    lb->meas_response_len = meas_response_len;
    lb->rng_state = 0xC0FFEEu;

    for (size_t i = 0; i < sizeof lb->identity_priv; i++)
        lb->identity_priv[i] = (uint8_t)(i + 3);
    br_ec_private_key identity = {
        BR_EC_secp384r1, lb->identity_priv, sizeof lb->identity_priv
    };
    br_ec_public_key identity_pub;
    lb->identity_pub_len = br_ec_compute_pub(&br_ec_prime_i31, &identity_pub,
                                              lb->identity_pub, &identity);

    plat->send_recv = lb_send_recv;
    plat->random = lb_random;
    plat->key_install = lb_key_install;
    /* Hardened BY DEFAULT, so the KATs exercise the same custody model a real
     * platform must provide. A test that wants the bring-up scaffold has to ask
     * for it explicitly via lb_disable_fabric_kdf() — the weak path is never
     * what you get by forgetting something. */
    plat->kdf_seed = lb_kdf_seed;
    plat->kdf_derive = lb_kdf_derive;
    plat->now_ms = NULL;
    plat->ctx = lb;
}
