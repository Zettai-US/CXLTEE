#include "admission.h"

#include "platform.h"
#include "sb_trust_mmio.h"

#include <stddef.h>

static int valid_io(const cxltee_runtime_admission_io_t *io)
{
    return io != NULL && io->read32 != NULL && io->write32 != NULL &&
           io->fence != NULL && io->max_polls != 0u;
}

static int foundation_ready(uint32_t status)
{
    const uint32_t required = SB_TRUST_STATUS_RUNTIME_VALID |
                              SB_TRUST_STATUS_DEBUG_POLICY_OK |
                              SB_TRUST_STATUS_IOPMP_LOCKED |
                              SB_TRUST_STATUS_ROOT_READY;
    return (status & required) == required &&
           (status & (SB_TRUST_STATUS_EVIDENCE_ERROR |
                      SB_TRUST_STATUS_ROOT_LOST)) == 0u;
}

int cxltee_runtime_waiting_for_gpu(const cxltee_runtime_admission_io_t *io)
{
    if (!valid_io(io)) return 0;
    uint32_t status = io->read32(io->ctx, CXLTEE_TRUST_BASE + SB_TRUST_STATUS);
    const uint32_t keys = CXLTEE_SESSION_STATUS_KEYS_READY |
        CXLTEE_SESSION_STATUS_GPU_KEYS_READY | CXLTEE_SESSION_STATUS_PRODUCER_KEY_READY |
        CXLTEE_SESSION_STATUS_CRYPTO_READY | CXLTEE_SESSION_STATUS_CONTEXT_LIVE;
    return foundation_ready(status) && !(status & SB_TRUST_STATUS_ATTESTATION_AUTHORIZED) &&
        io->read32(io->ctx, CXLTEE_BOOT_STATE_ADDR) == CXLTEE_BOOT_POLICY_LOCKED &&
        !(io->read32(io->ctx, CXLTEE_SESSION_STATUS_ADDR) & keys);
}

int cxltee_runtime_authorize_gpu(
    const cxltee_runtime_admission_io_t *io, uint32_t session_id)
{
    uint32_t status;

    if (!valid_io(io) || session_id == 0u ||
        io->read32(io->ctx, CXLTEE_BOOT_STATE_ADDR) !=
            CXLTEE_BOOT_POLICY_LOCKED)
        return 0;
    status = io->read32(io->ctx, CXLTEE_TRUST_BASE + SB_TRUST_STATUS);
    if (!foundation_ready(status))
        return 0;

    io->write32(io->ctx, CXLTEE_SESSION_ID_LO_ADDR, session_id);
    io->write32(io->ctx, CXLTEE_SESSION_ID_HI_ADDR, 0u);
    io->write32(io->ctx,
                CXLTEE_TRUST_BASE + SB_TRUST_ATTEST_SESSION_LO,
                session_id);
    io->write32(io->ctx,
                CXLTEE_TRUST_BASE + SB_TRUST_ATTEST_SESSION_HI, 0u);
    io->fence(io->ctx);
    io->write32(io->ctx, CXLTEE_TRUST_BASE + SB_TRUST_ATTEST_COMMIT,
                SB_TRUST_ATTEST_COMMIT_VALID | SB_TRUST_ATTEST_ALLOW);
    io->fence(io->ctx);

    status = io->read32(io->ctx, CXLTEE_TRUST_BASE + SB_TRUST_STATUS);
    return foundation_ready(status) &&
           (status & SB_TRUST_STATUS_ATTESTATION_AUTHORIZED) != 0u;
}

int cxltee_runtime_waiting_for_rm(const cxltee_runtime_admission_io_t *io)
{
    if (!valid_io(io))
        return 0;
    uint32_t status = io->read32(io->ctx, CXLTEE_TRUST_BASE + SB_TRUST_STATUS);
    return foundation_ready(status) &&
           (status & SB_TRUST_STATUS_ATTESTATION_AUTHORIZED) != 0u &&
           io->read32(io->ctx, CXLTEE_BOOT_STATE_ADDR) == CXLTEE_BOOT_POLICY_LOCKED &&
           (io->read32(io->ctx, CXLTEE_SESSION_STATUS_ADDR) &
            (CXLTEE_SESSION_STATUS_KEYS_READY | CXLTEE_SESSION_STATUS_GPU_KEYS_READY |
             CXLTEE_SESSION_STATUS_PRODUCER_KEY_READY | CXLTEE_SESSION_STATUS_CRYPTO_READY)) == 0u;
}

