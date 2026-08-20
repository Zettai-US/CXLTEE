/* gv_reader.h — bounds-checked, sticky-error byte reader.
 *
 * This is the security foundation of the verifier: the attestation report is
 * attacker-influenced (it arrives via the untrusted host courier), and the
 * target runtime is bare-metal RV64 with PMP-only isolation and NO MMU — an
 * out-of-bounds read is a real memory-safety bug, not a caught exception.
 *
 * Rules:
 *   - Every read is bounds-checked against the buffer end.
 *   - The first out-of-bounds access sets a STICKY error; all later reads then
 *     return 0 / NULL and keep the error set. Callers check gv_rd_ok() once at
 *     the end rather than after every field.
 *   - No allocation. The reader never copies; gv_rd_bytes() returns a pointer
 *     INTO the caller-owned buffer.
 */
#ifndef GV_READER_H
#define GV_READER_H

#include <stddef.h>
#include <stdint.h>

typedef struct {
    const uint8_t *buf;
    size_t         len;
    size_t         pos;
    int            err;   /* sticky: nonzero once any read overran */
} gv_reader_t;

void gv_reader_init(gv_reader_t *r, const uint8_t *buf, size_t len);

/* Numeric reads. On overrun: set err, return 0. */
uint8_t  gv_rd_u8(gv_reader_t *r);
uint16_t gv_rd_le16(gv_reader_t *r);
uint32_t gv_rd_le24(gv_reader_t *r);

/* Return a pointer to n bytes at the cursor and advance; NULL + err on overrun.
 * The returned pointer aliases the reader's buffer (no copy). */
const uint8_t *gv_rd_bytes(gv_reader_t *r, size_t n);

/* Advance without returning. Sets err on overrun. */
void gv_rd_skip(gv_reader_t *r, size_t n);

size_t gv_rd_remaining(const gv_reader_t *r);
size_t gv_rd_pos(const gv_reader_t *r);

/* 1 if no overrun has occurred, else 0. */
int gv_rd_ok(const gv_reader_t *r);

/* Create a sub-reader over the next n bytes (and advance the parent past them).
 * On overrun, the sub-reader is empty and both parent and child are in error.
 * Used to parse a length-delimited region without trusting inner lengths. */
gv_reader_t gv_rd_subreader(gv_reader_t *r, size_t n);

#endif /* GV_READER_H */
