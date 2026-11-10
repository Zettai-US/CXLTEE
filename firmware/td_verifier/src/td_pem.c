#include "td_pem.h"
#include <string.h>

static int space(uint8_t c) { return c==' ' || c=='\t' || c=='\r' || c=='\n'; }
static void skip(td_der_t *r)
{ while (r->len && space(r->data[0])) { ++r->data; --r->len; } }
static int literal(td_der_t *r, const char *s)
{
    size_t n=strlen(s);
    if (r->len<n || memcmp(r->data,s,n)) return 0;
    r->data+=n; r->len-=n; return 1;
}
static int base64(uint8_t c)
{
    if (c>='A' && c<='Z') return c-'A';
    if (c>='a' && c<='z') return c-'a'+26;
    if (c>='0' && c<='9') return c-'0'+52;
    if (c=='+') return 62;
    if (c=='/') return 63;
    if (c=='=') return 64;
    return -1;
}

int td_pem_chain(td_der_t input, uint8_t *scratch, size_t capacity, td_der_t certs[3])
{
    td_der_t decoded[3]={{0}};
    if (!certs) return 0;
    memset(certs,0,3*sizeof(*certs));
    if (!input.data || !input.len || input.len>TD_QUOTE_MAX_PCK_CHAIN_BYTES || !scratch) return 0;
    if (!input.data[input.len-1]) --input.len; /* One optional terminal NUL only. */
    size_t used=0;
    for (unsigned index=0;index<3;++index) {
        skip(&input);
        if (!literal(&input,"-----BEGIN CERTIFICATE-----")) return 0;
        if (input.len && input.data[0]=='\r') { ++input.data; --input.len; }
        if (!input.len || input.data[0]!='\n') return 0;
        ++input.data; --input.len;
        size_t start=used;
        uint8_t quartet[4];
        unsigned count=0;
        int padded=0, linebreak=1;
        while (input.len && input.data[0]!='-') {
            uint8_t c=*input.data++; --input.len;
            if (space(c)) { if (c=='\n') linebreak=1; continue; }
            int value=base64(c);
            if (value<0 || padded) return 0;
            linebreak=0;
            quartet[count++]=(uint8_t)value;
            if (count!=4) continue;
            if (quartet[0]>=64 || quartet[1]>=64) return 0;
            size_t n=3;
            if (quartet[2]==64) {
                if (quartet[3]!=64 || (quartet[1]&15)) return 0;
                n=1;
            } else if (quartet[3]==64) {
                if (quartet[2]&3) return 0;
                n=2;
            }
            if (n>capacity-used || n>TD_X509_MAX_CERT_BYTES-(used-start)) return 0;
            scratch[used++]=(uint8_t)((quartet[0]<<2)|(quartet[1]>>4));
            if (n>1) scratch[used++]=(uint8_t)((quartet[1]<<4)|(quartet[2]>>2));
            if (n>2) scratch[used++]=(uint8_t)((quartet[2]<<6)|quartet[3]);
            padded=n!=3; count=0;
        }
        if (count || used==start || !linebreak || !literal(&input,"-----END CERTIFICATE-----") ||
            (input.len && !space(input.data[0]))) return 0;
        decoded[index]=(td_der_t){scratch+start,used-start};
    }
    skip(&input);
    if (input.len) return 0;
    memcpy(certs,decoded,sizeof(decoded));
    return 1;
}
