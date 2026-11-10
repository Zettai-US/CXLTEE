#include "td_proof.h"
#include "td_pem.h"
#include "td_der.h"
#include "td_x509_internal.h"
#include <string.h>
#ifdef TD_PROOF_TEST_ROOT
#include "td_proof_test.h"
#endif

extern const uint8_t td_intel_root_der[];
extern const size_t td_intel_root_der_len;

/* Called only AFTER all these immutable private objects were authenticated.
 * Re-read their public validity fields to bound later authorization lifetime;
 * this helper is not an independent certificate or CRL verifier. */
static int complete_deadline(td_der_t root,const td_der_t certs[3],
    const td_proof_input_t *in,uint64_t json_deadline,uint64_t *out)
{
    const td_der_t all[]={certs[0],certs[1],root,in->tcb_signer,in->qe_signer};
    uint64_t limit=json_deadline;
    td_cert_t cert;
    for (unsigned i=0;i<5;++i) {
        if (!td_cert_parse(all[i],&cert) || cert.not_after==UINT64_MAX) return 0;
        /* X.509 notAfter is inclusive; represent the next integer second. */
        if (cert.not_after+1<limit) limit=cert.not_after+1;
    }
    const td_der_t crls[]={in->root_crl,in->pck_crl};
    for (unsigned i=0;i<2;++i) {
        td_der_t outer,tbs,field;
        uint64_t before,after;
        if (!td_der_one(crls[i],0x30,&outer) || !td_der_take(&outer,0x30,&tbs,NULL) ||
            !td_der_take(&tbs,2,&field,NULL) || !td_x509_algorithm(&tbs) ||
            !td_der_take(&tbs,0x30,&field,NULL) || !td_der_time(&tbs,&before) ||
            !td_der_time(&tbs,&after) || before>=after) return 0;
        if (after<limit) limit=after;
    }
    *out=limit;
    return 1;
}

static td_proof_status_t prepare(td_der_t root, const td_proof_input_t *in,
    td_proof_workspace_t *work, td_proof_result_t *out)
{
    if (!out) return TD_PROOF_ERR_NULL;
    td_der_t descriptor={(const uint8_t *)in,in?sizeof(*in):0};
    td_der_t workspace={(const uint8_t *)work,work?sizeof(*work):0};
    if (td_der_overlap(descriptor,out,sizeof(*out)) ||
        td_der_overlap(workspace,out,sizeof(*out)) ||
        (work && td_der_overlap(descriptor,work,sizeof(*work)))) return TD_PROOF_ERR_ALIAS;
    /* Check root even when in is NULL; test builds can supply its storage. */
    if (td_der_overlap(root,out,sizeof(*out)) ||
        (work && td_der_overlap(root,work,sizeof(*work)))) return TD_PROOF_ERR_ALIAS;
    if (!in) {
        memset(out,0,sizeof(*out));
        if (work) memset(work,0,sizeof(*work));
        return TD_PROOF_ERR_NULL;
    }
    const td_der_t blobs[]={in->quote,in->root_crl,in->pck_crl,in->tcb_info,
                           in->qe_identity,in->tcb_signer,in->qe_signer,root};
    const size_t limits[]={TD_QUOTE_MAX_BYTES,TD_X509_MAX_CRL_BYTES,TD_X509_MAX_CRL_BYTES,
        TD_COLLATERAL_MAX_JSON,TD_COLLATERAL_MAX_JSON,TD_X509_MAX_CERT_BYTES,
        TD_X509_MAX_CERT_BYTES,TD_X509_MAX_CERT_BYTES};
    for (unsigned i=0;i<8;++i)
        if (td_der_overlap(blobs[i],out,sizeof(*out)) ||
            (work && td_der_overlap(blobs[i],work,sizeof(*work)))) return TD_PROOF_ERR_ALIAS;
    memset(out,0,sizeof(*out));
    if (!work) return TD_PROOF_ERR_NULL;
    memset(work,0,sizeof(*work));
    for (unsigned i=0;i<8;++i) {
        if (!blobs[i].data) return TD_PROOF_ERR_NULL;
        if (!blobs[i].len || blobs[i].len>limits[i]) return TD_PROOF_ERR_FORMAT;
    }
    return TD_PROOF_OK;
}

