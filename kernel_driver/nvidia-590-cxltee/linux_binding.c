/* SPDX-License-Identifier: MIT */
#include "linux_binding.h"
#include "td_adapter.h"
#include "td_lab_time.h"
#include "cc_record_scratch.h"
#include "os_mailbox.h"
#include "os-interface.h"
#include <stdarg.h>
#include <string.h>

/* These immutable, PUBLIC deployment inputs are generated after physical
 * enrollment. No default identity, test key or permissive policy is linked. */
extern const td_lab_bootstrap_policy_t cxltee_td_client_policy;
extern const td_lab_time_policy_t cxltee_td_lab_time_policy;
extern const int cxltee_compile_only_build;
static struct {
    void *io;
    const void *owner;
} transport;
static td_lab_time_t lab_time;
static void log_public(const char *format, ...) {
    va_list args;
    va_start(args, format);
    os_log_error(format, args);
    va_end(args);
}

static cc_status_t sent(void *ctx, const uint8_t *p, size_t n) {
    (void)ctx;
    return n <= 8192 && os_cxltee_send(transport.io, p, (NvU32)n) == NV_OK ? CC_OK : CC_ERR_INTERNAL;
}
static cc_status_t received(void *ctx, uint8_t *p, size_t *n) {
    NvU32 length;
    (void)ctx;
    if (!n || *n > 8192) return CC_ERR_SIZE;
    length = (NvU32)*n; *n = 0;
    if (os_cxltee_receive(transport.io, p, &length) != NV_OK) return CC_ERR_INTERNAL;
    *n = length;
    return CC_OK;
}
static cc_status_t exchange(void *ctx, const uint8_t *p, size_t n, uint8_t *q, size_t *m) {
    cc_status_t result = sent(ctx, p, n);
    return result == CC_OK ? received(ctx, q, m) : result;
}
static cc_status_t random_bytes(void *ctx, uint8_t *out, size_t n) {
    (void)ctx;
    if (!out || n > 65535) return CC_ERR_SIZE;
    return os_get_random_bytes(out, (NvU16)n) == NV_OK ? CC_OK : CC_ERR_INTERNAL;
}
static cc_status_t forbidden_install(void *ctx, unsigned slot, const uint8_t *key, size_t n) {
    (void)ctx; (void)slot; (void)key; (void)n;
    return CC_ERR_UNSUPPORTED; /* Only FPGA firmware derives/installs GPU keys. */
}
static int monotonic(void *ctx, uint64_t *ticks) {
    NvU64 n;
    (void)ctx;
    if (os_cxltee_monotonic_ns(&n) != NV_OK) return 0;
    *ticks = n;
    return 1;
}
static cc_status_t time_authorization(void *ctx, const uint8_t request[136], uint8_t reply[240]) {
    (void)ctx;
    if (!td_lab_time_begin(&lab_time, &cxltee_td_lab_time_policy, monotonic, &transport, request))
        return CC_ERR_VERIFY;
    NvU32 n = 240;
    if (os_cxltee_authority(transport.io, 1, request, 136, reply, &n) != NV_OK || n != 240 ||
        !td_lab_time_accept(&lab_time, reply)) return CC_ERR_VERIFY;
    return CC_OK;
}
static cc_status_t td_authorization(void *ctx, const td_lab_client_challenge_t *c, uint8_t reply[208]) {
    uint8_t request[345];
    NvU32 n = 208;
    (void)ctx;
    for (unsigned i = 0; i < 8; ++i) request[i] = c->challenge.generation >> (8 * i);
    memcpy(request + 8, c->challenge.nonce, 32);
    memcpy(request + 40, c->challenge.policy_digest, 48);
    memcpy(request + 88, c->challenge.fpga_identity, 48);
    memcpy(request + 136, c->challenge.reportdata, 64);
    memcpy(request + 200, c->channel_binding, 48);
    memcpy(request + 248, c->endpoint_public_key, 97);
    NV_STATUS result = os_cxltee_authority(transport.io, 2, request, sizeof(request), reply, &n);
    memset(request, 0, sizeof(request));
    return result == NV_OK && n == 208 ? CC_OK : CC_ERR_VERIFY;
}
static const cc_platform_t platform = {
    .send_recv = exchange, .random = random_bytes, .key_install = forbidden_install, .ctx = &transport,
};
static const td_gpu_bootstrap_io_t mailbox = {received, sent, exchange, &transport, 4096};
static const td_lab_bootstrap_services_t services = {
    &platform, &mailbox, td_lab_time_certificate, td_lab_time_admission, &lab_time,
    time_authorization, td_authorization, &transport,
};
static void *allocate_zero(size_t n) {
    void *p = NULL;
    if (os_alloc_mem(&p, n) != NV_OK) return NULL;
    memset(p, 0, n);
    return p;
}
static void free_private(void *p) { os_free_mem(p); }
/* RM executes on a 12-KiB alternate stack. The record layer scrubs this
 * TD-private allocation before freeing it, including authentication failures. */
void *cc_record_private_allocate(size_t n) { return allocate_zero(n); }
void cc_record_private_release(void *p) { free_private(p); }
static NV_STATUS acquire(void *ctx, const void *owner) {
    (void)ctx;
    if (transport.owner || transport.io) return NV_ERR_IN_USE;
    NV_STATUS result = os_cxltee_acquire(&transport.io);
    if (result == NV_OK) transport.owner = owner;
    return result;
}
static void release(void *ctx, const void *owner) {
    (void)ctx;
    if (transport.owner != owner) return;
    os_cxltee_release(transport.io);
    td_lab_time_close(&lab_time);
    memset(&transport, 0, sizeof(transport));
}
static void failed(void *ctx, uint32_t step, int error) {
    (void)ctx;
    log_public("CXLTEE operator-lab bootstrap failed: step=%u error=%d\n", step, error);
}
static const CXLTEE_TD_BINDING binding = {
    &cxltee_td_client_policy, &services, allocate_zero, free_private, acquire, release, failed, &transport,
};
NV_STATUS cxlteeTdRegisterLinux(void *gpu_owner) {
    if (cxltee_compile_only_build) {
        log_public("CXLTEE: compile-only fixture build; physical bootstrap is disabled\n");
        return NV_ERR_NOT_SUPPORTED;
    }
    if (cxltee_td_lab_time_policy.operator_controls_vm_clock != 1 ||
        memcmp(cxltee_td_lab_time_policy.authority, cxltee_td_client_policy.time_authority, 97))
        return NV_ERR_INVALID_STATE;
    log_public("CXLTEE: OPERATOR-APPROVED LAB profile; operator trusts VM clock configuration; "
                 "not Intel TD attestation or production trusted time\n");
    return cxlteeTdRegisterPrepared(gpu_owner, &binding);
}
