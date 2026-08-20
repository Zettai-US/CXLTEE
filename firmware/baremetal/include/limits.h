/* limits.h — freestanding replacement for the hosted <limits.h>.
 *
 * Why this exists: GCC ships its own <limits.h>, but it chains via
 * #include_next into the C library's copy, which drags in features.h and a
 * multilib-specific gnu/stubs-*.h. On a cross toolchain that only ships one
 * multilib (here: lp64d, while Rocket is rv64imac/lp64) that chain breaks the
 * build — for a bare-metal target that should not be consulting glibc at all.
 *
 * So we define the limits ourselves for the target ABI (RV64 / LP64):
 *   char 8-bit signed, short 16, int 32, long 64, long long 64.
 * Values follow ISO C; keep in sync if the target ABI ever changes.
 *
 * Shared by firmware/gpu_verifier and firmware/cc_host (WS-4).
 */
#ifndef BAREMETAL_LIMITS_H
#define BAREMETAL_LIMITS_H

#define CHAR_BIT    8

#define SCHAR_MIN   (-128)
#define SCHAR_MAX   127
#define UCHAR_MAX   255

/* Plain `char` is signed on RISC-V Linux/ELF toolchains. */
#define CHAR_MIN    SCHAR_MIN
#define CHAR_MAX    SCHAR_MAX

#define SHRT_MIN    (-32768)
#define SHRT_MAX    32767
#define USHRT_MAX   65535

#define INT_MIN     (-INT_MAX - 1)
#define INT_MAX     2147483647
#define UINT_MAX    4294967295U

#define LONG_MIN    (-LONG_MAX - 1L)
#define LONG_MAX    9223372036854775807L
#define ULONG_MAX   18446744073709551615UL

#define LLONG_MIN   (-LLONG_MAX - 1LL)
#define LLONG_MAX   9223372036854775807LL
#define ULLONG_MAX  18446744073709551615ULL

#define MB_LEN_MAX  1

#endif /* BAREMETAL_LIMITS_H */
