/* kat_verify.c — end-to-end A-part decision against the real Blackwell vectors.
 *
 * Drives gv_verify() (parse -> cert-chain -> signature -> FWID -> nonce -> RIM)
 * to a single GPU_TRUSTED verdict, then confirms each stage rejects when broken.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "gv_verify.h"
#include "gv_report.h"
#include "gv_rim.h"

#define VAL_DAYS 739768u   /* 2025-06-01, within the Blackwell sample validity */
#define VAL_SECONDS 0u
#define MAXC 8

static int fails = 0;
#define CHECK(c,m) do{ if(c)printf("  ok   %s\n",m); else {printf("  FAIL %s\n",m);fails++;} }while(0)

static uint8_t *load_hex(const char *p, size_t *out){
    FILE *f=fopen(p,"rb"); if(!f){perror(p);exit(2);}
    fseek(f,0,SEEK_END); long sz=ftell(f); fseek(f,0,SEEK_SET);
    char *t=malloc((size_t)sz+1); size_t n=fread(t,1,(size_t)sz,f); t[n]=0; fclose(f);
    uint8_t *b=malloc(n/2+1); size_t bi=0; int hi=-1;
    for(size_t i=0;i<n;i++){char c=t[i];int v;
        if(c>='0'&&c<='9')v=c-'0'; else if(c>='a'&&c<='f')v=c-'a'+10;
        else if(c>='A'&&c<='F')v=c-'A'+10; else continue;
        if(hi<0)hi=v; else{b[bi++]=(uint8_t)((hi<<4)|v);hi=-1;}}
    free(t); *out=bi; return b;
}
static int b64(int c){
    if (c>='A'&&c<='Z') return c-'A';
    if (c>='a'&&c<='z') return c-'a'+26;
    if (c>='0'&&c<='9') return c-'0'+52;
    if (c=='+') return 62;
    if (c=='/') return 63;
    return -1;
}
static size_t load_pem(const char *path, uint8_t *d[], size_t l[], size_t max){
    FILE *f=fopen(path,"rb"); if(!f){perror(path);exit(2);}
    fseek(f,0,SEEK_END); long sz=ftell(f); fseek(f,0,SEEK_SET);
    char *t=malloc((size_t)sz+1); size_t n=fread(t,1,(size_t)sz,f); t[n]=0; fclose(f);
    char *p=t; size_t nc=0;
    while(nc<max){ char *b=strstr(p,"-----BEGIN CERTIFICATE-----"); if(!b)break;
        b+=27; char *e=strstr(b,"-----END CERTIFICATE-----"); if(!e)break;
        uint8_t *der=malloc((size_t)(e-b)); size_t di=0; unsigned acc=0; int bits=0;
        for(char *q=b;q<e;q++){int v=b64((unsigned char)*q); if(v<0)continue;
            acc=(acc<<6)|(unsigned)v; bits+=6; if(bits>=8){bits-=8; der[di++]=(uint8_t)((acc>>bits)&0xffu);}}
        d[nc]=der; l[nc]=di; nc++; p=e+25; }
    free(t); return nc;
}

int main(void){
    size_t rlen; uint8_t *rbuf = load_hex("test/fixtures/blackwellAttestationReport.hex", &rlen);
    uint8_t *ders[MAXC]; size_t lens[MAXC];
    size_t nc = load_pem("test/fixtures/blackwellCertChain.pem", ders, lens, MAXC);
    uint8_t *rootd[1]; size_t rootl[1];
    load_pem("certs/verifier_device_root.pem", rootd, rootl, 1);

    gv_trust_anchor_t ta;
    if (gv_x509_build_ta(rootd[0], rootl[0], &ta) != GV_OK){ printf("build TA failed\n"); return 1; }

    /* provisioned goldens: for the test, derive from the report itself */
    gv_report_t rep0;
    gv_report_parse(rbuf, rlen, &GV_SETTINGS_BLACKWELL, &rep0);
    static gv_golden_t gold[GV_MAX_BLOCKS]; size_t ng=0;
    for (uint16_t i=0;i<rep0.num_blocks;i++){ const gv_measurement_t *b=&rep0.blocks[i];
        if (b->value_size==0 || b->value_size>GV_RIM_MEAS_MAX) continue;
        gv_golden_t *g=&gold[ng++]; g->index=(uint8_t)(b->index-1); g->active=1;
        g->size=(uint8_t)b->value_size; g->n_alts=1;
        for (uint16_t j=0;j<b->value_size;j++) g->alt[0][j]=b->value[j]; }
    gv_golden_set_t goldens={gold,ng};

    const uint8_t *cptr[MAXC]; for(size_t i=0;i<nc;i++) cptr[i]=ders[i];
    gv_evidence_t ev = { rbuf, rlen, cptr, lens, nc-1 };   /* drop on-wire root */
    gv_policy_t   pol = { &GV_SETTINGS_BLACKWELL, &ta, &goldens, rbuf+4, VAL_DAYS, VAL_SECONDS };

    gv_claims_t cl; const char *stage=NULL;
    gv_status_t v = gv_verify(&ev, &pol, &cl, &stage);
    printf("  verdict: %s (stage=%s)\n", gv_status_str(v), stage?stage:"trusted");
    CHECK(v==GV_OK,                                              "GPU_TRUSTED end-to-end");
    CHECK(cl.driver_version && cl.driver_version_len>=6 &&
          memcmp(cl.driver_version,"575.32",6)==0,               "claim: driver 575.32");
    CHECK(cl.nvdec0_disabled==1,                                 "claim: NVDEC0 disabled");
    CHECK(cl.req_nonce==rbuf+4,                                  "claim: nonce matched");
    int fnz=0; for(int i=0;i<48;i++) if(cl.fwid[i]) fnz=1;
    CHECK(fnz,                                                   "claim: FWID populated");

    /* negatives — each broken input must reject at the right stage */
    uint8_t bad[32]={0}; pol.nonce=bad;
    v=gv_verify(&ev,&pol,&cl,&stage);
    CHECK(v==GV_ERR_NONCE_MISMATCH && stage && !strcmp(stage,"nonce"), "wrong nonce -> REJECTED@nonce");
    pol.nonce=rbuf+4;

    rbuf[100]^=0x01;
    v=gv_verify(&ev,&pol,&cl,&stage);
    CHECK(v==GV_ERR_SIG_VERIFY && stage && !strcmp(stage,"signature"), "tampered report -> REJECTED@signature");
    rbuf[100]^=0x01;

    gold[0].alt[0][0]^=0x01;
    v=gv_verify(&ev,&pol,&cl,&stage);
    CHECK(v==GV_ERR_MEAS_MISMATCH && stage && !strcmp(stage,"rim"), "bad golden -> REJECTED@rim");
    gold[0].alt[0][0]^=0x01;

    for (size_t i=0;i<nc;i++) free(ders[i]);
    free(rootd[0]);
    free(rbuf);
    printf(fails? "\nVERIFY KAT FAILED (%d)\n":"\nVERIFY KAT PASSED\n", fails);
    return fails?1:0;
}
