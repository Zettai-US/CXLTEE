#include "cc_ingress.h"
#include "cc_aead.h"
#include "cc_channel_binding.h"
#include <string.h>

/* Public CXLTC001 format constant, not session secret material. */
static const uint8_t public_iv[12] = {'C', 'X', 'L', 'S', 0, 0, 0, 0, 0, 0, 0, 0};
static void wipe(void *p, size_t n)
{
    volatile uint8_t *b = p;
    while (n--) *b++ = 0;
}
static int overlap(const void *a, size_t n, const void *b, size_t m)
{
    if (!a || !b || !n || !m) return 0;
    uintptr_t x = (uintptr_t)a, y = (uintptr_t)b;
    return x <= y ? y - x < n : x - y < m;
}
static int zero(const uint8_t *p, size_t n)
{
    uint8_t v = 0;
    while (n--) v |= *p++;
    return v == 0;
}
int cc_ingress_header_valid(const uint8_t h[128])
{
    static const uint8_t length[4] = {0, 0, 0x10, 0};
    return h && !memcmp(h, "CXLTC001", 8) && !zero(h + 40, 8) &&
           zero(h + 48, 8) && !memcmp(h + 56, length, 4) &&
           !memcmp(h + 60, public_iv, 12) && zero(h + 72, 56);
}
static cc_status_t derive(const cc_spdm_secrets_t *secrets, uint32_t session,
    uint64_t reservation, const uint8_t header[128], uint8_t key[32])
{
    /* Include the NUL domain terminator; integers are little endian, while
     * the 128-byte CXLTC001 header retains its canonical big-endian fields. */
    static const uint8_t domain[] = "CXLTEE native ingress record v1";
    uint8_t exporter[48] = {0}, info[sizeof domain + 4 + 8 + 128] = {0};
    cc_status_t status = cc_spdm_export_master_key(secrets, exporter, sizeof exporter);
    if (status == CC_OK) {
        memcpy(info, domain, sizeof domain);
        for (unsigned i = 0; i < 4; i++) info[sizeof domain + i] = (uint8_t)(session >> (8 * i));
        for (unsigned i = 0; i < 8; i++) info[sizeof domain + 4 + i] = (uint8_t)(reservation >> (8 * i));
        memcpy(info + sizeof domain + 12, header, 128);
        status = cc_hkdf_expand(CC_HASH_SHA384, exporter, sizeof exporter,
                                info, sizeof info, key, 32);
    }
    wipe(exporter, sizeof exporter);
    wipe(info, sizeof info);
    if (status != CC_OK) wipe(key, 32);
    return status;
}
cc_status_t cc_responder_ingress_key(const cc_responder_t *r, uint64_t reservation,
    const uint8_t header[128], uint8_t key[32])
{
    if (!key) return CC_ERR_NULL;
    if (overlap(r, sizeof(*r), key, 32) || overlap(header, 128, key, 32) ||
        (r && (overlap(r->plat, sizeof(*r->plat), key, 32) ||
               overlap(r->cert_chain, r->cert_chain_len, key, 32))))
        return CC_ERR_UNSUPPORTED;
    wipe(key, 32);
    if (!r || !header) return CC_ERR_NULL;
    if (!reservation || !cc_ingress_header_valid(header)) return CC_ERR_STATE;
    uint8_t binding[48];
    cc_status_t status = cc_responder_td_binding(r, binding);
    wipe(binding, sizeof binding);
    if (status == CC_OK) status = derive(&r->secrets, r->session_id, reservation, header, key);
    return status;
}
cc_status_t cc_session_seal_ingress(cc_session_t *s, uint64_t reservation,
    const uint8_t header[128], const uint8_t plaintext[4096], uint8_t record[4352])
{
    if (!s || !header || !plaintext || !record) return CC_ERR_NULL;
    if (overlap(s, sizeof(*s), header, 128) || overlap(s, sizeof(*s), plaintext, 4096) ||
        overlap(s, sizeof(*s), record, 4352) || overlap(s->plat, sizeof(*s->plat), record, 4352) ||
        overlap(header, 128, plaintext, 4096) || overlap(header, 128, record, 4352) ||
        overlap(plaintext, 4096, record, 4352)) return CC_ERR_UNSUPPORTED;
    wipe(record, 4352);
    if (!reservation || reservation <= s->ingress_reservation_floor ||
        !cc_ingress_header_valid(header)) return CC_ERR_STATE;
    uint8_t binding[48], key[32] = {0};
    cc_status_t status = cc_session_td_binding(s, binding);
    wipe(binding, sizeof binding);
    if (status == CC_OK) {
        s->ingress_reservation_floor = reservation; /* Burn before any seal. */
        status = derive(&s->secrets, s->session_id, reservation, header, key);
    }
    if (status == CC_OK) {
        memcpy(record, header, 128);
        status = cc_aes_gcm_seal(key, sizeof key, public_iv, sizeof public_iv, header, 128,
                                 plaintext, 4096, record + 128, record + 4224);
    }
    wipe(key, sizeof key);
    if (status != CC_OK) wipe(record, 4352);
    return status;
}