int cxltee_runtime_waiting_for_native_rm(
    const cxltee_runtime_admission_io_t *io)
{
    if (!valid_io(io))
        return 0;
    uint32_t status = io->read32(io->ctx, CXLTEE_TRUST_BASE + SB_TRUST_STATUS);
    if (!foundation_ready(status) ||
        (status & SB_TRUST_STATUS_ATTESTATION_AUTHORIZED) == 0u ||
        io->read32(io->ctx, CXLTEE_BOOT_STATE_ADDR) != CXLTEE_BOOT_POLICY_LOCKED)
        return 0;
    const uint32_t key_mask = CXLTEE_SESSION_STATUS_KEYS_READY |
                              CXLTEE_SESSION_STATUS_GPU_KEYS_READY |
                              CXLTEE_SESSION_STATUS_PRODUCER_KEY_READY |
                              CXLTEE_SESSION_STATUS_CRYPTO_READY |
                              CXLTEE_SESSION_STATUS_NATIVE_PROFILE |
                              CXLTEE_SESSION_STATUS_CONTEXT_LIVE;
    return (io->read32(io->ctx, CXLTEE_SESSION_STATUS_ADDR) & key_mask) ==
           (CXLTEE_SESSION_STATUS_PRODUCER_KEY_READY |
            CXLTEE_SESSION_STATUS_NATIVE_PROFILE);
}

static int native_authorized(const cxltee_runtime_admission_io_t *io)
{
    uint32_t status = io->read32(io->ctx, CXLTEE_TRUST_BASE + SB_TRUST_STATUS);
    return foundation_ready(status) &&
           (status & SB_TRUST_STATUS_ATTESTATION_AUTHORIZED) != 0u;
}

static int native_keys_ready(uint32_t status)
{
    const uint32_t required = CXLTEE_SESSION_STATUS_NATIVE_PROFILE |
        CXLTEE_SESSION_STATUS_KEYS_READY | CXLTEE_SESSION_STATUS_CRYPTO_READY |
        CXLTEE_SESSION_STATUS_PRODUCER_KEY_READY;
    return (status & required) == required &&
           (status & CXLTEE_SESSION_STATUS_GPU_KEYS_READY) == 0u;
}

int cxltee_runtime_native_active(const cxltee_runtime_admission_io_t *io)
{
    if (!valid_io(io) || !native_authorized(io))
        return 0;
    uint32_t status = io->read32(io->ctx, CXLTEE_SESSION_STATUS_ADDR);
    return native_keys_ready(status) &&
           (status & CXLTEE_SESSION_STATUS_CONTEXT_LIVE) != 0u &&
           io->read32(io->ctx, CXLTEE_BOOT_STATE_ADDR) == CXLTEE_BOOT_RUN;
}

int cxltee_runtime_activate_native(
    const cxltee_runtime_admission_io_t *io, uint64_t generation)
{
    int ready = 0;
    if (!valid_io(io) || !generation || generation > UINT32_MAX)
        return 0;
    for (uint32_t poll = 0u; poll < io->max_polls; ++poll) {
        uint32_t status = io->read32(io->ctx, CXLTEE_SESSION_STATUS_ADDR);
        if (!native_authorized(io) ||
            !(status & CXLTEE_SESSION_STATUS_NATIVE_PROFILE) ||
            (status & (CXLTEE_SESSION_STATUS_GPU_KEYS_READY |
                       CXLTEE_SESSION_STATUS_CONTEXT_LIVE)))
            goto failed;
        if (native_keys_ready(status) &&
            (status & CXLTEE_SESSION_STATUS_TRANSPORT_READY) &&
            io->read32(io->ctx, CXLTEE_BOOT_STATE_ADDR) == CXLTEE_BOOT_RUN) {
            ready = 1;
            break;
        }
    }
    if (!ready)
        goto failed;

    /* The destination rejects candidates unless policy is already RUN.
     * Raw K2 slot readiness is deliberately not a commit acknowledgement. */
    io->write32(io->ctx, CXLTEE_SESSION_EPOCH_ADDR, (uint32_t)generation);
    io->write32(io->ctx, CXLTEE_SESSION_ROUTE_ADDR, 0u);
    io->write32(io->ctx, CXLTEE_SESSION_SEQUENCE_LO_ADDR, 0u);
    io->write32(io->ctx, CXLTEE_SESSION_SEQUENCE_HI_ADDR, 0u);
    io->fence(io->ctx);
    io->write32(io->ctx, CXLTEE_SESSION_COMMAND_ADDR, CXLTEE_SESSION_CMD_COMMIT);
    io->fence(io->ctx);
    for (uint32_t poll = 0u; poll < io->max_polls; ++poll) {
        if (!native_authorized(io))
            break;
        if (cxltee_runtime_native_active(io))
            return 1;
    }
failed:
    cxltee_runtime_revoke(io);
    return 0;
}

