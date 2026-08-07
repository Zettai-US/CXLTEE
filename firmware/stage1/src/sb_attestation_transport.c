#include "sb_attestation_transport.h"

static void secure_zero(uint8_t *buffer, uint32_t length)
{
    volatile uint8_t *p = buffer;
    while (length-- != 0u)
        *p++ = 0u;
}

static void io_fence(void)
{
#if defined(__riscv)
    __asm__ volatile("fence iorw, iorw" ::: "memory");
#else
    __asm__ volatile("" ::: "memory");
#endif
}

static uint64_t direct_read64(void *ctx, uint32_t offset)
{
    volatile uint64_t *reg =
        (volatile uint64_t *)((uintptr_t)ctx + (uintptr_t)offset);
    uint64_t value = *reg;
    io_fence();
    return value;
}

static void direct_write64(void *ctx, uint32_t offset, uint64_t value)
{
    volatile uint64_t *reg =
        (volatile uint64_t *)((uintptr_t)ctx + (uintptr_t)offset);
    *reg = value;
    io_fence();
}

void sb_attestation_transport_init_mmio(sb_attestation_transport_t *transport,
                                        uintptr_t base,
                                        uint32_t max_polls)
{
    if (transport == 0)
        return;
    transport->read64 = direct_read64;
    transport->write64 = direct_write64;
    transport->relax = 0;
    transport->ctx = (void *)base;
    transport->max_polls = max_polls;
}

static uint64_t load_le64_padded(const uint8_t *input, uint32_t length)
{
    uint64_t word = 0;
    for (uint32_t i = 0; i < length; i++)
        word |= (uint64_t)input[i] << (8u * i);
    return word;
}

static void store_le64_bounded(uint8_t *output, uint32_t length,
                               uint64_t word)
{
    for (uint32_t i = 0; i < length; i++)
        output[i] = (uint8_t)(word >> (8u * i));
}

sb_attestation_result_t sb_attestation_send_recv(
    const sb_attestation_transport_t *transport,
    const uint8_t *request,
    uint32_t request_len,
    uint8_t *response,
    uint32_t *response_len)
{
    uint32_t capacity;
    uint64_t status;

    if (response_len == 0)
        return SB_ATTEST_ARGUMENT;
    capacity = *response_len;
    if (response != 0)
        secure_zero(response, capacity);
    *response_len = 0;

    if (transport == 0 || transport->read64 == 0 ||
        transport->write64 == 0 || transport->max_polls == 0u ||
        request == 0 || request_len == 0u ||
        request_len > SB_ATTEST_MAX_MESSAGE ||
        response == 0 || capacity == 0u)
        return SB_ATTEST_ARGUMENT;

    status = transport->read64(transport->ctx, SB_ATTEST_STATUS);
    if ((status & SB_ATTEST_STATUS_ERROR) != 0u)
        return SB_ATTEST_HW_ERROR;
    if ((status & (SB_ATTEST_STATUS_H2D_PENDING |
                   SB_ATTEST_STATUS_D2H_PENDING)) != 0u)
        return SB_ATTEST_BUSY;

    for (uint32_t offset = 0; offset < request_len; offset += 8u) {
        uint32_t remaining = request_len - offset;
        uint32_t chunk = remaining < 8u ? remaining : 8u;
        transport->write64(transport->ctx, offset,
                           load_le64_padded(request + offset, chunk));
    }
    transport->write64(transport->ctx, SB_ATTEST_TX_LEN, request_len);
    transport->write64(transport->ctx, SB_ATTEST_TX_SUBMIT, 1u);

    for (uint32_t poll = 0; poll < transport->max_polls; poll++) {
        status = transport->read64(transport->ctx, SB_ATTEST_STATUS);
        if ((status & SB_ATTEST_STATUS_ERROR) != 0u)
            return SB_ATTEST_HW_ERROR;
        if ((status & SB_ATTEST_STATUS_H2D_PENDING) != 0u) {
            uint32_t length = (uint32_t)transport->read64(
                transport->ctx, SB_ATTEST_RX_LEN);
            if (length == 0u || length > SB_ATTEST_MAX_MESSAGE ||
                length > capacity) {
                transport->write64(transport->ctx,
                                   SB_ATTEST_RX_CONSUME, 1u);
                return SB_ATTEST_RESPONSE_SIZE;
            }
            for (uint32_t offset = 0; offset < length; offset += 8u) {
                uint32_t remaining = length - offset;
                uint32_t chunk = remaining < 8u ? remaining : 8u;
                uint64_t word = transport->read64(transport->ctx, offset);
                store_le64_bounded(response + offset, chunk, word);
            }
            transport->write64(transport->ctx, SB_ATTEST_RX_CONSUME, 1u);
            *response_len = length;
            return SB_ATTEST_OK;
        }
        if (transport->relax != 0)
            transport->relax(transport->ctx);
    }
    return SB_ATTEST_TIMEOUT;
}
