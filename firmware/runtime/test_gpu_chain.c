/* Physical public certificate fixture: AK, IK, L3, L2, L1 as DER arguments.
 * No device secret or attestation acceptance is needed for these chain tests. */
#include "spdm_chain.h"
#include "gv_x509.h"
#include "bearssl.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static unsigned checks;
#define CHECK(x) do { ++checks; if (!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); return 1; } } while (0)
static uint8_t cert[5][2048], chain[8192];
static size_t len[5];
static size_t wire(unsigned last)
{
    size_t n=52;
    for (unsigned i=last+1;i>0;--i) { memcpy(chain+n,cert[i-1],len[i-1]); n+=len[i-1]; }
    chain[0]=(uint8_t)n;chain[1]=(uint8_t)(n>>8);chain[2]=chain[3]=0;
    br_sha384_context h;br_sha384_init(&h);br_sha384_update(&h,cert[last],len[last]);br_sha384_out(&h,chain+4);
    return n;
}
int main(int argc,char **argv)
{
    CHECK(argc==6);
    for (unsigned i=0;i<5;++i) {
        FILE *f=fopen(argv[i+1],"rb");CHECK(f!=NULL);
        len[i]=fread(cert[i],1,sizeof cert[i],f);CHECK(feof(f)&&len[i]>0);fclose(f);
    }
    gv_trust_anchor_t ta;gv_ec_pubkey_t leaf;cxltee_spdm_chain_t p;
    const uint8_t *issuers[]={cert[2],cert[3]};size_t sizes[]={len[2],len[3]};
    CHECK(gv_x509_build_ta(cert[4],len[4],&ta)==GV_OK);
    size_t n=wire(1);
    /* The generic SPDM path must remain strict; NVIDIA needs an explicit path. */
    CHECK(!cxltee_spdm_chain_parse_sha384(chain,n,cert[4],len[4],&p));
    CHECK(cxltee_spdm_chain_parse_nvidia_sha384(chain,n,&p)&&p.n_certs==2);
    CHECK(gv_x509_verify_chain(p.certs,p.cert_lens,p.n_certs,&ta,739936,0,&leaf)!=GV_OK);
    CHECK(cxltee_spdm_chain_add_issuers(&p,issuers,sizes,2)&&p.n_certs==4);
    CHECK(gv_x509_verify_chain(p.certs,p.cert_lens,p.n_certs,&ta,739936,0,&leaf)==GV_OK);
    CHECK(gv_x509_verify_chain(p.certs,p.cert_lens,p.n_certs,&ta,1,0,&leaf)!=GV_OK);
    /* Completed chains must not duplicate CAs already present on wire. */
    for (unsigned top=2;top<=3;++top) {
        n=wire(top);CHECK(cxltee_spdm_chain_parse_nvidia_sha384(chain,n,&p));
        CHECK(cxltee_spdm_chain_add_issuers(&p,issuers,sizes,2)&&p.n_certs==4);
        CHECK(gv_x509_verify_chain(p.certs,p.cert_lens,p.n_certs,&ta,739936,0,&leaf)==GV_OK);
    }
    n=wire(1);chain[51]^=1;
    CHECK(!cxltee_spdm_chain_parse_nvidia_sha384(chain,n,&p)&&p.n_certs==0);
    chain[51]^=1;chain[n-1]^=1;
    CHECK(cxltee_spdm_chain_parse_nvidia_sha384(chain,n,&p));
    CHECK(cxltee_spdm_chain_add_issuers(&p,issuers,sizes,2));
    CHECK(gv_x509_verify_chain(p.certs,p.cert_lens,p.n_certs,&ta,739936,0,&leaf)!=GV_OK);
    /* Recomputing RootHash over a forged IK is not a trust bypass. */
    cert[1][len[1]-1]^=1;n=wire(1);
    CHECK(cxltee_spdm_chain_parse_nvidia_sha384(chain,n,&p));
    CHECK(cxltee_spdm_chain_add_issuers(&p,issuers,sizes,2));
    CHECK(gv_x509_verify_chain(p.certs,p.cert_lens,p.n_certs,&ta,739936,0,&leaf)!=GV_OK);
    cert[1][len[1]-1]^=1;n=wire(1);
    CHECK(cxltee_spdm_chain_parse_nvidia_sha384(chain,n,&p));
    const uint8_t *reverse[]={cert[3],cert[2]};size_t reversed[]={len[3],len[2]};
    CHECK(cxltee_spdm_chain_add_issuers(&p,reverse,reversed,2));
    CHECK(gv_x509_verify_chain(p.certs,p.cert_lens,p.n_certs,&ta,739936,0,&leaf)!=GV_OK);
    n=wire(2);CHECK(cxltee_spdm_chain_parse_nvidia_sha384(chain,n,&p));
    CHECK(!cxltee_spdm_chain_add_issuers(&p,reverse,reversed,2)&&p.n_certs==0);
    CHECK(!cxltee_spdm_chain_parse_nvidia_sha384(chain,51,&p));
    printf("PASS GPU partial-chain authentication: %u checks\n",checks);return 0;
}
