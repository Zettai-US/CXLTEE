/* TEST ONLY: execute the actual RM registry/adapter with the existing real-
 * crypto bootstrap fixture. FPGA, GPU, OS and clocks remain modeled. */
#define main bootstrap_fixture_main
#include "../../firmware/td_verifier/test/kat_lab_bootstrap.c"
#undef main
#include "td_adapter.h"
#include "cc_ingress.h"
#include "cc_aead.h"
#include <stdlib.h>

static int gpu_owner, channel_owner;
static unsigned allocations, frees, acquired, released, public_step, revoke_gpu, nested_updates;
static const void *mailbox_owner;
static size_t adapter_bytes;
static void *allocate_zero(size_t n) {
    ++allocations;
    if (n == sizeof(client)) return &client;
    adapter_bytes = n;
    return calloc(1, n);
}
static void free_private(void *p) {
    ++frees;
    CHECK(zero(p, p == &client ? sizeof(client) : adapter_bytes));
    if (p != &client) free(p);
}
static NV_STATUS acquire(void *ctx, const void *owner) {
    (void)ctx;
    CHECK(!mailbox_owner && owner);
    mailbox_owner = owner;
    ++acquired;
    return NV_OK;
}
static void release(void *ctx, const void *owner) {
    (void)ctx;
    CHECK(mailbox_owner == owner && zero(&client, sizeof(client)));
    mailbox_owner = NULL;
    ++released;
}
static void failed(void *ctx, uint32_t step, int error) {
    (void)ctx;
    CHECK(error != CC_OK);
    public_step = step;
}
static NV_STATUS gpu_transport(void *context, const NvU8 *p, NvU32 n, NvU8 *out, NvU32 *m) {
    size_t length = *m;
    unsigned before = frees;
    if (revoke_gpu) {
        cxlteeProviderClose(&gpu_owner);
        CHECK(frees == before); /* GPU callback still borrows adapter/record state. */
    }
    if (nested_updates) {
        uint8_t key[32];
        CHECK(cxlteeProviderGlobal(&gpu_owner, 0, NV_TRUE, key, 32) == NV_OK);
        CHECK(!zero(key, 32));
        CHECK(cxlteeProviderGlobal(&gpu_owner, 1, NV_TRUE, key, 32) == NV_OK);
        memset(key, 0, sizeof(key));
    }
    cc_status_t result = gpu_backend(context, p, n, out, &length);
    CHECK(frees == before);
    *m = length;
    return result == CC_OK ? NV_OK : NV_ERR_INVALID_STATE;
}
int main(void) {
    for (unsigned prepared = 0; prepared < 2; ++prepared)
    for (unsigned mode = 0; mode <= 13; ++mode) {
        setup(mode <= 11 ? mode : 0);boot_mode=1;
        allocations = frees = acquired = released = public_step = 0;
        revoke_gpu = mode == 12;
        nested_updates = 0;
        pthread_t worker;
        CHECK(!pthread_create(&worker, NULL, firmware_worker, NULL));
        td_gpu_bootstrap_io_t io = mailbox;
        if (mode == 11) io.max_records = 1;
        td_lab_bootstrap_services_t s = services;
        s.mailbox = &io;
        CXLTEE_TD_BINDING binding = {&policy, &s, allocate_zero, free_private,
                                    acquire, release, failed, NULL};
        NV_STATUS result = prepared ? cxlteeTdRegisterPrepared(&gpu_owner, &binding) :
                                      cxlteeTdRegister(&gpu_owner, &binding);
        if (!prepared) CHECK(result == NV_OK);
        CHECK(!cxlteeProviderIsLive(&gpu_owner) && !backend_calls);
        NvU32 id = 0;
        if (result == NV_OK)
            result = cxlteeProviderOpen(&gpu_owner, gpu_transport, NULL, 2, &id);
        if (mode == 0 || mode == 13) {
            CHECK(result == NV_OK && id == server.storage.gpu.requester.session_id);
            CHECK(!cxlteeProviderIsLive(&gpu_owner) && cxlteeProviderIsControlLive(&gpu_owner));
            CHECK(client.phase==TD_LAB_BOOTSTRAP_BOOT_KEYS);
            CHECK(cxlteeProviderPrepareChannel(&gpu_owner,&channel_owner)==NV_ERR_NOT_READY);
            NvU32 denied_length=0;
            CHECK(cxlteeProviderSpdm(&gpu_owner,CXLTEE_SPDM_HEARTBEAT,NULL,0,NULL,&denied_length)==NV_ERR_NOT_READY);
            uint8_t key[32], h2d[32], d2h[32], old[32];
            CHECK(cxlteeProviderGlobal(&gpu_owner,0,NV_FALSE,key,32)==NV_OK);
            nested_updates=1;
            CHECK(cxlteeProviderAuthorizeGpu(&gpu_owner)==NV_OK);
            nested_updates=0;
            CHECK(cxlteeProviderIsLive(&gpu_owner) && client.phase==TD_LAB_BOOTSTRAP_READY);
            CHECK(cxlteeProviderAuthorizeGpu(&gpu_owner)==NV_ERR_NOT_READY);
            CHECK(cxlteeProviderGlobal(&gpu_owner, 0, NV_FALSE, key, 32) == NV_OK);
            CHECK(!memcmp(key, server.storage.gpu.requester.rm.globals[0].key, 32));
            CHECK(cxlteeProviderPrepareChannel(&gpu_owner, &channel_owner) == NV_OK);
            CHECK(cxlteeProviderCommitChannel(&gpu_owner, &channel_owner, h2d, d2h) == NV_OK);
            CHECK(!zero(h2d, 32) && !zero(d2h, 32) && memcmp(h2d, d2h, 32));
            memcpy(old, h2d, 32);
            CHECK(cxlteeProviderPrepareRotation(&gpu_owner, &channel_owner) == NV_OK);
            CHECK(cxlteeProviderCommitChannel(&gpu_owner, &channel_owner, h2d, d2h) == NV_OK);
            CHECK(memcmp(h2d, old, 32));
            CHECK(cxlteeProviderRetireChannel(&gpu_owner, &channel_owner) == NV_OK);
            /* Exercise the actual registry and encrypted firmware service
             * across the old 32-entry boundary, then retire and reuse a slot.
             * No live channel key may be evicted to admit a new one. */
            int channels[CC_RM_MAX_CHANNELS];
            for(unsigned i=0;i<CC_RM_MAX_CHANNELS;++i) {
                CHECK(cxlteeProviderPrepareChannel(&gpu_owner,&channels[i])==NV_OK);
                CHECK(cxlteeProviderCommitChannel(&gpu_owner,&channels[i],h2d,d2h)==NV_OK);
                CHECK(!zero(h2d,32) && !zero(d2h,32) && memcmp(h2d,d2h,32));
                CHECK(cc_session_rm_channel_capacity(&server.storage.gpu.requester)==CC_RM_MAX_CHANNELS-i-1);
            }
            CHECK(cxlteeProviderCheck(&gpu_owner)==NV_OK);
            CHECK(cxlteeProviderRetireChannel(&gpu_owner,&channels[0])==NV_OK);
            CHECK(cxlteeProviderPrepareChannel(&gpu_owner,&channels[0])==NV_OK);
            CHECK(cxlteeProviderCommitChannel(&gpu_owner,&channels[0],h2d,d2h)==NV_OK);
            for(unsigned i=0;i<CC_RM_MAX_CHANNELS;++i)
                CHECK(cxlteeProviderRetireChannel(&gpu_owner,&channels[i])==NV_OK);
            CHECK(cxlteeProviderCheck(&gpu_owner)==NV_OK);
            NvU32 n = 0;
            revoke_gpu = mode == 13;
            nested_updates = !revoke_gpu;
            result = cxlteeProviderSpdm(&gpu_owner, CXLTEE_SPDM_HEARTBEAT, NULL, 0, NULL, &n);
            if (!mode) {
                CHECK(result == NV_OK && !n);
                CHECK(cxlteeProviderGlobal(&gpu_owner, 0, NV_FALSE, key, 32) == NV_OK);
                CHECK(!memcmp(key, server.storage.gpu.requester.rm.globals[0].key, 32));
                CHECK(cxlteeProviderCheck(&gpu_owner) == NV_OK);
                /* Production adapter seals with the authenticated TD/FPGA
                 * session. The modeled FPGA independently opens the record;
                 * neither the API nor the record contains an exported K1. */
                uint8_t header[128]={0},plain[4096],record[4352],opened[4096],k1[32];
                memcpy(header,"CXLTC001",8);header[47]=1;header[58]=0x10;
                memcpy(header+60,"CXLS",4);
                for(unsigned i=0;i<sizeof plain;++i)plain[i]=(uint8_t)(i*31+7);
                memset(record,0xa5,sizeof record);
                CHECK(cxlteeProviderSealIngress(&gpu_owner,41,header,record,record)!=NV_OK);
                CHECK(record[0]==0xa5 && cxlteeProviderIsLive(&gpu_owner));
                CHECK(cxlteeProviderSealIngress(&gpu_owner,41,header,plain,record)==NV_OK);
                CHECK(!memcmp(record,header,128) && zero(record+4240,112));
                CHECK(cc_responder_ingress_key(&server.responder,41,header,k1)==CC_OK);
                CHECK(cc_aes_gcm_open(k1,32,header+60,12,header,128,record+128,4096,
                                     opened,record+4224)==CC_OK);
                CHECK(!memcmp(plain,opened,4096));
                record[4224]^=1;
                CHECK(cc_aes_gcm_open(k1,32,header+60,12,header,128,record+128,4096,
                                     opened,record+4224)==CC_ERR_AUTH);
                CHECK(cxlteeProviderSealIngress(&gpu_owner,42,header,plain,record)==NV_OK);
                CHECK(cc_responder_ingress_key(&server.responder,42,header,k1)==CC_OK);
                CHECK(cc_aes_gcm_open(k1,32,header+60,12,header,128,record+128,4096,
                                     opened,record+4224)==CC_OK);
                CHECK(!memcmp(plain,opened,4096));
                CHECK(cxlteeProviderSealIngress(&gpu_owner,42,header,plain,record)!=NV_OK);
                CHECK(zero(record,sizeof(record)) && !cxlteeProviderIsLive(&gpu_owner));
                memset(k1,0,sizeof k1);memset(plain,0,sizeof plain);memset(opened,0,sizeof opened);
            } else CHECK(result != NV_OK && !cxlteeProviderIsLive(&gpu_owner));
            memset(key, 0, sizeof(key)); memset(h2d, 0, sizeof(h2d));
            memset(d2h, 0, sizeof(d2h)); memset(old, 0, sizeof(old));
        } else {
            CHECK(result != NV_OK && !id && !cxlteeProviderIsLive(&gpu_owner));
            CHECK(public_step && zero(&client, sizeof(client)));
            uint8_t key[32]; memset(key, 0xa5, sizeof(key));
            CHECK(cxlteeProviderGlobal(&gpu_owner, 0, NV_FALSE, key, 32) != NV_OK);
            CHECK(zero(key, sizeof(key)));
        }
        cxlteeProviderClose(&gpu_owner);
        CHECK(allocations == 2 && frees == 2 && acquired == 1 && released == 1 && !mailbox_owner);
        cxlteeProviderClose(&gpu_owner); /* Deferred close cannot double free. */
        CHECK(frees == 2 && zero(&client, sizeof(client)));
        atomic_store(&stopping, 1);
        shutdown(td.fd, SHUT_RDWR);
        CHECK(!pthread_join(worker, NULL));
        close(td.fd); close(fpga.fd);
        cxltee_control_close(&server);
    }
    printf("NVIDIA TD adapter: %u checks PASS; modeled OS/FPGA/GPU; actual registry, bootstrap, "
           "channel keys, maintenance, nested RPC rotations and deferred close\n", assertions);
    return 0;
}
