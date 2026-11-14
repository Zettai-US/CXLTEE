#include "sb_managed_root.h"
#include "sb_stage1.h"
#include "sb_trust_mmio.h"
#include <string.h>

static uint8_t response[SB_SPDM_REQUESTER_RESPONSE_MAX];
static void clear(void *p, size_t n) {
  volatile uint8_t *b = p;
  while (n--)
    *b++ = 0;
}
static uint16_t le16(const uint8_t *p) {
  return (uint16_t)p[0] | ((uint16_t)p[1] << 8);
}
static uint32_t le32(const uint8_t *p) {
  return (uint32_t)le16(p) | ((uint32_t)le16(p + 2) << 16);
}
static int padded(size_t got, size_t want) {
  if (got < want || got - want > 3u)
    return 0;
  for (size_t i = want; i < got; i++)
    if (response[i])
      return 0;
  return 1;
}
static int exchange(sb_sdm_spdm_transport_t *t, const uint8_t *q, size_t qn,
                    size_t *n, uint8_t version, uint8_t code) {
  clear(response, sizeof response);
  *n = sizeof response;
  return sb_sdm_spdm_send_recv(t, q, qn, response, n) == SB_SDM_SPDM_OK &&
         *n >= 4 && response[0] == version && response[1] == code &&
         response[2] == 0 && response[3] == 0;
}
static int record_valid(const uint8_t *r, size_t n, unsigned count) {
  uint8_t seen[32] = {0};
  size_t off = 0;
  unsigned blocks = 0, config = 0, state = 0;
  while (off < n) {
    if (n - off < 7)
      return 0;
    unsigned ix = r[off], size = le16(r + off + 2), value = le16(r + off + 5),
             type = r[off + 4];
    if (r[off + 1] != 1 || size < 3 || size > n - off - 4 ||
        value + 3 != size || (seen[ix / 8] & (1u << (ix % 8))))
      return 0;
    seen[ix / 8] |= (uint8_t)(1u << (ix % 8));
    if (ix == 1) {
      if (type != 0x82 || value != 8)
        return 0;
      state++;
    }
    if ((ix >= 2 && ix <= 5) || (ix >= 0x40 && ix <= 0x5f)) {
      if (type != 1 || value != 48)
        return 0;
      config++;
    }
    off += 4 + size;
    blocks++;
  }
  return blocks == count && state == 1 && config > 0;
}
int __attribute__((weak)) sb_managed_root_load_uid(uint8_t uid_le[8]) {
  if (uid_le)
    clear(uid_le, 8);
  return 0;
}
sb_sdm_root_status_t sb_managed_root_collect(sb_sdm_spdm_transport_t *t,
                                             const uint8_t expected[8],
                                             sb_sdm_root_evidence_t *e) {
  static const uint8_t version[] = {0x10, 0x84, 0, 0};
  static const uint8_t caps[] = {0x12, 0xe1, 0,    0, 0, 0,    0,    0, 0, 0, 0,
                                 0,    0xfc, 0x0f, 0, 0, 0xfc, 0x0f, 0, 0};
  static const uint8_t alg[] = {0x12, 0xe3, 0, 0, 32, 0, 1, 0, 0x80, 0, 0,
                                0,    2,    0, 0, 0,  0, 0, 0, 0,    0, 0,
                                0,    0,    0, 0, 0,  0, 0, 0, 0,    0};
  static const uint8_t meas[] = {0x12, 0xe0, 0, 0xff};
  static const uint8_t domain[] = "CXLTEE-MANAGED-ROOT-v1";
  uint32_t chip[2] = {0};
  size_t words = 0, n = 0;
  uint8_t uid[8] = {0}, hash[48] = {0};
  sb_sha384_ctx_t sha;
  sb_sdm_root_status_t status = SB_SDM_ROOT_FORMAT;
  if (e)
    clear(e, sizeof *e);
  if (!t || !t->mailbox || !expected || !e)
    return SB_SDM_ROOT_ARGUMENT;
  unsigned nonzero = 0;
  for (unsigned i = 0; i < 8; i++)
    nonzero |= expected[i];
  if (!nonzero)
    return SB_SDM_ROOT_PROVISIONING;
  if (sb_sdm_mailbox_command(t->mailbox, 0x12, NULL, 0, chip, 2, &words) !=
          SB_SDM_MAILBOX_OK ||
      words != 2) {
    status = SB_SDM_ROOT_TRANSPORT;
    goto done;
  }
  for (unsigned i = 0; i < 8; i++)
    uid[i] = (uint8_t)(chip[i / 4] >> (8 * (i % 4)));
  if (memcmp(uid, expected, 8)) {
    status = SB_SDM_ROOT_POLICY;
    goto done;
  }
  if (!exchange(t, version, sizeof version, &n, 0x10, 0x04) || n < 8 ||
      response[4] != 0 || !response[5] || !padded(n, 6u + 2u * response[5]))
    goto done;
  unsigned found = 0;
  for (unsigned i = 0; i < response[5]; i++)
    found |= le16(response + 6 + 2 * i) == 0x1200;
  if (!found)
    goto done;
  if (!exchange(t, caps, sizeof caps, &n, 0x12, 0x61) || !padded(n, 20) ||
      response[4] || response[6] || response[7] ||
      ((le32(response + 8) & 0x18u) != 0x08u &&
       (le32(response + 8) & 0x18u) != 0x10u) ||
      le32(response + 12) < 256 || le32(response + 16) < le32(response + 12))
    goto done;
  if (!exchange(t, alg, sizeof alg, &n, 0x12, 0x63) || !padded(n, 36) ||
      le16(response + 4) != 36 || response[6] != 1 || response[7] ||
      le32(response + 8) != 4 || le32(response + 12) != 0x80 ||
      le32(response + 16) != 2)
    goto done;
  for (unsigned i = 20; i < 36; i++)
    if (response[i])
      goto done;
  if (!exchange(t, meas, sizeof meas, &n, 0x12, 0x60) || n < 42 || !response[4])
    goto done;
  size_t length = (size_t)response[5] | ((size_t)response[6] << 8) |
                  ((size_t)response[7] << 16);
  if (length > n - 42 || !record_valid(response + 8, length, response[4]))
    goto done;
  size_t opaque = 8 + length + 32;
  if (opaque + 2 > n || le16(response + opaque) != 0 || !padded(n, opaque + 2))
    goto done;
  sb_sha384_init(&sha);
  sb_sha384_update(&sha, domain, sizeof domain - 1);
  sb_sha384_update(&sha, uid, sizeof uid);
  sb_sha384_update(&sha, response + 8, length);
  sb_sha384_final(&sha, hash);
  for (unsigned i = 0; i < 12; i++)
    e->configuration_measurement[i] = le32(hash + 4 * i);
  e->policy = SB_TRUST_ROOT_MANAGED_DEPLOYMENT;
  status = SB_SDM_ROOT_OK;
done:
  clear(response, sizeof response);
  clear(chip, sizeof chip);
  clear(uid, sizeof uid);
  clear(hash, sizeof hash);
  clear(&sha, sizeof sha);
  if (status != SB_SDM_ROOT_OK)
    clear(e, sizeof *e);
  return status;
}
