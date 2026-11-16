#include "td_lab_bootstrap.h"
#include "td_boot_ready.h"
#ifdef CXLTEE_OPERATOR_LAB_PROFILE
#include "bearssl.h"
#include <string.h>

static void wipe(void *p, size_t n) {
    volatile uint8_t *b = p;
    while (n--)
        *b++ = 0;
}
static int nonzero(const void *p, size_t n) {
    const uint8_t *b = p;
    uint8_t v = 0;
    while (n--)
        v |= *b++;
    return v != 0;
}
static int overlap(const void *a, size_t n, const void *b, size_t m) {
    uintptr_t x = (uintptr_t)a, y = (uintptr_t)b;
    return a && b && n && m && (x <= y ? y - x < n : x - y < m);
}
static uint32_t get32(const uint8_t *p) {
    return (uint32_t)p[0] | (uint32_t)p[1] << 8 | (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24;
}
static void digest(const char *domain, size_t domain_length, const uint8_t *body, size_t length,
                   uint8_t out[48]) {
    br_sha384_context hash;
    br_sha384_init(&hash);
    br_sha384_update(&hash, domain, domain_length);
    br_sha384_update(&hash, body, length);
    br_sha384_out(&hash, out);
}
void td_lab_bootstrap_close(td_lab_bootstrap_t *s) {
    if (!s)
        return;
    td_gpu_maintenance_client_close(&s->maintenance);
    td_gpu_peer_close(&s->peer);
    td_rm_client_close(&s->rm);
    td_lab_client_close(&s->enrollment);
    cc_session_close(&s->session);
    wipe(s, sizeof(*s));
}
static cc_status_t fail(td_lab_bootstrap_t *s, cc_status_t result) {
    uint32_t step = s->step;
    td_lab_bootstrap_close(s);
    s->session.state = CC_SESSION_FAILED;
    s->phase = TD_LAB_BOOTSTRAP_FAILED;
    s->step = step;
    return result;
}

/* Keep the signed-time exchange workspace out of subsequent nested phases. */
static cc_status_t __attribute__((noinline)) boot_time(const td_lab_bootstrap_policy_t *p,
                             const td_lab_bootstrap_services_t *v) {
    static const char domain[] = "CXLTEE signed boot time v1";
    uint8_t request[136], response[240], policy[48], hash[48], ready[TD_BOOT_READY_BYTES];
    size_t n = sizeof(request);
    cc_status_t result = CC_ERR_VERIFY;
    if (td_admission_policy_digest(&p->admission, policy) == TD_ADMISSION_OK) {
        td_boot_ready_encode(ready, p->runtime_sha384, policy);
        result = v->mailbox->send(v->mailbox->ctx, ready, sizeof(ready));
    }
    if (result == CC_OK)
        result = v->mailbox->receive(v->mailbox->ctx, request, &n);
    if (result == CC_OK &&
        (n != sizeof(request) || memcmp(request, "CTTIME01", 8) || !nonzero(request + 8, 32) ||
         memcmp(request + 40, p->runtime_sha384, 48) ||
         memcmp(request + 88, policy, 48)))
        result = CC_ERR_VERIFY;
    if (result == CC_OK)
        result = v->time_authorization(v->authority_context, request, response);
    if (result == CC_OK) {
        digest(domain, sizeof(domain), response, 144, hash);
        br_ec_public_key key = {BR_EC_secp384r1, (unsigned char *)p->time_authority, 97};
        if (memcmp(response, request, 136) || !nonzero(response + 136, 8) ||
            !br_ecdsa_i31_vrfy_raw(&br_ec_prime_i31, hash, 48, &key, response + 144, 96))
            result = CC_ERR_VERIFY;
    }
    if (result == CC_OK)
        result = v->mailbox->send(v->mailbox->ctx, response, sizeof(response));
    wipe(request, sizeof(request));
    wipe(response, sizeof(response));
    wipe(policy, sizeof(policy));
    wipe(hash, sizeof(hash));
    wipe(ready, sizeof(ready));
    return result;
}

/* The session ID is observed only in authenticated FPGA relay requests. It is
 * not an authorization verdict: publish it only after the encrypted HANDOFF.
 * No plaintext GPU security keys are inspected or recreated in this bridge. */
static cc_status_t gpu_exchange(void *context, const uint8_t *in, size_t n, uint8_t *out,
                                size_t *length) {
    td_lab_gpu_bridge_t *gpu = context;
    if (!in || n < CC_NV_SPDM_HEADER_BYTES || !out || !length)
        return CC_ERR_NULL;
    cc_spdm_transport_type_t kind = (cc_spdm_transport_type_t)get32(in);
    cc_nv_spdm_view_t view;
    cc_status_t result = cc_nv_spdm_parse(in, n, kind, &view);
    if (result != CC_OK)
        return result;
    if (kind != CC_SPDM_TRANSPORT_NORMAL) {
        if (view.length < 4)
            return CC_ERR_SIZE;
        uint32_t id = get32(view.payload);
        if (!id || (gpu->session_id && id != gpu->session_id))
            return CC_ERR_AUTH;
        gpu->session_id = id;
    }
    return gpu->backend(gpu->context, in, n, out, length);
}

/* Keep the admission-only endpoint/key/token workspace off the stack while
 * the nested FPGA X.509 verifier or the GPU's RM transport is executing.
 * This is also used by the TD kernel, whose RM alternate stack is 12 KiB. */
static cc_status_t __attribute__((noinline)) admit_td(td_lab_bootstrap_t *s,
                            const td_lab_bootstrap_policy_t *p,
                            const td_lab_bootstrap_services_t *v) {
    cc_status_t result = CC_OK;
    cc_ecdhe_keypair_t endpoint = {0};
    uint8_t entropy[48] = {0}, public_key[97] = {4}, token[304] = {0}, hash[48] = {0};
    td_lab_client_challenge_t challenge = {0};
    if (result == CC_OK) {
        s->step = TD_LAB_STEP_ADMISSION;
        result = v->platform->random(v->platform->ctx, entropy, sizeof(entropy));
    }
    if (result == CC_OK)
        result = cc_ecdhe_generate(&endpoint, entropy, sizeof(entropy));
    wipe(entropy, sizeof(entropy));
    if (result == CC_OK) {
        memcpy(public_key + 1, endpoint.pub, sizeof(endpoint.pub));
        result = td_lab_client_init(&s->enrollment, &s->session, &p->admission, p->runtime_sha384,
                                    public_key, v->mailbox->rm_exchange, v->mailbox->ctx,
                                    v->admission_clock, v->clock_context);
    }
    if (result == CC_OK)
        result = td_lab_client_begin(&s->enrollment, &challenge);
    if (result == CC_OK)
        result = v->td_authorization(v->authority_context, &challenge, token);
    if (result == CC_OK) {
        static const char domain[] = "CXLTEE operator lab authorization v1";
        digest(domain, sizeof(domain), token, 112, hash);
        br_ec_public_key key = {BR_EC_secp384r1, (unsigned char *)td_lab_operator_public_key, 97};
        if (!br_ecdsa_i31_vrfy_raw(&br_ec_prime_i31, hash, 48, &key, token + 112, 96))
            result = CC_ERR_VERIFY;
    }
    if (result == CC_OK) {
        static const char domain[] = "CXLTEE operator lab endpoint v1";
        digest(domain, sizeof(domain), token, 208, hash);
        br_ec_private_key key = {BR_EC_secp384r1, endpoint.priv, sizeof(endpoint.priv)};
        if (br_ecdsa_i31_sign_raw(&br_ec_prime_i31, &br_sha384_vtable, hash, &key, token + 208) !=
            96)
            result = CC_ERR_INTERNAL;
    }
    cc_ecdhe_wipe(&endpoint);
    wipe(hash, sizeof(hash));
    wipe(public_key, sizeof(public_key));
    if (result == CC_OK)
        result = td_lab_client_commit(&s->enrollment, token, sizeof(token));
    wipe(token, sizeof(token));
    wipe(&challenge, sizeof(challenge));
    if (result == CC_OK)
        result = td_lab_client_release(&s->enrollment);
    return result;
}

static cc_status_t validate_context(td_lab_bootstrap_t *s,
                                    const td_lab_bootstrap_policy_t *p,
                                    const td_lab_bootstrap_services_t *v) {
    if (!s || !p || !v)
        return CC_ERR_NULL;
    if (overlap(s, sizeof(*s), p, sizeof(*p)) || overlap(s, sizeof(*s), v, sizeof(*v)))
        return CC_ERR_UNSUPPORTED;
    if (!v->platform || !v->mailbox) return CC_ERR_NULL;
    const void *borrowed[] = {p->device.root_der, v->platform, v->mailbox,
        v->platform->ctx, v->mailbox->ctx, v->clock_context,
        v->authority_context, td_lab_operator_public_key};
    const size_t sizes[] = {p->device.root_der_length, sizeof(*v->platform),
        sizeof(*v->mailbox), 1, 1, 1, 1, 97};
    for (unsigned i = 0; i < sizeof(sizes) / sizeof(sizes[0]); ++i)
        if (overlap(s, sizeof(*s), borrowed[i], sizes[i]))
            return CC_ERR_UNSUPPORTED;
    return CC_OK;
}

cc_status_t td_lab_bootstrap_prepare(td_lab_bootstrap_t *s,
                                     const td_lab_bootstrap_policy_t *p,
                                     const td_lab_bootstrap_services_t *v) {
    cc_status_t result = validate_context(s, p, v);
    if (result != CC_OK) return result;
    if (nonzero(s, sizeof(*s))) return CC_ERR_STATE;
    if (!v->mailbox->receive || !v->mailbox->send || !v->mailbox->rm_exchange ||
        !v->mailbox->max_records || !v->certificate_clock || !v->admission_clock ||
        !v->time_authorization || !v->td_authorization || !v->platform->random ||
        p->admission.version != TD_LAB_POLICY_VERSION || !nonzero(p->runtime_sha384, 48) ||
        p->time_authority[0] != 4)
        return fail(s, CC_ERR_VERIFY);
    s->phase = TD_LAB_BOOTSTRAP_OPENING;
    s->step = TD_LAB_STEP_TIME;
    result = boot_time(p, v);
    if (result == CC_OK) {
        s->step = TD_LAB_STEP_IDENTITY;
        result = td_fpga_client_open(&s->session, v->platform, &p->device, v->certificate_clock,
                                     v->clock_context);
    }
    if (result != CC_OK) return fail(s, result);
    s->prepared_policy = p;
    s->prepared_services = v;
    s->phase = TD_LAB_BOOTSTRAP_PREPARED;
    return CC_OK;
}

static cc_status_t bootstrap_open(td_lab_bootstrap_t *s, const td_lab_bootstrap_policy_t *p,
                                  const td_lab_bootstrap_services_t *v,
                                  cc_plat_send_recv_fn backend, void *gpu_context,
                                  uint32_t *session_id,int boot) {
    if (!backend || !session_id) return CC_ERR_NULL;
    cc_status_t result = validate_context(s, p, v);
    if (result != CC_OK) return result;
    const void *borrowed[] = {s, p, v, p->device.root_der, v->platform, v->mailbox,
        v->platform->ctx, v->mailbox->ctx, v->clock_context, v->authority_context,
        gpu_context, td_lab_operator_public_key};
    const size_t sizes[] = {sizeof(*s), sizeof(*p), sizeof(*v), p->device.root_der_length,
        sizeof(*v->platform), sizeof(*v->mailbox), 1, 1, 1, 1, 1, 97};
    for (unsigned i = 0; i < sizeof(sizes) / sizeof(sizes[0]); ++i)
        if (overlap(session_id, sizeof(*session_id), borrowed[i], sizes[i]))
            return CC_ERR_UNSUPPORTED;
    if (overlap(s, sizeof(*s), gpu_context, 1)) return CC_ERR_UNSUPPORTED;
    *session_id = 0;
    if (s->phase != TD_LAB_BOOTSTRAP_PREPARED) {
        result = td_lab_bootstrap_prepare(s, p, v);
        if (result != CC_OK) return result;
    }
    if (s->prepared_policy != p || s->prepared_services != v ||
        s->session.state != CC_SESSION_ESTABLISHED || !s->session.peer_authenticated)
        return fail(s, CC_ERR_VERIFY);
    s->prepared_policy = NULL;
    s->prepared_services = NULL;
    s->phase = TD_LAB_BOOTSTRAP_OPENING;
    if (result == CC_OK)
        result = admit_td(s, p, v);
    s->gpu.backend = backend;
    s->gpu.context = gpu_context;
    if (result == CC_OK) {
        s->step = TD_LAB_STEP_GPU;
        result = td_gpu_peer_init(&s->peer, &s->session, gpu_exchange, &s->gpu);
    }
    if (result == CC_OK)
        result = (boot?td_gpu_bootstrap_run_boot:td_gpu_bootstrap_run)(
            &s->peer, &s->rm, v->mailbox, s->rx, s->tx);
    if (result == CC_OK && !s->gpu.session_id)
        result = CC_ERR_VERIFY;
    if (result == CC_OK) {
        s->step = TD_LAB_STEP_MAINTENANCE;
        result = td_gpu_maintenance_client_init(&s->maintenance, &s->rm, &s->peer, v->mailbox,
                                                gpu_exchange, &s->gpu, s->tx, s->rx);
    }
    if (result != CC_OK)
        return fail(s, result);
    s->phase = boot?TD_LAB_BOOTSTRAP_BOOT_KEYS:TD_LAB_BOOTSTRAP_READY;
    *session_id = s->gpu.session_id;
    return CC_OK;
}
cc_status_t td_lab_bootstrap_open(td_lab_bootstrap_t *s,const td_lab_bootstrap_policy_t *p,
    const td_lab_bootstrap_services_t *v,cc_plat_send_recv_fn fn,void *ctx,uint32_t *id)
{return bootstrap_open(s,p,v,fn,ctx,id,0);}
cc_status_t td_lab_bootstrap_open_boot(td_lab_bootstrap_t *s,const td_lab_bootstrap_policy_t *p,
    const td_lab_bootstrap_services_t *v,cc_plat_send_recv_fn fn,void *ctx,uint32_t *id)
{return bootstrap_open(s,p,v,fn,ctx,id,1);}
cc_status_t td_lab_bootstrap_authorize(td_lab_bootstrap_t *s)
{
    if(!s)return CC_ERR_NULL;
    if(s->phase!=TD_LAB_BOOTSTRAP_BOOT_KEYS)return CC_ERR_STATE;
    uint8_t receipt[TD_GPU_AUTH_RECEIPT_BYTES]={0};size_t n=sizeof receipt;
    cc_status_t result=td_gpu_maintenance_call(&s->maintenance,TD_GPU_MAINT_AUTHORIZE,
        NULL,0,receipt,&n);
    if(result==CC_OK && (n!=sizeof receipt || memcmp(receipt,TD_GPU_AUTH_RECEIPT,sizeof receipt)))
        result=CC_ERR_AUTH;
    wipe(receipt,sizeof receipt);
    if(result!=CC_OK)return fail(s,result);
    s->phase=TD_LAB_BOOTSTRAP_READY;return CC_OK;
}
#endif
