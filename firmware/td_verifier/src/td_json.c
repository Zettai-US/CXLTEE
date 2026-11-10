#include "td_json.h"
#include <string.h>

static void whitespace(td_der_t *r)
{
    while (r->len && (r->data[0] == ' ' || r->data[0] == '\n' ||
                     r->data[0] == '\r' || r->data[0] == '\t')) { ++r->data; --r->len; }
}

static int hex(uint8_t c)
{
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

static int unit(td_der_t *r, unsigned *value)
{
    if (r->len < 4) return 0;
    *value = 0;
    for (size_t i = 0; i < 4; ++i) {
        int n = hex(r->data[i]);
        if (n < 0) return 0;
        *value = (*value << 4) | (unsigned)n;
    }
    r->data += 4; r->len -= 4;
    return 1;
}

static int string(td_der_t *r)
{
    if (!r->len || r->data[0] != '"') return 0;
    ++r->data; --r->len;
    while (r->len) {
        uint8_t c = *r->data++; --r->len;
        if (c == '"') return 1;
        if (c < 0x20 || c > 0x7e) return 0;
        if (c != '\\') continue;
        if (!r->len) return 0;
        c = *r->data++; --r->len;
        if (c == 'u') {
            unsigned n, low;
            if (!unit(r, &n)) return 0;
            if (n >= 0xd800 && n <= 0xdbff) {
                if (r->len < 2 || r->data[0] != '\\' || r->data[1] != 'u') return 0;
                r->data += 2; r->len -= 2;
                if (!unit(r, &low) || low < 0xdc00 || low > 0xdfff) return 0;
            } else if (n >= 0xdc00 && n <= 0xdfff) return 0;
        } else if (c != '"' && c != '\\' && c != '/' && c != 'b' && c != 'f' &&
                   c != 'n' && c != 'r' && c != 't') return 0;
    }
    return 0;
}

static int value(td_der_t *r, unsigned depth)
{
    whitespace(r);
    if (!r->len || depth >= 12) return 0;
    if (r->data[0] == '"') return string(r);
    if (r->data[0] == '{' || r->data[0] == '[') {
        int object = r->data[0] == '{';
        uint8_t end = object ? '}' : ']';
        ++r->data; --r->len; whitespace(r);
        if (r->len && r->data[0] == end) { ++r->data; --r->len; return 1; }
        while (r->len) {
            if (object) {
                if (!string(r)) return 0;
                whitespace(r);
                if (!r->len || r->data[0] != ':') return 0;
                ++r->data; --r->len;
            }
            if (!value(r, depth+1)) return 0;
            whitespace(r);
            if (!r->len) return 0;
            uint8_t c = *r->data++; --r->len;
            if (c == end) return 1;
            if (c != ',') return 0;
            whitespace(r);
        }
        return 0;
    }
    if (r->data[0] < '0' || r->data[0] > '9') return 0;
    uint8_t first = *r->data++; --r->len;
    unsigned digits = 1;
    while (r->len && r->data[0] >= '0' && r->data[0] <= '9') {
        if (first == '0' || ++digits > 20) return 0;
        ++r->data; --r->len;
    }
    return 1;
}

int td_json_valid(td_der_t input)
{
    if (!input.data || !value(&input, 0)) return 0;
    whitespace(&input);
    return !input.len;
}

int td_json_string(td_der_t input, td_der_t *out)
{
    td_der_t r = input;
    if (!r.data || !string(&r) || r.len) return 0;
    *out = (td_der_t){input.data + 1, input.len - 2};
    return 1;
}

int td_json_equal(td_der_t input, const char *text)
{
    td_der_t s;
    return td_json_string(input, &s) && s.len == strlen(text) && !memcmp(s.data, text, s.len);
}

int td_json_map(td_der_t r, const char *const *keys, size_t count, td_der_t *out)
{
    if (count > 32 || !td_json_valid(r)) return 0;
    memset(out, 0, count * sizeof(*out));
    whitespace(&r);
    if (r.data[0] != '{') return 0;
    ++r.data; --r.len; whitespace(&r);
    uint32_t seen = 0;
    if (r.len && r.data[0] == '}') return 1;
    while (r.len) {
        td_der_t key = r;
        if (!string(&r)) return 0;
        key.len -= r.len;
        whitespace(&r);
        if (!r.len || r.data[0] != ':') return 0;
        ++r.data; --r.len; whitespace(&r);
        td_der_t item = r;
        if (!value(&r, 0)) return 0;
        item.len -= r.len;
        size_t index;
        for (index = 0; index < count; ++index) if (td_json_equal(key, keys[index])) break;
        if (index == count || (seen & (UINT32_C(1) << index))) return 0;
        seen |= UINT32_C(1) << index; out[index] = item;
        whitespace(&r);
        if (!r.len) return 0;
        if (r.data[0] == '}') return 1; /* Whole document already validated above. */
        if (r.data[0] != ',') return 0;
        ++r.data; --r.len; whitespace(&r);
    }
    return 0;
}

int td_json_array(td_der_t input, td_der_t *out)
{
    if (!td_json_valid(input)) return 0;
    whitespace(&input);
    if (input.data[0] != '[') return 0;
    /* Trim only trailing JSON whitespace before the final closing bracket. */
    size_t end = input.len;
    while (end && (input.data[end-1] == ' ' || input.data[end-1] == '\n' ||
                   input.data[end-1] == '\r' || input.data[end-1] == '\t')) --end;
    if (end < 2 || input.data[end-1] != ']') return 0;
    *out = (td_der_t){input.data+1,end-2};
    whitespace(out);
    return 1;
}

int td_json_next(td_der_t *r, td_der_t *item)
{
    whitespace(r);
    if (!r->len) return 0;
    *item = *r;
    if (!value(r, 0)) return -1;
    item->len -= r->len;
    whitespace(r);
    if (r->len) {
        if (r->data[0] != ',') return -1;
        ++r->data; --r->len; whitespace(r);
        if (!r->len) return -1;
    }
    return 1;
}

int td_json_uint(td_der_t input, uint32_t limit, uint32_t *out)
{
    if (!input.data || !input.len || input.len > 10 || (input.len > 1 && input.data[0] == '0')) return 0;
    uint64_t v = 0;
    for (size_t i = 0; i < input.len; ++i) {
        if (input.data[i] < '0' || input.data[i] > '9') return 0;
        v = v*10 + input.data[i]-'0';
    }
    if (v > limit) return 0;
    *out = (uint32_t)v;
    return 1;
}

int td_json_hex(td_der_t input, uint8_t *out, size_t n)
{
    td_der_t s;
    if (!td_json_string(input, &s) || n > SIZE_MAX/2 || s.len != n*2) return 0;
    for (size_t i = 0; i < n; ++i) {
        int a = hex(s.data[2*i]), b = hex(s.data[2*i+1]);
        if (a < 0 || b < 0) return 0;
        out[i] = (uint8_t)((a<<4)|b);
    }
    return 1;
}

int td_json_date(td_der_t input, uint64_t *out)
{
    td_der_t s;
    uint8_t der[17] = {0x18,15};
    static const uint8_t positions[15] = {0,1,2,3,5,6,8,9,11,12,14,15,17,18,19};
    if (!td_json_string(input, &s) || s.len != 20 || s.data[4] != '-' || s.data[7] != '-' ||
        s.data[10] != 'T' || s.data[13] != ':' || s.data[16] != ':' || s.data[19] != 'Z') return 0;
    for (size_t i = 0; i < 15; ++i) der[2+i] = s.data[positions[i]];
    td_der_t r = {der,sizeof(der)};
    return td_der_time(&r, out) && !r.len;
}
