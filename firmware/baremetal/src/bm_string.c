/* bm_string.c — freestanding mem/str routines for the Rocket target.
 *
 * GCC emits calls to memcpy/memset/memmove/memcmp even under -ffreestanding
 * (structure assignment, array init, builtin expansion), so these must exist at
 * link time regardless of what our own code calls directly.
 *
 * Correctness over speed: byte loops, no unaligned tricks, no libc assumptions.
 * If profiling later shows the verifier or the CC engine is memcpy-bound, this
 * is the one file to optimise (word-at-a-time when both sides are aligned).
 *
 * Note memcmp is NOT constant time — it is the C library contract, used for
 * non-secret comparisons. Secret-dependent compares use the constant-time
 * helpers in the callers (gv_verify's ct_eq, cc_kdf's zero checks); never
 * route a secret through memcmp.
 */
#include <string.h>

void *memcpy(void *dst, const void *src, size_t n)
{
    unsigned char *d = (unsigned char *)dst;
    const unsigned char *s = (const unsigned char *)src;
    for (size_t i = 0; i < n; i++) d[i] = s[i];
    return dst;
}

void *memmove(void *dst, const void *src, size_t n)
{
    unsigned char *d = (unsigned char *)dst;
    const unsigned char *s = (const unsigned char *)src;
    if (d == s || n == 0) return dst;
    if (d < s) {
        for (size_t i = 0; i < n; i++) d[i] = s[i];
    } else {
        for (size_t i = n; i > 0; i--) d[i - 1] = s[i - 1];
    }
    return dst;
}

void *memset(void *dst, int c, size_t n)
{
    unsigned char *d = (unsigned char *)dst;
    for (size_t i = 0; i < n; i++) d[i] = (unsigned char)c;
    return dst;
}

int memcmp(const void *a, const void *b, size_t n)
{
    const unsigned char *p = (const unsigned char *)a;
    const unsigned char *q = (const unsigned char *)b;
    for (size_t i = 0; i < n; i++) {
        if (p[i] != q[i]) return (int)p[i] - (int)q[i];
    }
    return 0;
}

size_t strlen(const char *s)
{
    size_t n = 0;
    while (s[n]) n++;
    return n;
}
