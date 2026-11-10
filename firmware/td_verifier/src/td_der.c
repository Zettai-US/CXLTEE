#include "td_der.h"
#include <string.h>

int td_der_take(td_der_t *r, uint8_t tag, td_der_t *value, td_der_t *encoded)
{
    if (!r->data || r->len < 2 || r->data[0] != tag || (tag & 31u) == 31u)
        return 0;
    const uint8_t *start = r->data;
    size_t header = 2, n = start[1];
    if (n & 128u) {
        size_t bytes = n & 127u;
        if (!bytes || bytes > 4 || bytes > r->len - 2 || start[2] == 0)
            return 0;
        n = 0;
        for (size_t i = 0; i < bytes; ++i) n = (n << 8) | start[2 + i];
        if (n < 128) return 0;
        header += bytes;
    }
    if (n > r->len - header) return 0;
    if (value) *value = (td_der_t){start + header, n};
    if (encoded) *encoded = (td_der_t){start, header + n};
    r->data += header + n;
    r->len -= header + n;
    return 1;
}

int td_der_one(td_der_t e, uint8_t tag, td_der_t *v)
{
    return td_der_take(&e, tag, v, NULL) && e.len == 0;
}

int td_der_positive(td_der_t e, td_der_t *v)
{
    if (!e.len || (e.data[0] & 128u)) return 0;
    if (e.len > 1 && e.data[0] == 0) {
        if (!(e.data[1] & 128u)) return 0;
        ++e.data; --e.len;
    }
    *v = e;
    return 1;
}

int td_der_uint(td_der_t e, uint64_t *v)
{
    td_der_t n;
    if (!td_der_positive(e, &n) || n.len > 8) return 0;
    *v = 0;
    for (size_t i = 0; i < n.len; ++i) *v = (*v << 8) | n.data[i];
    return 1;
}

static int decimal(const uint8_t *p, size_t n, unsigned *out)
{
    *out = 0;
    for (size_t i = 0; i < n; ++i) {
        if (p[i] < '0' || p[i] > '9') return 0;
        *out = *out * 10 + p[i] - '0';
    }
    return 1;
}

int td_der_time(td_der_t *r, uint64_t *out)
{
    static const unsigned mdays[12] = {31,28,31,30,31,30,31,31,30,31,30,31};
    td_der_t value;
    if (!r->len) return 0;
    uint8_t tag = r->data[0];
    size_t digits = tag == 0x17 ? 2 : 4;
    if ((tag != 0x17 && tag != 0x18) || !td_der_take(r, tag, &value, NULL) ||
        value.len != digits + 11 || value.data[value.len - 1] != 'Z') return 0;
    unsigned y, m, d, h, min, sec;
    const uint8_t *p = value.data;
    if (!decimal(p, digits, &y) || !decimal(p+digits, 2, &m) ||
        !decimal(p+digits+2, 2, &d) || !decimal(p+digits+4, 2, &h) ||
        !decimal(p+digits+6, 2, &min) || !decimal(p+digits+8, 2, &sec)) return 0;
    if (tag == 0x17) y += y >= 50 ? 1900 : 2000;
    if (y < 1970 || y > 9999 || m < 1 || m > 12 || !d || h > 23 || min > 59 || sec > 59)
        return 0;
    unsigned leap = y % 4 == 0 && (y % 100 != 0 || y % 400 == 0);
    if (d > mdays[m-1] + (m == 2 ? leap : 0)) return 0;
    uint64_t days = 365u * (uint64_t)(y - 1970) + (y-1)/4 - 1969/4 -
                    (y-1)/100 + 1969/100 + (y-1)/400 - 1969/400;
    for (unsigned i = 1; i < m; ++i) days += mdays[i-1] + (i == 2 ? leap : 0);
    *out = (days + d - 1) * UINT64_C(86400) + h*3600u + min*60u + sec;
    return 1;
}

int td_der_equal(td_der_t a, td_der_t b)
{
    return a.len == b.len && (!a.len || memcmp(a.data, b.data, a.len) == 0);
}

int td_der_overlap(td_der_t a, const void *out, size_t n)
{
    uintptr_t x = (uintptr_t)a.data, y = (uintptr_t)out;
    if (!a.len || !n || !a.data || !out) return 0;
    return x <= y ? y - x < a.len : x - y < n;
}
