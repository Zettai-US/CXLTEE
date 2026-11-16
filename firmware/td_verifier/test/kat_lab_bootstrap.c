/* TEST ONLY: complete client/server crypto; modeled FPGA/GPU and operator. */
#include "TEST_fpga_identity.h"
#include "bearssl.h"
#include "control_state.h"
#include "plat_loopback.h"
#include "signed_clock.h"
#include "td_lab_bootstrap.h"
#include "td_boot_ready.h"
#include <assert.h>
#include <pthread.h>
#include <stdatomic.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>

static td_lab_bootstrap_t client;
static cxltee_control_state_t server;
static td_lab_bootstrap_policy_t policy;
static lb_ctx_t gpu;
static cc_platform_t gpu_platform;
static cxltee_signed_clock_t firmware_time;
static struct endpoint {
    int fd;
    unsigned seed;
} td, fpga;
static unsigned assertions, fault, backend_calls;
static int boot_mode;
static atomic_int stopping;
static cc_status_t server_result;
static uint8_t chain[4096];
static size_t chain_length;
#define CHECK(x)                                                                                   \
    do {                                                                                           \
        ++assertions;                                                                              \
        if (!(x)) {                                                                                \
            fprintf(stderr, "bootstrap line %d: %s\n", __LINE__, #x);                              \
            assert(x);                                                                             \
        }                                                                                          \
    } while (0)
#define NOW UINT64_C(1794000000)

static void put64(uint8_t *p, uint64_t n) {
    for (unsigned i = 0; i < 8; i++)
        p[i] = (uint8_t)(n >> (8 * i));
}
static int zero(const void *p, size_t n) {
    const uint8_t *b = p;
    uint8_t v = 0;
    while (n--)
        v |= *b++;
    return !v;
}
static cc_status_t send_record(void *ctx, const uint8_t *p, size_t n) {
    if (ctx == &td && fault == 10 && client.peer.phase == TD_GPU_HANDED_OFF)
        return CC_ERR_INTERNAL; /* Applied handoff, lost final ACK: never retry. */
    return send(((struct endpoint *)ctx)->fd, p, n, MSG_NOSIGNAL) == (ssize_t)n ? CC_OK
                                                                                : CC_ERR_INTERNAL;
}
static cc_status_t receive_record(void *ctx, uint8_t *p, size_t *n) {
    ssize_t got = recv(((struct endpoint *)ctx)->fd, p, *n, MSG_TRUNC);
    if (got <= 0 || (size_t)got > *n)
        return CC_ERR_INTERNAL;
    *n = (size_t)got;
    return CC_OK;
}
static cc_status_t exchange(void *ctx, const uint8_t *in, size_t n, uint8_t *out, size_t *m) {
    cc_status_t s = send_record(ctx, in, n);
    return s == CC_OK ? receive_record(ctx, out, m) : s;
}
static cc_status_t random_bytes(void *ctx, uint8_t *out, size_t n) {
    struct endpoint *e = ctx;
    while (n--) {
        e->seed = e->seed * 1664525u + 1013904223u;
        *out++ = (uint8_t)(e->seed >> 24);
    }
    return CC_OK;
}
static cc_status_t forbidden_install(void *ctx, unsigned slot, const uint8_t *key, size_t n) {
    (void)ctx;
    (void)slot;
    (void)key;
    (void)n;
    CHECK(0);
    return CC_ERR_UNSUPPORTED;
}
static cc_status_t sign_bytes(void *ctx, const uint8_t *hash, size_t n, uint8_t *out, size_t *m) {
    (void)ctx;
    if (n != 48 || *m < 96)
        return CC_ERR_SIZE;
    br_ec_private_key key = {BR_EC_secp384r1, (unsigned char *)device_scalar, 48};
    *m = br_ecdsa_i31_sign_raw(&br_ec_prime_i31, &br_sha384_vtable, hash, &key, out);
    return *m == 96 ? CC_OK : CC_ERR_INTERNAL;
}
static const cc_platform_t td_platform = {
    .send_recv = exchange, .random = random_bytes, .key_install = forbidden_install, .ctx = &td};
static const cc_platform_t fpga_platform = {.send_recv = exchange,
                                            .random = random_bytes,
                                            .key_install = forbidden_install,
                                            .sign = sign_bytes,
                                            .ctx = &fpga};
static const td_gpu_bootstrap_io_t mailbox = {receive_record, send_record, exchange, &td, 512};
static int local_clock(void *ctx, uint64_t *lo, uint64_t *hi) {
    (void)ctx;
    *lo = NOW;
    *hi = NOW + 3;
    return 1;
}
static int lab_clock(void *ctx, uint64_t *wall, uint64_t *ticks) {
    (void)ctx;
    *wall = NOW + 1;
    *ticks = 20;
    return 1;
}
static int firmware_clock(void *ctx, uint64_t *lo, uint64_t *hi, uint64_t *ticks) {
    (void)ctx;
    *ticks = 20;
    return cxltee_time_read(&firmware_time, *ticks, lo, hi);
}
static int firmware_random(void *ctx, uint8_t *p, size_t n) {
    return random_bytes(ctx, p, n) == CC_OK;
}
static const td_admission_services_t admission_services = {firmware_random, NULL, &fpga,
                                                           firmware_clock};

static void sign_authority(const char *label, size_t label_length, const uint8_t *data, size_t n,
                           const uint8_t scalar[48], uint8_t signature[96]) {
    uint8_t digest[48];
    br_sha384_context hash;
    br_sha384_init(&hash);
    br_sha384_update(&hash, label, label_length);
    br_sha384_update(&hash, data, n);
    br_sha384_out(&hash, digest);
    br_ec_private_key key = {BR_EC_secp384r1, (unsigned char *)scalar, 48};
    CHECK(br_ecdsa_i31_sign_raw(&br_ec_prime_i31, &br_sha384_vtable, digest, &key, signature) ==
          96);
}
static cc_status_t time_authorization(void *ctx, const uint8_t request[136], uint8_t reply[240]) {
    (void)ctx;
    static const char domain[] = "CXLTEE signed boot time v1";
    memcpy(reply, request, 136);
    put64(reply + 136, NOW);
    sign_authority(domain, sizeof(domain), reply, 144, time_scalar, reply + 144);
    if (fault == 1)
        reply[239] ^= 1;
    if (fault == 2)
        reply[8] ^= 1;
    return CC_OK;
}
static cc_status_t td_authorization(void *ctx, const td_lab_client_challenge_t *c,
                                    uint8_t reply[208]) {
    (void)ctx;
    static const char domain[] = "CXLTEE operator lab authorization v1";
    uint8_t digest[48];
    CHECK(td_admission_policy_digest(&policy.admission, digest) == TD_ADMISSION_OK);
    CHECK(!memcmp(c->challenge.policy_digest, digest, 48));
    CHECK(!memcmp(c->challenge.fpga_identity, policy.runtime_sha384, 48));
    memset(reply, 0, 208);
    memcpy(reply, "CTLAB001", 8);
    put64(reply + 8, c->challenge.generation);
    memcpy(reply + 16, c->challenge.reportdata, 64);
    put64(reply + 80, NOW - 5);
    put64(reply + 88, NOW + 300);
    put64(reply + 96, policy.admission.epoch);
    if (fault == 4)
        reply[16] ^= 1;
    if (fault == 5)
        put64(reply + 88, NOW - 1);
    sign_authority(domain, sizeof(domain), reply, 112, operator_scalar, reply + 112);
    if (fault == 3)
        reply[207] ^= 1;
    return CC_OK;
}
static const td_lab_bootstrap_services_t services = {&td_platform,     &mailbox, local_clock,
                                                     lab_clock,        NULL,     time_authorization,
                                                     td_authorization, NULL};
static cc_status_t gpu_backend(void *ctx, const uint8_t *in, size_t n, uint8_t *out, size_t *m) {
    (void)ctx;
    ++backend_calls;
    cc_spdm_transport_type_t kind = (cc_spdm_transport_type_t)in[0];
    cc_nv_spdm_view_t view;
    cc_status_t status = cc_nv_spdm_parse(in, n, kind, &view);
    if (status != CC_OK || *m < 12)
        return CC_ERR_SIZE;
    size_t size = *m - 12;
    if (gpu.established && kind == CC_SPDM_TRANSPORT_SECURED) {
        uint8_t plain[CC_ATTEST_REQ_LEN];
        size_t bytes = sizeof(plain);
        status = cc_spdm_record_decode(&gpu.records, view.payload, view.length, plain, &bytes);
        if (status != CC_OK)
            return status;
        CHECK(plain[0] == 0x11 && ((bytes==4 && plain[1]==0xe8) ||
              (boot_mode && bytes==CC_ATTEST_REQ_LEN && plain[1]==0xe0)));
        plain[1] &= 0x7f;
        status = cc_spdm_record_encode(&gpu.records, plain, bytes, NULL, 0, out + 12, &size);
        memset(plain, 0, sizeof(plain));
    } else
        status =
            gpu_platform.send_recv(gpu_platform.ctx, view.payload, view.length, out + 12, &size);
    if (status != CC_OK)
        return status;
    if (fault == 7 && kind == CC_SPDM_TRANSPORT_SECURED)
        out[12 + size - 1] ^= 1;
    status = cc_nv_spdm_header(kind, size, out);
    *m = size + 12;
    return status;
}

/* TEST ONLY: transport fixture checks nonce correspondence, not GPU policy. */
static cc_status_t modeled_gpu_authorize(const uint8_t *report,size_t n,const uint8_t nonce[32])
{
    CHECK(boot_mode && n==2*CC_ATTEST_REQ_LEN && !zero(nonce,32));
    CHECK(!memcmp(report+4,nonce,32));
    return td_rm_server_complete_boot(&server.storage.gpu.rm_service);
}

/* Same public ready message as the real runtime; no signed-clock ticks
 * elapse while waiting for a VM that has not started the protocol yet. */
static void *firmware_worker(void *unused) {
    (void)unused;
    uint8_t input[8192], output[8192], nonce[32] = {1}, hash[48];
    cxltee_time_config_t clock = {
        .minimum_hz = 100, .maximum_hz = 100, .max_roundtrip_ticks = 1000, .max_age_ticks = 360000};
    memcpy(clock.authority, time_public, 97);
    size_t n = sizeof(input), m = sizeof(output);
    server_result = CC_ERR_INTERNAL;
    if (td_admission_policy_digest(&policy.admission, hash) != TD_ADMISSION_OK ||
        receive_record(&fpga, input, &n) != CC_OK)
        goto done;
    if (fault == 12) input[0] ^= 1;
    if (fault == 13) input[8] ^= 1;
    if (fault == 14) input[56] ^= 1;
    if (fault == 15) --n;
    if (!td_boot_ready_matches(input, n, policy.runtime_sha384, hash))
        goto done;
    n = sizeof(input);
    if (!cxltee_time_begin(&firmware_time, &clock, nonce, policy.runtime_sha384, hash, 10, output))
        goto done;
    if (fault == 6)
        output[40] ^= 1;
    if (send_record(&fpga, output, 136) != CC_OK || receive_record(&fpga, input, &n) != CC_OK ||
        n != 240 || !cxltee_time_accept(&firmware_time, input, 20))
        goto done;
    if (cxltee_control_init(&server, &fpga_platform, chain, chain_length) != CC_OK)
        goto done;
    while (server.responder.state != CC_RSP_ESTABLISHED) {
        n = sizeof(input);
        m = sizeof(output);
        if (receive_record(&fpga, input, &n) != CC_OK ||
            cc_responder_handle(&server.responder, input, n, output, &m) != CC_OK ||
            send_record(&fpga, output, m) != CC_OK)
            goto done;
    }
    if (cxltee_control_begin_enrollment(&server, &policy.admission, &admission_services,
                                        policy.runtime_sha384) != CC_OK)
        goto done;
    while (server.storage.enroll.context.phase != TD_ENROLL_ADMITTED) {
        n = sizeof(input);
        m = sizeof(output);
        if (receive_record(&fpga, input, &n) != CC_OK ||
            td_enroll_handle(&server.storage.enroll.context, input, n, output, &m) !=
                TD_ENROLL_OK ||
            (fault == 9 && server.storage.enroll.context.phase == TD_ENROLL_ADMITTED) ||
            send_record(&fpga, output, m) != CC_OK)
            goto done;
    }
    if (cxltee_control_enter_gpu(&server, &fpga_platform, exchange, &fpga) != CC_OK)
        goto done;
    cc_session_t *g = &server.storage.gpu.requester;
    if (cc_session_open(g, 0x11, CC_SPDM_HASH_SHA_384, 0) != CC_OK ||
        cc_session_authenticate_peer_p384(g, gpu.identity_pub, gpu.identity_pub_len) != CC_OK ||
        cc_session_rm_start(g) != CC_OK ||
        (boot_mode?cxltee_control_start_rm_boot:cxltee_control_start_rm)(&server) != CC_OK ||
        (boot_mode?td_gpu_relay_handoff_boot:td_gpu_relay_handoff)(&server.storage.gpu.relay) != CC_OK)
        goto done;
    if(boot_mode){
        if(td_gpu_maintenance_server_init_boot(&server.storage.gpu.maintenance,
            &server.storage.gpu.rm_service,&server.storage.gpu.relay,
            server.storage.gpu.evidence,sizeof server.storage.gpu.evidence,modeled_gpu_authorize)!=CC_OK)
            goto done;
    }else{
    if (td_gpu_maintenance_server_init(&server.storage.gpu.maintenance,
                                       &server.storage.gpu.rm_service, &server.storage.gpu.relay,
                                       server.storage.gpu.evidence,
                                       sizeof(server.storage.gpu.evidence)) != CC_OK)
        goto done;
    }
    while (!atomic_load(&stopping)) {
        n = sizeof(input);
        m = sizeof(output);
        if (receive_record(&fpga, input, &n) != CC_OK) {
            if (atomic_load(&stopping))
                server_result = CC_OK;
            goto done;
        }
        cc_status_t status =
            n == TD_GPU_MAINT_REQUEST_BYTES
                ? td_gpu_maintenance_handle(&server.storage.gpu.maintenance, input, n, output, &m)
                : td_rm_server_handle(&server.storage.gpu.rm_service, input, n, output, &m);
        if (status != CC_OK || send_record(&fpga, output, m) != CC_OK)
            goto done;
    }
    server_result = CC_OK;
done:
    shutdown(fpga.fd, SHUT_RDWR);
    return NULL;
}

static void setup(unsigned mode) {
    memset(&client, 0, sizeof(client));
    memset(&server, 0, sizeof(server));
    memset(&firmware_time, 0, sizeof(firmware_time));
    memset(&policy, 0, sizeof(policy));
    fault = mode;
    backend_calls = 0;
    td.seed = 31;
    fpga.seed = 73;
    int sockets[2];
    CHECK(socketpair(AF_UNIX, SOCK_SEQPACKET, 0, sockets) == 0);
    td.fd = sockets[0];
    fpga.fd = sockets[1];
    struct timeval timeout = {.tv_sec = 2};
    CHECK(!setsockopt(td.fd, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout)));
    CHECK(!setsockopt(fpga.fd, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout)));
    policy.device.root_der = root_der;
    policy.device.root_der_length = sizeof(root_der);
    br_sha256_context h;
    br_sha256_init(&h);
    br_sha256_update(&h, leaf_der, sizeof(leaf_der));
    br_sha256_out(&h, policy.device.leaf_sha256);
    if (fault == 8)
        policy.device.leaf_sha256[0] ^= 1;
    policy.admission = (td_admission_policy_t){
        .version = 2, .epoch = 7, .challenge_ticks = 1000, .lease_ticks = 5000};
    policy.admission.tdinfo[16] = 1;
    policy.runtime_sha384[0] = 1;
    memcpy(policy.time_authority, time_public, 97);
    memset(chain, 0, sizeof(chain));
    chain_length = 52 + sizeof(root_der) + sizeof(leaf_der);
    chain[0] = (uint8_t)chain_length;
    chain[1] = (uint8_t)(chain_length >> 8);
    br_sha384_context hash;
    br_sha384_init(&hash);
    br_sha384_update(&hash, root_der, sizeof(root_der));
    br_sha384_out(&hash, chain + 4);
    memcpy(chain + 52, root_der, sizeof(root_der));
    memcpy(chain + 52 + sizeof(root_der), leaf_der, sizeof(leaf_der));
    static const uint8_t modeled_gpu_chain[512] = {1, 2, 3};
    lb_init(&gpu, &gpu_platform, modeled_gpu_chain, sizeof(modeled_gpu_chain), NULL, 0);
    gpu.hash = CC_HASH_SHA384;
    gpu.hash_len = 48;
    gpu.maintenance_period = 1;
    atomic_store(&stopping, 0);
}
int main(void) {
    uint8_t ready[TD_BOOT_READY_BYTES], runtime[48] = {1}, digest[48] = {2};
    td_boot_ready_encode(ready, runtime, digest);
    CHECK(td_boot_ready_matches(ready, sizeof ready, runtime, digest));
    for (unsigned i = 0; i < sizeof ready; ++i) {
        ready[i] ^= 1;
        CHECK(!td_boot_ready_matches(ready, sizeof ready, runtime, digest));
        ready[i] ^= 1;
    }
    CHECK(!td_boot_ready_matches(ready, sizeof ready - 1, runtime, digest));
    CHECK(!td_boot_ready_matches(ready, sizeof ready + 1, runtime, digest));
    CHECK(!td_boot_ready_matches(NULL, sizeof ready, runtime, digest));
    for (boot_mode=0;boot_mode<2;++boot_mode)
    for (unsigned prepared = 0; prepared < 2; ++prepared)
    for (unsigned mode = 0; mode <= 15; ++mode) {
        setup(mode);
        pthread_t worker;
        CHECK(!pthread_create(&worker, NULL, firmware_worker, NULL));
        uint32_t id = 0xdeadbeef;
        td_gpu_bootstrap_io_t bounded_mailbox = mailbox;
        td_lab_bootstrap_services_t bounded_services = services;
        if (mode == 11) bounded_mailbox.max_records = 1;
        bounded_services.mailbox = &bounded_mailbox;
        cc_status_t status = CC_OK;
        if (prepared) {
            id = 0;
            status = td_lab_bootstrap_prepare(&client, &policy, &bounded_services);
            if (status == CC_OK) {
                CHECK(client.phase == TD_LAB_BOOTSTRAP_PREPARED && !backend_calls);
                CHECK(zero(&client.rm, sizeof(client.rm)) && !client.gpu.session_id);
                CHECK(td_lab_bootstrap_prepare(&client, &policy, &bounded_services) == CC_ERR_STATE);
            }
        }
        if (status == CC_OK)
            status = (boot_mode?td_lab_bootstrap_open_boot:td_lab_bootstrap_open)(&client, &policy, &bounded_services, gpu_backend, NULL, &id);
        if (!mode) {
            if (status != CC_OK)
                fprintf(stderr, "open status=%d server phase=%u responder=%d backend_calls=%u\n",
                        status, server.phase, server.responder.state, backend_calls);
            CHECK(status == CC_OK && id && id == server.storage.gpu.requester.session_id);
            if(boot_mode){
                CHECK(client.phase==TD_LAB_BOOTSTRAP_BOOT_KEYS);
                CHECK(td_lab_bootstrap_authorize(&client)==CC_OK);
                CHECK(td_lab_bootstrap_authorize(&client)==CC_ERR_STATE);
            }
            CHECK(client.phase == TD_LAB_BOOTSTRAP_READY && client.rm.phase == TD_RM_READY);
            CHECK(zero(&client.enrollment, sizeof(client.enrollment)) &&
                  zero(&client.peer, sizeof(client.peer)));
            td_rm_request_t request = {TD_RM_GLOBAL_GET, 0, 0, 0, 0};
            td_rm_reply_t reply;
            CHECK(td_rm_client_call(&client.rm, &request, &reply) == CC_OK);
            CHECK(!memcmp(reply.keys, server.storage.gpu.requester.rm.globals[0].key, 32));
            size_t n = 0;
            CHECK(td_gpu_maintenance_call(&client.maintenance, TD_GPU_MAINT_HEARTBEAT, NULL, 0,
                                          NULL, &n) == CC_OK);
            request.op = TD_RM_INFO;
            CHECK(td_rm_client_call(&client.rm, &request, &reply) == CC_OK);
            memset(&reply, 0, sizeof(reply));
        } else {
            CHECK(status != CC_OK && !id && client.phase == TD_LAB_BOOTSTRAP_FAILED);
            CHECK(zero(&client.session.secrets, sizeof(client.session.secrets)));
            CHECK(zero(&client.session.records, sizeof(client.session.records)));
            CHECK(zero(&client.rm, sizeof(client.rm)) &&
                  zero(&client.maintenance, sizeof(client.maintenance)));
            if (mode < 7 || mode == 8 || mode == 9 || mode == 11 || mode >= 12)
                CHECK(!backend_calls);
            unsigned step = mode == 1 || mode == 2 || mode == 6 || mode >= 12 ? TD_LAB_STEP_TIME :
                mode == 8 ? TD_LAB_STEP_IDENTITY :
                mode == 7 || mode == 10 || mode == 11 ? TD_LAB_STEP_GPU : TD_LAB_STEP_ADMISSION;
            CHECK(client.step == step);
        }
        atomic_store(&stopping, 1);
        shutdown(td.fd, SHUT_RDWR);
        CHECK(!pthread_join(worker, NULL));
        if (!mode)
            CHECK(server_result == CC_OK);
        close(td.fd);
        close(fpga.fd);
        td_lab_bootstrap_close(&client);
        CHECK(zero(&client, sizeof(client)));
        cxltee_control_close(&server);
    }
    /* An authenticated boot handoff is not a fully authorized handoff, and
     * the boot client must not silently accept a different protocol either. */
    for(boot_mode=0;boot_mode<2;++boot_mode){
        setup(0);pthread_t worker;uint32_t id=0;
        CHECK(!pthread_create(&worker,NULL,firmware_worker,NULL));
        CHECK((boot_mode?td_lab_bootstrap_open:td_lab_bootstrap_open_boot)(
            &client,&policy,&services,gpu_backend,NULL,&id)==CC_ERR_AUTH);
        CHECK(!id && client.phase==TD_LAB_BOOTSTRAP_FAILED && zero(&client.rm,sizeof client.rm));
        atomic_store(&stopping,1);shutdown(td.fd,SHUT_RDWR);
        CHECK(!pthread_join(worker,NULL));close(td.fd);close(fpga.fd);
        td_lab_bootstrap_close(&client);cxltee_control_close(&server);
    }
    boot_mode=0;
    /* A prepared identity is neither GPU authorization nor a transferable
     * capability. Replacing either borrowed configuration fails and scrubs it;
     * cancellation before GPU boot needs no GPU callback. */
    for (unsigned changed = 0; changed < 3; ++changed) {
        setup(0);
        pthread_t worker;
        CHECK(!pthread_create(&worker, NULL, firmware_worker, NULL));
        CHECK(td_lab_bootstrap_prepare(&client, &policy, &services) == CC_OK);
        CHECK(!backend_calls && client.phase == TD_LAB_BOOTSTRAP_PREPARED);
        td_lab_bootstrap_policy_t copied_policy = policy;
        td_lab_bootstrap_services_t copied_services = services;
        uint32_t id = 0xdeadbeef;
        if (changed < 2) {
            CHECK(td_lab_bootstrap_open(&client, changed ? &policy : &copied_policy,
                  changed ? &copied_services : &services, gpu_backend, NULL, &id) == CC_ERR_VERIFY);
            CHECK(!id && client.phase == TD_LAB_BOOTSTRAP_FAILED && !backend_calls);
            CHECK(zero(&client.session.secrets, sizeof(client.session.secrets)));
        }
        td_lab_bootstrap_close(&client);
        CHECK(zero(&client, sizeof(client)) && !backend_calls);
        atomic_store(&stopping, 1);
        shutdown(td.fd, SHUT_RDWR);
        CHECK(!pthread_join(worker, NULL));
        close(td.fd); close(fpga.fd);
        cxltee_control_close(&server);
    }
    printf("Lab bootstrap: %u checks PASS; actual signed time, FPGA identity, TD enrollment, GPU "
           "relay, RM and heartbeat; modeled hardware\n",
           assertions);
    return 0;
}
