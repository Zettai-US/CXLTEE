/* SPDX-License-Identifier: MIT */
#include "source_bounds.h"
#include <assert.h>
#include <stdio.h>
int main(void)
{
    const uint64_t first=4ULL<<20,last=(16ULL<<30)-4096;
    assert(cts_pages_valid(first,first+4096));
    assert(cts_pages_valid(first,last));
    assert(cts_pages_valid(last,first));
    assert(!cts_pages_valid(first,first));
    assert(!cts_pages_valid(first-4096,first));
    assert(!cts_pages_valid(first,first-4096));
    assert(!cts_pages_valid(first+1,last));
    assert(!cts_pages_valid(first,last+1));
    assert(!cts_pages_valid(first,last+4096));
    assert(!cts_pages_valid(last+4096,first));
    assert(!cts_pages_valid(UINT64_MAX-4095,first));
    assert(!cts_pages_valid(first,UINT64_MAX-4095));
    puts("CXL source-page bounds passed; no DMA mapping or hardware I/O performed");
    return 0;
}