int cxltee_runtime_refresh_native(const cxltee_runtime_admission_io_t *io)
{
    if (!cxltee_runtime_native_active(io))
        return 0;
    if (io->read32(io->ctx, CXLTEE_SESSION_STATUS_ADDR) &
        CXLTEE_SESSION_STATUS_TRANSPORT_READY) {
        io->write32(io->ctx, CXLTEE_SESSION_COMMAND_ADDR,
                    CXLTEE_SESSION_CMD_REFRESH);
        io->fence(io->ctx);
    }
    return 1;
}

int cxltee_runtime_activate_data_plane(
    const cxltee_runtime_admission_io_t *io, uint32_t generation,
    uint8_t direction, uint16_t stream_id, uint64_t initial_sequence)
{
    uint32_t status;
    int transport_ready = 0;

    if (!valid_io(io) || generation == 0u || direction > 1u)
        return 0;
    status = io->read32(io->ctx, CXLTEE_TRUST_BASE + SB_TRUST_STATUS);
    if (!foundation_ready(status) ||
        (status & SB_TRUST_STATUS_ATTESTATION_AUTHORIZED) == 0u)
        return 0;

    /* The NVIDIA H2D/D2H pair and the independently established producer/TD
     * ingress key are distinct domains. Never commit a translator session
     * when only the GPU half has been installed. */
    status = io->read32(io->ctx, CXLTEE_SESSION_STATUS_ADDR);
    if ((status & (CXLTEE_SESSION_STATUS_KEYS_READY |
                   CXLTEE_SESSION_STATUS_GPU_KEYS_READY |
                   CXLTEE_SESSION_STATUS_PRODUCER_KEY_READY)) !=
        (CXLTEE_SESSION_STATUS_KEYS_READY |
         CXLTEE_SESSION_STATUS_GPU_KEYS_READY |
         CXLTEE_SESSION_STATUS_PRODUCER_KEY_READY))
        return 0;

    for (uint32_t poll = 0u; poll < io->max_polls; ++poll) {
        status = io->read32(io->ctx, CXLTEE_SESSION_STATUS_ADDR);
        if ((status & CXLTEE_SESSION_STATUS_TRANSPORT_READY) != 0u) {
            transport_ready = 1;
            break;
        }
    }
    if (!transport_ready)
        return 0;

    io->write32(io->ctx, CXLTEE_SESSION_EPOCH_ADDR, generation);
    io->write32(io->ctx, CXLTEE_SESSION_ROUTE_ADDR,
                ((uint32_t)stream_id << 1) | direction);
    io->write32(io->ctx, CXLTEE_SESSION_SEQUENCE_LO_ADDR,
                (uint32_t)initial_sequence);
    io->write32(io->ctx, CXLTEE_SESSION_SEQUENCE_HI_ADDR,
                (uint32_t)(initial_sequence >> 32));
    io->fence(io->ctx);
    io->write32(io->ctx, CXLTEE_SESSION_COMMAND_ADDR,
                CXLTEE_SESSION_CMD_COMMIT);
    io->fence(io->ctx);

    for (uint32_t poll = 0u; poll < io->max_polls; ++poll) {
        status = io->read32(io->ctx, CXLTEE_SESSION_STATUS_ADDR);
        if ((status & CXLTEE_SESSION_STATUS_CRYPTO_READY) != 0u &&
            io->read32(io->ctx, CXLTEE_BOOT_STATE_ADDR) == CXLTEE_BOOT_RUN)
            return 1;
    }
    cxltee_runtime_revoke(io);
    return 0;
}

void cxltee_runtime_revoke(const cxltee_runtime_admission_io_t *io)
{
    if (!valid_io(io))
        return;
    io->write32(io->ctx, CXLTEE_SESSION_COMMAND_ADDR,
                CXLTEE_SESSION_CMD_REVOKE);
    io->fence(io->ctx);
}
