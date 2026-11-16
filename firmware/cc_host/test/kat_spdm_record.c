/* kat_spdm_record.c — SPDM secured-message records against an independent model,
 * plus the replay/reorder/forgery properties the session depends on.
 */
#include <stdio.h>
#include <string.h>
#include "cc_spdm_record.h"
#include "cc_vectors.h"

static int fails = 0;
#define CHECK(c,m) do{ if(c)printf("  ok   %s\n",m); else {printf("  FAIL %s\n",m);fails++;} }while(0)
#define EQ(a,b,n) (memcmp((a),(b),(n))==0)
#define SID 0xDEADBEEFu

static void ctx_init(cc_spdm_record_ctx_t *c, uint8_t seq_hdr_len)
{
    /* Loopback: tx and rx share key+salt so one context can read its own
     * records — this isolates the record format from key-schedule plumbing. */
    cc_spdm_record_init(c, SID, seq_hdr_len, kat_rec_key, kat_rec_salt,
                        kat_rec_key, kat_rec_salt);
}

/* Construct a responder record directly, independently of record_encode.
 * The observed physical transport length includes a 12-byte NVIDIA descriptor:
 * 4139 - 12 - 6-byte SPDM header - 16-byte tag = 4105 encrypted bytes.
 * Its application/padding split is deliberately not inferred from that length. */
static size_t large_response(uint8_t *wire, size_t application, size_t padding)
{
    uint8_t plain[4161];
    size_t encrypted = 2 + application + padding;
    plain[0] = (uint8_t)application;
    plain[1] = (uint8_t)(application >> 8);
    for (size_t i = 2; i < encrypted; ++i) plain[i] = (uint8_t)(i * 7);
    for (unsigned i = 0; i < 4; ++i) wire[i] = (uint8_t)(SID >> (8 * i));
    wire[4] = (uint8_t)(encrypted + 16);
    wire[5] = (uint8_t)((encrypted + 16) >> 8);
    CHECK(cc_aes_gcm_seal(kat_rec_key, 32, kat_rec_salt, 12, wire, 6,
                         plain, encrypted, wire + 6, wire + 6 + encrypted) == CC_OK,
          "independent large responder record constructed");
    return 6 + encrypted + 16;
}

static void large_records(void)
{
    cc_spdm_record_ctx_t ctx;
    uint8_t wire[4200], decoded[4161];
    size_t wire_len = large_response(wire, 4103, 0), n = sizeof decoded;
    ctx_init(&ctx, 0);
    CHECK(wire_len == 4127 &&
          cc_spdm_record_decode(&ctx, wire, wire_len, decoded, &n) == CC_OK && n == 4103,
          "physical-sized 4105-byte plaintext fits secured-record scratch");
    int same = n == 4103;
    for (size_t i = 0; same && i < n; ++i) if (decoded[i] != (uint8_t)((i + 2) * 7)) same = 0;
    CHECK(same && ctx.rx.sequence_number == 1, "large record returns exact authenticated bytes");

    ctx_init(&ctx, 0); n = 4096; memset(decoded, 0xa5, sizeof decoded);
    CHECK(cc_spdm_record_decode(&ctx, wire, wire_len, decoded, &n) == CC_ERR_SIZE &&
          n == 4103 && !ctx.rx.sequence_number && decoded[0] == 0xa5,
          "larger scratch does not relax caller output capacity");
    wire[wire_len - 1] ^= 1; ctx_init(&ctx, 0); n = sizeof decoded;
    CHECK(cc_spdm_record_decode(&ctx, wire, wire_len, decoded, &n) == CC_ERR_AUTH &&
          !ctx.rx.sequence_number && decoded[0] == 0xa5,
          "large record tag corruption exposes no plaintext and consumes no sequence");

    wire_len = large_response(wire, 4084, 19); ctx_init(&ctx, 0); n = sizeof decoded;
    CHECK(wire_len == 4127 && cc_spdm_record_decode(&ctx, wire, wire_len, decoded, &n) == CC_OK && n == 4084,
          "same wire size with padding returns only the declared payload");
    wire_len = large_response(wire, 4096, 32); ctx_init(&ctx, 0); n = sizeof decoded;
    CHECK(cc_spdm_record_decode(&ctx, wire, wire_len, decoded, &n) == CC_OK && n == 4096,
          "full 4-KiB application plus length and padding is accepted");
    wire_len = large_response(wire, 4158, 0); ctx_init(&ctx, 0); n = sizeof decoded;
    CHECK(cc_spdm_record_decode(&ctx, wire, wire_len, decoded, &n) == CC_OK && n == 4158,
          "exact bounded scratch capacity is accepted");
    wire_len = large_response(wire, 4159, 0); ctx_init(&ctx, 0); n = sizeof decoded;
    CHECK(cc_spdm_record_decode(&ctx, wire, wire_len, decoded, &n) == CC_ERR_SIZE && !ctx.rx.sequence_number,
          "one byte beyond bounded scratch is rejected");
}

