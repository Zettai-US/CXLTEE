#include "sb_runtime_admit.h"

#include "sb_trust_mmio.h"

#include <stddef.h>

static uint32_t load_le32(const uint8_t *bytes)
{
    return (uint32_t)bytes[0] |
           ((uint32_t)bytes[1] << 8) |
           ((uint32_t)bytes[2] << 16) |
           ((uint32_t)bytes[3] << 24);
}

static void write_iopmp_entry(const sb_runtime_admit_io_t *io,
                              uint8_t index,
                              const sb_runtime_iopmp_entry_t *entry)
{
    io->write32(io->ctx, SB_TRUST_IOPMP_INDEX, index);
    io->write32(io->ctx, SB_TRUST_IOPMP_CONTROL,
                sb_trust_iopmp_control(entry->enable,
                                       entry->allow_read,
                                       entry->allow_write));
    io->write32(io->ctx, SB_TRUST_IOPMP_BASE_LO,
                (uint32_t)entry->base);
    io->write32(io->ctx, SB_TRUST_IOPMP_BASE_HI,
                (uint32_t)(entry->base >> 32));
    io->write32(io->ctx, SB_TRUST_IOPMP_LIMIT_LO,
                (uint32_t)entry->limit);
    io->write32(io->ctx, SB_TRUST_IOPMP_LIMIT_HI,
                (uint32_t)(entry->limit >> 32));
    io->write32(io->ctx, SB_TRUST_IOPMP_SOURCE_MASK, entry->source_mask);
    io->fence(io->ctx);
    io->write32(io->ctx, SB_TRUST_IOPMP_COMMAND,
                SB_TRUST_IOPMP_COMMIT);
    io->fence(io->ctx);
}

sb_runtime_admit_status_t sb_runtime_admit(
    const sb_runtime_profile_t *profile,
    const sb_verify_result_t *verified,
    const sb_runtime_admit_io_t *io)
{
    sb_pmp_plan_t pmp_plan;
    uint32_t status;

    if (profile == NULL || verified == NULL || io == NULL ||
        io->write32 == NULL || io->read32 == NULL || io->fence == NULL ||
        io->apply_pmp == NULL)
        return SB_RUNTIME_ADMIT_ARGUMENT;
    if (!sb_runtime_profile_validate(profile) ||
        verified->security_version < profile->manifest.min_security_version ||
        verified->entry_point < SB_RUNTIME_LOAD_ADDRESS ||
        verified->entry_point - SB_RUNTIME_LOAD_ADDRESS >= SB_RUNTIME_MAX_SIZE)
        return SB_RUNTIME_ADMIT_PROFILE;

    for (uint8_t index = 0u; index < SB_RUNTIME_IOPMP_ENTRY_COUNT; ++index)
        write_iopmp_entry(io, index, &profile->iopmp[index]);
    io->write32(io->ctx, SB_TRUST_IOPMP_COMMAND, SB_TRUST_IOPMP_LOCK);
    io->fence(io->ctx);
    status = io->read32(io->ctx, SB_TRUST_STATUS);
    if ((status & SB_TRUST_STATUS_IOPMP_LOCKED) == 0u)
        return SB_RUNTIME_ADMIT_IOPMP;

    for (uint8_t word = 0u; word < SB_TRUST_MEASUREMENT_WORDS; ++word) {
        io->write32(io->ctx,
                    SB_TRUST_MEASUREMENT_WORD0 +
                        (uint32_t)word * sizeof(uint32_t),
                    load_le32(verified->measurement +
                              (size_t)word * sizeof(uint32_t)));
    }
    io->write32(io->ctx, SB_TRUST_SECURITY_VERSION,
                verified->security_version);
    io->fence(io->ctx);
    io->write32(io->ctx, SB_TRUST_EVIDENCE_COMMIT,
                SB_TRUST_EVIDENCE_MEASUREMENT |
                    SB_TRUST_EVIDENCE_DEBUG_COMMIT |
                    SB_TRUST_EVIDENCE_DEBUG_ALLOW);
    io->fence(io->ctx);
    status = io->read32(io->ctx, SB_TRUST_STATUS);
    if ((status & (SB_TRUST_STATUS_RUNTIME_VALID |
                   SB_TRUST_STATUS_DEBUG_POLICY_OK)) !=
        (SB_TRUST_STATUS_RUNTIME_VALID |
         SB_TRUST_STATUS_DEBUG_POLICY_OK))
        return SB_RUNTIME_ADMIT_EVIDENCE;

    if (sb_pmp_build_plan(&profile->pmp, &pmp_plan) != SB_PMP_OK ||
        io->apply_pmp(io->ctx, &pmp_plan) != SB_PMP_OK)
        return SB_RUNTIME_ADMIT_PMP;
    return SB_RUNTIME_ADMIT_OK;
}