static td_proof_status_t verify(td_der_t root, int test_root, const td_proof_input_t *in,
    uint64_t now, uint32_t minimum, td_proof_workspace_t *work, td_proof_result_t *out)
{
    td_proof_status_t status=prepare(root,in,work,out);
    if (status!=TD_PROOF_OK) return status;
    if (!now) return TD_PROOF_ERR_TIME; /* Both writable objects already zero. */
    td_quote_view_t quote;
    td_der_t certs[3];
    td_pck_identity_t pck;
    td_collateral_result_t collateral;
    status=TD_PROOF_ERR_FORMAT;
    if (td_quote_parse(in->quote.data,in->quote.len,&quote)!=TD_QUOTE_OK ||
        !td_pem_chain((td_der_t){quote.pck_chain,quote.pck_chain_len},work->der,sizeof(work->der),certs)) goto done;
    status=TD_PROOF_ERR_ROOT;
    if (!td_der_equal(certs[2],root)) goto done;
    td_x509_status_t cert_status;
#ifdef TD_PROOF_TEST_ROOT
    if (test_root) cert_status=td_x509_test_pck(root,certs[0],certs[1],in->root_crl,in->pck_crl,now,&pck);
    else
#else
    (void)test_root;
#endif
    cert_status=td_x509_verify_pck(certs[0],certs[1],in->root_crl,in->pck_crl,now,&pck);
    status=TD_PROOF_ERR_PCK;
    if (cert_status!=TD_X509_OK) goto done;
    status=TD_PROOF_ERR_QUOTE;
    if (td_quote_check_signature_links(in->quote.data,in->quote.len,pck.point)!=TD_QUOTE_OK) goto done;
    status=TD_PROOF_ERR_COLLATERAL;
#ifdef TD_PROOF_TEST_ROOT
    if (test_root) {
        uint8_t tcb_point[65],qe_point[65];
        if (td_x509_test_signer(root,in->tcb_signer,in->root_crl,now,tcb_point)!=TD_X509_OK ||
            td_x509_test_signer(root,in->qe_signer,in->root_crl,now,qe_point)!=TD_X509_OK ||
            td_collateral_test_verify(in->tcb_info,in->qe_identity,tcb_point,qe_point,now,minimum,
                &pck,in->quote.data,in->quote.len,&collateral)!=TD_COLLATERAL_OK) goto done;
    } else
#endif
    if (td_collateral_verify(in->tcb_info,in->qe_identity,in->tcb_signer,in->qe_signer,
            in->root_crl,now,minimum,&pck,in->quote.data,in->quote.len,&collateral)!=TD_COLLATERAL_OK) goto done;
    uint64_t valid_until;
    status=TD_PROOF_ERR_TIME;
    if (!complete_deadline(root,certs,in,collateral.next_update,&valid_until) || now>=valid_until) goto done;
    /* No failure is possible after publishing the copied authenticated claims. */
    out->quote_version=quote.version; out->body_type=quote.body_type;
    out->report_len=(uint16_t)quote.report_len;
    memcpy(out->report,quote.report,quote.report_len);
    memcpy(out->fmspc,pck.fmspc,sizeof(out->fmspc));
    memcpy(out->pce_id,pck.pce_id,sizeof(out->pce_id));
    out->verified_at=now; out->valid_until=valid_until;
    out->root_crl_number=pck.root_crl_number;
    out->pck_crl_number=pck.pck_crl_number; out->collateral=collateral;
    status=TD_PROOF_OK;
done:
    memset(work,0,sizeof(*work));
    return status;
}

td_proof_status_t td_proof_verify(const td_proof_input_t *in,uint64_t now,uint32_t minimum,
    td_proof_workspace_t *work,td_proof_result_t *out)
{
    return verify((td_der_t){td_intel_root_der,td_intel_root_der_len},0,in,now,minimum,work,out);
}

#ifdef TD_PROOF_TEST_ROOT
td_proof_status_t td_proof_test_verify(td_der_t root,const td_proof_input_t *in,uint64_t now,
    uint32_t minimum,td_proof_workspace_t *work,td_proof_result_t *out)
{
    return verify(root,1,in,now,minimum,work,out);
}
#endif
