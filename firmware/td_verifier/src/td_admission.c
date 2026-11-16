#include "td_admission.h"
#include "td_der.h"
#include "td_lab_admission.h"
#include "bearssl.h"
#include <string.h>
#ifdef TD_ADMISSION_TEST_ROOT
#include "td_admission_test.h"
#endif

extern const uint8_t td_intel_root_der[];
extern const size_t td_intel_root_der_len;

#define MAGIC UINT32_C(0x54444131)
enum { READY=1,PENDING,VERIFYING,AUTHORIZED };
static void wipe(void *p,size_t n)
{ volatile uint8_t *b=p; while (n--) *b++=0; }
static int nonzero(const uint8_t *p,size_t n)
{ uint8_t v=0; for (size_t i=0;i<n;++i) v|=p[i]; return v!=0; }
static uint64_t le64(const uint8_t *p)
{ uint64_t n=0; for (unsigned i=0;i<8;++i) n|=(uint64_t)p[i]<<(8*i); return n; }
static void put(uint8_t *p,uint64_t n,unsigned bytes)
{ for (unsigned i=0;i<bytes;++i) p[i]=(uint8_t)(n>>(8*i)); }
static int overlaps(const void *a,size_t n,const void *b,size_t m)
{ return a && b && td_der_overlap((td_der_t){a,n},b,m); }
static int policy_valid(const td_admission_policy_t *p)
{
    /* Only known non-debug/non-migration, non-profiling feature bits are supported.
     * LASS27, SEPT_VE_DISABLE28, PKS30, KL31 still require exact policy equality. */
    const uint64_t supported=UINT64_C(0xd8000000);
    if (!p || p->reserved || !p->epoch || !p->challenge_ticks ||
        !p->lease_ticks || (le64(p->tdinfo)&~supported) ||
        !nonzero(p->tdinfo+16,48)) return 0;
#ifdef CXLTEE_OPERATOR_LAB_PROFILE
    if (p->version==TD_LAB_POLICY_VERSION)
        return !p->minimum_evaluation && !p->quote_versions;
#endif
    return p->version==1 && p->minimum_evaluation && p->quote_versions &&
        !(p->quote_versions&~UINT32_C(0x30)) && !p->reserved && p->epoch &&
        p->challenge_ticks && p->lease_ticks && !(le64(p->tdinfo)&~supported) &&
        nonzero(p->tdinfo+16,48);
}

td_admission_status_t td_admission_policy_digest(const td_admission_policy_t *p,uint8_t out[48])
{
    static const char label[]="CXLTEE TD policy v1";
    if (!out) return TD_ADMISSION_ERR_NULL;
    if (overlaps(p,sizeof(*p),out,48)) return TD_ADMISSION_ERR_ALIAS;
    memset(out,0,48);
    if (!p) return TD_ADMISSION_ERR_NULL;
    if (!policy_valid(p)) return TD_ADMISSION_ERR_POLICY;
    uint8_t header[40];
    put(header,p->version,4);put(header+4,p->minimum_evaluation,4);
    put(header+8,p->quote_versions,4);put(header+12,0,4);
    put(header+16,p->epoch,8);put(header+24,p->challenge_ticks,8);put(header+32,p->lease_ticks,8);
    br_sha384_context h;br_sha384_init(&h);
#ifdef CXLTEE_OPERATOR_LAB_PROFILE
    static const char lab_label[]="CXLTEE operator lab policy v1";
    if (p->version==TD_LAB_POLICY_VERSION)
        br_sha384_update(&h,lab_label,sizeof(lab_label));
    else
#endif
        br_sha384_update(&h,label,sizeof(label));
    br_sha384_update(&h,header,sizeof(header));
    br_sha384_update(&h,p->tdinfo,sizeof(p->tdinfo));br_sha384_out(&h,out);
    return TD_ADMISSION_OK;
}

td_admission_status_t td_admission_reportdata(const uint8_t policy[48],const uint8_t identity[48],
    const uint8_t channel[48],const uint8_t nonce[32],uint64_t generation,
    const uint8_t endpoint[97],uint8_t out[64])
{
    static const char label[]="CXLTEE TD channel quote v1";
    if (!out) return TD_ADMISSION_ERR_NULL;
    const td_der_t all[]={{policy,48},{identity,48},{channel,48},{nonce,32},{endpoint,97}};
    for (unsigned i=0;i<5;++i) if (overlaps(all[i].data,all[i].len,out,64)) return TD_ADMISSION_ERR_ALIAS;
    memset(out,0,64);
    for (unsigned i=0;i<5;++i) if (!all[i].data) return TD_ADMISSION_ERR_NULL;
    if (!generation || endpoint[0]!=4) return TD_ADMISSION_ERR_BINDING;
    uint8_t gen[8];put(gen,generation,8);
    br_sha512_context h;br_sha512_init(&h);br_sha512_update(&h,label,sizeof(label));
    for (unsigned i=0;i<4;++i) br_sha512_update(&h,all[i].data,all[i].len);
    br_sha512_update(&h,gen,sizeof(gen));br_sha512_update(&h,endpoint,97);br_sha512_out(&h,out);
    return TD_ADMISSION_OK;
}

