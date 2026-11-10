#include "td_pem.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

static uint8_t scratch[TD_PEM_WORKSPACE_BYTES];
static const char cert[] = "-----BEGIN CERTIFICATE-----\nMAMCAQE=\n-----END CERTIFICATE-----\n";

int main(void)
{
    char input[sizeof(cert)*4];
    td_der_t out[3];
    snprintf(input,sizeof(input),"%s%s%s",cert,cert,cert);
    size_t len=strlen(input);
    assert(td_pem_chain((td_der_t){(const uint8_t *)input,len},scratch,sizeof(scratch),out));
    const uint8_t expected[]={0x30,3,2,1,1};
    for (unsigned i=0;i<3;++i) assert(out[i].len==sizeof(expected) && !memcmp(out[i].data,expected,sizeof(expected)));
    assert(!td_pem_chain((td_der_t){(const uint8_t *)input,len},scratch,14,out));
    const uint8_t zero[sizeof(out)]={0}; assert(!memcmp(out,zero,sizeof(out)));
    assert(td_pem_chain((td_der_t){(const uint8_t *)input,len},scratch,15,out));
    assert(td_pem_chain((td_der_t){(const uint8_t *)input,len+1},scratch,sizeof(scratch),out));
    input[len]='X';
    assert(!td_pem_chain((td_der_t){(const uint8_t *)input,len+1},scratch,sizeof(scratch),out));
    input[len]=0;
    for (size_t n=0;n<len-1;++n)
        assert(!td_pem_chain((td_der_t){(const uint8_t *)input,n},scratch,sizeof(scratch),out));
    char *padding=strstr(input,"QE="); assert(padding); padding[1]='F';
    assert(!td_pem_chain((td_der_t){(const uint8_t *)input,len},scratch,sizeof(scratch),out));
    puts("Three-certificate PEM bounds/truncations/padding KAT: PASS");
}
