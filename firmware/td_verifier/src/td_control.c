#include "td_control.h"
#include "cc_channel_binding.h"
#include "td_der.h"
#ifdef TD_CONTROL_TEST_ROOT
#include "td_control_test.h"
#endif

static void wipe(void *p,size_t n)
{ volatile uint8_t *b=p;while(n--) *b++=0; }
static int responder_alias(const cc_responder_t *r,const void *out,size_t n)
{
    if (!r || !out) return 0;
    if (td_der_overlap((td_der_t){(const uint8_t *)r,sizeof(*r)},out,n)) return 1;
    if (r->plat && td_der_overlap((td_der_t){(const uint8_t *)r->plat,sizeof(*r->plat)},out,n)) return 1;
    return r->cert_chain && td_der_overlap((td_der_t){r->cert_chain,r->cert_chain_len},out,n);
}

td_admission_status_t td_control_begin(td_admission_t *a,const cc_responder_t *r,
    const uint8_t endpoint[97],td_admission_challenge_t *out)
{
    if (!a || !out) return TD_ADMISSION_ERR_NULL;
    if (responder_alias(r,a,sizeof(*a)) || responder_alias(r,out,sizeof(*out))) return TD_ADMISSION_ERR_ALIAS;
    uint8_t binding[CC_TD_BINDING_LEN];
    cc_status_t transport=cc_responder_td_binding(r,binding);
    /* NULL channel invokes core alias guards and fail-closed cleanup, instead
     * of duplicating its evolving writable-input protection contract here. */
    td_admission_status_t s=td_admission_begin(a,transport==CC_OK?binding:NULL,endpoint,out);
    wipe(binding,sizeof binding);
    if (s==TD_ADMISSION_ERR_ALIAS) return s;
    return transport==CC_OK?s:TD_ADMISSION_ERR_TRANSPORT;
}

static td_admission_status_t finish(td_der_t root,int test_root,td_admission_t *a,
    const cc_responder_t *r,const td_proof_input_t *proof,
    td_proof_workspace_t *work,const uint8_t signature[96])
{
    if (!a) return TD_ADMISSION_ERR_NULL;
    if (responder_alias(r,a,sizeof(*a)) || responder_alias(r,work,work?sizeof(*work):0))
        return TD_ADMISSION_ERR_ALIAS;
    uint8_t binding[CC_TD_BINDING_LEN];
    cc_status_t transport=cc_responder_td_binding(r,binding);
    td_admission_status_t s;
#ifdef TD_CONTROL_TEST_ROOT
    if (test_root) s=td_admission_test_finish(root,a,transport==CC_OK?binding:NULL,proof,work,signature);
    else
#else
    (void)root;(void)test_root;
#endif
    s=td_admission_finish(a,transport==CC_OK?binding:NULL,proof,work,signature);
    wipe(binding,sizeof binding);
    if (s==TD_ADMISSION_ERR_ALIAS) return s;
    return transport==CC_OK?s:TD_ADMISSION_ERR_TRANSPORT;
}

td_admission_status_t td_control_finish(td_admission_t *a,const cc_responder_t *r,
    const td_proof_input_t *proof,td_proof_workspace_t *work,const uint8_t signature[96])
{ return finish((td_der_t){0},0,a,r,proof,work,signature); }

#ifdef CXLTEE_OPERATOR_LAB_PROFILE
td_admission_status_t td_control_finish_lab(td_admission_t *a,const cc_responder_t *r,
    const uint8_t commit[TD_LAB_COMMIT_BYTES])
{
    if (!a) return TD_ADMISSION_ERR_NULL;
    if (responder_alias(r,a,sizeof(*a))) return TD_ADMISSION_ERR_ALIAS;
    uint8_t binding[CC_TD_BINDING_LEN];
    cc_status_t transport=cc_responder_td_binding(r,binding);
    td_admission_status_t s=td_admission_finish_lab(a,transport==CC_OK?binding:NULL,commit);
    wipe(binding,sizeof binding);
    if (s==TD_ADMISSION_ERR_ALIAS) return s;
    return transport==CC_OK?s:TD_ADMISSION_ERR_TRANSPORT;
}
#endif

static td_admission_status_t check(td_admission_t *a,const cc_responder_t *r,int pending)
{
    if (!a) return TD_ADMISSION_ERR_NULL;
    if (responder_alias(r,a,sizeof(*a))) return TD_ADMISSION_ERR_ALIAS;
    uint8_t binding[CC_TD_BINDING_LEN];
    cc_status_t transport=cc_responder_td_binding(r,binding);
    td_admission_status_t s=pending?td_admission_check_pending(a,transport==CC_OK?binding:NULL):
        td_admission_check(a,transport==CC_OK?binding:NULL);
    wipe(binding,sizeof binding);
    return transport==CC_OK?s:TD_ADMISSION_ERR_TRANSPORT;
}

td_admission_status_t td_control_check(td_admission_t *a,const cc_responder_t *r)
{ return check(a,r,0); }
td_admission_status_t td_control_check_pending(td_admission_t *a,const cc_responder_t *r)
{ return check(a,r,1); }

#ifdef TD_CONTROL_TEST_ROOT
td_admission_status_t td_control_test_finish(td_der_t root,td_admission_t *a,
    const cc_responder_t *r,const td_proof_input_t *proof,
    td_proof_workspace_t *work,const uint8_t signature[96])
{ return finish(root,1,a,r,proof,work,signature); }
#endif
