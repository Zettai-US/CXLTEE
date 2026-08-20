/* kat_report.c — known-answer tests for gv_report_parse against the REAL NVIDIA
 * sample attestation reports: Hopper (nvtrust 1.3.0) and Blackwell (attestation
 * C++ SDK). Host-only harness; the code under test is the same portable core
 * that cross-compiles to bare-metal RV64.
 *
 * Expected values are derived from the SDK sources + the shipped vectors:
 *   Hopper  : 4117 B, 64 blocks, meas_rec 3520, opaque 422, sig 96, signed 4021
 *   Blackwell:4121 B, 64 blocks, meas_rec 3520, opaque 426, sig 96, signed 4025
 * (Blackwell report/crypto layout is identical to Hopper — the only deltas are
 * in the cert/RIM stages, so ONE parser handles both.)
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "gv_report.h"

static int fails = 0;
#define CHECK(cond, msg) do { \
    if (cond) { printf("    ok   %s\n", msg); } \
    else      { printf("    FAIL %s\n", msg); fails++; } \
} while (0)

static uint8_t *load_hex(const char *path, size_t *out_len)
{
    FILE *f = fopen(path, "rb");
    if (!f) { perror(path); exit(2); }
    fseek(f, 0, SEEK_END); long fsz = ftell(f); fseek(f, 0, SEEK_SET);
    char *txt = malloc((size_t)fsz + 1);
    size_t n = fread(txt, 1, (size_t)fsz, f); txt[n] = 0; fclose(f);
    uint8_t *buf = malloc(n / 2 + 1);
    size_t bi = 0; int hi = -1;
    for (size_t i = 0; i < n; i++) {
        char c = txt[i]; int v;
        if (c >= '0' && c <= '9') v = c - '0';
        else if (c >= 'a' && c <= 'f') v = c - 'a' + 10;
        else if (c >= 'A' && c <= 'F') v = c - 'A' + 10;
        else continue;
        if (hi < 0) hi = v; else { buf[bi++] = (uint8_t)((hi << 4) | v); hi = -1; }
    }
    free(txt); *out_len = bi; return buf;
}

/* decode up to 32 hex bytes for the nonce compare */
static int nonce_hex_eq(const uint8_t *got, const char *hex)
{
    for (int i = 0; i < GV_NONCE_LEN; i++) {
        int hi = hex[2*i], lo = hex[2*i+1];
        #define HV(c) ((c)>='0'&&(c)<='9'?(c)-'0':((c)|0x20)-'a'+10)
        uint8_t b = (uint8_t)((HV(hi) << 4) | HV(lo));
        #undef HV
        if (b != got[i]) return 0;
    }
    return 1;
}

typedef struct {
    const char          *name;
    const char          *path;
    const gv_settings_t *settings;
    size_t   total;
    uint8_t  blocks;
    uint32_t meas_len;
    uint16_t opaque_len;
    size_t   signed_len;
    const char *nonce_hex;   /* NULL to skip value check */
} kat_case_t;

static const kat_case_t CASES[] = {
    { "HOPPER",    "test/fixtures/hopperAttestationReport.hex",    &GV_SETTINGS_HOPPER,
      4117, 64, 3520, 422, 4021, NULL },
    { "BLACKWELL", "test/fixtures/blackwellAttestationReport.hex", &GV_SETTINGS_BLACKWELL,
      4121, 64, 3520, 426, 4025,
      "931d8dd0add203ac3d8b4fbde75e115278eefcdceac5b87671a748f32364dfcb" },
};

static void run_case(const kat_case_t *c)
{
    printf("  [%s]  %s\n", c->name, c->path);
    size_t len = 0;
    uint8_t *buf = load_hex(c->path, &len);

    gv_report_t rep;
    gv_status_t st = gv_report_parse(buf, len, c->settings, &rep);
    printf("    parse: %s\n", gv_status_str(st));
    CHECK(st == GV_OK, "parse returns GV_OK");
    if (st != GV_OK) { free(buf); return; }

    CHECK(len == c->total,                       "total length");
    CHECK(rep.spdm_version == 0x11,              "SPDMVersion 0x11");
    CHECK(rep.response_code == 0x60,             "MEASUREMENTS(0x60)");
    CHECK(rep.number_of_blocks == c->blocks,     "NumberOfBlocks");
    CHECK(rep.num_blocks == c->blocks,           "parsed all blocks");
    CHECK(rep.meas_record_len == c->meas_len,    "MeasurementRecordLength");
    CHECK(rep.opaque_len == c->opaque_len,       "OpaqueLength");
    CHECK(rep.signature_len == 96,               "signature length 96");
    CHECK(rep.signed_len == c->signed_len,       "signed region = len-96");
    CHECK(rep.signed_data == buf,                "signed region at report[0]");
    CHECK(rep.signature == buf + c->signed_len,  "signature at report[signed_len]");
    CHECK(rep.req_nonce == buf + 4,              "requester nonce at request[4]");
    if (c->nonce_hex)
        CHECK(nonce_hex_eq(rep.req_nonce, c->nonce_hex), "requester nonce value matches");

    /* every block value pointer must lie within the measurement record */
    const uint8_t *lo = buf + GV_REQ_LEN + 8;
    const uint8_t *hi = lo + rep.meas_record_len;
    int in_bounds = 1;
    for (int i = 0; i < rep.num_blocks; i++) {
        const uint8_t *v = rep.blocks[i].value;
        if (v < lo || v + rep.blocks[i].value_size > hi) in_bounds = 0;
    }
    CHECK(in_bounds, "all block values within measurement record");
    free(buf);
}

int main(void)
{
    for (size_t i = 0; i < sizeof(CASES)/sizeof(CASES[0]); i++)
        run_case(&CASES[i]);
    printf(fails ? "\nKAT FAILED (%d)\n" : "\nKAT PASSED (all cases)\n", fails);
    return fails ? 1 : 0;
}
