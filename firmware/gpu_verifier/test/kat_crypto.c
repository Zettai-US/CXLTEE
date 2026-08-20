/* kat_crypto.c — known-answer test for the certificate + signature stages.
 *
 * Full "check the GPU" cert path against the REAL Blackwell vectors:
 *   1. validate the device cert chain (leaf..intermediates) to the vendored
 *      NVIDIA Device Identity CA root  -> trust-rooted leaf public key
 *   2. verify the attestation report's ECDSA-P384/SHA-384 signature with that key
 *   3. negatives: tampered report rejected; wrong trust root rejected
 *
 * Host harness; gv_crypto/gv_x509 are the same portable core deployed on RV64.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "gv_report.h"
#include "gv_crypto.h"
#include "gv_x509.h"
#include "gv_opaque.h"

/* BearSSL validation time = 2025-06-01 (within the Blackwell sample validity).
 * days since 0000-01-01 = unix/86400 + 719528. On-device this comes from a
 * trusted time source or expiry is handled as a separate claim (NVIDIA model). */
#define VAL_DAYS    739768u
#define VAL_SECONDS 0u
#define MAX_CERTS   8

static int fails = 0;
#define CHECK(cond, msg) do { \
    if (cond) { printf("  ok   %s\n", msg); } \
    else      { printf("  FAIL %s\n", msg); fails++; } \
} while (0)

static uint8_t *load_hex(const char *path, size_t *out_len)
{
    FILE *f = fopen(path, "rb"); if (!f) { perror(path); exit(2); }
    fseek(f, 0, SEEK_END); long sz = ftell(f); fseek(f, 0, SEEK_SET);
    char *t = malloc((size_t)sz + 1); size_t n = fread(t, 1, (size_t)sz, f); t[n]=0; fclose(f);
    uint8_t *b = malloc(n/2 + 1); size_t bi = 0; int hi = -1;
    for (size_t i=0;i<n;i++){ char c=t[i]; int v;
        if(c>='0'&&c<='9')v=c-'0'; else if(c>='a'&&c<='f')v=c-'a'+10;
        else if(c>='A'&&c<='F')v=c-'A'+10; else continue;
        if(hi<0)hi=v; else { b[bi++]=(uint8_t)((hi<<4)|v); hi=-1; } }
    free(t); *out_len=bi; return b;
}

static int b64val(int c){
    if (c>='A'&&c<='Z') return c-'A';
    if (c>='a'&&c<='z') return c-'a'+26;
    if (c>='0'&&c<='9') return c-'0'+52;
    if (c=='+') return 62;
    if (c=='/') return 63;
    return -1;
}
/* Read a whole file into memory (NUL-terminated). */
static char *slurp(const char *path){
    FILE *f=fopen(path,"rb"); if(!f){ perror(path); exit(2); }
    fseek(f,0,SEEK_END); long sz=ftell(f); fseek(f,0,SEEK_SET);
    char *t=malloc((size_t)sz+1); size_t n=fread(t,1,(size_t)sz,f); t[n]=0; fclose(f); return t;
}
/* Decode one PEM cert block starting at *pp; advance *pp past it. Returns DER
 * (malloc'd) and its length, or NULL when no further block. */
static uint8_t *next_cert_der(char **pp, size_t *der_len){
    char *b = strstr(*pp, "-----BEGIN CERTIFICATE-----");
    if(!b) return NULL;
    b += strlen("-----BEGIN CERTIFICATE-----");
    char *e = strstr(b, "-----END CERTIFICATE-----");
    if(!e){ fprintf(stderr,"unterminated PEM cert\n"); exit(2); }
    uint8_t *der = malloc((size_t)(e-b)); size_t di=0; unsigned acc=0; int bits=0;
    for(char *p=b; p<e; p++){ int v=b64val((unsigned char)*p); if(v<0)continue;
        acc=(acc<<6)|(unsigned)v; bits+=6; if(bits>=8){ bits-=8; der[di++]=(uint8_t)((acc>>bits)&0xffu); } }
    *pp = e + strlen("-----END CERTIFICATE-----");
    *der_len = di; return der;
}
/* Load all cert blocks from a PEM file. */
static size_t load_pem_chain(const char *path, uint8_t *ders[], size_t lens[], size_t max){
    char *txt = slurp(path); char *p = txt; size_t n = 0;
    while (n < max){ size_t dl=0; uint8_t *d = next_cert_der(&p, &dl); if(!d) break; ders[n]=d; lens[n]=dl; n++; }
    free(txt); return n;
}

