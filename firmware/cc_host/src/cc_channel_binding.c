#include "cc_channel_binding.h"

static void wipe(void *p,size_t n)
{ volatile uint8_t *b=p;while(n--) *b++=0; }
static void copy(uint8_t *d,const uint8_t *s,size_t n)
{ while(n--) *d++=*s++; }
static int overlap(const void *a,size_t n,const void *b,size_t m)
{
    if (!a || !b || !n || !m) return 0;
    uintptr_t x=(uintptr_t)a,y=(uintptr_t)b;
    return x<=y?y-x<n:x-y<m;
}
static int nonzero(const uint8_t *p,size_t n)
{ uint8_t v=0;while(n--) v|=*p++;return v!=0; }
static void put(uint8_t *out,uint32_t value,unsigned n)
{ for(unsigned i=0;i<n;++i)out[i]=(uint8_t)(value>>(8*i)); }

static cc_status_t prepare(const void *object,size_t size,const cc_platform_t *plat,
    const uint8_t *chain,size_t chain_len,uint8_t *out)
{
    if (!out) return CC_ERR_NULL;
    if (overlap(object,size,out,48) || overlap(plat,sizeof(*plat),out,48) ||
        overlap(chain,chain_len,out,48)) return CC_ERR_UNSUPPORTED;
    wipe(out,48);
    return object?CC_OK:CC_ERR_NULL;
}

static cc_status_t derive(cc_hash_t hash,size_t hash_len,uint16_t version,
    const cc_spdm_secrets_t *secrets,const cc_spdm_transcript_t *transcript,
    uint32_t session_id,const cc_spdm_record_ctx_t *records,uint8_t out[48])
{
    static const char label[]="CXLTEE TD SPDM binding v1";
    if (hash!=CC_HASH_SHA384 || hash_len!=48 || version!=CC_SPDM_VERSION_11 ||
        secrets->hash!=hash || secrets->version!=version ||
        transcript->hash!=hash || transcript->started!=1 ||
        !session_id || records->session_id!=session_id || records->seq_hdr_len!=0)
        return CC_ERR_UNSUPPORTED;
    uint8_t exporter[48]={0},th2[48]={0};
    uint8_t info[sizeof(label)+2+2+4+4+48]={0};
    cc_status_t s=cc_spdm_export_master_key(secrets,exporter,sizeof exporter);
    if (s==CC_OK && !nonzero(exporter,sizeof exporter)) s=CC_ERR_WEAK_KEY;
    if (s==CC_OK) s=cc_transcript_hash(transcript,th2);
    if (s==CC_OK) {
        copy(info,(const uint8_t *)label,sizeof label);
        size_t n=sizeof label;
        put(info+n,48,2);n+=2;put(info+n,version,2);n+=2;
        put(info+n,CC_SPDM_HASH_SHA_384,4);n+=4;put(info+n,session_id,4);n+=4;
        copy(info+n,th2,sizeof th2);
        s=cc_hkdf_expand(hash,exporter,sizeof exporter,info,sizeof info,out,48);
        if (s==CC_OK && !nonzero(out,48)) s=CC_ERR_WEAK_KEY;
    }
    wipe(exporter,sizeof exporter);wipe(th2,sizeof th2);wipe(info,sizeof info);
    if (s!=CC_OK) wipe(out,48);
    return s;
}

cc_status_t cc_session_td_binding(const cc_session_t *s,uint8_t out[48])
{
    cc_status_t st=prepare(s,sizeof(*s),s?s->plat:NULL,NULL,0,out);
    if (st!=CC_OK) return st;
    if (s->state!=CC_SESSION_ESTABLISHED || s->peer_authenticated!=1) return CC_ERR_STATE;
    if (s->conn.version!=0x11 || s->conn.base_hash_algo!=CC_SPDM_HASH_SHA_384 ||
        s->conn.base_asym_algo!=CC_SPDM_ASYM_ECDSA_P384 || s->conn.dhe_group!=CC_SPDM_DHE_SECP384R1 ||
        s->conn.aead_suite!=CC_SPDM_AEAD_AES_256_GCM || s->conn.key_schedule!=CC_SPDM_KEY_SCHEDULE_HMAC_HASH)
        return CC_ERR_UNSUPPORTED;
    return derive(s->hash,s->hash_len,s->spdm_version,&s->secrets,&s->transcript,s->session_id,&s->records,out);
}

cc_status_t cc_responder_td_binding(const cc_responder_t *r,uint8_t out[48])
{
    cc_status_t st=prepare(r,sizeof(*r),r?r->plat:NULL,r?r->cert_chain:NULL,r?r->cert_chain_len:0,out);
    if (st!=CC_OK) return st;
    if (r->state!=CC_RSP_ESTABLISHED) return CC_ERR_STATE;
    /* Responder advertises the fixed P384/AES256GCM profile in rsp_algorithms. */
    if (r->version!=0x11) return CC_ERR_UNSUPPORTED;
    return derive(r->hash,r->hash_len,r->spdm_version,&r->secrets,&r->transcript,r->session_id,&r->records,out);
}
