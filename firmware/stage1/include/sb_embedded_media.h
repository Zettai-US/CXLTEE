#ifndef SB_EMBEDDED_MEDIA_H
#define SB_EMBEDDED_MEDIA_H
#include "sb_stage1.h"
#include <stdint.h>

#define SB_EMBEDDED_SLOT_BASE UINT32_C(0x800a0000)
#define SB_EMBEDDED_SLOT_SIZE UINT32_C(0x20000)

typedef struct {
    const volatile uint8_t *bytes;
    uint32_t size;
} sb_embedded_media_t;

/* A boot-media adapter only: all bytes still pass through sb_verify_runtime. */
sb_media_status_t sb_embedded_read_exact(void *ctx, uint32_t offset,
                                        void *destination, uint32_t length);
#endif