td_admission_status_t td_admission_possession_digest(const uint8_t reportdata[64],td_der_t quote,uint8_t out[48])
{
    static const char label[]="CXLTEE TD endpoint possession v1";
    if (!out) return TD_ADMISSION_ERR_NULL;
    if (overlaps(reportdata,64,out,48) || overlaps(quote.data,quote.len,out,48)) return TD_ADMISSION_ERR_ALIAS;
    memset(out,0,48);
    if (!reportdata || !quote.data) return TD_ADMISSION_ERR_NULL;
    if (!quote.len || quote.len>TD_QUOTE_MAX_BYTES) return TD_ADMISSION_ERR_PROOF;
    uint8_t digest[48];br_sha384_context h;
    br_sha384_init(&h);br_sha384_update(&h,quote.data,quote.len);br_sha384_out(&h,digest);
    br_sha384_init(&h);br_sha384_update(&h,label,sizeof(label));
    br_sha384_update(&h,reportdata,64);br_sha384_update(&h,digest,48);br_sha384_out(&h,out);
    return TD_ADMISSION_OK;
}

void td_admission_close(td_admission_t *a) { if (a) wipe(a,sizeof(*a)); }
void td_admission_revoke(td_admission_t *a)
{
    if (!a) return;
    if (a->magic!=MAGIC) { td_admission_close(a);return; }
    wipe(a->channel,sizeof(a->channel));wipe(a->endpoint,sizeof(a->endpoint));
    wipe(a->nonce,sizeof(a->nonce));wipe(a->reportdata,sizeof(a->reportdata));
    a->issued_unix=a->issued_ticks=a->deadline_ticks=a->valid_until=0;a->state=READY;
}

static int initialized(const td_admission_t *a)
{
    return a->magic==MAGIC && a->state>=READY && a->state<=AUTHORIZED &&
        (a->services.clock || a->services.clock_window) && a->services.random;
}
static td_admission_status_t sample_clock(td_admission_t *a,uint64_t *wall,uint64_t *ticks)
{
    *wall=*ticks=0;uint64_t upper=0;
    int ok;
    if(a->services.clock_window)
        ok=a->services.clock_window(a->services.ctx,wall,&upper,ticks);
    else {ok=a->services.clock(a->services.ctx,wall,ticks);upper=*wall;}
    if (!ok || !*wall || upper<*wall || upper<a->last_unix_upper ||
        *wall<a->last_unix || *ticks<a->last_ticks) return TD_ADMISSION_ERR_CLOCK;
    a->last_unix=*wall;a->last_unix_upper=upper;a->last_ticks=*ticks;return TD_ADMISSION_OK;
}
static int valid_point(const uint8_t point[97])
{
    if (point[0]!=4) return 0;
    uint8_t copy[97],one=1;memcpy(copy,point,sizeof(copy));
    return br_ec_prime_i31.mul(copy,sizeof(copy),&one,1,BR_EC_secp384r1)!=0;
}

td_admission_status_t td_admission_init(td_admission_t *a,const td_admission_policy_t *p,
    const td_admission_services_t *services,const uint8_t identity[48])
{
    if (!a) return TD_ADMISSION_ERR_NULL;
    if (overlaps(p,sizeof(*p),a,sizeof(*a)) || overlaps(services,sizeof(*services),a,sizeof(*a)) ||
        overlaps(identity,48,a,sizeof(*a))) return TD_ADMISSION_ERR_ALIAS;
    td_admission_close(a);
    if (!p || !services || !identity || (!services->clock && !services->clock_window) || !services->random) return TD_ADMISSION_ERR_NULL;
    uint8_t digest[48];
    td_admission_status_t s=td_admission_policy_digest(p,digest);
    if (s!=TD_ADMISSION_OK) return s;
    if (!nonzero(identity,48)) return TD_ADMISSION_ERR_BINDING;
    a->policy=*p;a->services=*services;memcpy(a->policy_digest,digest,48);
    memcpy(a->fpga_identity,identity,48);a->magic=MAGIC;a->state=READY;return TD_ADMISSION_OK;
}

