#ifndef CXLTEE_RUNTIME_TEARDOWN_H
#define CXLTEE_RUNTIME_TEARDOWN_H

#include <stddef.h>
#include <stdint.h>

#define CXLTEE_TEARDOWN_MAX_BUFFERS 16u

typedef uint32_t (*cxltee_teardown_read32_fn)(void *ctx, uintptr_t address);
typedef void (*cxltee_teardown_write32_fn)(void *ctx, uintptr_t address,
                                           uint32_t value);
typedef void (*cxltee_teardown_close_fn)(void *ctx);

typedef struct {
    void *address;
    size_t length;
} cxltee_teardown_buffer_t;

typedef struct {
    cxltee_teardown_read32_fn read32;
    cxltee_teardown_write32_fn write32;
    void *io_ctx;
    cxltee_teardown_close_fn revoke_admission;
    cxltee_teardown_close_fn close_requester;
    cxltee_teardown_close_fn close_responder;
    cxltee_teardown_close_fn close_signer;
    void *close_ctx;
    cxltee_teardown_buffer_t buffers[CXLTEE_TEARDOWN_MAX_BUFFERS];
    size_t buffer_count;
    uint32_t captured_epoch;
    int request_latched;
    int fault_latched;
    int quiesced;
} cxltee_teardown_t;

typedef enum {
    CXLTEE_TEARDOWN_NONE = 0,
    CXLTEE_TEARDOWN_REQUESTED = 1,
    CXLTEE_TEARDOWN_FAULTED = -1
} cxltee_teardown_poll_result_t;

void cxltee_teardown_init(cxltee_teardown_t *teardown,
                          cxltee_teardown_read32_fn read32,
                          cxltee_teardown_write32_fn write32,
                          void *io_ctx);

void cxltee_teardown_set_close_callbacks(
    cxltee_teardown_t *teardown,
    cxltee_teardown_close_fn revoke_admission,
    cxltee_teardown_close_fn close_requester,
    cxltee_teardown_close_fn close_responder,
    cxltee_teardown_close_fn close_signer,
    void *close_ctx);

int cxltee_teardown_add_buffer(cxltee_teardown_t *teardown,
                               void *address, size_t length);
cxltee_teardown_poll_result_t cxltee_teardown_poll(
    cxltee_teardown_t *teardown);
int cxltee_teardown_sensitive_allowed(const cxltee_teardown_t *teardown);
uint32_t cxltee_teardown_epoch(const cxltee_teardown_t *teardown);
int cxltee_teardown_quiesce_and_ack(cxltee_teardown_t *teardown,
                                    uint32_t epoch);

#endif
