/* SPDX-License-Identifier: MIT */
#include "bounds.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

static void envelope(unsigned char record[4352])
{
    memset(record, 0, 4352);
    memcpy(record, "CXLTC001", 8);
    record[47] = 1; /* Canonical big-endian sequence. */
    record[58] = 0x10; /* 4096-byte page. */
    memcpy(record + 60, "CXLS", 4);
    /* Ciphertext/tag are opaque: shape checks must not claim authenticity. */
    memset(record + 128, 0xa5, 4112);
}

int main(void)
{
    unsigned char record[4352];
    const uint64_t first = 2 * 1024 * 1024;
    const uint64_t limit = 4 * 1024 * 1024;
    const uint64_t last = limit - sizeof record;
    assert(cti_range_valid(first));
    assert(cti_range_valid(last));
    assert(!cti_range_valid(0)); /* Separate output view starts at DPA zero. */
    assert(!cti_range_valid(first - 64));
    assert(!cti_range_valid(first + 1));
    assert(!cti_range_valid(last + 64));
    assert(!cti_range_valid(limit));
    assert(!cti_range_valid(UINT64_MAX));
    assert(!cti_range_valid(UINT64_MAX - sizeof record + 1));
    for (uint64_t dpa = first; dpa <= last; dpa += 64) {
        assert(cti_range_valid(dpa));
        unsigned stores = 0;
        for (unsigned offset = 0; offset < sizeof record; offset += 64) {
            assert(dpa + offset >= first && dpa + offset + 64 <= limit);
            ++stores;
        }
        assert(stores == 68);
    }
    envelope(record);
    assert(cti_record_shape_valid(record));
    assert(!cti_record_shape_valid(NULL));
    /* Every fixed byte, including the unused tail, must be enforced. */
    for (unsigned i = 0; i < sizeof record; ++i) {
        if (i < 8 || (i >= 48 && i < 128) || i >= 4240) {
            record[i] ^= 1;
            assert(!cti_record_shape_valid(record));
            record[i] ^= 1;
        }
    }
    record[47] = 0;
    assert(!cti_record_shape_valid(record));
    record[40] = 1;
    assert(cti_record_shape_valid(record));
    record[128] ^= 1;
    record[4224] ^= 1;
    assert(cti_record_shape_valid(record)); /* No tag-validation shortcut. */
    puts("Ingress bounds/envelope checks passed; no hardware I/O performed");
    return 0;
}