td_admission_status_t td_admission_begin(td_admission_t *a,const uint8_t channel[48],
    const uint8_t endpoint[97],td_admission_challenge_t *out)
{
    if (!a || !out) return TD_ADMISSION_ERR_NULL;
    if (overlaps(a,sizeof(*a),out,sizeof(*out)) || overlaps(channel,48,a,sizeof(*a)) ||
        overlaps(endpoint,97,a,sizeof(*a)) || overlaps(channel,48,out,sizeof(*out)) ||
        overlaps(endpoint,97,out,sizeof(*out))) return TD_ADMISSION_ERR_ALIAS;
    memset(out,0,sizeof(*out));
    if (!initialized(a)) { td_admission_close(a);return TD_ADMISSION_ERR_STATE; }
    td_admission_revoke(a);
    td_admission_status_t s=TD_ADMISSION_ERR_NULL;
    if (!channel || !endpoint) return s;
    if (!nonzero(channel,48) || !valid_point(endpoint)) return TD_ADMISSION_ERR_BINDING;
    if (a->generation==UINT64_MAX) return TD_ADMISSION_ERR_OVERFLOW;
    uint64_t wall,ticks;
    s=sample_clock(a,&wall,&ticks);if (s!=TD_ADMISSION_OK) return s;
    if (ticks>UINT64_MAX-a->policy.challenge_ticks) return TD_ADMISSION_ERR_OVERFLOW;
    ++a->generation;
    if (!a->services.random(a->services.ctx,a->nonce,sizeof(a->nonce)) || !nonzero(a->nonce,sizeof(a->nonce))) {
        td_admission_revoke(a);return TD_ADMISSION_ERR_RANDOM;
    }
    memcpy(a->channel,channel,48);memcpy(a->endpoint,endpoint,97);
    s=td_admission_reportdata(a->policy_digest,a->fpga_identity,a->channel,a->nonce,a->generation,a->endpoint,a->reportdata);
    if (s!=TD_ADMISSION_OK) { td_admission_revoke(a);return s; }
    a->issued_unix=wall;a->issued_ticks=ticks;a->deadline_ticks=ticks+a->policy.challenge_ticks;a->state=PENDING;
    out->generation=a->generation;memcpy(out->nonce,a->nonce,32);
    memcpy(out->policy_digest,a->policy_digest,48);memcpy(out->fpga_identity,a->fpga_identity,48);
    memcpy(out->reportdata,a->reportdata,64);return TD_ADMISSION_OK;
}

static int finish_alias(td_admission_t *a,const uint8_t channel[48],const td_proof_input_t *in,
    td_proof_workspace_t *work,const uint8_t signature[96],td_der_t root)
{
    if (overlaps(a,sizeof(*a),work,work?sizeof(*work):0)) return 1;
    td_der_t fixed[]={{channel,48},{signature,96},{(const uint8_t *)in,in?sizeof(*in):0},root};
    for (unsigned i=0;i<4;++i)
        if (overlaps(fixed[i].data,fixed[i].len,a,sizeof(*a)) ||
            overlaps(fixed[i].data,fixed[i].len,work,work?sizeof(*work):0)) return 1;
    if (in) {
        const td_der_t blobs[]={in->quote,in->root_crl,in->pck_crl,in->tcb_info,in->qe_identity,in->tcb_signer,in->qe_signer};
        for (unsigned i=0;i<7;++i)
            if (overlaps(blobs[i].data,blobs[i].len,a,sizeof(*a)) ||
                overlaps(blobs[i].data,blobs[i].len,work,work?sizeof(*work):0)) return 1;
    }
    return 0;
}

