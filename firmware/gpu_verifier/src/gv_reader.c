/* gv_reader.c — bounds-checked byte reader (see gv_reader.h). */
#include "gv_reader.h"

void gv_reader_init(gv_reader_t *r, const uint8_t *buf, size_t len)
{
    r->buf = buf;
    r->len = (buf == NULL) ? 0 : len;
    r->pos = 0;
    r->err = (buf == NULL) ? 1 : 0;
}

/* Return 1 and leave cursor if n bytes are available; else set sticky err. */
static int have(gv_reader_t *r, size_t n)
{
    if (r->err) return 0;
    if (n > r->len - r->pos) {   /* len - pos never underflows: pos <= len */
        r->err = 1;
        return 0;
    }
    return 1;
}

uint8_t gv_rd_u8(gv_reader_t *r)
{
    if (!have(r, 1)) return 0;
    return r->buf[r->pos++];
}

uint16_t gv_rd_le16(gv_reader_t *r)
{
    if (!have(r, 2)) return 0;
    uint16_t v = (uint16_t)r->buf[r->pos]
               | (uint16_t)((uint16_t)r->buf[r->pos + 1] << 8);
    r->pos += 2;
    return v;
}

uint32_t gv_rd_le24(gv_reader_t *r)
{
    if (!have(r, 3)) return 0;
    uint32_t v = (uint32_t)r->buf[r->pos]
               | ((uint32_t)r->buf[r->pos + 1] << 8)
               | ((uint32_t)r->buf[r->pos + 2] << 16);
    r->pos += 3;
    return v;
}

const uint8_t *gv_rd_bytes(gv_reader_t *r, size_t n)
{
    if (!have(r, n)) return NULL;
    const uint8_t *p = r->buf + r->pos;
    r->pos += n;
    return p;
}

void gv_rd_skip(gv_reader_t *r, size_t n)
{
    if (have(r, n)) r->pos += n;
}

size_t gv_rd_remaining(const gv_reader_t *r)
{
    if (r->err) return 0;
    return r->len - r->pos;
}

size_t gv_rd_pos(const gv_reader_t *r) { return r->pos; }

int gv_rd_ok(const gv_reader_t *r) { return r->err == 0; }

gv_reader_t gv_rd_subreader(gv_reader_t *r, size_t n)
{
    gv_reader_t sub;
    const uint8_t *p = gv_rd_bytes(r, n);
    if (p == NULL) {
        gv_reader_init(&sub, NULL, 0);   /* empty + error */
        return sub;
    }
    gv_reader_init(&sub, p, n);
    return sub;
}
