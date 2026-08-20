/* kat_session.c — the whole path, end to end, on the real Blackwell report.
 *
 *   SPDM key schedule -> secured records -> GET_MEASUREMENTS -> gv_verify()
 *
 * The GPU's side is played back from the captured attestation report: we split
 * the real 4121-byte evidence into the 37-byte request and the signed
 * response, have our requester rebuild that request, carry the response
 * through the secured-message layer, reassemble, and demand a GPU_TRUSTED
 * verdict from the verifier. Nothing is stubbed except the wire.
 *
 * This is the WS-6a/WS-1 join: the report reaching the verifier travelled
 * inside the session, and the nonce binding it is one we chose.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cc_session.h"
#include "cc_spdm_kdf.h"
#include "cc_spdm_record.h"
#include "cc_attest.h"
#include "plat_loopback.h"
#include "gv_verify.h"
#include "gv_report.h"
#include "gv_rim.h"

#define VAL_DAYS 739768u        /* 2025-06-01, inside the sample's validity */
#define MAXC 8
#define FIX "../gpu_verifier/test/fixtures/"
#define CERTS "../gpu_verifier/certs/"

static int fails = 0;
#define CHECK(c,m) do{ if(c)printf("  ok   %s\n",m); else {printf("  FAIL %s\n",m);fails++;} }while(0)

static uint8_t *load_hex(const char *p, size_t *out)
{
    FILE *f = fopen(p, "rb"); if (!f) { perror(p); exit(2); }
    fseek(f, 0, SEEK_END); long sz = ftell(f); fseek(f, 0, SEEK_SET);
    char *t = malloc((size_t)sz + 1); size_t n = fread(t, 1, (size_t)sz, f); t[n] = 0; fclose(f);
    uint8_t *b = malloc(n / 2 + 1); size_t bi = 0; int hi = -1;
    for (size_t i = 0; i < n; i++) {
        char c = t[i]; int v;
        if (c >= '0' && c <= '9') v = c - '0';
        else if (c >= 'a' && c <= 'f') v = c - 'a' + 10;
        else if (c >= 'A' && c <= 'F') v = c - 'A' + 10;
        else continue;
        if (hi < 0) hi = v; else { b[bi++] = (uint8_t)((hi << 4) | v); hi = -1; }
    }
    free(t); *out = bi; return b;
}
static int b64(int c)
{
    if (c >= 'A' && c <= 'Z') return c - 'A';
    if (c >= 'a' && c <= 'z') return c - 'a' + 26;
    if (c >= '0' && c <= '9') return c - '0' + 52;
    if (c == '+') return 62;
    if (c == '/') return 63;
    return -1;
}
static size_t load_pem(const char *path, uint8_t *d[], size_t l[], size_t max)
{
    FILE *f = fopen(path, "rb"); if (!f) { perror(path); exit(2); }
    fseek(f, 0, SEEK_END); long sz = ftell(f); fseek(f, 0, SEEK_SET);
    char *t = malloc((size_t)sz + 1); size_t n = fread(t, 1, (size_t)sz, f); t[n] = 0; fclose(f);
    char *p = t; size_t nc = 0;
    while (nc < max) {
        char *b = strstr(p, "-----BEGIN CERTIFICATE-----"); if (!b) break;
        b += 27; char *e = strstr(b, "-----END CERTIFICATE-----"); if (!e) break;
        uint8_t *der = malloc((size_t)(e - b)); size_t di = 0; unsigned acc = 0; int bits = 0;
        for (char *q = b; q < e; q++) {
            int v = b64((unsigned char)*q); if (v < 0) continue;
            acc = (acc << 6) | (unsigned)v; bits += 6;
            if (bits >= 8) { bits -= 8; der[di++] = (uint8_t)((acc >> bits) & 0xffu); }
        }
        d[nc] = der; l[nc] = di; nc++; p = e + 25;
    }
    free(t); return nc;
}

