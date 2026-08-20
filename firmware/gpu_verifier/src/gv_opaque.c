/* gv_opaque.c — OpaqueData TLV parser (see gv_opaque.h). */
#include "gv_opaque.h"
#include "gv_reader.h"

gv_status_t gv_opaque_find(const uint8_t *opaque, size_t len, uint16_t type,
                           const uint8_t **out_data, uint16_t *out_size)
{
    if (opaque == NULL || out_data == NULL || out_size == NULL) return GV_ERR_NULL;

    gv_reader_t r;
    gv_reader_init(&r, opaque, len);
    while (gv_rd_remaining(&r) >= 4) {
        uint16_t t = gv_rd_le16(&r);
        uint16_t s = gv_rd_le16(&r);
        const uint8_t *d = gv_rd_bytes(&r, s);
        if (!gv_rd_ok(&r)) return GV_ERR_TRUNCATED;
        if (t == type) { *out_data = d; *out_size = s; return GV_OK; }
    }
    return GV_ERR_NOT_FOUND;
}
