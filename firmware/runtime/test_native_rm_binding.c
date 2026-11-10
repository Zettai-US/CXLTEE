/* Public synthetic fixture: C-derived RM H2D key -> modeled native K2 slot. */
#include "native_control.h"
#include "cc_session.h"
#ifdef CXLTEE_RV64_KAT
/* Freestanding RV64 execution shares the production soft-float crypto archive. */
#define assert(condition) do { if (!(condition)) __builtin_trap(); } while (0)
#else
#include <assert.h>
#include <stdio.h>
#endif
#include <string.h>

cc_status_t cxltee_native_bind_rm_h2d(cc_session_t *, const cxltee_native_io_t *,
                                      uint64_t, uint64_t, uint64_t,
                                      const uint8_t rm_keyout[32]);

typedef struct {
    uint32_t words[128], status;
    unsigned installs, revokes, writes;
    int stuck;
} model_t;

static uint32_t read32(void *opaque, uintptr_t address)
{
    model_t *m = opaque;
    assert(address >= CXLTEE_NATIVE_BASE && address < CXLTEE_NATIVE_BASE + 512u);
    if (address == CXLTEE_NATIVE_BASE + 4u) return m->status;
    return m->words[(address - CXLTEE_NATIVE_BASE) / 4u];
}

static void write32(void *opaque, uintptr_t address, uint32_t value)
{
    model_t *m = opaque;
    assert(address >= CXLTEE_NATIVE_BASE && address < CXLTEE_NATIVE_BASE + 512u);
    unsigned word = (unsigned)((address - CXLTEE_NATIVE_BASE) / 4u);
    m->words[word] = value;
    ++m->writes;
    if (word == 0u && value == 4u) {
        ++m->installs;
        m->status = m->stuck ? CXLTEE_NATIVE_BUSY_BIT : CXLTEE_NATIVE_INSTALLED;
    }
    if (word == 0u && value == 2u) {
        ++m->revokes;
        m->status = 0u;
    }
}

static void fence_io(void *opaque) { (void)opaque; }
static cxltee_native_io_t make_io(model_t *model)
{
    return (cxltee_native_io_t){{read32, write32, fence_io, model, 4u}, NULL};
}

static cc_session_t session;
static cc_rm_channel_material_t material;
static void start(void)
{
    memset(&session, 0, sizeof session);
    memset(&material, 0, sizeof material);
    session.state = CC_SESSION_ESTABLISHED;
    session.peer_authenticated = 1;
    session.custody = CC_CUSTODY_FIRMWARE;
    session.secrets.hash = CC_HASH_SHA384;
    for (unsigned i = 0; i < 48u; ++i)
        session.secrets.export_master_secret[i] = (uint8_t)i;
    assert(cc_session_rm_start(&session) == CC_OK);
    assert(cc_session_rm_allocate_channel(&session, 7u, 1u, &material) == CC_OK);
}

static void assert_c_key_installed(const model_t *m)
{
    for (unsigned i = 0; i < 8u; ++i) {
        uint32_t v = ((uint32_t)material.h2d[4u*i] << 24) |
                     ((uint32_t)material.h2d[4u*i + 1u] << 16) |
                     ((uint32_t)material.h2d[4u*i + 2u] << 8) |
                     material.h2d[4u*i + 3u];
        assert(m->words[28u + i] == v);
    }
    assert(m->words[2] == 1u && m->words[3] == 0u);
    assert(m->words[6] == 9u && m->words[7] == 0u);
}

#ifdef CXLTEE_RV64_VECTOR
/* Public fixture only: export the synthetic C-derived slot words for the
 * separate RTL MMIO integration test. Production firmware has no such path. */
