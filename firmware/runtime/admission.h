#ifndef CXLTEE_RUNTIME_ADMISSION_H
#define CXLTEE_RUNTIME_ADMISSION_H

#include <stdint.h>

typedef uint32_t (*cxltee_runtime_read32_fn)(void *ctx, uintptr_t address);
typedef void (*cxltee_runtime_write32_fn)(void *ctx, uintptr_t address,
                                          uint32_t value);
typedef void (*cxltee_runtime_fence_fn)(void *ctx);

typedef struct {
    cxltee_runtime_read32_fn read32;
    cxltee_runtime_write32_fn write32;
    cxltee_runtime_fence_fn fence;
    void *ctx;
    uint32_t max_polls;
} cxltee_runtime_admission_io_t;

int cxltee_runtime_authorize_gpu(
    const cxltee_runtime_admission_io_t *io, uint32_t session_id);
/* Read-only boot guard: no GPU authorization or installed data keys. */
int cxltee_runtime_waiting_for_gpu(const cxltee_runtime_admission_io_t *io);
/* Read-only guard for the pre-channel state: policy locked, GPU authorized,
 * root/foundation intact, and no installed-key/crypto-ready indication. */
int cxltee_runtime_waiting_for_rm(const cxltee_runtime_admission_io_t *io);
/* After K1 is installed, remain POLICY_LOCKED with no ordinary H2D/D2H,
 * GPU-key or crypto-ready indication. Native K2 has its own protected slot. */
int cxltee_runtime_waiting_for_native_rm(
    const cxltee_runtime_admission_io_t *io);
/* Native K2 slot readiness permits RUN, but does not grant HDM access until
 * the hardware accepts a separately committed CXL session. */
int cxltee_runtime_activate_native(
    const cxltee_runtime_admission_io_t *io, uint64_t generation);
int cxltee_runtime_native_active(const cxltee_runtime_admission_io_t *io);
/* Call only after successful control/TD expiry polling. A busy transport is
 * retried by the caller; hardware retains its bounded lease deadline. */
int cxltee_runtime_refresh_native(const cxltee_runtime_admission_io_t *io);
int cxltee_runtime_activate_data_plane(
    const cxltee_runtime_admission_io_t *io, uint32_t generation,
    uint8_t direction, uint16_t stream_id, uint64_t initial_sequence);
void cxltee_runtime_revoke(const cxltee_runtime_admission_io_t *io);

#endif
