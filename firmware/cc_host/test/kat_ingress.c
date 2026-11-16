/* Synthetic identities/entropy; actual SPDM, HKDF and AES-GCM implementation. */
#include "cc_ingress.h"
#include "cc_aead.h"
#include "td_spdm_fixture.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

static uint8_t header[128], plaintext[4096], record[4352], second[4352], decoded[4096];
static uint8_t key[32], next_key[32], exporter[48], th2[48];
static int zero(const uint8_t *p, size_t n)
{
    uint8_t v = 0;
    while (n--) v |= *p++;
    return !v;
}
static void canonical(void)
{
    memset(header, 0, sizeof header);
    memcpy(header, "CXLTC001", 8);
    for (unsigned i = 8; i < 40; i++) header[i] = (uint8_t)i;
    header[47] = 1;
    header[58] = 0x10;
    memcpy(header + 60, "CXLS", 4);
}
int main(int argc, char **argv)
{
    assert(argc == 2);
    cc_session_t *q = td_test_requester();
    cc_responder_t *r = td_test_responder();
    canonical();
    for (unsigned i = 0; i < sizeof plaintext; i++) plaintext[i] = (uint8_t)(i * 17 + 3);
    assert(cc_ingress_header_valid(header));
    assert(td_test_open(0, 0) == CC_OK);
    assert(cc_session_seal_ingress(q, 1, header, plaintext, record) != CC_OK);
    assert(q->ingress_reservation_floor == 0 && zero(record, sizeof record));
    assert(td_test_authenticate() == CC_OK);
    assert(cc_session_seal_ingress(q, 1, header, plaintext, record) == CC_OK);
    assert(q->ingress_reservation_floor == 1 && zero(record + 4240, 112));
    assert(cc_responder_ingress_key(r, 1, header, key) == CC_OK);
    assert(cc_aes_gcm_open(key, 32, header + 60, 12, header, 128,
                           record + 128, 4096, decoded, record + 4224) == CC_OK);
    assert(!memcmp(decoded, plaintext, 4096));
    uint32_t session;
    assert(td_test_export_inputs(exporter, th2, &session) == CC_OK);
    FILE *out = fopen(argv[1], "wb");
    assert(out);
    uint8_t sid[4];
    for (unsigned i = 0; i < 4; i++) sid[i] = (uint8_t)(session >> (8 * i));
    assert(fwrite(exporter, 1, 48, out) == 48 && fwrite(sid, 1, 4, out) == 4);
    assert(fwrite(key, 1, 32, out) == 32 && fwrite(record, 1, 4352, out) == 4352);
    assert(fwrite(plaintext, 1, 4096, out) == 4096 && fclose(out) == 0);
    /* Same header and fixed nonce, changed page, fresh reservation: different K1. */
    plaintext[0] ^= 1;
    assert(cc_session_seal_ingress(q, 2, header, plaintext, second) == CC_OK);
    assert(cc_responder_ingress_key(r, 2, header, next_key) == CC_OK);
    assert(memcmp(key, next_key, 32) && memcmp(record + 128, second + 128, 4096));
    assert(cc_aes_gcm_open(next_key, 32, header + 60, 12, header, 128,
                           second + 128, 4096, decoded, second + 4224) == CC_OK);
    assert(!memcmp(decoded, plaintext, 4096));
    assert(cc_aes_gcm_open(key, 32, header + 60, 12, header, 128,
                           second + 128, 4096, decoded, second + 4224) == CC_ERR_AUTH);
    assert(zero(decoded, sizeof decoded));
    assert(cc_session_seal_ingress(q, 2, header, plaintext, second) == CC_ERR_STATE);
    assert(zero(second, sizeof second));
    assert(cc_session_seal_ingress(q, 1, header, plaintext, second) == CC_ERR_STATE);
    assert(cc_session_seal_ingress(q, 0, header, plaintext, second) == CC_ERR_STATE);
    for (unsigned i = 0; i < 128; i++) {
        header[i] ^= 1;
        cc_status_t status = cc_responder_ingress_key(r, 1, header, next_key);
        assert((status == CC_OK && memcmp(key, next_key, 32)) ||
               (status == CC_ERR_STATE && zero(next_key, 32)));
        header[i] ^= 1;
    }
    for (unsigned i = 128; i < 4240; i++) {
        record[i] ^= 1;
        assert(cc_aes_gcm_open(key, 32, header + 60, 12, header, 128,
                               record + 128, 4096, decoded, record + 4224) == CC_ERR_AUTH);
        assert(zero(decoded, sizeof decoded));
        record[i] ^= 1;
    }
    uint64_t floor = q->ingress_reservation_floor;
    assert(cc_session_seal_ingress(q, 3, header, plaintext, (uint8_t *)q) == CC_ERR_UNSUPPORTED);
    assert(cc_session_seal_ingress(q, 3, header, record, record) == CC_ERR_UNSUPPORTED);
    assert(cc_session_seal_ingress(q, 3, header, (uint8_t *)q, record) == CC_ERR_UNSUPPORTED);
    assert(cc_responder_ingress_key(r, 1, header, (uint8_t *)r) == CC_ERR_UNSUPPORTED);
    assert(cc_responder_ingress_key(r, 1, header, header) == CC_ERR_UNSUPPORTED);
    assert(q->ingress_reservation_floor == floor);
    assert(cc_session_seal_ingress(q, UINT64_MAX, header, plaintext, record) == CC_OK);
    assert(cc_session_seal_ingress(q, UINT64_MAX, header, plaintext, second) == CC_ERR_STATE);
    assert(cc_session_seal_ingress(q, 1, header, plaintext, second) == CC_ERR_STATE);
    td_test_close();
    assert(cc_responder_ingress_key(r, 1, header, next_key) != CC_OK && zero(next_key, 32));
    assert(td_test_open(1, 0) == CC_OK);
    assert(q->session_id == session);
    assert(cc_session_seal_ingress(q, 1, header, plaintext, record) == CC_OK);
    assert(cc_responder_ingress_key(r, 1, header, next_key) == CC_OK);
    assert(memcmp(key, next_key, 32));
    td_test_close();
    puts("Ingress PASS: actual SPDM handshake, per-reservation K1, 128 header mutations, "
         "4112 ciphertext/tag mutations, replay/exhaustion/alias/fresh-session checks (hosted TEST identities)");
}
