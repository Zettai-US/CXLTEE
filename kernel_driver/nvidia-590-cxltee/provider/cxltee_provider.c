/* SPDX-License-Identifier: MIT */
#include "gpu/conf_compute/cxltee_provider.h"
#include "cc_rm_capacity.h"
#include <stddef.h>
#define MAX_OWNERS 32u
#define MAX_CHANNELS CC_RM_MAX_CHANNELS
#define MAX_NESTED_RPC_UPDATES 2u
#define RPC_GLOBAL_H2D 0u
#define RPC_GLOBAL_D2H 1u
enum { BOUND=1,OPENING,ACTIVE,BUSY,FAILED };
enum { KIND_NONE=0,KIND_OPEN,KIND_COMMAND,KIND_SPDM,KIND_NATIVE,KIND_INGRESS };
typedef struct {void *identity;NvU64 cookie,generation;} channel_t;
typedef struct {
    void *owner,*ctx;
    CXLTEE_PROVIDER_OPS ops;
    CXLTEE_NATIVE_EXCHANGE native_exchange;
    CXLTEE_INGRESS_SEAL ingress_seal;
    CXLTEE_GPU_EXCHANGE gpu_exchange;
    void *gpu_io;
    NvU32 phase,pending,callback_depth;
    NvU32 callback_kind,nested_depth,nested_updates,nested_mask;
    NvBool closed,unregister,gpu_active,boot_pending;
    void *pending_identity;
    NvU64 globals[13],ratchet,last_cookie,epoch;
    channel_t channels[MAX_CHANNELS];
    void *native_identity;
    NvU64 native_floor,native_pending_id;
    NvU64 ingress_floor;
    NvBool native_pending,native_result_ready;
} provider_t;
static provider_t providers[MAX_OWNERS];
static NvU64 last_epoch;
static const NvU32 global_ids[]={0,1,2,3,5,7,10,0x10000,0x10001,0x10002,0x10003,0x10004,0x10005};
static void wipe(void *p,NvU32 n){volatile NvU8 *b=p;while(n--)*b++=0;}
static void copy(void *d,const void *s,NvU32 n){NvU8 *a=d;const NvU8 *b=s;while(n--)*a++=*b++;}
static NvBool zero(const void *p,NvU32 n){const NvU8 *b=p;NvU8 v=0;while(n--)v|=*b++;return v==0;}
static NvBool overlap(const void *a,NvU32 n,const void *b,NvU32 m)
{NvUPtr x=(NvUPtr)a,y=(NvUPtr)b;return a && b && n && m && (x<=y?y-x<n:x-y<m);}
static NvBool protected(const void *p,NvU32 n)
{return overlap(p,n,providers,sizeof providers);}
static provider_t *find(void *owner)
{if(owner)for(unsigned i=0;i<MAX_OWNERS;++i)if(providers[i].owner==owner)return &providers[i];return NULL;}
/* RM transport failures may request teardown while a callback is on stack.
 * Invalidate immediately, but keep its context and registry entry alive until
 * that callback returns. In particular, never free an active adapter context. */
