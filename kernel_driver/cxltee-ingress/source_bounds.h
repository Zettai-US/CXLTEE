/* SPDX-License-Identifier: MIT */
#ifndef CXLTEE_SOURCE_BOUNDS_H
#define CXLTEE_SOURCE_BOUNDS_H
#include "bounds.h"
#define CTS_CAPACITY (16ULL << 30)
#define CTS_OUTPUT_MIN (4ULL << 20)
#define CTS_PAGE_BYTES 4096U
static inline int cts_pages_valid(cti_u64 cipher, cti_u64 tag)
{
    return cipher >= CTS_OUTPUT_MIN && tag >= CTS_OUTPUT_MIN &&
        cipher <= CTS_CAPACITY - CTS_PAGE_BYTES &&
        tag <= CTS_CAPACITY - CTS_PAGE_BYTES && cipher != tag &&
        !(cipher & (CTS_PAGE_BYTES - 1)) && !(tag & (CTS_PAGE_BYTES - 1));
}
#endif
