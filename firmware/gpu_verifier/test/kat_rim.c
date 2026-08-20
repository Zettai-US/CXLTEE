/* kat_rim.c — exercises the RIM measurement-comparison engine against the real
 * Blackwell report's measurement blocks.
 *
 * We don't ship a Blackwell golden RIM (NVIDIA fetches it from a service at
 * provisioning time), so this validates the *engine* with a golden set derived
 * from the report itself: exact match passes, tamper fails, the "alternatives"
 * any-match works, a missing index fails, and MSR-35 is skipped when NVDEC0 is
 * off. Real independent goldens are a host provisioning-time step (extract from
 * the NVIDIA RIM, bake into the authenticated firmware).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "gv_report.h"
#include "gv_rim.h"

static int fails = 0;
#define CHECK(c,m) do{ if(c)printf("  ok   %s\n",m); else {printf("  FAIL %s\n",m);fails++;} }while(0)

static uint8_t *load_hex(const char *path, size_t *out){
    FILE *f=fopen(path,"rb"); if(!f){perror(path);exit(2);}
    fseek(f,0,SEEK_END); long sz=ftell(f); fseek(f,0,SEEK_SET);
    char *t=malloc((size_t)sz+1); size_t n=fread(t,1,(size_t)sz,f); t[n]=0; fclose(f);
    uint8_t *b=malloc(n/2+1); size_t bi=0; int hi=-1;
    for(size_t i=0;i<n;i++){char c=t[i];int v;
        if(c>='0'&&c<='9')v=c-'0'; else if(c>='a'&&c<='f')v=c-'a'+10;
        else if(c>='A'&&c<='F')v=c-'A'+10; else continue;
        if(hi<0)hi=v; else{b[bi++]=(uint8_t)((hi<<4)|v);hi=-1;}}
    free(t); *out=bi; return b;
}

int main(void){
    size_t len=0; uint8_t *buf=load_hex("test/fixtures/blackwellAttestationReport.hex",&len);
    gv_report_t rep;
    if (gv_report_parse(buf,len,&GV_SETTINGS_BLACKWELL,&rep)!=GV_OK){ printf("parse failed\n"); return 1; }

    /* golden set = the report's own measurements (self-consistent) */
    static gv_golden_t gold[GV_MAX_BLOCKS]; size_t ng=0;
    for (uint16_t i=0;i<rep.num_blocks;i++){
        const gv_measurement_t *b=&rep.blocks[i];
        if (b->value_size==0 || b->value_size>GV_RIM_MEAS_MAX) continue;
        gv_golden_t *g=&gold[ng++];
        g->index=(uint8_t)(b->index-1); g->active=1; g->size=(uint8_t)b->value_size; g->n_alts=1;
        memcpy(g->alt[0], b->value, b->value_size);
    }
    gv_golden_set_t set={gold,ng};
    printf("  built %zu goldens from %u blocks\n", ng, rep.num_blocks);

    CHECK(gv_rim_verify(&rep,&set,0)==GV_OK, "all measurements match goldens");

    gold[0].alt[0][0]^=0x01;
    CHECK(gv_rim_verify(&rep,&set,0)==GV_ERR_MEAS_MISMATCH, "tampered golden -> MEAS_MISMATCH");

    /* alternatives: two alts, first wrong (the tampered one), second correct -> pass */
    gold[0].n_alts=2; memcpy(gold[0].alt[1],gold[0].alt[0],gold[0].size); gold[0].alt[1][0]^=0x01;
    CHECK(gv_rim_verify(&rep,&set,0)==GV_OK, "alternatives: any-match passes");
    gold[0].alt[0][0]^=0x01; gold[0].n_alts=1;   /* restore */

    gv_golden_t miss={200,1,48,1,{{0}}}; gv_golden_set_t mset={&miss,1};
    CHECK(gv_rim_verify(&rep,&mset,0)==GV_ERR_NOT_FOUND, "missing index -> NOT_FOUND");

    /* MSR 35: a wrong golden is skipped when NVDEC0 disabled, checked when enabled */
    gv_golden_t g35={GV_MSR_NVDEC0_INDEX,1,48,1,{{0xAA}}}; gv_golden_set_t s35={&g35,1};
    CHECK(gv_rim_verify(&rep,&s35,1)==GV_OK,            "MSR35 skipped when NVDEC0 disabled");
    CHECK(gv_rim_verify(&rep,&s35,0)!=GV_OK,            "MSR35 checked when NVDEC0 enabled");

    free(buf);
    printf(fails? "\nRIM KAT FAILED (%d)\n":"\nRIM KAT PASSED\n", fails);
    return fails?1:0;
}