static void finish_close(provider_t *s)
{
    if (!s || s->phase != FAILED || s->callback_depth) return;
    if (!s->closed)
    {
        s->closed = NV_TRUE;
        ++s->callback_depth;
        s->ops.close(s->ctx);
        --s->callback_depth;
    }
    if (s->unregister) wipe(s, sizeof(*s));
}
static NV_STATUS abort_provider(provider_t *s,NV_STATUS status)
{
    if(s && !s->owner)return status;
    if(s && s->phase!=FAILED){
        s->phase=FAILED;
        wipe(s->globals,sizeof s->globals);wipe(s->channels,sizeof s->channels);
        s->pending=0;s->pending_identity=NULL;s->ratchet=s->last_cookie=0;
        s->native_identity=NULL;s->native_floor=s->native_pending_id=0;
        s->ingress_floor=0;
        s->native_pending=s->native_result_ready=NV_FALSE;
        /* Stack depth/transport ownership belong to the active frames. They
         * must unwind even when a callback revokes and then returns success. */
        s->callback_kind=KIND_NONE;s->nested_updates=0;s->nested_mask=0;
    }
    finish_close(s);
    return status;
}
static NV_STATUS callback_done(provider_t *s,NvU32 expected,NV_STATUS status)
{
    if (status != NV_OK || s->phase != expected)
        status = abort_provider(s,status != NV_OK ? status : NV_ERR_INVALID_STATE);
    else
    {
        s->phase = ACTIVE;
        s->callback_kind = KIND_NONE;
    }
    --s->callback_depth;
    finish_close(s);
    return status;
}
void cxlteeProviderAbort(void *owner){(void)abort_provider(find(owner),NV_ERR_INVALID_STATE);}
void cxlteeProviderClose(void *owner)
{
    provider_t *s=find(owner);
    if(s){s->unregister=NV_TRUE;abort_provider(s,NV_ERR_INVALID_STATE);}
}
NV_STATUS cxlteeProviderRegister(void *owner,const CXLTEE_PROVIDER_OPS *ops,void *ctx)
{
    if(!owner || !ops || !ops->open || !ops->command || !ops->spdm || !ops->close)return NV_ERR_INVALID_ARGUMENT;
    if(protected(owner,1) || protected(ops,sizeof(*ops)) || protected(ctx,1))return NV_ERR_INVALID_ARGUMENT;
    if(find(owner) || last_epoch==~(NvU64)0)return NV_ERR_INVALID_STATE;
    for(unsigned i=0;i<MAX_OWNERS;++i)if(!providers[i].owner){
        providers[i].epoch=++last_epoch;providers[i].owner=owner;providers[i].ctx=ctx;providers[i].ops=*ops;providers[i].phase=BOUND;return NV_OK;
    }
    return NV_ERR_INSUFFICIENT_RESOURCES;
}
NV_STATUS cxlteeProviderAttachNative(void *owner,CXLTEE_NATIVE_EXCHANGE exchange)
{
    provider_t *s=find(owner);
    if(!exchange)return NV_ERR_INVALID_ARGUMENT;
    if(!s || s->phase!=BOUND || s->native_exchange)return NV_ERR_NOT_READY;
    s->native_exchange=exchange;return NV_OK;
}
NV_STATUS cxlteeProviderRequireGpuAuthorization(void *owner)
{
    provider_t *s=find(owner);
    if(!s || s->phase!=BOUND || s->boot_pending)return NV_ERR_NOT_READY;
    s->boot_pending=NV_TRUE;return NV_OK;
}
NV_STATUS cxlteeProviderAttachIngress(void *owner,CXLTEE_INGRESS_SEAL seal)
{
    provider_t *s=find(owner);
    if(!seal)return NV_ERR_INVALID_ARGUMENT;
    if(!s || s->phase!=BOUND || s->ingress_seal)return NV_ERR_NOT_READY;
    s->ingress_seal=seal;return NV_OK;
}
NV_STATUS cxlteeProviderSealIngress(void *owner,NvU64 reservation,
    const NvU8 header[128],const NvU8 plaintext[4096],NvU8 record[4352])
{
    provider_t *s=find(owner);
    if(!header || !plaintext || !record || protected(header,128) ||
       protected(plaintext,4096) || protected(record,4352) ||
       overlap(header,128,plaintext,4096) || overlap(header,128,record,4352) ||
       overlap(plaintext,4096,record,4352) ||
       (s && (overlap(header,128,s->ctx,1) || overlap(plaintext,4096,s->ctx,1) ||
              overlap(record,4352,s->ctx,1))))return NV_ERR_INVALID_ARGUMENT;
    wipe(record,4352);
    if(!s || s->phase!=ACTIVE || s->boot_pending)return NV_ERR_NOT_READY;
    if(!reservation || reservation<=s->ingress_floor || !s->ingress_seal ||
       s->pending || s->native_pending)return abort_provider(s,NV_ERR_INVALID_STATE);
    s->ingress_floor=reservation;
    s->phase=BUSY;s->callback_kind=KIND_INGRESS;++s->callback_depth;
    NV_STATUS st=s->ingress_seal(s->ctx,reservation,header,plaintext,record);
    st=callback_done(s,BUSY,st);
    if(st!=NV_OK)wipe(record,4352);
    return st;
}
/* While the actual GPU transport is on the stack the GSP RPC pump can only
 * rotate the locked-RPC control-plane pair, one nested command deep, once per
 * key. Every other implicit reentry stays refused with the session intact. */