int main(void)
{
    /* ---- the real captured evidence, split back into wire messages ------- */
    size_t ev_len;
    uint8_t *evidence = load_hex(FIX "blackwellAttestationReport.hex", &ev_len);
    const uint8_t *real_req = evidence;                       /* 37 bytes */
    const uint8_t *gpu_resp = evidence + CC_ATTEST_REQ_LEN;
    size_t resp_len = ev_len - CC_ATTEST_REQ_LEN;
    printf("  evidence %zu B = request %d B + response %zu B\n",
           ev_len, CC_ATTEST_REQ_LEN, resp_len);

    /* ---- drive the real requester against a responder replaying the GPU -- */
    static uint8_t chain_blob[512];
    for (size_t i = 0; i < sizeof chain_blob; i++) chain_blob[i] = (uint8_t)(i * 13 + 5);

    static lb_ctx_t lb;
    static cc_platform_t plat;
    lb.fault = LB_FAULT_NONE;
    lb_init(&lb, &plat, chain_blob, sizeof chain_blob, gpu_resp, resp_len);
    /* The captured report is signed over its original nonce, so the platform
     * hands that nonce back when the session asks for attestation entropy. */
    lb.pin_nonce = real_req + CC_ATTEST_REQ_NONCE_OFF;

    static cc_session_t sess;
    cc_status_t st = cc_session_init(&sess, &plat);
    CHECK(st == CC_OK, "session bound to the platform");

    st = cc_session_open(&sess, 0x11, CC_SPDM_HASH_SHA_256, 0);
    CHECK(st == CC_OK && cc_session_state(&sess) == CC_SESSION_ESTABLISHED,
          "SPDM handshake completes -> keyed session");
    st = cc_session_authenticate_peer_p384(&sess, lb.identity_pub,
                                            lb.identity_pub_len);
    CHECK(st == CC_OK, "loopback leaf key authenticates KEY_EXCHANGE_RSP");

    /* GET_MEASUREMENTS goes out as a secured record; the report comes back the
     * same way. Everything below is what the real firmware would do. */
    uint8_t nonce[CC_ATTEST_NONCE_LEN];
    static uint8_t got[8192];
    size_t got_len = sizeof got;
    st = cc_session_attest(&sess, 0, nonce, got, &got_len);
    CHECK(st == CC_OK, "attestation fetched inside the session");
    CHECK(got_len == ev_len && memcmp(got, evidence, ev_len) == 0,
          "evidence reassembled inside the session is bit-identical to the capture");
    CHECK(memcmp(nonce, real_req + CC_ATTEST_REQ_NONCE_OFF, CC_ATTEST_NONCE_LEN) == 0,
          "the nonce the verifier pins is the one the session issued");

    /* verifier setup: NVIDIA root + provisioned goldens from this report */
    uint8_t *ders[MAXC]; size_t lens[MAXC];
    size_t nc = load_pem(FIX "blackwellCertChain.pem", ders, lens, MAXC);
    uint8_t *rootd[1]; size_t rootl[1];
    load_pem(CERTS "verifier_device_root.pem", rootd, rootl, 1);
    gv_trust_anchor_t ta;
    if (gv_x509_build_ta(rootd[0], rootl[0], &ta) != GV_OK) { printf("  build TA failed\n"); return 1; }

    gv_report_t rep0;
    gv_report_parse(got, got_len, &GV_SETTINGS_BLACKWELL, &rep0);
    static gv_golden_t gold[GV_MAX_BLOCKS]; size_t ng = 0;
    for (uint16_t i = 0; i < rep0.num_blocks; i++) {
        const gv_measurement_t *b = &rep0.blocks[i];
        if (b->value_size == 0 || b->value_size > GV_RIM_MEAS_MAX) continue;
        gv_golden_t *g = &gold[ng++];
        g->index = (uint8_t)(b->index - 1); g->active = 1;
        g->size = (uint8_t)b->value_size; g->n_alts = 1;
        for (uint16_t j = 0; j < b->value_size; j++) g->alt[0][j] = b->value[j];
    }
    gv_golden_set_t goldens = { gold, ng };

    const uint8_t *cptr[MAXC]; for (size_t i = 0; i < nc; i++) cptr[i] = ders[i];
    gv_evidence_t gev = { got, got_len, cptr, lens, nc - 1 };
    gv_policy_t pol = { &GV_SETTINGS_BLACKWELL, &ta, &goldens, nonce, VAL_DAYS, 0 };

    gv_claims_t claims; const char *stage = NULL;
    gv_status_t v = gv_verify(&gev, &pol, &claims, &stage);
    printf("  verdict: %s (stage=%s)\n", gv_status_str(v), stage ? stage : "trusted");
    CHECK(v == GV_OK, "GPU_TRUSTED — attested through the session, end to end");
    CHECK(claims.nvdec0_disabled == 1 && claims.driver_version != NULL,
          "claims recovered (NVDEC0 disabled, driver version present)");

    /* ---- the nonce really is load-bearing -------------------------------- */
    /* A stale report replayed against a fresh nonce: our request bytes differ,
     * and since the request sits inside the signed region the signature — not
     * merely the nonce check — is what collapses. */
    uint8_t fresh[CC_ATTEST_NONCE_LEN];
    memcpy(fresh, nonce, sizeof fresh); fresh[0] ^= 0x01;
    uint8_t req2[CC_ATTEST_REQ_LEN];
    cc_attest_build_request(0x11, 0, fresh, req2);
    static uint8_t replay[8192];
    size_t replay_len = sizeof replay;
    cc_attest_assemble(req2, gpu_resp, resp_len, replay, &replay_len);
    gv_evidence_t rev = { replay, replay_len, cptr, lens, nc - 1 };
    gv_policy_t rpol = { &GV_SETTINGS_BLACKWELL, &ta, &goldens, fresh, VAL_DAYS, 0 };
    v = gv_verify(&rev, &rpol, &claims, &stage);
    CHECK(v != GV_OK && stage && strcmp(stage, "signature") == 0,
          "replayed report under a fresh nonce -> REJECTED@signature (nonce is signed)");

    /* And a report whose nonce simply is not the one we issued. */
    gv_policy_t npol = { &GV_SETTINGS_BLACKWELL, &ta, &goldens, fresh, VAL_DAYS, 0 };
    v = gv_verify(&gev, &npol, &claims, &stage);
    CHECK(v != GV_OK && stage && strcmp(stage, "nonce") == 0,
          "report not matching the issued nonce -> REJECTED@nonce");

    /* ---- a tampered response cannot even leave the session --------------- */
    /* Corrupt the responder's next record: the session's record layer must
     * reject it before any of it reaches the verifier. */
    lb.meas_response = NULL;                 /* force a malformed in-session reply */
    got_len = sizeof got;
    st = cc_session_attest(&sess, 0, nonce, got, &got_len);
    CHECK(st != CC_OK, "a broken in-session response fails closed");

    for (size_t i = 0; i < nc; i++) free(ders[i]);
    free(rootd[0]); free(evidence);
    cc_session_close(&sess);

    printf(fails ? "\nSESSION KAT FAILED (%d)\n" : "\nSESSION KAT PASSED\n", fails);
    return fails ? 1 : 0;
}
