/* string.h — freestanding replacement for the hosted <string.h>.
 *
 * A freestanding C implementation provides no <string.h>, but portable
 * libraries (BearSSL among them) include it for the mem/str declarations. On the
 * Rocket target we therefore supply our own: these declarations plus the
 * matching definitions in bm_string.c. Put this directory FIRST on the include
 * path for bare-metal builds so it wins over any host glibc header.
 *
 * Deliberately minimal — only what the firmware and BearSSL actually use. Add
 * a function here when a link error names it, not speculatively.
 *
 * Shared by firmware/gpu_verifier and firmware/cc_host (WS-4).
 */
#ifndef BAREMETAL_STRING_H
#define BAREMETAL_STRING_H

#include <stddef.h>

void   *memcpy(void *dst, const void *src, size_t n);
void   *memmove(void *dst, const void *src, size_t n);
void   *memset(void *dst, int c, size_t n);
int     memcmp(const void *a, const void *b, size_t n);
size_t  strlen(const char *s);

#endif /* BAREMETAL_STRING_H */
