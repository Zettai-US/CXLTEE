/* Independent record vectors plus allocator exhaustion and plaintext erasure. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cc_record_scratch.h"
#define main record_vector_main
#include "kat_spdm_record.c"
#undef main

static void *allocated;
static size_t allocated_bytes;
static unsigned allocations, releases, erase_failures;
static int exhaust;
void *cc_record_private_allocate(size_t n)
{
    if (exhaust) return NULL;
    if (allocated) abort();
    allocated = malloc(n);
    if (allocated) {
        allocated_bytes = n;
        memset(allocated, 0xa5, n); /* The record layer must wipe unused tails. */
        ++allocations;
    }
    return allocated;
}
void cc_record_private_release(void *p)
{
    if (p != allocated || !p) abort();
    for (size_t i = 0; i < allocated_bytes; ++i)
        if (((const unsigned char *)p)[i] != 0) { ++erase_failures; break; }
    free(p); allocated = NULL; allocated_bytes = 0; ++releases;
}
int main(void)
{
    if (record_vector_main()) return 1;
    CHECK(allocations && allocations == releases && !allocated,
          "every record call releases its private scratch");
    CHECK(!erase_failures, "entire private span erased after success and tag failure");
    cc_spdm_record_ctx_t ctx;
    unsigned char out[512], before[512];
    memset(out, 0x5a, sizeof out); memcpy(before, out, sizeof out);
    ctx_init(&ctx, 0);
    size_t n=sizeof out;
    exhaust=1;
    CHECK(cc_spdm_record_encode(&ctx,kat_rec_app,sizeof kat_rec_app,NULL,0,out,&n)==CC_ERR_INTERNAL,
          "encode allocation failure rejects without stack fallback");
    CHECK(ctx.tx.sequence_number==0 && !memcmp(out,before,sizeof out),
          "failed allocation consumes no IV and writes no output");
    n=sizeof out;
    CHECK(cc_spdm_record_decode(&ctx,kat_rec_seq0_nohdr,sizeof kat_rec_seq0_nohdr,out,&n)==CC_ERR_INTERNAL,
          "decode allocation failure rejects without stack fallback");
    CHECK(ctx.rx.sequence_number==0 && !memcmp(out,before,sizeof out),
          "failed decode allocation exposes no plaintext or sequence change");
    exhaust=0;
    n=sizeof out;
    CHECK(cc_spdm_record_decode(&ctx,kat_rec_seq0_nohdr,sizeof kat_rec_seq0_nohdr,out,&n)==CC_OK,
          "same valid record succeeds when memory is available");
    CHECK(!erase_failures && !allocated && allocations==releases,
          "recovery call also erases and releases the entire allocation");
    printf("private scratch: %u allocations, %u releases; failures=%d\n",allocations,releases,fails);
    return fails != 0;
}
