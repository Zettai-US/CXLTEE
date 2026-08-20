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
int cxltee_runtime_activate_data_plane(
    const cxltee_runtime_admission_io_t *io, uint32_t generation,
    uint8_t direction, uint16_t stream_id, uint64_t initial_sequence);
void cxltee_runtime_revoke(const cxltee_runtime_admission_io_t *io);

#endif