static NvBool nested_rpc_rotation(const provider_t *s,NvU32 op,NvU32 id)
{
    return s->callback_kind==KIND_SPDM && s->gpu_active && !s->nested_depth &&
           op==CXLTEE_KEY_GLOBAL_UPDATE && (id==RPC_GLOBAL_H2D || id==RPC_GLOBAL_D2H) &&
           s->nested_updates<MAX_NESTED_RPC_UPDATES && !((s->nested_mask>>id)&1);
}
static NV_STATUS command(provider_t *s,const CXLTEE_KEY_REQUEST *q,CXLTEE_KEY_REPLY *out)
{
    wipe(out,sizeof(*out));
    NvU32 nested=s && s->phase==BUSY && nested_rpc_rotation(s,q->op,q->id);
    if(!s || (s->phase!=ACTIVE && !nested))return NV_ERR_NOT_READY;
    if(s->boot_pending && q->op!=CXLTEE_KEY_GLOBAL_GET &&
       q->op!=CXLTEE_KEY_GLOBAL_UPDATE && q->op!=CXLTEE_KEY_INFO)return NV_ERR_NOT_READY;
    if(nested){++s->nested_depth;++s->callback_depth;}
    else{s->phase=BUSY;s->callback_kind=KIND_COMMAND;++s->callback_depth;}
    NV_STATUS st=s->ops.command(s->ctx,q,out);
    if(nested){
        --s->nested_depth;
        if(st!=NV_OK || s->phase!=BUSY || s->callback_kind!=KIND_SPDM || !s->gpu_active)
            st=abort_provider(s,st!=NV_OK?st:NV_ERR_INVALID_STATE);
        else{s->nested_mask|=1u<<q->id;++s->nested_updates;}
        --s->callback_depth;
        finish_close(s);
    }else st=callback_done(s,BUSY,st);
    if(st!=NV_OK)wipe(out,sizeof(*out));
    return st;
}
static NV_STATUS check(provider_t *s)
{
    CXLTEE_KEY_REQUEST q={CXLTEE_KEY_INFO,0,0,0,0};CXLTEE_KEY_REPLY out;
    NV_STATUS st=command(s,&q,&out);NvU32 capacity=MAX_CHANNELS;
    if(st==NV_OK){
        for(unsigned i=0;i<MAX_CHANNELS;++i)capacity-=s->channels[i].identity!=NULL;
        if(out.id!=capacity || out.cookie!=s->last_cookie || out.generation!=s->ratchet || !zero(out.keys,64))st=NV_ERR_INVALID_STATE;
    }
    wipe(&out,sizeof out);return st==NV_OK?NV_OK:abort_provider(s,st);
}
NV_STATUS cxlteeProviderCheck(void *owner)
{provider_t *s=find(owner);return s && s->phase==ACTIVE?check(s):NV_ERR_NOT_READY;}
NvBool cxlteeProviderIsLive(void *owner)
{provider_t *s=find(owner);return s && !s->boot_pending && (s->phase==ACTIVE || s->phase==BUSY);}
NvBool cxlteeProviderIsControlLive(void *owner)
{provider_t *s=find(owner);return s && (s->phase==ACTIVE || s->phase==BUSY);}
NvU64 cxlteeProviderEpoch(void *owner)
{provider_t *s=find(owner);return cxlteeProviderIsLive(owner)?s->epoch:0;}
NvU64 cxlteeProviderControlEpoch(void *owner)
{provider_t *s=find(owner);return cxlteeProviderIsControlLive(owner)?s->epoch:0;}
/* The adapter borrows this callback only for its open/SPDM operation. The
 * window covers one synchronous physical-transport call, not arbitrary work
 * in the adapter, and never admits nested GPU transfers. */
