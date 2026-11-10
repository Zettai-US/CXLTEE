#include "sb_dice_policy.h"
#include <string.h>

typedef struct {
  const uint8_t *p;
  size_t n;
} view;
static const uint8_t tcb_oid[] = {0x67, 0x81, 0x05, 0x05, 0x04, 0x01};
static const uint8_t multi_oid[] = {0x67, 0x81, 0x05, 0x05, 0x04, 0x05};
static const uint8_t eku_oid[] = {0x55, 0x1d, 0x25};
static const uint8_t sha384[] = {0x60, 0x86, 0x48, 0x01, 0x65,
                                 0x03, 0x04, 0x02, 0x02};
static int eq(view v, const void *p, size_t n) {
  return v.n == n && memcmp(v.p, p, n) == 0;
}
static int read_tlv(view *v, unsigned *tag, view *out) {
  size_t n, k, h = 2;
  if (v->n < 2 || (v->p[0] & 31) == 31)
    return 0;
  *tag = v->p[0];
  n = v->p[1];
  if (n & 128) {
    k = n & 127;
    if (!k || k > sizeof(size_t) || k > v->n - 2 || !v->p[2])
      return 0;
    n = 0;
    h += k;
    for (size_t i = 0; i < k; i++) {
      if (n > (SIZE_MAX >> 8))
        return 0;
      n = (n << 8) | v->p[2 + i];
    }
    if (n < 128)
      return 0;
  }
  if (n > v->n - h)
    return 0;
  out->p = v->p + h;
  out->n = n;
  v->p += h + n;
  v->n -= h + n;
  return 1;
}
static int take(view *v, unsigned want, view *out) {
  unsigned tag;
  return read_tlv(v, &tag, out) && tag == want;
}
static int integer(view v, unsigned *x) {
  if (!v.n || v.n > 4 || v.p[0] & 128 ||
      (v.n > 1 && !v.p[0] && !(v.p[1] & 128)))
    return 0;
  *x = 0;
  for (size_t i = 0; i < v.n; i++)
    *x = (*x << 8) | v.p[i];
  return 1;
}
static int digest_list(view v) {
  unsigned count = 0;
  view a, o, d;
  while (v.n) {
    if (++count > 8 || !take(&v, 0x30, &a) || !take(&a, 6, &o) ||
        !eq(o, sha384, sizeof sha384) || !take(&a, 4, &d) || d.n != 48 || a.n)
      return 0;
  }
  return count != 0;
}
static int tcb(view v, sb_dice_policy_t *out, unsigned *count) {
  unsigned tag, last = 0, first = 1, layer = 99, flags = 0, have_flags = 0,
                have_vendor = 0, have_digest = 0, have_type = 0;
  view f;
  if (++*count > 32)
    return 0;
  while (v.n) {
    if (!read_tlv(&v, &tag, &f))
      return 0;
    unsigned idx = tag & 31;
    if (idx > 9 || (tag != 0xa6 && tag != (0x80 | idx)) ||
        (!first && idx <= last))
      return 0;
    first = 0;
    last = idx;
    switch (idx) {
    case 0:
      if (!eq(f, "intel.com", 9))
        return 0;
      have_vendor = 1;
      break;
    case 1:
      if (!eq(f, "Agilex", 6))
        return 0;
      break;
    case 2:
      if (!f.n || f.n > 128)
        return 0;
      break;
    case 3:
    case 5: {
      unsigned x;
      if (!integer(f, &x))
        return 0;
      break;
    }
    case 4:
      if (!integer(f, &layer) || layer > 2)
        return 0;
      break;
    case 6:
      if (!digest_list(f))
        return 0;
      have_digest = 1;
      break;
    case 7:
      /* DER named-bit string. Reject reserved flags and noncanonical encodings.
       */
      if (f.n == 1 && f.p[0] == 0)
        flags = 0;
      else if (f.n == 2 && f.p[0] >= 4 && f.p[0] <= 7 && f.p[1] &&
               !(f.p[1] & 15)) {
        unsigned zeros = 0, x = f.p[1];
        while (!(x & 1)) {
          zeros++;
          x >>= 1;
        }
        if (zeros != f.p[0])
          return 0;
        flags = f.p[1] >> 4;
      } else
        return 0;
      have_flags = 1;
      break;
    case 8:
      if (!f.n || f.n > 1024)
        return 0;
      break;
    case 9:
      if (!f.n || f.n > 32)
        return 0;
      have_type = 1;
      break;
    }
  }
  if (!have_vendor || layer > 2 || (*count > 1 && layer != out->layer))
    return 0;
  out->layer = layer;
  if (have_flags) {
    if (layer != 1 || have_type || !have_digest || out->firmware_flags_present)
      return 0;
    out->firmware_flags_present = 1;
    out->operational_flags = flags;
  }
  return 1;
}
static int extended_usage(view v, unsigned layer) {
  static const uint8_t base[] = {0x67, 0x81, 0x05, 0x05, 0x04, 0x64};
  static const uint8_t spdm[] = {0x2b, 0x06, 0x01, 0x04, 0x01,
                                 0x83, 0x1c, 0x82, 0x12, 0x03};
  view seq, o;
  unsigned mask = 0, bit;
  if (!take(&v, 0x30, &seq) || v.n)
    return 0;
  while (seq.n) {
    if (!take(&seq, 6, &o))
      return 0;
    if (o.n == sizeof base + 1 && !memcmp(o.p, base, sizeof base)) {
      switch (o.p[sizeof base]) {
      case 6:
        bit = 1;
        break;
      case 8:
        bit = 2;
        break;
      case 12:
        bit = 4;
        break;
      default:
        return 0;
      }
    } else if (eq(o, spdm, sizeof spdm))
      bit = 8;
    else
      return 0;
    if (mask & bit)
      return 0;
    mask |= bit;
  }
  return layer == 0 ? mask == 5 : layer == 1 ? mask == 4 : mask == 10;
}
int sb_dice_extension_oid(const unsigned char *p, size_t n) {
  view v = {p, n};
  return eq(v, tcb_oid, sizeof tcb_oid) || eq(v, multi_oid, sizeof multi_oid) ||
         eq(v, eku_oid, sizeof eku_oid);
}
int sb_dice_certificate_parse(const uint8_t *der, size_t size,
                              sb_dice_policy_t *out) {
  view v = {der, size}, cert, tbs, f, extensions, ext, oid, value, eku = {0},
       seen[32];
  unsigned tag, count = 0, have_dice = 0, have_eku = 0, eku_critical = 0,
                critical, tcbs = 0;
  if (!out)
    return 0;
  memset(out, 0, sizeof *out);
  if (!der || !take(&v, 0x30, &cert) || v.n || !take(&cert, 0x30, &tbs))
    return 0;
  /* Let the X.509 engine validate the signed fields; locate v3 extensions. */
  if (tbs.n && tbs.p[0] == 0xa0 && !take(&tbs, 0xa0, &f))
    return 0;
  for (unsigned i = 0; i < 6; i++)
    if (!read_tlv(&tbs, &tag, &f))
      return 0;
  while (tbs.n && (tbs.p[0] == 0x81 || tbs.p[0] == 0x82))
    if (!read_tlv(&tbs, &tag, &f))
      return 0;
  if (!tbs.n)
    return 1;
  if (!take(&tbs, 0xa3, &f) || tbs.n || !take(&f, 0x30, &extensions) || f.n)
    return 0;
  while (extensions.n) {
    if (count == 32 || !take(&extensions, 0x30, &ext) || !take(&ext, 6, &oid) ||
        !oid.n)
      return 0;
    for (unsigned i = 0; i < count; i++)
      if (eq(oid, seen[i].p, seen[i].n))
        return 0;
    seen[count++] = oid;
    critical = 0;
    if (ext.n && ext.p[0] == 1) {
      if (!take(&ext, 1, &f) || f.n != 1 || f.p[0] != 255)
        return 0;
      critical = 1;
    }
    if (!take(&ext, 4, &value) || ext.n)
      return 0;
    if (eq(oid, tcb_oid, sizeof tcb_oid) ||
        eq(oid, multi_oid, sizeof multi_oid)) {
      if (have_dice++ || !critical || !take(&value, 0x30, &f) || value.n)
        return 0;
      if (eq(oid, tcb_oid, sizeof tcb_oid)) {
        if (!tcb(f, out, &tcbs))
          return 0;
      } else {
        while (f.n) {
          view entry;
          if (!take(&f, 0x30, &entry) || !tcb(entry, out, &tcbs))
            return 0;
        }
      }
      if (!tcbs)
        return 0;
    } else if (eq(oid, eku_oid, sizeof eku_oid)) {
      have_eku = 1;
      eku = value;
      eku_critical = critical;
    }
  }
  if (have_dice) {
    if (!have_eku || !eku_critical || !extended_usage(eku, out->layer))
      return 0;
    if (out->layer == 1 && !out->firmware_flags_present)
      return 0;
    out->present = 1;
  }
  return 1;
}