static void rv_write(const char *data, unsigned length)
{
    register long result __asm__("a0") = 1;
    register const char *buffer __asm__("a1") = data;
    register long count __asm__("a2") = length;
    register long syscall __asm__("a7") = 64;
    __asm__ volatile("ecall" : "+r"(result) : "r"(buffer), "r"(count), "r"(syscall) : "memory");
    assert(result == (long)length);
}
static void emit_public_key_vector(const model_t *m)
{
    static const char start_marker[] = "NATIVE_KEY_VECTOR_BEGIN\n";
    static const char end_marker[] = "NATIVE_KEY_VECTOR_END\n";
    static const char hex[] = "0123456789abcdef";
    char lines[8u * 9u];
    for (unsigned i = 0; i < 8u; ++i) {
        uint32_t word = m->words[28u + i];
        for (unsigned nibble = 0; nibble < 8u; ++nibble)
            lines[i * 9u + nibble] = hex[(word >> (28u - 4u * nibble)) & 15u];
        lines[i * 9u + 8u] = '\n';
    }
    rv_write(start_marker, sizeof start_marker - 1u);
    rv_write(lines, sizeof lines);
    rv_write(end_marker, sizeof end_marker - 1u);
    memset(lines, 0, sizeof lines);
}
#endif

int main(void)
{
    model_t m = {0};
    cxltee_native_io_t io = make_io(&m);
    start();
    assert(cxltee_native_bind_rm_h2d(&session, &io, 7u, 1u, 9u,
                                     material.h2d) == CC_OK);
    assert(m.installs == 1u && !m.revokes);
    assert(session.rm.pinned_cookie == 7u && session.rm.pinned_generation == 1u);
    assert_c_key_installed(&m);
#ifdef CXLTEE_RV64_VECTOR
    emit_public_key_vector(&m);
#endif

    /* A repeated bind is terminal; an installed slot cannot be silently reused. */
    assert(cxltee_native_bind_rm_h2d(&session, &io, 7u, 1u, 9u,
                                     material.h2d) == CC_ERR_STATE);
    assert(m.installs == 1u && m.revokes == 1u && session.state == CC_SESSION_FAILED);

    memset(&m, 0, sizeof m); start();
    uint8_t wrong[32]; memcpy(wrong, material.h2d, sizeof wrong); wrong[13] ^= 1u;
    assert(cxltee_native_bind_rm_h2d(&session, &io, 7u, 1u, 9u,
                                     wrong) == CC_ERR_AUTH);
    assert(!m.installs && m.revokes == 1u && session.state == CC_SESSION_FAILED);
    assert(!session.rm.active);

    memset(&m, 0, sizeof m); start(); m.stuck = 1;
    assert(cxltee_native_bind_rm_h2d(&session, &io, 7u, 1u, 9u,
                                     material.h2d) == CC_ERR_INTERNAL);
    assert(m.installs == 1u && m.revokes == 1u && session.state == CC_SESSION_FAILED);

    memset(&m, 0, sizeof m); start(); m.status = CXLTEE_NATIVE_INSTALLED;
    assert(cxltee_native_bind_rm_h2d(&session, &io, 7u, 1u, 9u,
                                     material.h2d) == CC_ERR_INTERNAL);
    assert(!m.installs && m.revokes == 1u && session.state == CC_SESSION_FAILED);

    memset(&m, 0, sizeof m); start();
    assert(cxltee_native_bind_rm_h2d(&session, &io, 8u, 1u, 9u,
                                     material.h2d) == CC_ERR_STATE);
    assert(!m.installs && m.revokes == 1u && session.state == CC_SESSION_FAILED);

    memset(&m, 0, sizeof m); start();
    assert(cxltee_native_bind_rm_h2d(&session, NULL, 7u, 1u, 9u,
                                     material.h2d) == CC_ERR_NULL);
    assert(!m.writes && session.rm.active);
#ifdef CXLTEE_RV64_KAT
    static const char message[] = "NATIVE RM BIND KAT PASSED (RV64 modeled MMIO)\n";
    register long fd __asm__("a0") = 1;
    register const char *data __asm__("a1") = message;
    register long count __asm__("a2") = sizeof message - 1u;
    register long syscall __asm__("a7") = 64;
    __asm__ volatile("ecall" : "+r"(fd) : "r"(data), "r"(count), "r"(syscall) : "memory");
#else
    printf("NATIVE RM BIND KAT PASSED (hosted modeled MMIO)\n");
#endif
    return 0;
}
