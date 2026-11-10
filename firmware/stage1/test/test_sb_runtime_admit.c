#include "sb_runtime_admit.h"

#include "sb_trust_mmio.h"

#include <stdint.h>
#include <stdio.h>
#include <string.h>

typedef struct {
    struct { uint32_t offset; uint32_t value; } writes[96];
    unsigned write_count;
    unsigned fences;
    unsigned pmp_calls;
    uint32_t status;
    sb_pmp_status_t pmp_status;
    sb_pmp_plan_t pmp_plan;
} mock_io_t;

static unsigned tests;
static unsigned failures;

static void expect(int condition, const char *name)
{
    ++tests;
    if (condition)
        printf("PASS: %s\n", name);
    else {
        ++failures;
        fprintf(stderr, "FAIL: %s\n", name);
    }
}

static sb_runtime_profile_t valid_profile(void)
{
    sb_runtime_profile_t profile;
    memset(&profile, 0, sizeof profile);
    profile.flash_slot_base = UINT32_C(0x100000);
    profile.signing_key_count = 1u;
    profile.iopmp_entry_count = 1u;
    profile.manifest.slot_size = UINT32_C(0x80000);
    profile.manifest.min_security_version = 4u;
    profile.manifest.allowed_key_mask = 1u;
    profile.signing_keys[0].public_key[0] = 4u;
    profile.pmp.runtime = (sb_pmp_region_t){
        UINT64_C(0x80040000), UINT64_C(0x40000), SB_PMP_RX
    };
    profile.pmp.workspace = (sb_pmp_region_t){
        UINT64_C(0x80080000), UINT64_C(0x10000), SB_PMP_RW
    };
    profile.pmp.shared_ciphertext = (sb_pmp_region_t){
        UINT64_C(0x100000000), UINT64_C(0x40000000), SB_PMP_RW
    };
    profile.pmp.safe_mmio = (sb_pmp_region_t){
        UINT64_C(0x47ffc0000), UINT64_C(0x40000), SB_PMP_RW
    };
    profile.iopmp[0] = (sb_runtime_iopmp_entry_t){
        1u, 1u, 1u, UINT16_C(3), UINT64_C(0x100000000),
        UINT64_C(0x13fffffff)
    };
    return profile;
}

static sb_verify_result_t valid_result(void)
{
    sb_verify_result_t result;
    memset(&result, 0, sizeof result);
    result.security_version = 4u;
    result.entry_point = UINT64_C(0x80040100);
    for (unsigned i = 0u; i < sizeof result.measurement; ++i)
        result.measurement[i] = (uint8_t)i;
    return result;
}

static void write32(void *opaque, uint32_t offset, uint32_t value)
{
    mock_io_t *mock = opaque;
    if (mock->write_count < 96u) {
        mock->writes[mock->write_count].offset = offset;
        mock->writes[mock->write_count].value = value;
    }
    ++mock->write_count;
    if (offset == SB_TRUST_IOPMP_COMMAND && value == SB_TRUST_IOPMP_LOCK)
        mock->status |= SB_TRUST_STATUS_IOPMP_LOCKED;
    if (offset == SB_TRUST_EVIDENCE_COMMIT)
        mock->status |= SB_TRUST_STATUS_RUNTIME_VALID |
                        SB_TRUST_STATUS_DEBUG_POLICY_OK;
}

static uint32_t read32(void *opaque, uint32_t offset)
{
    mock_io_t *mock = opaque;
    return offset == SB_TRUST_STATUS ? mock->status : 0u;
}

static void fence_io(void *opaque)
{
    mock_io_t *mock = opaque;
    ++mock->fences;
}

static sb_pmp_status_t apply_pmp(void *opaque, const sb_pmp_plan_t *plan)
{
    mock_io_t *mock = opaque;
    ++mock->pmp_calls;
    mock->pmp_plan = *plan;
    return mock->pmp_status;
}

static sb_runtime_admit_io_t io_for(mock_io_t *mock)
{
    const sb_runtime_admit_io_t io = {
        write32, read32, fence_io, apply_pmp, mock
    };
    return io;
}

static void test_success(void)
{
    sb_runtime_profile_t profile = valid_profile();
    sb_verify_result_t result = valid_result();
    mock_io_t mock;
    sb_runtime_admit_io_t io;
    memset(&mock, 0, sizeof mock);
    mock.pmp_status = SB_PMP_OK;
    io = io_for(&mock);

    expect(sb_runtime_admit(&profile, &result, &io) == SB_RUNTIME_ADMIT_OK,
           "verified runtime policy admission succeeds");
    expect(mock.write_count == 47u,
           "all four IOPMP slots and runtime evidence are programmed");
    expect(mock.writes[0].offset == SB_TRUST_IOPMP_INDEX &&
           mock.writes[0].value == 0u &&
           mock.writes[7].offset == SB_TRUST_IOPMP_COMMAND &&
           mock.writes[7].value == SB_TRUST_IOPMP_COMMIT,
           "first IOPMP entry uses ordered staging then commit");
    expect(mock.writes[32].offset == SB_TRUST_IOPMP_COMMAND &&
           mock.writes[32].value == SB_TRUST_IOPMP_LOCK,
           "IOPMP locks only after every slot is initialized");
    expect(mock.writes[33].offset == SB_TRUST_MEASUREMENT_WORD0 &&
           mock.writes[33].value == UINT32_C(0x03020100),
           "SHA-384 measurement words preserve byte order");
    expect(mock.writes[46].offset == SB_TRUST_EVIDENCE_COMMIT &&
           mock.pmp_calls == 1u,
           "evidence is committed before hart PMP locks");
    expect((mock.pmp_plan.pmpcfg0 & UINT64_C(0xff)) == UINT64_C(0x9d),
           "runtime hart permission is locked RX");
}

static void test_fail_closed(void)
{
    sb_runtime_profile_t profile = valid_profile();
    sb_verify_result_t result = valid_result();
    mock_io_t mock;
    sb_runtime_admit_io_t io;

    memset(&mock, 0, sizeof mock); io = io_for(&mock);
    result.security_version = 3u;
    expect(sb_runtime_admit(&profile, &result, &io) ==
           SB_RUNTIME_ADMIT_PROFILE && mock.write_count == 0u,
           "rollback result performs no policy writes");

    result = valid_result(); memset(&mock, 0, sizeof mock); io = io_for(&mock);
    /* Ignore lock write to model a broken hardware path. */
    mock.status = 0u;
    io.write32 = NULL;
    expect(sb_runtime_admit(&profile, &result, &io) ==
           SB_RUNTIME_ADMIT_ARGUMENT,
           "missing hardware operation is rejected");

    memset(&mock, 0, sizeof mock); io = io_for(&mock);
    mock.pmp_status = SB_PMP_ERR_CSR;
    expect(sb_runtime_admit(&profile, &result, &io) ==
           SB_RUNTIME_ADMIT_PMP,
           "PMP CSR failure blocks runtime admission");
}

int main(void)
{
    test_success();
    test_fail_closed();
    if (failures != 0u) {
        fprintf(stderr, "%u/%u runtime admission tests failed\n",
                failures, tests);
        return 1;
    }
    printf("ALL sb_runtime_admit TESTS PASSED (%u checks)\n", tests);
    return 0;
}