static td_admission_status_t finish(td_admission_t *a,const uint8_t channel[48],
    const td_proof_input_t *in,td_proof_workspace_t *work,const uint8_t signature[96],td_der_t root,int test_root)
{
    if (!a) return TD_ADMISSION_ERR_NULL;
    if (finish_alias(a,channel,in,work,signature,root)) return TD_ADMISSION_ERR_ALIAS;
    td_admission_status_t s=TD_ADMISSION_ERR_STATE;
    td_proof_result_t proof={0};uint64_t wall,ticks;
    if (!initialized(a)) { td_admission_close(a);goto failed; }
    if (a->state!=PENDING) goto failed;
    a->state=VERIFYING; /* Consume even a malformed non-alias attempt. */
    s=TD_ADMISSION_ERR_POLICY;if (a->policy.version!=1) goto failed;
    s=TD_ADMISSION_ERR_NULL;if (!channel || !in || !work || !signature) goto failed;
    s=sample_clock(a,&wall,&ticks);if (s!=TD_ADMISSION_OK) goto failed;
    s=TD_ADMISSION_ERR_BINDING;if (memcmp(channel,a->channel,48)) goto failed;
    s=TD_ADMISSION_ERR_TIMEOUT;if (ticks>=a->deadline_ticks) goto failed;
    td_proof_status_t verified;
#ifdef TD_ADMISSION_TEST_ROOT
    if (test_root) verified=td_proof_test_verify(root,in,wall,a->policy.minimum_evaluation,work,&proof);
    else
#else
    (void)test_root;(void)root;
#endif
    verified=td_proof_verify(in,wall,a->policy.minimum_evaluation,work,&proof);
    s=TD_ADMISSION_ERR_PROOF;if (verified!=TD_PROOF_OK) goto failed;
    s=TD_ADMISSION_ERR_MEASUREMENT;
    if (!(a->policy.quote_versions&(UINT32_C(1)<<proof.quote_version)) ||
        memcmp(proof.report+120,a->policy.tdinfo,400) ||
        (proof.body_type==3 && nonzero(proof.report+600,48))) goto failed;
    s=TD_ADMISSION_ERR_BINDING;if (memcmp(proof.report+520,a->reportdata,64)) goto failed;
    uint8_t digest[48];
    s=td_admission_possession_digest(a->reportdata,in->quote,digest);if (s!=TD_ADMISSION_OK) goto failed;
    br_ec_public_key endpoint={BR_EC_secp384r1,a->endpoint,sizeof(a->endpoint)};
    s=TD_ADMISSION_ERR_POSSESSION;
    if (!br_ecdsa_i31_vrfy_raw(&br_ec_prime_i31,digest,sizeof(digest),&endpoint,signature,96)) goto failed;
    s=sample_clock(a,&wall,&ticks);if (s!=TD_ADMISSION_OK) goto failed;
    s=TD_ADMISSION_ERR_TIMEOUT;if (ticks>=a->deadline_ticks || a->last_unix_upper>=proof.valid_until) goto failed;
    s=TD_ADMISSION_ERR_OVERFLOW;if (ticks>UINT64_MAX-a->policy.lease_ticks) goto failed;
    a->valid_until=proof.valid_until;a->deadline_ticks=ticks+a->policy.lease_ticks;a->state=AUTHORIZED;
    wipe(a->nonce,sizeof(a->nonce));wipe(a->reportdata,sizeof(a->reportdata));wipe(&proof,sizeof(proof));
    return TD_ADMISSION_OK;
failed:
    td_admission_revoke(a);if (work) wipe(work,sizeof(*work));wipe(&proof,sizeof(proof));return s;
}

td_admission_status_t td_admission_finish(td_admission_t *a,const uint8_t channel[48],
    const td_proof_input_t *in,td_proof_workspace_t *work,const uint8_t signature[96])
{
    /* The implicit production anchor is immutable input too. Reject overlap
     * before mutating state or wiping a caller-supplied workspace on failure. */
    return finish(a,channel,in,work,signature,
        (td_der_t){td_intel_root_der,td_intel_root_der_len},0);
}

