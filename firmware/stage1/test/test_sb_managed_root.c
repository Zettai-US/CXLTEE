#include "sb_managed_root.h"
#include "sb_trust_mmio.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static unsigned fault, step;
static const uint8_t uid[8] = {1, 2, 3, 4, 5, 6, 7, 8};
static void check(int ok, const char *label) {
  if (!ok) {
    fprintf(stderr, "FAIL %s fault=%u\n", label, fault);
    exit(1);
  }
}
sb_sdm_mailbox_status_t sb_sdm_mailbox_command(sb_sdm_mailbox_t *m,
                                               uint16_t code, const uint32_t *q,
                                               size_t qn, uint32_t *r,
                                               size_t cap, size_t *rn) {
  (void)m;
  check(code == 0x12 && !q && !qn && cap == 2, "UID query only");
  r[0] = 0x04030201;
  r[1] = 0x08070605;
  *rn = 2;
  if (fault == 1)
    r[0] ^= 1;
  if (fault == 2)
    return SB_SDM_MAILBOX_RESPONSE_ERROR;
  return SB_SDM_MAILBOX_OK;
}
sb_sdm_spdm_status_t sb_sdm_spdm_send_recv(sb_sdm_spdm_transport_t *t,
                                           const uint8_t *q, size_t qn,
                                           uint8_t *r, size_t *n) {
  (void)t;
  check(*n >= 128, "bounded response capacity");
  memset(r, 0, *n);
  step++;
  if (step == 1) {
    check(qn == 4 && q[0] == 0x10 && q[1] == 0x84, "version first");
    uint8_t v[] = {0x10, 4, 0, 0, 0, 1, 0, 0x12};
    memcpy(r, v, 8);
    *n = 8;
    if (fault == 3)
      r[7] = 0x11;
  } else if (step == 2) {
    check(qn == 20 && q[1] == 0xe1, "caps second");
    r[0] = 0x12;
    r[1] = 0x61;
    r[5] = 0x0e;
    r[8] = 0x32;
    r[10] = 6;
    r[12] = 0xf8;
    r[13] = 0x0f;
    r[17] = 0x20;
    *n = 20;
    if (fault == 4)
      r[8] = 0;
  } else if (step == 3) {
    check(qn == 32 && q[1] == 0xe3, "algorithms third");
    r[0] = 0x12;
    r[1] = 0x63;
    r[4] = 36;
    r[6] = 1;
    r[8] = 4;
    r[12] = 0x80;
    r[16] = 2;
    *n = 36;
    if (fault == 5)
      r[8] = 2;
  } else {
    check(step == 4 && qn == 4 && q[0] == 0x12 && q[1] == 0xe0 && q[2] == 0 &&
              q[3] == 0xff,
          "only unsigned local measurements, never claim a signature");
    r[0] = 0x12;
    r[1] = 0x60;
    r[4] = 2;
    r[5] = 70;
    uint8_t *v = r + 8;
    v[0] = 1;
    v[1] = 1;
    v[2] = 11;
    v[4] = 0x82;
    v[5] = 8;
    v += 15;
    v[0] = 2;
    v[1] = 1;
    v[2] = 51;
    v[4] = 1;
    v[5] = 48;
    memset(v + 7, 0x55, 48);
    memset(r + 78, fault == 13 ? 9 : 7, 32);
    *n = 112;
    if (fault == 6) {
      r[1] = 0x7f;
      r[2] = 5;
      *n = 4;
    }
    if (fault == 7)
      r[5] = 0xff;
    if (fault == 8)
      r[23] = 1;
    if (fault == 9)
      r[23] = 0x18;
    if (fault == 10)
      r[4] = 3;
    if (fault == 11)
      r[110] = 1;
    if (fault == 12)
      *n = 111;
    if (fault == 14) {
      *n = 113;
      r[112] = 1;
    }
  }
  return SB_SDM_SPDM_OK;
}
int main(void) {
  sb_sdm_mailbox_t m = {0};
  sb_sdm_spdm_transport_t t = {.mailbox = &m};
  sb_sdm_root_evidence_t good, e;
  uint8_t zero[8] = {0};
  check(!sb_managed_root_load_uid(zero),
        "unconfigured profile refuses admission");
  fault = 0;
  step = 0;
  check(sb_managed_root_collect(&t, uid, &good) == SB_SDM_ROOT_OK,
        "positive local collection");
  check(step == 4 && good.policy == SB_TRUST_ROOT_MANAGED_DEPLOYMENT,
        "distinct managed policy only");
  for (fault = 1; fault <= 14; fault++) {
    step = 0;
    memset(&e, 0xa5, sizeof e);
    sb_sdm_root_status_t s = sb_managed_root_collect(&t, uid, &e);
    if (fault == 13) {
      check(s == SB_SDM_ROOT_OK && !memcmp(&e, &good, sizeof e),
            "transport nonce excluded from stable measurement");
      continue;
    }
    check(s != SB_SDM_ROOT_OK, "malformed or unavailable evidence rejected");
    const uint8_t *p = (const uint8_t *)&e;
    for (size_t i = 0; i < sizeof e; i++)
      check(p[i] == 0, "failure clears all output");
  }
  step = 0;
  check(sb_managed_root_collect(&t, zero, &e) == SB_SDM_ROOT_PROVISIONING &&
            !step,
        "zero UID denied");
  check(sb_managed_root_collect(NULL, uid, &e) == SB_SDM_ROOT_ARGUMENT,
        "null transport denied");
  printf("MANAGED_ROOT_HOST_PASS\n");
  return 0;
}
