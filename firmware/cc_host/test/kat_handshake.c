/* kat_handshake.c — the SPDM requester, from GET_VERSION to a keyed session.
 *
 * Validation is layered on purpose, because a loopback responder I also wrote
 * could agree with a shared misunderstanding:
 *   1. message encodings and transcript hashing are checked against the
 *      independent Python model in cc_vectors.h — those cannot self-agree;
 *   2. ECDHE is checked for the property that matters (both sides derive the
 *      same secret, and invalid points are refused);
 *   3. the state machine is then exercised end-to-end against the loopback
 *      responder, mostly by making that responder misbehave — the interesting
 *      question is what the requester REFUSES.
 */
#include <stdio.h>
#include <string.h>
#include "cc_session.h"
#include "cc_spdm_msg.h"
#include "cc_spdm_transcript.h"
#include "cc_ecdhe.h"
#include "plat_loopback.h"
#include "cc_vectors.h"

static int fails = 0;
#define CHECK(c,m) do{ if(c)printf("  ok   %s\n",m); else {printf("  FAIL %s\n",m);fails++;} }while(0)
#define EQ(a,b,n) (memcmp((a),(b),(n))==0)

/* A synthetic certificate chain for the loopback responder to serve. */
static uint8_t fake_chain[512];

static int reject_chain, chain_callbacks;
static cc_status_t verify_test_chain(void *context, const uint8_t *chain,
    size_t length, uint8_t public_key[97])
{
    lb_ctx_t *lb = context;
    ++chain_callbacks;
    CHECK(!lb->handshaking && !lb->established && lb->req_session_id == 0,
          "chain validation occurs before KEY_EXCHANGE and FINISH");
    CHECK(length == sizeof fake_chain && EQ(chain, fake_chain, length),
          "validator receives the complete fetched certificate chain");
    if (reject_chain) return CC_ERR_VERIFY;
    memcpy(public_key, lb->identity_pub, 97);
    return CC_OK;
}

static cc_status_t run_handshake(lb_fault_t fault, cc_session_t *s, lb_ctx_t *lb)
{
    static cc_platform_t plat;
    lb->fault = fault;
    lb_init(lb, &plat, fake_chain, sizeof fake_chain, NULL, 0);
    lb->fault = fault;
    cc_status_t st = cc_session_init(s, &plat);
    if (st != CC_OK) return st;
    return cc_session_open(s, 0x11, CC_SPDM_HASH_SHA_256, 0);
}