#ifdef CXLTEE_OPERATOR_LAB_PROFILE
td_admission_status_t td_admission_finish_lab(td_admission_t *a,
    const uint8_t channel[48],const uint8_t commit[TD_LAB_COMMIT_BYTES])
{
    static const char authorization_domain[]="CXLTEE operator lab authorization v1";
    static const char possession_domain[]="CXLTEE operator lab endpoint v1";
    if (!a) return TD_ADMISSION_ERR_NULL;
    if (overlaps(channel,48,a,sizeof(*a)) ||
        overlaps(commit,TD_LAB_COMMIT_BYTES,a,sizeof(*a)) ||
        overlaps(td_lab_operator_public_key,97,a,sizeof(*a)))
        return TD_ADMISSION_ERR_ALIAS;
    td_admission_status_t s=TD_ADMISSION_ERR_STATE;
    uint64_t wall,ticks;
    uint8_t digest[48]={0};
    if (!initialized(a)) { td_admission_close(a);return s; }
    if (a->state!=PENDING) goto failed;
    a->state=VERIFYING;
    s=TD_ADMISSION_ERR_POLICY;
    if (a->policy.version!=TD_LAB_POLICY_VERSION ||
        !valid_point(td_lab_operator_public_key)) goto failed;
    s=TD_ADMISSION_ERR_NULL;if (!channel || !commit) goto failed;
    s=sample_clock(a,&wall,&ticks);if (s!=TD_ADMISSION_OK) goto failed;
    s=TD_ADMISSION_ERR_TIMEOUT;if (ticks>=a->deadline_ticks) goto failed;
    s=TD_ADMISSION_ERR_BINDING;
    if (memcmp(channel,a->channel,48) || memcmp(commit,"CTLAB001",8) ||
        le64(commit+8)!=a->generation || memcmp(commit+16,a->reportdata,64) ||
        le64(commit+96)!=a->policy.epoch || nonzero(commit+104,8)) goto failed;
    uint64_t before=le64(commit+80),after=le64(commit+88);
    s=TD_ADMISSION_ERR_TIMEOUT;
    if (!before || after<=before || after-before>TD_LAB_MAX_VALIDITY_SECONDS ||
        wall<before || a->last_unix_upper>=after) goto failed;
    br_sha384_context h;br_sha384_init(&h);
    br_sha384_update(&h,authorization_domain,sizeof authorization_domain);
    br_sha384_update(&h,commit,TD_LAB_BODY_BYTES);br_sha384_out(&h,digest);
    br_ec_public_key root={BR_EC_secp384r1,(unsigned char *)td_lab_operator_public_key,97};
    s=TD_ADMISSION_ERR_PROOF;
    if (!br_ecdsa_i31_vrfy_raw(&br_ec_prime_i31,digest,48,&root,
                              commit+TD_LAB_BODY_BYTES,96)) goto failed;
    br_sha384_init(&h);br_sha384_update(&h,possession_domain,sizeof possession_domain);
    br_sha384_update(&h,commit,TD_LAB_AUTHORIZATION_BYTES);br_sha384_out(&h,digest);
    br_ec_public_key endpoint={BR_EC_secp384r1,a->endpoint,sizeof a->endpoint};
    s=TD_ADMISSION_ERR_POSSESSION;
    if (!br_ecdsa_i31_vrfy_raw(&br_ec_prime_i31,digest,48,&endpoint,
                              commit+TD_LAB_AUTHORIZATION_BYTES,96)) goto failed;
    s=sample_clock(a,&wall,&ticks);if (s!=TD_ADMISSION_OK) goto failed;
    s=TD_ADMISSION_ERR_TIMEOUT;
    if (ticks>=a->deadline_ticks || wall<before || a->last_unix_upper>=after) goto failed;
    s=TD_ADMISSION_ERR_OVERFLOW;if (ticks>UINT64_MAX-a->policy.lease_ticks) goto failed;
    a->valid_until=after;a->deadline_ticks=ticks+a->policy.lease_ticks;
    a->state=AUTHORIZED;
    wipe(a->nonce,sizeof a->nonce);wipe(a->reportdata,sizeof a->reportdata);
    wipe(digest,sizeof digest);return TD_ADMISSION_OK;
failed:
    wipe(digest,sizeof digest);td_admission_revoke(a);return s;
}
#endif

static td_admission_status_t check_state(td_admission_t *a,const uint8_t channel[48],unsigned expected)
{
    if (!a) return TD_ADMISSION_ERR_NULL;
    if (overlaps(channel,48,a,sizeof(*a))) return TD_ADMISSION_ERR_ALIAS;
    td_admission_status_t s=TD_ADMISSION_ERR_STATE;uint64_t wall,ticks;
    if (!initialized(a)) { td_admission_close(a);return s; }
    if (a->state!=expected) goto failed;
    s=TD_ADMISSION_ERR_NULL;if (!channel) goto failed;
    s=TD_ADMISSION_ERR_BINDING;if (memcmp(channel,a->channel,48)) goto failed;
    s=sample_clock(a,&wall,&ticks);if (s!=TD_ADMISSION_OK) goto failed;
    s=TD_ADMISSION_ERR_TIMEOUT;
    if (ticks>=a->deadline_ticks || (expected==AUTHORIZED && a->last_unix_upper>=a->valid_until)) goto failed;
    return TD_ADMISSION_OK;
failed:
    td_admission_revoke(a);return s;
}

td_admission_status_t td_admission_check(td_admission_t *a,const uint8_t channel[48])
{ return check_state(a,channel,AUTHORIZED); }
td_admission_status_t td_admission_check_pending(td_admission_t *a,const uint8_t channel[48])
{ return check_state(a,channel,PENDING); }

#ifdef TD_ADMISSION_TEST_ROOT
td_admission_status_t td_admission_test_finish(td_der_t root,td_admission_t *a,const uint8_t channel[48],
    const td_proof_input_t *in,td_proof_workspace_t *work,const uint8_t signature[96])
{ return finish(a,channel,in,work,signature,root,1); }
#endif
