#include "td_collateral.h"
#include "collateral_modeled_claims.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

static uint8_t tcb[TD_COLLATERAL_MAX_JSON], qe[TD_COLLATERAL_MAX_JSON];
static uint8_t signer[TD_X509_MAX_CERT_BYTES], crl[TD_X509_MAX_CRL_BYTES];

static td_der_t load(const char *name, uint8_t *buf, size_t capacity)
{
    FILE *f = fopen(name, "rb"); assert(f);
    size_t n = fread(buf, 1, capacity, f);
    assert(!ferror(f) && fgetc(f) == EOF && fclose(f) == 0);
    return (td_der_t){buf,n};
}

int main(void)
{
    td_der_t t = load("test/fixtures/collateral/tcb-info.json", tcb, sizeof(tcb));
    td_der_t q = load("test/fixtures/collateral/qe-identity.json", qe, sizeof(qe));
    td_der_t s = load("test/fixtures/certs/production-tcb-signer.der", signer, sizeof(signer));
    td_der_t c = load("test/fixtures/certs/production-root-crl.der", crl, sizeof(crl));
    td_pck_identity_t pck = {0};
    memcpy(pck.fmspc, modeled_fmspc, 6);
    memcpy(pck.pce_id, modeled_pce_id, 2);
    memcpy(pck.component_svn, modeled_sgx_svn, 16);
    pck.pce_svn = MODELED_PCE_SVN;
    td_collateral_result_t out;
    assert(td_collateral_verify(t, q, s, s, c, MODELED_TIME, 20, &pck,
                               modeled_quote, sizeof(modeled_quote), &out) == TD_COLLATERAL_OK);
    assert(out.tcb_evaluation_number == 20 && out.qe_evaluation_number == 20);
    assert(out.next_update > MODELED_TIME);
    /* A missing QE signer pointer must not reach same-certificate memcmp. */
    assert(td_collateral_verify(t, q, s, (td_der_t){NULL,s.len}, c, MODELED_TIME, 20, &pck,
                               modeled_quote, sizeof(modeled_quote), &out) == TD_COLLATERAL_ERR_NULL);
    assert(td_collateral_verify(t, q, s, s, c, MODELED_TIME, 21, &pck,
                               modeled_quote, sizeof(modeled_quote), &out) != TD_COLLATERAL_OK);
    const uint8_t zero[sizeof(out)] = {0};
    assert(!memcmp(&out, zero, sizeof(out)));
    /* Invalid signature text must be rejected, not trusted because its JSON parsed. */
    qe[q.len-4] = qe[q.len-4] == '0' ? '1' : '0';
    assert(td_collateral_verify(t, q, s, s, c, MODELED_TIME, 20, &pck,
                               modeled_quote, sizeof(modeled_quote), &out) != TD_COLLATERAL_OK);
    assert(!memcmp(&out, zero, sizeof(out)));
    puts("Intel production collateral authenticated against MODELED claims: PASS");
    puts("No quote signature/device identity/admission or physical TD proven by this KAT.");
    return 0;
}
