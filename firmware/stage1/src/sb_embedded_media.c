#include "sb_embedded_media.h"
#include <stddef.h>

sb_media_status_t sb_embedded_read_exact(void *ctx, uint32_t offset,
                                        void *destination, uint32_t length)
{
    const sb_embedded_media_t *media = ctx;
    uint8_t *output = destination;
    if (media == NULL || media->bytes == NULL || output == NULL || length == 0u ||
        offset > media->size || length > media->size - offset) {
        if (output != NULL) {
            volatile uint8_t *wipe = output;
            for (uint32_t i = 0; i < length; ++i)
                wipe[i] = 0;
        }
        return SB_MEDIA_BOUNDS;
    }
    for (uint32_t i = 0; i < length; ++i)
        output[i] = media->bytes[offset + i];
    return SB_MEDIA_OK;
}
