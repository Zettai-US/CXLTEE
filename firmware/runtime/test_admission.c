#include "admission.h"
#include "platform.h"
#include "sb_trust_mmio.h"

#include <stdint.h>
#include <stdio.h>
#include <string.h>

typedef struct {
    uint32_t trust_status;
    uint32_t session_status;
    uint32_t boot_state;
    uintptr_t address[32];
    uint32_t value[32];
    unsigned writes;
    unsigned receipt_after, receipt_reads;
    int native_commit, drop_receipt, lose_root_on_commit;
} fake_t;

static uint32_t read32(void *opaque, uintptr_t address)
{
    fake_t *fake = opaque;
    if (address == CXLTEE_TRUST_BASE + SB_TRUST_STATUS)
        return fake->trust_status;
    if (address == CXLTEE_SESSION_STATUS_ADDR) {
        if (fake->native_commit && !fake->drop_receipt &&
            ++fake->receipt_reads >= fake->receipt_after)
            fake->session_status |= CXLTEE_SESSION_STATUS_CONTEXT_LIVE;
        return fake->session_status;
    }
    if (address == CXLTEE_BOOT_STATE_ADDR)
        return fake->boot_state;
    return 0u;
}

static void write32(void *opaque, uintptr_t address, uint32_t value)
{
    fake_t *fake = opaque;
    if (fake->writes < 32u) {
        fake->address[fake->writes] = address;
        fake->value[fake->writes] = value;
        ++fake->writes;
    }
    if (address == CXLTEE_TRUST_BASE + SB_TRUST_ATTEST_COMMIT &&
        value == (SB_TRUST_ATTEST_COMMIT_VALID | SB_TRUST_ATTEST_ALLOW))
        fake->trust_status |= SB_TRUST_STATUS_ATTESTATION_AUTHORIZED;
    if (address == CXLTEE_SESSION_COMMAND_ADDR &&
        value == CXLTEE_SESSION_CMD_COMMIT) {
        if (fake->session_status & CXLTEE_SESSION_STATUS_NATIVE_PROFILE) {
            fake->native_commit = 1;
            if (fake->lose_root_on_commit)
                fake->trust_status |= SB_TRUST_STATUS_ROOT_LOST;
        } else {
            fake->session_status |= CXLTEE_SESSION_STATUS_CRYPTO_READY;
            fake->boot_state = CXLTEE_BOOT_RUN;
        }
    }
    if (address == CXLTEE_SESSION_COMMAND_ADDR && value == CXLTEE_SESSION_CMD_REVOKE) {
        fake->native_commit = 0;
        fake->session_status &= ~CXLTEE_SESSION_STATUS_CONTEXT_LIVE;
    }
}

static void fence(void *opaque) { (void)opaque; }

static int find_write(const fake_t *fake, uintptr_t address, uint32_t value)
{
    for (unsigned i = 0u; i < fake->writes; ++i)
        if (fake->address[i] == address && fake->value[i] == value)
            return (int)i;
    return -1;
}

static unsigned tests;
static unsigned failures;
static void expect(int condition, const char *name)
{
    ++tests;
    if (condition) printf("PASS: %s\n", name);
    else { ++failures; fprintf(stderr, "FAIL: %s\n", name); }
}

static void expect_no_session_commit(
    const cxltee_runtime_admission_io_t *io, fake_t *fake,
    uint32_t trust_status, uint32_t session_status, const char *name)
{
    memset(fake, 0, sizeof *fake);
    fake->boot_state = CXLTEE_BOOT_POLICY_LOCKED;
    fake->trust_status = trust_status;
    fake->session_status = session_status;
    expect(!cxltee_runtime_activate_data_plane(io, 1u, 0u, 0u, 0u) &&
           find_write(fake, CXLTEE_SESSION_COMMAND_ADDR,
                      CXLTEE_SESSION_CMD_COMMIT) < 0,
           name);
}