int main(void)
{
    const char *report   = "test/fixtures/blackwellAttestationReport.hex";
    const char *chainpem = "test/fixtures/blackwellCertChain.pem";
    const char *rootpem  = "certs/verifier_device_root.pem";

    size_t rlen=0; uint8_t *rbuf = load_hex(report, &rlen);
    gv_report_t rep;
    gv_status_t st = gv_report_parse(rbuf, rlen, &GV_SETTINGS_BLACKWELL, &rep);
    CHECK(st == GV_OK, "parse Blackwell report");
    if (st != GV_OK) return 1;

    /* device cert chain (leaf-first) + the vendored NVIDIA root */
    uint8_t *ders[MAX_CERTS]; size_t lens[MAX_CERTS];
    size_t nc = load_pem_chain(chainpem, ders, lens, MAX_CERTS);
    printf("  chain: %zu certs\n", nc);
    CHECK(nc == 5, "5-cert device chain loaded");

    uint8_t *root_ders[1]; size_t root_lens[1];
    size_t nr = load_pem_chain(rootpem, root_ders, root_lens, 1);
    CHECK(nr == 1, "trust root loaded");

    gv_trust_anchor_t ta;
    st = gv_x509_build_ta(root_ders[0], root_lens[0], &ta);
    printf("  build TA: %s (dn=%zuB)\n", gv_status_str(st), ta.ta.dn.len);
    CHECK(st == GV_OK, "build trust anchor from NVIDIA Device Identity CA");

    /* validate leaf..intermediates (drop the on-wire root; trust our local root) */
    const uint8_t *cptr[MAX_CERTS];
    for (size_t i=0;i<nc;i++) cptr[i]=ders[i];
    gv_ec_pubkey_t leaf;
    st = gv_x509_verify_chain(cptr, lens, nc-1, &ta, VAL_DAYS, VAL_SECONDS, &leaf);
    printf("  verify chain: %s (leaf qlen=%zu)\n", gv_status_str(st), leaf.qlen);
    CHECK(st == GV_OK, "device cert chain validates to NVIDIA root");

    /* the report signature must verify under the TRUST-ROOTED leaf key */
    st = gv_verify_report_signature(&rep, &leaf);
    CHECK(st == GV_OK, "report signature verifies under chain-validated key");

    /* negative: tamper one byte in the signed region -> rejected */
    rbuf[100] ^= 0x01;
    CHECK(gv_verify_report_signature(&rep,&leaf)==GV_ERR_SIG_VERIFY, "tampered report REJECTED");
    rbuf[100] ^= 0x01;

    /* negative: wrong trust root (use the leaf cert as a bogus anchor) -> chain fails */
    gv_trust_anchor_t bad_ta;
    if (gv_x509_build_ta(ders[0], lens[0], &bad_ta) == GV_OK) {
        gv_ec_pubkey_t junk;
        st = gv_x509_verify_chain(cptr, lens, nc-1, &bad_ta, VAL_DAYS, VAL_SECONDS, &junk);
        CHECK(st == GV_ERR_CERT_CHAIN, "chain to WRONG root REJECTED");
    } else {
        CHECK(0, "wrong-root anchor build (unexpected)");
    }

    /* ---- opaque fields: driver/vbios versions + FWID device binding ---- */
    const uint8_t *dv; uint16_t dvs;
    st = gv_opaque_find(rep.opaque, rep.opaque_len, GV_OPAQUE_DRIVER_VERSION, &dv, &dvs);
    CHECK(st==GV_OK && dvs>=6 && memcmp(dv,"575.32",6)==0, "opaque driver version = 575.32");

    const uint8_t *vv; uint16_t vvs;
    st = gv_opaque_find(rep.opaque, rep.opaque_len, GV_OPAQUE_VBIOS_VERSION, &vv, &vvs);
    CHECK(st==GV_OK && vvs>=5, "opaque VBIOS version present");

    const uint8_t *rfwid; uint16_t rfs;
    st = gv_opaque_find(rep.opaque, rep.opaque_len, GV_OPAQUE_FWID, &rfwid, &rfs);
    CHECK(st==GV_OK && rfs==48, "opaque FWID present (48B)");

    uint8_t cfwid[48];
    gv_status_t fst = gv_x509_dice_fwid(ders[0], lens[0], cfwid);
    printf("  leaf DICE FWID: %s\n", gv_status_str(fst));
    CHECK(fst==GV_OK, "leaf cert DICE FWID (OID 2.23.133.5.4.1.1) extracted");
    if (fst==GV_OK && st==GV_OK && rfs==48)
        CHECK(memcmp(rfwid,cfwid,48)==0, "report FWID == cert DICE FWID (device binding)");

    for (size_t i=0;i<nc;i++) free(ders[i]);
    free(root_ders[0]); free(rbuf);
    printf(fails ? "\nCRYPTO KAT FAILED (%d)\n" : "\nCRYPTO KAT PASSED\n", fails);
    return fails ? 1 : 0;
}
