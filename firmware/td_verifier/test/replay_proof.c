/* Hosted sanitized replay of independent synthetic proof vectors. */
#include "td_proof_test.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static uint64_t number(FILE *f,unsigned n)
{
    uint64_t value=0;
    for (unsigned i=0;i<n;++i) { int c=fgetc(f); assert(c!=EOF); value|=(uint64_t)(uint8_t)c<<(8*i); }
    return value;
}
static td_der_t blob(FILE *f)
{
    size_t n=(size_t)number(f,4); assert(n<=65536);
    uint8_t *p=malloc(n?n:1); assert(p);
    assert(fread(p,1,n,f)==n); return (td_der_t){p,n};
}
int main(int argc,char **argv)
{
    assert(argc==2);
    FILE *f=fopen(argv[1],"rb"); assert(f);
    char magic[8]; assert(fread(magic,1,8,f)==8 && !memcmp(magic,"TDPROOF2",8));
    unsigned count=0;
    for (;;) {
        int first=fgetc(f); if (first==EOF) { assert(feof(f) && !ferror(f)); break; }
        assert(ungetc(first,f)!=EOF);
        unsigned expected=(unsigned)number(f,4);
        uint64_t now=number(f,8); uint32_t floor=(uint32_t)number(f,4);
        unsigned production=(unsigned)number(f,4);
        td_der_t b[8]; for (unsigned i=0;i<8;++i) b[i]=blob(f);
        td_proof_input_t in={b[1],b[2],b[3],b[4],b[5],b[6],b[7]};
        td_proof_result_t out,want;
        assert(fread(&want,1,sizeof(want),f)==sizeof(want));
        td_proof_workspace_t work;
        memset(&work,0xa5,sizeof(work)); memset(&out,0xa5,sizeof(out));
        td_proof_status_t s=production?td_proof_verify(&in,now,floor,&work,&out):
            td_proof_test_verify(b[0],&in,now,floor,&work,&out);
        assert((s==TD_PROOF_OK)==(expected!=0));
        assert(!memcmp(&out,&want,sizeof(out)));
        const uint8_t *w=(const uint8_t *)&work;
        for (size_t i=0;i<sizeof(work);++i) assert(w[i]==0);
        for (unsigned i=0;i<8;++i) free((void *)b[i].data);
        ++count;
    }
    assert(fclose(f)==0);
    printf("ASan/UBSan complete synthetic proof replay: %u vectors PASS\n",count);
}