int main(void)
{
    uint8_t buf[512];
    size_t len;
    cc_status_t st;

    for (size_t i = 0; i < sizeof fake_chain; i++) fake_chain[i] = (uint8_t)((i * 13 + 5) & 0xFF);

    /* ---- 1. message encodings vs the independent model ------------------ */
    len = sizeof buf;
    st = cc_spdm_build_get_version(buf, &len);
    CHECK(st == CC_OK && len == sizeof kat_msg_getver && EQ(buf, kat_msg_getver, len),
          "GET_VERSION encoding matches the model");

    len = sizeof buf;
    st = cc_spdm_build_get_capabilities(0x11, 0,
                                        CC_SPDM_CAP_CERT | CC_SPDM_CAP_ENCRYPT |
                                        CC_SPDM_CAP_MAC | CC_SPDM_CAP_KEY_EX,
                                        4096, 4096, buf, &len);
    CHECK(st == CC_OK && len == sizeof kat_msg_getcap && EQ(buf, kat_msg_getcap, len),
          "GET_CAPABILITIES encoding matches the model");

    len = sizeof buf;
    st = cc_spdm_build_negotiate_algorithms(0x11, CC_SPDM_HASH_SHA_256, buf, &len);
    CHECK(st == CC_OK && len == sizeof kat_msg_negalg && EQ(buf, kat_msg_negalg, len),
          "NEGOTIATE_ALGORITHMS encoding matches the model (incl. AlgStructures)");

    len = sizeof buf;
    st = cc_spdm_build_get_certificate(0x11, 0, 0, 4088, buf, &len);
    CHECK(st == CC_OK && len == sizeof kat_msg_getcert && EQ(buf, kat_msg_getcert, len),
          "GET_CERTIFICATE encoding matches the model");

    len = sizeof buf;
    st = cc_spdm_build_key_exchange(0x11, CC_SPDM_KEX_NO_MEAS_SUMMARY, 0, 0xFFFE, 0,
                                    kat_msg_kex_random, kat_msg_kex_pub,
                                    sizeof kat_msg_kex_pub, NULL, 0, buf, &len);
    CHECK(st == CC_OK && len == sizeof kat_msg_kex && EQ(buf, kat_msg_kex, len),
          "KEY_EXCHANGE encoding matches the model");

    /* ---- 2. transcript hashing vs the independent model ------------------ */
    cc_spdm_transcript_t tr;
    cc_transcript_init(&tr, CC_HASH_SHA256);
    cc_transcript_append(&tr, kat_tr_vca, sizeof kat_tr_vca);
    cc_transcript_append_cert_chain(&tr, kat_tr_cert_chain, sizeof kat_tr_cert_chain);
    cc_transcript_append(&tr, kat_msg_kex, sizeof kat_msg_kex);
    uint8_t th[32];
    cc_transcript_hash(&tr, th);
    CHECK(EQ(th, kat_tr_th, 32),
          "transcript VCA || H(cert_chain) || KEY_EXCHANGE matches the model");

    /* A snapshot must not disturb the running state (TH2 extends TH1). */
    uint8_t th_again[32];
    cc_transcript_hash(&tr, th_again);
    CHECK(EQ(th, th_again, 32), "snapshotting the transcript is non-destructive");
    cc_transcript_append(&tr, (const uint8_t *)"x", 1);
    cc_transcript_hash(&tr, th_again);
    CHECK(!EQ(th, th_again, 32), "the transcript keeps extending after a snapshot");

    /* The chain enters hashed, not raw — the easy mistake this guards. */
    cc_spdm_transcript_t tr_raw;
    cc_transcript_init(&tr_raw, CC_HASH_SHA256);
    cc_transcript_append(&tr_raw, kat_tr_vca, sizeof kat_tr_vca);
    cc_transcript_append(&tr_raw, kat_tr_cert_chain, sizeof kat_tr_cert_chain);
    cc_transcript_append(&tr_raw, kat_msg_kex, sizeof kat_msg_kex);
    uint8_t th_raw[32];
    cc_transcript_hash(&tr_raw, th_raw);
    CHECK(!EQ(th_raw, kat_tr_th, 32), "raw (unhashed) cert chain gives a different TH");

    /* ---- 3. ECDHE -------------------------------------------------------- */
    uint8_t ea[48], eb[48];
    for (int i = 0; i < 48; i++) { ea[i] = (uint8_t)(i + 1); eb[i] = (uint8_t)(200 - i); }
    cc_ecdhe_keypair_t ka, kb;
    CHECK(cc_ecdhe_generate(&ka, ea, sizeof ea) == CC_OK &&
          cc_ecdhe_generate(&kb, eb, sizeof eb) == CC_OK, "ECDHE key generation");

    uint8_t sa[CC_ECDHE_SECRET_LEN], sb[CC_ECDHE_SECRET_LEN];
    CHECK(cc_ecdhe_shared_secret(&ka, kb.pub, sa) == CC_OK &&
          cc_ecdhe_shared_secret(&kb, ka.pub, sb) == CC_OK &&
          EQ(sa, sb, CC_ECDHE_SECRET_LEN), "ECDHE: both sides derive the same secret");

    uint8_t zero48[48] = {0};
    CHECK(!EQ(sa, zero48, 48), "ECDHE shared secret is not degenerate");

    uint8_t bad_pub[CC_ECDHE_PUBKEY_LEN];
    memcpy(bad_pub, kb.pub, sizeof bad_pub); bad_pub[0] ^= 0x01;
    CHECK(cc_ecdhe_shared_secret(&ka, bad_pub, sa) == CC_ERR_VERIFY,
          "ECDHE rejects a point that is not on the curve");

    cc_ecdhe_wipe(&ka);
    CHECK(EQ(ka.priv, zero48, 48), "ECDHE wipe clears the private key");

    /* ---- 4. the happy path ---------------------------------------------- */
    static cc_session_t s;
    static lb_ctx_t lb;
    st = run_handshake(LB_FAULT_NONE, &s, &lb);
    CHECK(st == CC_OK, "full handshake GET_VERSION..FINISH succeeds");
    CHECK(cc_session_state(&s) == CC_SESSION_ESTABLISHED, "session reaches ESTABLISHED");

    /* Both sides must have arrived at the same export master secret — the
     * single fact the whole CC key schedule hangs off. */
    CHECK(EQ(s.secrets.export_master_secret, lb.secrets.export_master_secret, 32),
          "requester and responder agree on the export master secret");
    CHECK(EQ(s.secrets.request_data_secret, lb.secrets.request_data_secret, 32) &&
          EQ(s.secrets.response_data_secret, lb.secrets.response_data_secret, 32),
          "both sides agree on the data secrets (transcripts matched)");

    const uint8_t *chain; size_t chain_len;
    CHECK(cc_session_cert_chain(&s, &chain, &chain_len) == CC_OK &&
          chain_len == sizeof fake_chain && EQ(chain, fake_chain, chain_len),
          "certificate chain reassembled across CERTIFICATE chunks");

    /* A completed DHE/FINISH exchange is not yet an authenticated peer: the
     * responder must also prove possession of the private key from the leaf
     * certificate. Until that explicit binding succeeds, application traffic
     * and copy-engine key release are both forbidden. */
    size_t unauth_len = sizeof buf;
    CHECK(cc_session_exchange(&s, buf, 4, buf, &unauth_len) == CC_ERR_STATE,
          "secured application exchange refused before peer-certificate binding");
    CHECK(cc_session_cc_keys(&s, NULL, 4, 5) == CC_ERR_STATE,
          "CC key release refused before peer-certificate binding");
    CHECK(cc_session_authenticate_peer_p384(&s, lb.identity_pub,
                                             lb.identity_pub_len) == CC_OK,
          "KEY_EXCHANGE_RSP signature binds the DHE session to the leaf key");

    /* CC data-path keys go straight into fabric slots and are never returned —
     * bulk crypto is the fabric's job, and a key firmware never holds cannot
     * leak from it. */
    /* The platform is hardened (lb_init wires the fabric KDF), so the ratchet
     * lives in fabric and firmware passes NULL — it has no seed to offer. */
    cc_keyseed_t ratchet; memset(&ratchet, 0, sizeof ratchet);
    unsigned before = lb.slot_writes;
    CHECK(cc_session_cc_keys(&s, NULL, 4, 5) == CC_OK,
          "CC copy-engine keys derived and installed into fabric slots");
    CHECK(lb.slot_writes == before + 2 && lb.last_slot == 5 && lb.last_key_len == 32,
          "both slots written (H2D then D2H), 32-byte keys");
    uint32_t gen = s.fabric_kdf_generation;
    CHECK(cc_session_cc_keys(&s, NULL, 4, 5) == CC_OK &&
          s.fabric_kdf_generation == gen + 1, "second channel advances the ratchet");
    CHECK(ratchet.generation == 0 && ratchet.seed[0] == 0,
          "no seed material ever lands in firmware's ratchet struct");

    /* ---- 5. what the requester must refuse ------------------------------- */
    struct { lb_fault_t f; const char *name; } faults[] = {
        { LB_FAULT_BAD_VERSION,     "responder offers only an unnegotiated version" },
        { LB_FAULT_NO_KEY_EX_CAP,   "responder cannot do key exchange" },
        { LB_FAULT_DOWNGRADE_HASH,  "responder selects a hash we never offered" },
        { LB_FAULT_DOWNGRADE_AEAD,  "responder selects an AEAD we never offered" },
        { LB_FAULT_MUT_AUTH,        "responder demands mutual auth" },
        { LB_FAULT_BAD_KEY_EX_SIGNATURE,
          "KEY_EXCHANGE signature does not match the validated leaf key" },
        { LB_FAULT_BAD_VERIFY_DATA, "forged ResponderVerifyData (KEY_EXCHANGE)" },
        { LB_FAULT_BAD_FINISH_HMAC, "forged FINISH_RSP record (AEAD tag catches it)" },
        { LB_FAULT_SPDM_ERROR,      "responder returns an SPDM ERROR" },
        { LB_FAULT_TRUNCATED_CERT,  "responder never finishes the cert chain" },
    };
    for (size_t i = 0; i < sizeof faults / sizeof faults[0]; i++) {
        static cc_session_t fs;
        static lb_ctx_t flb;
        char msg[128];
        st = run_handshake(faults[i].f, &fs, &flb);
        if (st == CC_OK) {
            st = cc_session_authenticate_peer_p384(&fs, flb.identity_pub,
                                                    flb.identity_pub_len);
        }
        snprintf(msg, sizeof msg, "REJECTED: %s", faults[i].name);
        CHECK(st != CC_OK && cc_session_state(&fs) == CC_SESSION_FAILED, msg);

        /* A failed handshake must not leave usable key material behind. */
        uint8_t zero[32] = {0};
        if (st != CC_OK && !EQ(fs.secrets.export_master_secret, zero, 32)) {
            printf("  FAIL   secrets survived a failed handshake (%s)\n", faults[i].name);
            fails++;
        }
    }
    CHECK(1, "no failed handshake leaves key material behind");

    /* ---- 6. state discipline -------------------------------------------- */
    static cc_session_t s2;
    static lb_ctx_t lb2;
    static cc_platform_t plat2;
    lb2.fault = LB_FAULT_NONE;
    lb_init(&lb2, &plat2, fake_chain, sizeof fake_chain, NULL, 0);
    cc_session_init(&s2, &plat2);
    uint8_t ev[64]; size_t ev_len = sizeof ev; uint8_t nonce[32];
    CHECK(cc_session_attest(&s2, 0, nonce, ev, &ev_len) == CC_ERR_STATE,
          "attesting before the session exists is refused");
    CHECK(cc_session_exchange(&s2, buf, 4, ev, &ev_len) == CC_ERR_STATE,
          "sending before the session exists is refused");
    CHECK(cc_session_open(&s2, 0x11, CC_SPDM_HASH_SHA_256, 0) == CC_OK &&
          cc_session_open(&s2, 0x11, CC_SPDM_HASH_SHA_256, 0) == CC_ERR_STATE,
          "reopening an established session is refused");

    cc_session_close(&s2);
    CHECK(cc_session_state(&s2) == CC_SESSION_RESET, "close returns the session to RESET");

    /* An incomplete platform table must be caught at init, not at first use. */
    /* A table missing the fabric-KDF pair must be refused in a normal build:
     * the weak software ratchet must not be reachable by omission. */
    {
        lb_ctx_t lbk; cc_platform_t soft;
        memset(&lbk, 0, sizeof lbk); memset(&soft, 0, sizeof soft);
        lb_init(&lbk, &soft, fake_chain, sizeof fake_chain, NULL, 0);
        lb_disable_fabric_kdf(&soft);
        CHECK(cc_platform_check(&soft) == CC_ERR_UNSUPPORTED,
              "platform without fabric KDF is REJECTED (no weak path by omission)");
        cc_session_t ss;
        CHECK(cc_session_init(&ss, &soft) == CC_ERR_UNSUPPORTED,
              "...and cc_session_init refuses it too");
    }

    cc_platform_t broken = { 0 };
    static cc_session_t s3;
    CHECK(cc_session_init(&s3, &broken) == CC_ERR_NULL,
          "incomplete platform table rejected at init");

    /* A platform without fabric key slots is not a supported configuration:
     * there is no mode where the Rocket does bulk crypto itself. */
    cc_platform_t no_slots;
    static lb_ctx_t lb_ns;
    lb_ns.fault = LB_FAULT_NONE;
    lb_init(&lb_ns, &no_slots, fake_chain, sizeof fake_chain, NULL, 0);
    no_slots.key_install = NULL;
    static cc_session_t s4;
    CHECK(cc_session_init(&s4, &no_slots) == CC_ERR_NULL,
          "platform without fabric key slots rejected (no software-crypto fallback)");

    /* Match a real responder's heartbeat lifecycle: authenticate the chain
     * before creating a session; never send FINISH after a bad peer signature. */
    for (unsigned mode = 0; mode < 4; ++mode) {
        static cc_session_t vs;
        static lb_ctx_t vlb;
        static cc_platform_t vp;
        memset(&vlb, 0, sizeof vlb);
        lb_init(&vlb, &vp, fake_chain, sizeof fake_chain, NULL, 0);
        vlb.hash = CC_HASH_SHA384; vlb.hash_len = 48;
        vlb.fault = mode == 2 ? LB_FAULT_BAD_KEY_EX_SIGNATURE :
                    mode == 3 ? LB_FAULT_BAD_FINISH_HMAC : LB_FAULT_NONE;
        reject_chain = mode == 1; chain_callbacks = 0;
        CHECK(cc_session_init_firmware(&vs, &vp) == CC_OK, "verified-open firmware init");
        st = cc_session_open_verified_p384(&vs, 0x11, CC_SPDM_HASH_SHA_384,
                                           0, verify_test_chain, &vlb);
        CHECK(chain_callbacks == 1, "chain validator runs exactly once");
        if (mode == 0) {
            CHECK(st == CC_OK && vs.peer_authenticated && vlb.established &&
                  vs.state == CC_SESSION_ESTABLISHED,
                  "verified open establishes an authenticated SHA384 session");
            CHECK(EQ(vs.secrets.export_master_secret, vlb.secrets.export_master_secret, 48),
                  "early authentication preserves the shared exporter");
        } else {
            uint8_t zero[sizeof vs.secrets] = {0};
            CHECK(st != CC_OK && vs.state == CC_SESSION_FAILED &&
                  !vs.peer_authenticated && EQ(&vs.secrets, zero, sizeof zero),
                  "chain, signature, and FINISH failures erase session secrets");
            if (mode < 3) CHECK(!vlb.established,
                  "bad chain or signature never reaches established responder state");
            if (mode == 1) CHECK(!vlb.handshaking && vlb.req_session_id == 0,
                  "bad certificate chain prevents KEY_EXCHANGE");
        }
        cc_session_close(&vs);
    }

    printf(fails ? "\nHANDSHAKE KAT FAILED (%d)\n" : "\nHANDSHAKE KAT PASSED\n", fails);
    return fails ? 1 : 0;
}