int main(void)
{
    large_records();
    cc_spdm_record_ctx_t ctx;
    uint8_t out[512], app[512];
    size_t out_len, app_len;

    /* --- encode matches the model, byte for byte ------------------------- */
    ctx_init(&ctx, 0);
    out_len = sizeof out;
    cc_status_t st = cc_spdm_record_encode(&ctx, kat_rec_app, sizeof kat_rec_app,
                                           NULL, 0, out, &out_len);
    CHECK(st == CC_OK && out_len == sizeof kat_rec_seq0_nohdr &&
          EQ(out, kat_rec_seq0_nohdr, out_len), "encode seq=0 (no seq in header) matches vector");
    CHECK(out_len == cc_spdm_record_size(0, sizeof kat_rec_app, 0), "record_size agrees with encoder");
    CHECK(ctx.tx.sequence_number == 1, "TX sequence advanced after encode");

    /* Second message on the same context uses seq=1 -> different ciphertext. */
    out_len = sizeof out;
    st = cc_spdm_record_encode(&ctx, kat_rec_app, sizeof kat_rec_app, NULL, 0, out, &out_len);
    CHECK(st == CC_OK && EQ(out, kat_rec_seq1_nohdr, out_len), "encode seq=1 matches vector (IV = salt XOR seq)");

    /* --- sequence number carried in the header --------------------------- */
    ctx_init(&ctx, 2);
    out_len = sizeof out;
    st = cc_spdm_record_encode(&ctx, kat_rec_app, sizeof kat_rec_app, NULL, 0, out, &out_len);
    CHECK(st == CC_OK && out_len == sizeof kat_rec_seq0_hdr2 &&
          EQ(out, kat_rec_seq0_hdr2, out_len), "encode with 2-byte seq in header matches vector");

    /* --- random padding (length hiding) ---------------------------------- */
    const uint8_t pad[4] = { 0xAA, 0xBB, 0xCC, 0xDD };
    ctx_init(&ctx, 0);
    out_len = sizeof out;
    st = cc_spdm_record_encode(&ctx, kat_rec_app, sizeof kat_rec_app, pad, sizeof pad, out, &out_len);
    CHECK(st == CC_OK && out_len == sizeof kat_rec_seq0_pad4 &&
          EQ(out, kat_rec_seq0_pad4, out_len), "encode with padding matches vector");

    /* --- decode round-trip; padding is invisible to the caller ------------ */
    ctx_init(&ctx, 0);
    app_len = sizeof app;
    st = cc_spdm_record_decode(&ctx, kat_rec_seq0_pad4, sizeof kat_rec_seq0_pad4, app, &app_len);
    CHECK(st == CC_OK && app_len == sizeof kat_rec_app && EQ(app, kat_rec_app, app_len),
          "decode strips padding and returns the exact application message");
    CHECK(ctx.rx.sequence_number == 1, "RX sequence advanced after successful decode");

    /* --- ordering: the next record must be the next sequence number ------- */
    ctx_init(&ctx, 0);
    app_len = sizeof app;
    st = cc_spdm_record_decode(&ctx, kat_rec_seq1_nohdr, sizeof kat_rec_seq1_nohdr, app, &app_len);
    CHECK(st == CC_ERR_AUTH, "record from the future (seq=1 when 0 expected) rejected");
    CHECK(ctx.rx.sequence_number == 0, "failed decode does NOT advance RX (no desync from forgeries)");

    /* --- replay ----------------------------------------------------------- */
    ctx_init(&ctx, 0);
    app_len = sizeof app;
    cc_spdm_record_decode(&ctx, kat_rec_seq0_nohdr, sizeof kat_rec_seq0_nohdr, app, &app_len);
    app_len = sizeof app;
    st = cc_spdm_record_decode(&ctx, kat_rec_seq0_nohdr, sizeof kat_rec_seq0_nohdr, app, &app_len);
    CHECK(st == CC_ERR_AUTH, "replay of an accepted record rejected");

    /* --- tampering: ciphertext, tag, AAD header --------------------------- */
    uint8_t bad[512];
    size_t bad_len = sizeof kat_rec_seq0_nohdr;

    memcpy(bad, kat_rec_seq0_nohdr, bad_len); bad[10] ^= 0x01;   /* ciphertext byte */
    ctx_init(&ctx, 0); app_len = sizeof app;
    CHECK(cc_spdm_record_decode(&ctx, bad, bad_len, app, &app_len) == CC_ERR_AUTH,
          "tampered ciphertext rejected");

    memcpy(bad, kat_rec_seq0_nohdr, bad_len); bad[bad_len - 1] ^= 0x80;   /* tag */
    ctx_init(&ctx, 0); app_len = sizeof app;
    CHECK(cc_spdm_record_decode(&ctx, bad, bad_len, app, &app_len) == CC_ERR_AUTH,
          "tampered tag rejected");

    memcpy(bad, kat_rec_seq0_nohdr, bad_len); bad[0] ^= 0x01;     /* session id (AAD) */
    ctx_init(&ctx, 0); app_len = sizeof app;
    CHECK(cc_spdm_record_decode(&ctx, bad, bad_len, app, &app_len) == CC_ERR_AUTH,
          "wrong session id rejected (header is authenticated as AAD)");

    /* --- malformed framing ------------------------------------------------ */
    ctx_init(&ctx, 0); app_len = sizeof app;
    CHECK(cc_spdm_record_decode(&ctx, kat_rec_seq0_nohdr, 8, app, &app_len) == CC_ERR_SIZE,
          "truncated record rejected");

    memcpy(bad, kat_rec_seq0_nohdr, bad_len);
    bad[4] = 0xFF; bad[5] = 0xFF;                                 /* length field lies */
    ctx_init(&ctx, 0); app_len = sizeof app;
    CHECK(cc_spdm_record_decode(&ctx, bad, bad_len, app, &app_len) == CC_ERR_SIZE,
          "length field inconsistent with record size rejected");

    /* Caller buffer too small: report the needed size, decrypt nothing. */
    ctx_init(&ctx, 0); app_len = 4;
    st = cc_spdm_record_decode(&ctx, kat_rec_seq0_nohdr, sizeof kat_rec_seq0_nohdr, app, &app_len);
    CHECK(st == CC_ERR_SIZE && app_len == sizeof kat_rec_app, "short output buffer reports required size");

    /* --- encode guards ---------------------------------------------------- */
    ctx_init(&ctx, 0);
    out_len = 4;
    st = cc_spdm_record_encode(&ctx, kat_rec_app, sizeof kat_rec_app, NULL, 0, out, &out_len);
    CHECK(st == CC_ERR_SIZE && out_len == cc_spdm_record_size(0, sizeof kat_rec_app, 0),
          "short encode buffer reports required size");
    CHECK(ctx.tx.sequence_number == 0, "failed encode does not consume a sequence number");

    out_len = sizeof out;
    CHECK(cc_spdm_record_encode(&ctx, NULL, 0, NULL, 0, out, &out_len) == CC_ERR_SIZE,
          "empty application message rejected");

    /* Sequence exhaustion must fail closed, never wrap into IV reuse. */
    ctx_init(&ctx, 0);
    ctx.tx.sequence_number = 0xFFFFFFFFFFFFFFFFull;
    out_len = sizeof out;
    CHECK(cc_spdm_record_encode(&ctx, kat_rec_app, sizeof kat_rec_app, NULL, 0, out, &out_len)
          == CC_ERR_IV_OVERFLOW, "TX sequence exhaustion -> CC_ERR_IV_OVERFLOW (rekey required)");

    /* --- a full multi-message exchange ------------------------------------ */
    cc_spdm_record_ctx_t a, b;
    ctx_init(&a, 0); ctx_init(&b, 0);
    int ok = 1;
    for (int i = 0; i < 8; i++) {
        uint8_t msg[32];
        for (int j = 0; j < 32; j++) msg[j] = (uint8_t)(i * 32 + j);
        out_len = sizeof out;
        if (cc_spdm_record_encode(&a, msg, sizeof msg, NULL, 0, out, &out_len) != CC_OK) { ok = 0; break; }
        app_len = sizeof app;
        if (cc_spdm_record_decode(&b, out, out_len, app, &app_len) != CC_OK) { ok = 0; break; }
        if (app_len != sizeof msg || memcmp(app, msg, sizeof msg) != 0) { ok = 0; break; }
    }
    CHECK(ok && a.tx.sequence_number == 8 && b.rx.sequence_number == 8,
          "8-message exchange round-trips with both counters in step");

    cc_spdm_record_wipe(&a);
    uint8_t zero[32] = {0};
    CHECK(EQ(a.tx.key, zero, 32), "record_wipe clears the keys");

    printf(fails ? "\nSPDM-RECORD KAT FAILED (%d)\n" : "\nSPDM-RECORD KAT PASSED\n", fails);
    return fails ? 1 : 0;
}