int main(void)
{
    fake_t fake;
    cxltee_runtime_admission_io_t io = {
        read32, write32, fence, &fake, 8u
    };

    const uint32_t foundation = SB_TRUST_STATUS_RUNTIME_VALID |
                                SB_TRUST_STATUS_DEBUG_POLICY_OK |
                                SB_TRUST_STATUS_IOPMP_LOCKED |
                                SB_TRUST_STATUS_ROOT_READY;
    memset(&fake,0,sizeof fake);fake.boot_state=CXLTEE_BOOT_POLICY_LOCKED;
    fake.trust_status=foundation;
    expect(cxltee_runtime_waiting_for_gpu(&io) && !fake.writes,"boot keys do not open hardware data gates");
    const uint32_t forbidden_boot_keys[]={CXLTEE_SESSION_STATUS_KEYS_READY,
        CXLTEE_SESSION_STATUS_GPU_KEYS_READY,CXLTEE_SESSION_STATUS_PRODUCER_KEY_READY,
        CXLTEE_SESSION_STATUS_CRYPTO_READY,CXLTEE_SESSION_STATUS_CONTEXT_LIVE};
    for(unsigned i=0;i<sizeof forbidden_boot_keys/sizeof forbidden_boot_keys[0];++i){
        fake.session_status=forbidden_boot_keys[i];
        expect(!cxltee_runtime_waiting_for_gpu(&io),"boot rejects any installed data key or context");
    }
    fake.session_status=0;fake.trust_status|=SB_TRUST_STATUS_ATTESTATION_AUTHORIZED;
    expect(!cxltee_runtime_waiting_for_gpu(&io),"authorized GPU is not boot-only");
    fake.trust_status=foundation|SB_TRUST_STATUS_ROOT_LOST;
    expect(!cxltee_runtime_waiting_for_gpu(&io),"boot rejects root loss");
    const uint32_t all_key_domains = CXLTEE_SESSION_STATUS_KEYS_READY |
                                     CXLTEE_SESSION_STATUS_GPU_KEYS_READY |
                                     CXLTEE_SESSION_STATUS_PRODUCER_KEY_READY;
    const uint32_t session_ready = all_key_domains |
                                   CXLTEE_SESSION_STATUS_TRANSPORT_READY;
    const struct {
        uint32_t bit;
        const char *name;
    } foundation_requirements[] = {
        {SB_TRUST_STATUS_RUNTIME_VALID,
         "missing runtime-valid foundation blocks session commit"},
        {SB_TRUST_STATUS_DEBUG_POLICY_OK,
         "missing debug-policy foundation blocks session commit"},
        {SB_TRUST_STATUS_IOPMP_LOCKED,
         "missing IOPMP-lock foundation blocks session commit"},
        {SB_TRUST_STATUS_ROOT_READY,
         "missing root-ready foundation blocks session commit"},
    };

    memset(&fake, 0, sizeof fake);
    fake.boot_state = CXLTEE_BOOT_POLICY_LOCKED;
    fake.trust_status = foundation;
    expect(cxltee_runtime_authorize_gpu(&io, UINT32_C(0x12345678)),
           "trusted GPU session is authorized in POLICY_LOCKED");
    expect(find_write(&fake, CXLTEE_SESSION_ID_LO_ADDR,
                      UINT32_C(0x12345678)) >= 0 &&
           find_write(&fake, CXLTEE_TRUST_BASE + SB_TRUST_ATTEST_SESSION_LO,
                      UINT32_C(0x12345678)) >= 0,
           "hardware current and attested session IDs are identical");

    unsigned before = fake.writes;
    expect(cxltee_runtime_waiting_for_rm(&io) && fake.writes == before,
           "verified GPU remains POLICY_LOCKED without installing keys or committing");
    const uint32_t forbidden_pending[] = {
        CXLTEE_SESSION_STATUS_KEYS_READY, CXLTEE_SESSION_STATUS_GPU_KEYS_READY,
        CXLTEE_SESSION_STATUS_PRODUCER_KEY_READY, CXLTEE_SESSION_STATUS_CRYPTO_READY
    };
    for (unsigned i = 0; i < sizeof forbidden_pending / sizeof forbidden_pending[0]; ++i) {
        fake.session_status = forbidden_pending[i];
        expect(!cxltee_runtime_waiting_for_rm(&io) && fake.writes == before,
               "pending RM state rejects premature key or crypto readiness");
    }
    fake.session_status = 0;
    fake.trust_status |= SB_TRUST_STATUS_ROOT_LOST;
    expect(!cxltee_runtime_waiting_for_rm(&io), "pending RM state rejects lost root");
    fake.trust_status &= ~SB_TRUST_STATUS_ROOT_LOST;
    fake.trust_status &= ~SB_TRUST_STATUS_ATTESTATION_AUTHORIZED;
    expect(!cxltee_runtime_waiting_for_rm(&io), "pending RM state requires GPU authorization");
    fake.trust_status |= SB_TRUST_STATUS_ATTESTATION_AUTHORIZED;

    fake.session_status = CXLTEE_SESSION_STATUS_PRODUCER_KEY_READY;
    expect(!cxltee_runtime_waiting_for_native_rm(&io),
           "native runtime rejects a legacy bitstream");
    fake.session_status |= CXLTEE_SESSION_STATUS_NATIVE_PROFILE;
    expect(cxltee_runtime_waiting_for_native_rm(&io) && fake.writes == before,
           "native RM wait requires the installed producer K1 while policy stays locked");
    fake.session_status = 0;
    expect(!cxltee_runtime_waiting_for_native_rm(&io),
           "native RM wait refuses a missing producer K1");
    const uint32_t forbidden_native[] = {
        CXLTEE_SESSION_STATUS_KEYS_READY, CXLTEE_SESSION_STATUS_GPU_KEYS_READY,
        CXLTEE_SESSION_STATUS_CRYPTO_READY, CXLTEE_SESSION_STATUS_CONTEXT_LIVE
    };
    for (unsigned i = 0; i < sizeof forbidden_native / sizeof forbidden_native[0]; ++i) {
        fake.session_status = CXLTEE_SESSION_STATUS_PRODUCER_KEY_READY |
                              CXLTEE_SESSION_STATUS_NATIVE_PROFILE |
                              forbidden_native[i];
        expect(!cxltee_runtime_waiting_for_native_rm(&io),
               "native RM wait refuses premature data-plane key or crypto readiness");
    }
    fake.session_status = CXLTEE_SESSION_STATUS_PRODUCER_KEY_READY |
                          CXLTEE_SESSION_STATUS_NATIVE_PROFILE;
    fake.boot_state = CXLTEE_BOOT_RUN;
    expect(!cxltee_runtime_waiting_for_native_rm(&io),
           "native RM wait refuses RUN state");
    fake.boot_state = CXLTEE_BOOT_POLICY_LOCKED;
    fake.trust_status &= ~SB_TRUST_STATUS_ATTESTATION_AUTHORIZED;
    expect(!cxltee_runtime_waiting_for_native_rm(&io),
           "native RM wait requires fresh attestation authorization");
    fake.trust_status |= SB_TRUST_STATUS_ATTESTATION_AUTHORIZED;
    fake.session_status = 0;

    fake.session_status = session_ready;
    expect(cxltee_runtime_activate_data_plane(&io, 7u, 0u, 3u, 9u),
           "keyed session commit reaches RUN");
    expect(!cxltee_runtime_waiting_for_rm(&io), "RUN is not an inactive pending RM state");
    const int epoch_write = find_write(
        &fake, CXLTEE_SESSION_EPOCH_ADDR, 7u);
    const int commit_write = find_write(
        &fake, CXLTEE_SESSION_COMMAND_ADDR, CXLTEE_SESSION_CMD_COMMIT);
    expect(epoch_write >= 0 && commit_write >= 0 && epoch_write < commit_write,
           "generation is bound before the commit pulse");

    for (unsigned i = 0u;
         i < sizeof foundation_requirements / sizeof foundation_requirements[0];
        ++i) {
        expect_no_session_commit(
            &io, &fake,
            (foundation | SB_TRUST_STATUS_ATTESTATION_AUTHORIZED) &
                ~foundation_requirements[i].bit,
            session_ready, foundation_requirements[i].name);
    }
    expect_no_session_commit(
        &io, &fake, foundation, session_ready,
        "missing attestation authorization blocks session commit");
    expect_no_session_commit(
        &io, &fake, foundation | SB_TRUST_STATUS_ATTESTATION_AUTHORIZED,
        session_ready & ~CXLTEE_SESSION_STATUS_KEYS_READY,
        "missing TD key domain blocks session commit");
    expect_no_session_commit(
        &io, &fake, foundation | SB_TRUST_STATUS_ATTESTATION_AUTHORIZED,
        session_ready & ~CXLTEE_SESSION_STATUS_GPU_KEYS_READY,
        "missing GPU key domain blocks session commit");
    expect_no_session_commit(
        &io, &fake, foundation | SB_TRUST_STATUS_ATTESTATION_AUTHORIZED,
        session_ready & ~CXLTEE_SESSION_STATUS_PRODUCER_KEY_READY,
        "missing producer key domain blocks session commit");
    expect_no_session_commit(
        &io, &fake, foundation | SB_TRUST_STATUS_ATTESTATION_AUTHORIZED,
        session_ready & ~CXLTEE_SESSION_STATUS_TRANSPORT_READY,
        "missing transport readiness blocks session commit");

    memset(&fake, 0, sizeof fake);
    fake.boot_state = CXLTEE_BOOT_RUNTIME_VERIFY;
    fake.trust_status = foundation;
    expect(!cxltee_runtime_authorize_gpu(&io, 1u) && fake.writes == 0u,
           "authorization outside POLICY_LOCKED fails before writes");
    fake.boot_state = CXLTEE_BOOT_POLICY_LOCKED;
    fake.trust_status = foundation | SB_TRUST_STATUS_EVIDENCE_ERROR;
    expect(!cxltee_runtime_authorize_gpu(&io, 1u),
           "sticky evidence failure blocks authorization");

    memset(&fake, 0, sizeof fake);
    fake.boot_state = CXLTEE_BOOT_POLICY_LOCKED;
    fake.trust_status = foundation |
                        SB_TRUST_STATUS_ATTESTATION_AUTHORIZED;
    fake.session_status = CXLTEE_SESSION_STATUS_GPU_KEYS_READY;
    expect(!cxltee_runtime_activate_data_plane(&io, 1u, 0u, 0u, 0u) &&
           fake.writes == 0u,
           "GPU keys alone cannot activate without a producer/TD key");

    memset(&fake, 0, sizeof fake);
    fake.boot_state = CXLTEE_BOOT_POLICY_LOCKED;
    fake.trust_status = foundation |
                        SB_TRUST_STATUS_ATTESTATION_AUTHORIZED;
    fake.session_status = CXLTEE_SESSION_STATUS_KEYS_READY |
                          CXLTEE_SESSION_STATUS_GPU_KEYS_READY |
                          CXLTEE_SESSION_STATUS_PRODUCER_KEY_READY;
    expect(!cxltee_runtime_activate_data_plane(&io, 1u, 0u, 0u, 0u),
           "missing transport readiness blocks data-plane commit");
    expect(find_write(&fake, CXLTEE_SESSION_COMMAND_ADDR,
                      CXLTEE_SESSION_CMD_COMMIT) < 0,
           "timeout never emits a session commit");

    cxltee_runtime_revoke(&io);
    expect(find_write(&fake, CXLTEE_SESSION_COMMAND_ADDR,
                      CXLTEE_SESSION_CMD_REVOKE) >= 0,
           "failure path emits session revoke");

    /* Native: RUN follows the protected slot, but success must wait for the
     * independent destination-domain COMMIT receipt. */
    const uint32_t native_ready = CXLTEE_SESSION_STATUS_NATIVE_PROFILE |
        CXLTEE_SESSION_STATUS_PRODUCER_KEY_READY | CXLTEE_SESSION_STATUS_KEYS_READY |
        CXLTEE_SESSION_STATUS_CRYPTO_READY | CXLTEE_SESSION_STATUS_TRANSPORT_READY |
        CXLTEE_SESSION_STATUS_LEASE_READY;
    fake_t native_fixture = { .trust_status = foundation | SB_TRUST_STATUS_ATTESTATION_AUTHORIZED,
        .session_status = native_ready, .boot_state = CXLTEE_BOOT_RUN, .receipt_after = 3u };
    fake = native_fixture;
    expect(!cxltee_runtime_native_active(&io), "installed native slot is not a committed context");
    expect(cxltee_runtime_activate_native(&io, 7u) && fake.receipt_reads == 3u &&
           cxltee_runtime_native_active(&io), "native activation waits for delayed CXL receipt");
    expect(find_write(&fake, CXLTEE_SESSION_EPOCH_ADDR, 7u) >= 0 &&
           find_write(&fake, CXLTEE_SESSION_EPOCH_ADDR, 7u) <
           find_write(&fake, CXLTEE_SESSION_COMMAND_ADDR, CXLTEE_SESSION_CMD_COMMIT),
           "native generation is written before COMMIT");
    expect(cxltee_runtime_refresh_native(&io) &&
           find_write(&fake, CXLTEE_SESSION_COMMAND_ADDR, CXLTEE_SESSION_CMD_REFRESH) >= 0,
           "live authorized native session can renew hardware lease");
    fake.session_status &= ~CXLTEE_SESSION_STATUS_TRANSPORT_READY;
    before = fake.writes;
    expect(cxltee_runtime_refresh_native(&io) && fake.writes > before,
           "busy data writer does not suppress an available control lease renewal");
    fake.session_status &= ~CXLTEE_SESSION_STATUS_LEASE_READY;
    before = fake.writes;
    expect(cxltee_runtime_refresh_native(&io) && fake.writes == before,
           "busy control transport defers refresh without claiming an acknowledgement");
    fake.trust_status |= SB_TRUST_STATUS_ROOT_LOST;
    expect(!cxltee_runtime_refresh_native(&io) && fake.writes == before,
           "lost authority never renews the hardware lease");

    const uint32_t required_native_bits[] = { CXLTEE_SESSION_STATUS_NATIVE_PROFILE,
        CXLTEE_SESSION_STATUS_PRODUCER_KEY_READY, CXLTEE_SESSION_STATUS_KEYS_READY,
        CXLTEE_SESSION_STATUS_CRYPTO_READY, CXLTEE_SESSION_STATUS_TRANSPORT_READY };
    for (unsigned i = 0; i < sizeof required_native_bits / sizeof *required_native_bits; ++i) {
        fake = native_fixture;
        fake.session_status &= ~required_native_bits[i];
        expect(!cxltee_runtime_activate_native(&io, 7u) &&
               find_write(&fake, CXLTEE_SESSION_COMMAND_ADDR, CXLTEE_SESSION_CMD_COMMIT) < 0,
               "missing native prerequisite blocks COMMIT");
    }
    const uint32_t forbidden_native_bits[] = {
        CXLTEE_SESSION_STATUS_CONTEXT_LIVE, CXLTEE_SESSION_STATUS_GPU_KEYS_READY };
    for (unsigned i = 0; i < sizeof forbidden_native_bits / sizeof *forbidden_native_bits; ++i) {
        fake = native_fixture;
        fake.session_status |= forbidden_native_bits[i];
        expect(!cxltee_runtime_activate_native(&io, 7u) &&
               find_write(&fake, CXLTEE_SESSION_COMMAND_ADDR, CXLTEE_SESSION_CMD_COMMIT) < 0,
               "stale context or wrong key profile cannot be accepted as a new native bind");
    }
    for (unsigned i = 0; i < sizeof foundation_requirements / sizeof *foundation_requirements; ++i) {
        fake = native_fixture;
        fake.trust_status &= ~foundation_requirements[i].bit;
        expect(!cxltee_runtime_activate_native(&io, 7u) &&
               find_write(&fake, CXLTEE_SESSION_COMMAND_ADDR, CXLTEE_SESSION_CMD_COMMIT) < 0,
               "native activation retains every foundation prerequisite");
    }
    fake = native_fixture;
    fake.boot_state = CXLTEE_BOOT_POLICY_LOCKED;
    expect(!cxltee_runtime_activate_native(&io, 7u) &&
           find_write(&fake, CXLTEE_SESSION_COMMAND_ADDR, CXLTEE_SESSION_CMD_COMMIT) < 0,
           "candidate must not be sent before hardware policy RUN");
    fake = native_fixture;
    fake.drop_receipt = 1;
    expect(!cxltee_runtime_activate_native(&io, 7u) &&
           find_write(&fake, CXLTEE_SESSION_COMMAND_ADDR, CXLTEE_SESSION_CMD_COMMIT) >= 0 &&
           find_write(&fake, CXLTEE_SESSION_COMMAND_ADDR, CXLTEE_SESSION_CMD_REVOKE) >= 0,
           "lost CDC receipt times out and revokes despite raw slot readiness");
    fake = native_fixture;
    fake.lose_root_on_commit = 1;
    expect(!cxltee_runtime_activate_native(&io, 7u) &&
           find_write(&fake, CXLTEE_SESSION_COMMAND_ADDR, CXLTEE_SESSION_CMD_REVOKE) >= 0,
           "authority lost during COMMIT cannot return success");
    fake = native_fixture;
    expect(!cxltee_runtime_activate_native(&io, UINT64_C(0x100000000)) &&
           !cxltee_runtime_activate_native(&io, 0) && fake.writes == 0,
           "native lifecycle generation cannot truncate or wrap to zero");

    if (failures != 0u) return 1;
    printf("ALL cxltee_runtime_admission TESTS PASSED (%u checks)\n", tests);
    return 0;
}