static NV_STATUS gpu_exchange(void *ctx,const NvU8 *in,NvU32 n,NvU8 *out,NvU32 *m)
{
    provider_t *s=ctx;
    if(!m || protected(m,sizeof(*m)))return NV_ERR_INVALID_ARGUMENT;
    NvU32 cap=*m;
    if(!in || !out || !n || !cap || n>4608 || cap>8192 || protected(in,n) || protected(out,cap) ||
       overlap(in,n,out,cap) || overlap(in,n,m,sizeof(*m)) || overlap(out,cap,m,sizeof(*m)))return NV_ERR_INVALID_ARGUMENT;
    *m=0;wipe(out,cap);
    if(!s->owner || s->gpu_active || !((s->phase==OPENING && s->callback_kind==KIND_OPEN) ||
       (s->phase==BUSY && s->callback_kind==KIND_SPDM)))return NV_ERR_NOT_READY;
    NvU32 phase=s->phase,kind=s->callback_kind,length=cap;
    s->gpu_active=NV_TRUE;s->nested_updates=s->nested_mask=0;++s->callback_depth;
    NV_STATUS st=s->gpu_exchange(s->gpu_io,in,n,out,&length);
    s->gpu_active=NV_FALSE;s->nested_updates=s->nested_mask=0;
    if(st!=NV_OK || s->phase!=phase || s->callback_kind!=kind || length>cap)
        st=abort_provider(s,st!=NV_OK?st:NV_ERR_INVALID_STATE);
    --s->callback_depth;finish_close(s);
    if(st!=NV_OK){wipe(out,cap);return st;}
    *m=length;return NV_OK;
}
NV_STATUS cxlteeProviderOpen(void *owner,CXLTEE_GPU_EXCHANGE exchange,void *io,NvU32 requester,NvU32 *session)
{
    provider_t *s=find(owner);
    if(!session || !exchange || protected(session,sizeof(*session)))return NV_ERR_INVALID_ARGUMENT;
    if(overlap(session,sizeof(*session),io,1) || (s && overlap(session,sizeof(*session),s->ctx,1)))return NV_ERR_INVALID_ARGUMENT;
    *session=0;if(!s || s->phase!=BOUND)return NV_ERR_NOT_READY;
    NvU32 id=0;s->phase=OPENING;s->callback_kind=KIND_OPEN;++s->callback_depth;
    s->gpu_exchange=exchange;s->gpu_io=io;
    NV_STATUS st=s->ops.open(s->ctx,gpu_exchange,s,requester,&id);
    if(st==NV_OK && (!id || id==(NvU32)~0u))st=NV_ERR_INVALID_STATE;
    st=callback_done(s,OPENING,st);
    if(st!=NV_OK)return st;
    st=check(s);if(st==NV_OK)*session=id;return st;
}
NV_STATUS cxlteeProviderGlobal(void *owner,NvU32 id,NvBool update,NvU8 *key,NvU32 n)
{
    provider_t *s=find(owner);
    if(!key || protected(key,n) || (s && overlap(key,n,s->ctx,1)))return NV_ERR_INVALID_ARGUMENT;
    wipe(key,n<32?n:32);
    NvU32 nested=s && s->phase==BUSY && nested_rpc_rotation(s,update?CXLTEE_KEY_GLOBAL_UPDATE:CXLTEE_KEY_GLOBAL_GET,id);
    if(!s || (s->phase!=ACTIVE && !nested))return NV_ERR_NOT_READY;
    if(n!=32 || (update!=NV_FALSE && update!=NV_TRUE))return abort_provider(s,NV_ERR_INVALID_ARGUMENT);
    unsigned index;for(index=0;index<13 && global_ids[index]!=id;++index){}
    if(index==13 || (update && s->globals[index]==~(NvU64)0))return abort_provider(s,NV_ERR_INVALID_ARGUMENT);
    NvU64 next=s->globals[index]+(update?1:0);
    CXLTEE_KEY_REQUEST q={update?CXLTEE_KEY_GLOBAL_UPDATE:CXLTEE_KEY_GLOBAL_GET,id,0,s->globals[index],0};CXLTEE_KEY_REPLY out;
    NV_STATUS st=command(s,&q,&out);
    if(st==NV_OK && (out.id!=id || out.cookie || out.generation!=next || zero(out.keys,32) || !zero(out.keys+32,32)))st=NV_ERR_INVALID_STATE;
    if(st==NV_OK){s->globals[index]=next;copy(key,out.keys,32);}
    wipe(&out,sizeof out);return st==NV_OK?NV_OK:abort_provider(s,st);
}
NV_STATUS cxlteeProviderPrepareChannel(void *owner,void *identity)
{
    provider_t *s=find(owner);if(!identity)return NV_ERR_INVALID_ARGUMENT;
    if(!s || s->phase!=ACTIVE || s->boot_pending)return NV_ERR_NOT_READY;
    if(s->native_identity==identity)return abort_provider(s,NV_ERR_INVALID_STATE);
    if(s->pending || s->ratchet==~(NvU64)0)return abort_provider(s,NV_ERR_INVALID_STATE);
    NV_STATUS st=check(s);if(st!=NV_OK)return st;
    unsigned index;for(index=0;index<MAX_CHANNELS && s->channels[index].identity!=identity;++index){}
    if(index==MAX_CHANNELS){
        if(s->last_cookie==~(NvU64)0)return abort_provider(s,NV_ERR_INVALID_STATE);
        for(index=0;index<MAX_CHANNELS && s->channels[index].identity;++index){}
        if(index==MAX_CHANNELS)return abort_provider(s,NV_ERR_INSUFFICIENT_RESOURCES);
    }
    s->pending=index+1;s->pending_identity=identity;return NV_OK;
}
NV_STATUS cxlteeProviderPrepareRotation(void *owner,void *identity)
{
    provider_t *s=find(owner);
    if(!identity)return NV_ERR_INVALID_ARGUMENT;
    if(!s || s->phase!=ACTIVE || s->boot_pending)return NV_ERR_NOT_READY;
    if(s->native_identity==identity)return abort_provider(s,NV_ERR_INVALID_STATE);
    for(unsigned i=0;i<MAX_CHANNELS;++i)
        if(s->channels[i].identity==identity)return cxlteeProviderPrepareChannel(owner,identity);
    return abort_provider(s,NV_ERR_INVALID_STATE);
}
NV_STATUS cxlteeProviderCommitChannel(void *owner,void *identity,NvU8 h2d[32],NvU8 d2h[32])
{
    provider_t *s=find(owner);
    if(!identity || !h2d || !d2h || protected(h2d,32) || protected(d2h,32) || overlap(h2d,32,d2h,32) ||
       (s && (overlap(h2d,32,s->ctx,1) || overlap(d2h,32,s->ctx,1))))return NV_ERR_INVALID_ARGUMENT;
    wipe(h2d,32);wipe(d2h,32);
    if(!s || s->phase!=ACTIVE || s->boot_pending)return NV_ERR_NOT_READY;
    if(!s->pending || s->pending_identity!=identity)return abort_provider(s,NV_ERR_INVALID_STATE);
    channel_t *c=&s->channels[s->pending-1];NvBool allocate=c->identity==NULL;
    NvU64 cookie=allocate?s->last_cookie+1:c->cookie,next=s->ratchet+1;
    CXLTEE_KEY_REQUEST q={allocate?CXLTEE_KEY_CHANNEL_ALLOC:CXLTEE_KEY_CHANNEL_ROTATE,0,cookie,c->generation,next};CXLTEE_KEY_REPLY out;
    NV_STATUS st=command(s,&q,&out);
    if(st==NV_OK && (out.id || out.cookie!=cookie || out.generation!=next || zero(out.keys,32) || zero(out.keys+32,32)))st=NV_ERR_INVALID_STATE;
    if(st==NV_OK){
        c->identity=identity;c->cookie=cookie;c->generation=next;s->ratchet=next;
        if(allocate)s->last_cookie=cookie;
        s->pending=0;s->pending_identity=NULL;copy(h2d,out.keys,32);copy(d2h,out.keys+32,32);
    }
    wipe(&out,sizeof out);return st==NV_OK?NV_OK:abort_provider(s,st);
}
NV_STATUS cxlteeProviderRetireChannel(void *owner,void *identity)
{
    provider_t *s=find(owner);if(!identity)return NV_ERR_INVALID_ARGUMENT;
    if(!s || s->phase!=ACTIVE || s->boot_pending)return NV_ERR_NOT_READY;
    if(s->native_identity==identity)return abort_provider(s,NV_ERR_INVALID_STATE);
    if(s->pending)return abort_provider(s,NV_ERR_INVALID_STATE);
    unsigned index;for(index=0;index<MAX_CHANNELS && s->channels[index].identity!=identity;++index){}
    if(index==MAX_CHANNELS)return abort_provider(s,NV_ERR_INVALID_STATE);
    channel_t *c=&s->channels[index];CXLTEE_KEY_REQUEST q={CXLTEE_KEY_CHANNEL_RETIRE,0,c->cookie,c->generation,0};CXLTEE_KEY_REPLY out;
    NV_STATUS st=command(s,&q,&out);
    if(st==NV_OK && (out.id || out.cookie!=q.cookie || out.generation!=q.generation || !zero(out.keys,64)))st=NV_ERR_INVALID_STATE;
    if(st==NV_OK)wipe(c,sizeof(*c));
    wipe(&out,sizeof out);
    return st==NV_OK?NV_OK:abort_provider(s,st);
}
static channel_t *native_channel(provider_t *s,void *identity)
{
    if(!s || !identity)return NULL;
    for(unsigned i=0;i<MAX_CHANNELS;++i)
        if(s->channels[i].identity==identity)return &s->channels[i];
    return NULL;
}
static NvBool range_overlap(NvU64 a,NvU64 an,NvU64 b,NvU64 bn)
{return a<b+bn && b<a+an;}
static NvBool native_descriptor_valid(const CXLTEE_NATIVE_DESCRIPTOR *d)
{
    const NvU64 limit=((NvU64)1)<<34;
    if(!d || !d->reservation || d->length!=4096u ||
       !d->input_address || d->input_address>limit-4352u ||
       !d->cipher_address || d->cipher_address>limit-4096u ||
       !d->tag_address || d->tag_address>limit-4096u ||
       (d->input_address&63u) || (d->cipher_address&4095u) ||
       (d->tag_address&4095u))return NV_FALSE;
    return !range_overlap(d->input_address,4352u,d->cipher_address,4096u) &&
           !range_overlap(d->input_address,4352u,d->tag_address,4096u) &&
           !range_overlap(d->cipher_address,4096u,d->tag_address,4096u);
}
static NV_STATUS native_call(provider_t *s,NvU32 op,const channel_t *channel,
    const CXLTEE_NATIVE_DESCRIPTOR *d,const NvU8 key[32],CXLTEE_NATIVE_REPLY *out)
{
    if(!s || s->phase!=ACTIVE || s->boot_pending)return NV_ERR_NOT_READY;
    if(!s->native_exchange)return abort_provider(s,NV_ERR_NOT_READY);
    s->phase=BUSY;s->callback_kind=KIND_NATIVE;++s->callback_depth;
    CXLTEE_NATIVE_REPLY reply={0};
    NV_STATUS st=s->native_exchange(s->ctx,op,channel->cookie,channel->generation,
                                     d,key,&reply);
    st=callback_done(s,BUSY,st);
    if(st==NV_OK && out)copy(out,&reply,sizeof reply);
    wipe(&reply,sizeof reply);
    return st;
}
NV_STATUS cxlteeProviderBindNative(void *owner,void *identity,const NvU8 rmKeyOut[32])
{
    provider_t *s=find(owner);
    if(!identity || !rmKeyOut || protected(rmKeyOut,32) ||
       (s && overlap(rmKeyOut,32,s->ctx,1)))return NV_ERR_INVALID_ARGUMENT;
    if(!s || s->phase!=ACTIVE || s->boot_pending)return NV_ERR_NOT_READY;
    channel_t *c=native_channel(s,identity);
    if(!c || s->pending || s->native_identity)return abort_provider(s,NV_ERR_INVALID_STATE);
    NV_STATUS st=native_call(s,CXLTEE_PROVIDER_NATIVE_BIND,c,NULL,rmKeyOut,NULL);
    if(st==NV_OK)s->native_identity=identity;
    return st;
}
NV_STATUS cxlteeProviderReserveNative(void *owner,void *identity,
    const CXLTEE_NATIVE_DESCRIPTOR *d,CXLTEE_NATIVE_REPLY *out)
{
    provider_t *s=find(owner);
    if(!out || !d || protected(out,sizeof(*out)) || protected(d,sizeof(*d)) ||
       overlap(out,sizeof(*out),d,sizeof(*d)) ||
       (s && (overlap(out,sizeof(*out),s->ctx,1) ||
              overlap(d,sizeof(*d),s->ctx,1))))return NV_ERR_INVALID_ARGUMENT;
    wipe(out,sizeof(*out));
    if(!s || s->phase!=ACTIVE || s->boot_pending)return NV_ERR_NOT_READY;
    channel_t *c=native_channel(s,identity);
    if(!c || s->native_identity!=identity || s->native_pending ||
       d->reservation<=s->native_floor || !native_descriptor_valid(d))
        return abort_provider(s,NV_ERR_INVALID_STATE);
    NV_STATUS st=native_call(s,CXLTEE_PROVIDER_NATIVE_RESERVE,c,d,NULL,out);
    if(st==NV_OK && (out->reservation!=d->reservation ||
        out->status!=CXLTEE_PROVIDER_NATIVE_QUEUED || out->error))
        st=NV_ERR_INVALID_STATE;
    if(st==NV_OK){
        for(unsigned i=0;i<12;++i)if(out->nonce[i]!=d->nonce[i])st=NV_ERR_INVALID_STATE;
    }
    if(st!=NV_OK){wipe(out,sizeof(*out));return abort_provider(s,st);}
    s->native_floor=d->reservation;s->native_pending_id=d->reservation;
    s->native_pending=NV_TRUE;s->native_result_ready=NV_FALSE;
    return NV_OK;
}
NV_STATUS cxlteeProviderResultNative(void *owner,void *identity,NvU64 reservation,
    CXLTEE_NATIVE_REPLY *out)
{
    provider_t *s=find(owner);
    if(!out || protected(out,sizeof(*out)) ||
       (s && overlap(out,sizeof(*out),s->ctx,1)))return NV_ERR_INVALID_ARGUMENT;
    wipe(out,sizeof(*out));if(!s || s->phase!=ACTIVE || s->boot_pending)return NV_ERR_NOT_READY;
    channel_t *c=native_channel(s,identity);
    if(!c || s->native_identity!=identity || !s->native_pending ||
       reservation!=s->native_pending_id)return abort_provider(s,NV_ERR_INVALID_STATE);
    CXLTEE_NATIVE_DESCRIPTOR d={0};d.reservation=reservation;
    NV_STATUS st=native_call(s,CXLTEE_PROVIDER_NATIVE_RESULT,c,&d,NULL,out);
    if(st==NV_OK && (out->reservation!=reservation || out->error ||
       (out->status!=CXLTEE_PROVIDER_NATIVE_PENDING &&
        out->status!=CXLTEE_PROVIDER_NATIVE_SUCCESS) || !zero(out->nonce,12)))
        st=NV_ERR_INVALID_STATE;
    if(st!=NV_OK){wipe(out,sizeof(*out));return abort_provider(s,st);}
    if(out->status==CXLTEE_PROVIDER_NATIVE_SUCCESS)s->native_result_ready=NV_TRUE;
    return NV_OK;
}
NV_STATUS cxlteeProviderAckNative(void *owner,void *identity,NvU64 reservation,
    CXLTEE_NATIVE_REPLY *out)
{
    provider_t *s=find(owner);
    if(!out || protected(out,sizeof(*out)) ||
       (s && overlap(out,sizeof(*out),s->ctx,1)))return NV_ERR_INVALID_ARGUMENT;
    wipe(out,sizeof(*out));if(!s || s->phase!=ACTIVE || s->boot_pending)return NV_ERR_NOT_READY;
    channel_t *c=native_channel(s,identity);
    if(!c || s->native_identity!=identity || !s->native_pending ||
       !s->native_result_ready || reservation!=s->native_pending_id)
        return abort_provider(s,NV_ERR_INVALID_STATE);
    CXLTEE_NATIVE_DESCRIPTOR d={0};d.reservation=reservation;
    NV_STATUS st=native_call(s,CXLTEE_PROVIDER_NATIVE_ACK_RESULT,c,&d,NULL,out);
    if(st==NV_OK && (out->reservation!=reservation ||
       out->status!=CXLTEE_PROVIDER_NATIVE_ACKED || out->error ||
       !zero(out->nonce,12)))st=NV_ERR_INVALID_STATE;
    if(st!=NV_OK){wipe(out,sizeof(*out));return abort_provider(s,st);}
    s->native_pending=NV_FALSE;s->native_result_ready=NV_FALSE;
    s->native_pending_id=0;
    return NV_OK;
}
NV_STATUS cxlteeProviderSpdm(void *owner,NvU32 op,const NvU8 *in,NvU32 n,NvU8 *out,NvU32 *m)
{
    provider_t *s=find(owner);
    if(!m || protected(m,sizeof(*m)))return NV_ERR_INVALID_ARGUMENT;
    NvU32 cap=*m;
    if((cap && !out) || (n && !in) || cap>8192 || n>4608 || protected(out,cap) || protected(in,n) ||
       overlap(out,cap,m,sizeof(*m)) || overlap(in,n,out,cap) || overlap(in,n,m,sizeof(*m)) ||
       (s && (overlap(out,cap,s->ctx,1) || overlap(m,sizeof(*m),s->ctx,1))))return NV_ERR_INVALID_ARGUMENT;
    *m=0;if(out)wipe(out,cap);
    if(!s || s->phase!=ACTIVE)return NV_ERR_NOT_READY;
    if(op<CXLTEE_SPDM_HEARTBEAT || op>CXLTEE_SPDM_AUTHORIZE)return abort_provider(s,NV_ERR_INVALID_ARGUMENT);
    if(s->boot_pending != (op==CXLTEE_SPDM_AUTHORIZE))return NV_ERR_NOT_READY;
    s->phase=BUSY;s->callback_kind=KIND_SPDM;++s->callback_depth;
    NvU32 length=cap;NV_STATUS st=s->ops.spdm(s->ctx,op,in,n,out,&length);
    if(st==NV_OK && length>cap)st=NV_ERR_INVALID_STATE;
    st=callback_done(s,BUSY,st);
    if(st!=NV_OK){if(out)wipe(out,cap);return st;}
    *m=length;return NV_OK;
}
NV_STATUS cxlteeProviderAuthorizeGpu(void *owner)
{
    provider_t *s=find(owner);
    if(!s || s->phase!=ACTIVE || !s->boot_pending)return NV_ERR_NOT_READY;
    NvU8 receipt[8]={0};NvU32 n=sizeof receipt;
    NV_STATUS st=cxlteeProviderSpdm(owner,CXLTEE_SPDM_AUTHORIZE,NULL,0,receipt,&n);
    static const NvU8 expected[8]={'C','T','G','A','0','0','0','1'};
    if(st==NV_OK){
        if(n!=sizeof receipt)st=NV_ERR_INVALID_STATE;
        else for(unsigned i=0;i<sizeof receipt;++i)if(receipt[i]!=expected[i])st=NV_ERR_INVALID_STATE;
    }
    wipe(receipt,sizeof receipt);
    if(st!=NV_OK)return abort_provider(s,st);
    s->boot_pending=NV_FALSE;return NV_OK;
}
