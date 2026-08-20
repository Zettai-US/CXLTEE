/* cc_spdm_transcript.c — running SPDM transcript hash (see cc_spdm_transcript.h). */
#include "cc_spdm_transcript.h"
#include "bearssl_hash.h"

/* The opaque storage in the header must actually fit the backend context. */
_Static_assert(sizeof(br_hash_compat_context) <= sizeof(uint64_t) * CC_TRANSCRIPT_CTX_WORDS,
               "CC_TRANSCRIPT_CTX_WORDS too small for br_hash_compat_context");

static const br_hash_class *hash_vtable(cc_hash_t h)
{
    switch (h) {
    case CC_HASH_SHA256: return &br_sha256_vtable;
    case CC_HASH_SHA384: return &br_sha384_vtable;
    default:             return NULL;
    }
}

static br_hash_compat_context *ctx_of(cc_spdm_transcript_t *t)
{
    return (br_hash_compat_context *)(void *)t->opaque;
}
static const br_hash_compat_context *ctx_of_const(const cc_spdm_transcript_t *t)
{
    return (const br_hash_compat_context *)(const void *)t->opaque;
}

cc_status_t cc_transcript_init(cc_spdm_transcript_t *t, cc_hash_t hash)
{
    const br_hash_class *vt = hash_vtable(hash);
    if (t == NULL) return CC_ERR_NULL;
    if (vt == NULL) return CC_ERR_UNSUPPORTED;

    for (size_t i = 0; i < CC_TRANSCRIPT_CTX_WORDS; i++) t->opaque[i] = 0;
    t->hash = hash;
    vt->init(&ctx_of(t)->vtable);
    t->started = 1;
    return CC_OK;
}

cc_status_t cc_transcript_append(cc_spdm_transcript_t *t,
                                 const uint8_t *data, size_t len)
{
    if (t == NULL) return CC_ERR_NULL;
    if (!t->started) return CC_ERR_INTERNAL;
    if (data == NULL && len) return CC_ERR_NULL;
    if (len == 0) return CC_OK;                    /* appending nothing is legal */

    br_hash_compat_context *c = ctx_of(t);
    c->vtable->update(&c->vtable, data, len);
    return CC_OK;
}

cc_status_t cc_transcript_append_cert_chain(cc_spdm_transcript_t *t,
                                            const uint8_t *cert_chain, size_t len)
{
    if (t == NULL || cert_chain == NULL) return CC_ERR_NULL;
    if (len == 0) return CC_ERR_SIZE;

    uint8_t digest[CC_HASH_MAX_SIZE];
    cc_status_t st = cc_hash(t->hash, cert_chain, len, digest);
    if (st != CC_OK) return st;
    st = cc_transcript_append(t, digest, cc_hash_size(t->hash));

    for (size_t i = 0; i < sizeof(digest); i++) ((volatile uint8_t *)digest)[i] = 0;
    return st;
}

cc_status_t cc_transcript_hash(const cc_spdm_transcript_t *t, uint8_t *out)
{
    if (t == NULL || out == NULL) return CC_ERR_NULL;
    if (!t->started) return CC_ERR_INTERNAL;

    /* BearSSL's out() takes a const context and leaves it usable, so a
     * snapshot costs nothing and the transcript continues afterwards. */
    const br_hash_compat_context *c = ctx_of_const(t);
    c->vtable->out(&c->vtable, out);
    return CC_OK;
}

void cc_transcript_wipe(cc_spdm_transcript_t *t)
{
    if (t == NULL) return;
    volatile uint8_t *p = (volatile uint8_t *)t;
    for (size_t i = 0; i < sizeof(*t); i++) p[i] = 0;
}
