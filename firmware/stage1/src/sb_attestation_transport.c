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
    transport->cancel = 0;
    transport->cancel_ctx = 0;
    transport->counter = 0;
    transport->counter_ctx = 0;
    transport->timeout_ticks = 0;
}

void sb_attestation_transport_set_cancel(
    sb_attestation_transport_t *transport,
    sb_attestation_cancel_fn cancel,
    void *cancel_ctx)
{
    if (transport == 0)
        return;
    transport->cancel = cancel;
    transport->cancel_ctx = cancel_ctx;
}

int sb_attestation_transport_set_deadline(sb_attestation_transport_t *transport,
    sb_attestation_counter_fn counter, void *ctx, uint64_t timeout_ticks)
{
    if (!transport || !counter || !timeout_ticks)
        return 0;
    transport->counter = counter;
    transport->counter_ctx = ctx;
    transport->timeout_ticks = timeout_ticks;
    return 1;
}

typedef struct {
    uint64_t start, last;
} transport_budget_t;

static sb_attestation_result_t budget_begin(const sb_attestation_transport_t *t,
                                            transport_budget_t *budget)
{
    budget->start = budget->last = 0;
    if (t->cancel && t->cancel(t->cancel_ctx))
        return SB_ATTEST_CANCELLED;
    if (!!t->counter != !!t->timeout_ticks)
        return SB_ATTEST_ARGUMENT;
    if (t->counter && !t->counter(t->counter_ctx, &budget->start))
        return SB_ATTEST_TIMEOUT;
    budget->last = budget->start;
    return SB_ATTEST_OK;
}

static sb_attestation_result_t budget_check(const sb_attestation_transport_t *t,
                                            transport_budget_t *budget)
{
    uint64_t now;
    if (t->cancel && t->cancel(t->cancel_ctx))
        return SB_ATTEST_CANCELLED;
    if (t->counter) {
        if (!t->counter(t->counter_ctx, &now) || now < budget->last ||
            now - budget->start >= t->timeout_ticks)
            return SB_ATTEST_TIMEOUT;
        budget->last = now;
    }
    return SB_ATTEST_OK;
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
    uint32_t tx_offset = 0u;
    uint32_t rx_offset = 0u;
    uint32_t rx_total = 0u;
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
    transport_budget_t budget;
    sb_attestation_result_t stop = budget_begin(transport, &budget);
    if (stop != SB_ATTEST_OK)
        return stop;

    status = transport->read64(transport->ctx, SB_ATTEST_STATUS);
    if ((status & SB_ATTEST_STATUS_ERROR) != 0u)
        return SB_ATTEST_HW_ERROR;
    if ((status & (SB_ATTEST_STATUS_H2D_PENDING |
                   SB_ATTEST_STATUS_D2H_PENDING)) != 0u)
        return SB_ATTEST_BUSY;

    while (tx_offset < request_len) {
        uint32_t frame_len = request_len - tx_offset;
        uint64_t flags = tx_offset == 0u ? SB_ATTEST_FRAME_FIRST : 0u;
        int consumed = 0;

        if ((stop = budget_check(transport, &budget)) != SB_ATTEST_OK) {
            secure_zero(response, capacity);
            return stop;
        }
        if (frame_len > SB_ATTEST_FRAME_BYTES)
            frame_len = SB_ATTEST_FRAME_BYTES;
        if (tx_offset + frame_len == request_len)
            flags |= SB_ATTEST_FRAME_LAST;
        for (uint32_t offset = 0u; offset < frame_len; offset += 8u) {
            uint32_t remaining = frame_len - offset;
            uint32_t chunk = remaining < 8u ? remaining : 8u;
            if ((stop = budget_check(transport, &budget)) != SB_ATTEST_OK) {
                secure_zero(response, capacity);
                return stop;
            }
            transport->write64(transport->ctx, offset,
                               load_le64_padded(request + tx_offset + offset,
                                                chunk));
        }
        transport->write64(transport->ctx, SB_ATTEST_TX_OFFSET, tx_offset);
        transport->write64(transport->ctx, SB_ATTEST_TX_TOTAL, request_len);
        transport->write64(transport->ctx, SB_ATTEST_TX_FLAGS, flags);
        transport->write64(transport->ctx, SB_ATTEST_TX_LEN, frame_len);
        transport->write64(transport->ctx, SB_ATTEST_TX_SUBMIT, 1u);

        for (uint32_t poll = 0u; poll < transport->max_polls; ++poll) {
            if ((stop = budget_check(transport, &budget)) != SB_ATTEST_OK) {
                secure_zero(response, capacity);
                return stop;
            }
            status = transport->read64(transport->ctx, SB_ATTEST_STATUS);
            if ((status & SB_ATTEST_STATUS_ERROR) != 0u) {
                secure_zero(response, capacity);
                return SB_ATTEST_HW_ERROR;
            }
            if ((status & SB_ATTEST_STATUS_D2H_PENDING) == 0u) {
                consumed = 1;
                break;
            }
            if (transport->relax != 0)
                transport->relax(transport->ctx);
        }
        if (!consumed)
            return SB_ATTEST_TIMEOUT;
        tx_offset += frame_len;
    }

    for (;;) {
        int pending = 0;
        for (uint32_t poll = 0u; poll < transport->max_polls; ++poll) {
            if ((stop = budget_check(transport, &budget)) != SB_ATTEST_OK) {
                secure_zero(response, capacity);
                return stop;
            }
            status = transport->read64(transport->ctx, SB_ATTEST_STATUS);
            if ((status & SB_ATTEST_STATUS_ERROR) != 0u) {
                secure_zero(response, capacity);
                return SB_ATTEST_HW_ERROR;
            }
            if ((status & SB_ATTEST_STATUS_H2D_PENDING) != 0u) {
                pending = 1;
                break;
            }
            if (transport->relax != 0)
                transport->relax(transport->ctx);
        }
        if (!pending) {
            secure_zero(response, capacity);
            return SB_ATTEST_TIMEOUT;
        }
        if ((stop = budget_check(transport, &budget)) != SB_ATTEST_OK) {
            secure_zero(response, capacity);
            return stop;
        }

        uint32_t frame_len = (uint32_t)transport->read64(
            transport->ctx, SB_ATTEST_RX_LEN);
        uint32_t frame_offset = (uint32_t)transport->read64(
            transport->ctx, SB_ATTEST_RX_OFFSET);
        uint32_t frame_total = (uint32_t)transport->read64(
            transport->ctx, SB_ATTEST_RX_TOTAL);
        uint64_t frame_flags = transport->read64(
            transport->ctx, SB_ATTEST_RX_FLAGS);
        int first = (frame_flags & SB_ATTEST_FRAME_FIRST) != 0u;
        int last = (frame_flags & SB_ATTEST_FRAME_LAST) != 0u;
        int malformed = frame_len == 0u ||
            frame_len > SB_ATTEST_FRAME_BYTES ||
            frame_total == 0u || frame_total > SB_ATTEST_MAX_MESSAGE ||
            frame_total > capacity || frame_offset != rx_offset ||
            frame_offset + frame_len > frame_total ||
            frame_offset + frame_len < frame_offset ||
            first != (frame_offset == 0u) ||
            last != (frame_offset + frame_len == frame_total) ||
            (frame_flags & ~(SB_ATTEST_FRAME_FIRST |
                             SB_ATTEST_FRAME_LAST)) != 0u ||
            (rx_offset != 0u && frame_total != rx_total);

        if (rx_offset == 0u)
            rx_total = frame_total;
        if (malformed) {
            transport->write64(transport->ctx, SB_ATTEST_RX_CONSUME, 1u);
            secure_zero(response, capacity);
            return SB_ATTEST_RESPONSE_SIZE;
        }
        for (uint32_t offset = 0u; offset < frame_len; offset += 8u) {
            uint32_t remaining = frame_len - offset;
            uint32_t chunk = remaining < 8u ? remaining : 8u;
            if ((stop = budget_check(transport, &budget)) != SB_ATTEST_OK) {
                secure_zero(response, capacity);
                return stop;
            }
            uint64_t word = transport->read64(transport->ctx, offset);
            store_le64_bounded(response + rx_offset + offset, chunk, word);
        }
        transport->write64(transport->ctx, SB_ATTEST_RX_CONSUME, 1u);
        rx_offset += frame_len;
        if (last) {
            if ((stop = budget_check(transport, &budget)) != SB_ATTEST_OK) {
                secure_zero(response, capacity);
                return stop;
            }
            *response_len = rx_offset;
            return SB_ATTEST_OK;
        }
    }
}

sb_attestation_result_t sb_attestation_receive(
    const sb_attestation_transport_t *transport,
    uint8_t *request,
    uint32_t *request_len)
{
    uint32_t capacity;
    uint32_t rx_offset = 0u;
    uint32_t rx_total = 0u;
    uint64_t status;

    if (request_len == 0)
        return SB_ATTEST_ARGUMENT;
    capacity = *request_len;
    if (request != 0)
        secure_zero(request, capacity);
    *request_len = 0u;
    if (transport == 0 || transport->read64 == 0 ||
        transport->write64 == 0 || transport->max_polls == 0u ||
        request == 0 || capacity == 0u)
        return SB_ATTEST_ARGUMENT;
    transport_budget_t budget;
    sb_attestation_result_t stop = budget_begin(transport, &budget);
    if (stop != SB_ATTEST_OK)
        return stop;

    for (;;) {
        int pending = 0;
        for (uint32_t poll = 0u; poll < transport->max_polls; ++poll) {
            if ((stop = budget_check(transport, &budget)) != SB_ATTEST_OK) {
                secure_zero(request, capacity);
                return stop;
            }
            status = transport->read64(transport->ctx, SB_ATTEST_STATUS);
            if ((status & SB_ATTEST_STATUS_ERROR) != 0u) {
                secure_zero(request, capacity);
                return SB_ATTEST_HW_ERROR;
            }
            if ((status & SB_ATTEST_STATUS_H2D_PENDING) != 0u) {
                pending = 1;
                break;
            }
            if (transport->relax != 0)
                transport->relax(transport->ctx);
        }
        if (!pending) {
            secure_zero(request, capacity);
            return SB_ATTEST_TIMEOUT;
        }
        if ((stop = budget_check(transport, &budget)) != SB_ATTEST_OK) {
            secure_zero(request, capacity);
            return stop;
        }

        uint32_t frame_len = (uint32_t)transport->read64(
            transport->ctx, SB_ATTEST_RX_LEN);
        uint32_t frame_offset = (uint32_t)transport->read64(
            transport->ctx, SB_ATTEST_RX_OFFSET);
        uint32_t frame_total = (uint32_t)transport->read64(
            transport->ctx, SB_ATTEST_RX_TOTAL);
        uint64_t frame_flags = transport->read64(
            transport->ctx, SB_ATTEST_RX_FLAGS);
        int first = (frame_flags & SB_ATTEST_FRAME_FIRST) != 0u;
        int last = (frame_flags & SB_ATTEST_FRAME_LAST) != 0u;
        int malformed = frame_len == 0u ||
            frame_len > SB_ATTEST_FRAME_BYTES ||
            frame_total == 0u || frame_total > SB_ATTEST_MAX_MESSAGE ||
            frame_total > capacity || frame_offset != rx_offset ||
            frame_offset + frame_len > frame_total ||
            frame_offset + frame_len < frame_offset ||
            first != (frame_offset == 0u) ||
            last != (frame_offset + frame_len == frame_total) ||
            (frame_flags & ~(SB_ATTEST_FRAME_FIRST |
                             SB_ATTEST_FRAME_LAST)) != 0u ||
            (rx_offset != 0u && frame_total != rx_total);

        if (rx_offset == 0u)
            rx_total = frame_total;
        if (malformed) {
            transport->write64(transport->ctx, SB_ATTEST_RX_CONSUME, 1u);
            secure_zero(request, capacity);
            return SB_ATTEST_RESPONSE_SIZE;
        }
        for (uint32_t offset = 0u; offset < frame_len; offset += 8u) {
            uint32_t remaining = frame_len - offset;
            uint32_t chunk = remaining < 8u ? remaining : 8u;
            if ((stop = budget_check(transport, &budget)) != SB_ATTEST_OK) {
                secure_zero(request, capacity);
                return stop;
            }
            uint64_t word = transport->read64(transport->ctx, offset);
            store_le64_bounded(request + rx_offset + offset, chunk, word);
        }
        transport->write64(transport->ctx, SB_ATTEST_RX_CONSUME, 1u);
        rx_offset += frame_len;
        if (last) {
            if ((stop = budget_check(transport, &budget)) != SB_ATTEST_OK) {
                secure_zero(request, capacity);
                return stop;
            }
            *request_len = rx_offset;
            return SB_ATTEST_OK;
        }
    }
}

sb_attestation_result_t sb_attestation_send(
    const sb_attestation_transport_t *transport,
    const uint8_t *response,
    uint32_t response_len)
{
    uint32_t tx_offset = 0u;
    uint64_t status;

    if (transport == 0 || transport->read64 == 0 ||
        transport->write64 == 0 || transport->max_polls == 0u ||
        response == 0 || response_len == 0u ||
        response_len > SB_ATTEST_MAX_MESSAGE)
        return SB_ATTEST_ARGUMENT;
    transport_budget_t budget;
    sb_attestation_result_t stop = budget_begin(transport, &budget);
    if (stop != SB_ATTEST_OK)
        return stop;
    status = transport->read64(transport->ctx, SB_ATTEST_STATUS);
    if ((status & SB_ATTEST_STATUS_ERROR) != 0u)
        return SB_ATTEST_HW_ERROR;
    if ((status & SB_ATTEST_STATUS_D2H_PENDING) != 0u)
        return SB_ATTEST_BUSY;

    while (tx_offset < response_len) {
        uint32_t frame_len = response_len - tx_offset;
        uint64_t flags = tx_offset == 0u ? SB_ATTEST_FRAME_FIRST : 0u;
        int consumed = 0;
        if ((stop = budget_check(transport, &budget)) != SB_ATTEST_OK)
            return stop;
        if (frame_len > SB_ATTEST_FRAME_BYTES)
            frame_len = SB_ATTEST_FRAME_BYTES;
        if (tx_offset + frame_len == response_len)
            flags |= SB_ATTEST_FRAME_LAST;
        for (uint32_t offset = 0u; offset < frame_len; offset += 8u) {
            uint32_t remaining = frame_len - offset;
            uint32_t chunk = remaining < 8u ? remaining : 8u;
            if ((stop = budget_check(transport, &budget)) != SB_ATTEST_OK)
                return stop;
            transport->write64(transport->ctx, offset,
                               load_le64_padded(response + tx_offset + offset,
                                                chunk));
        }
        transport->write64(transport->ctx, SB_ATTEST_TX_OFFSET, tx_offset);
        transport->write64(transport->ctx, SB_ATTEST_TX_TOTAL, response_len);
        transport->write64(transport->ctx, SB_ATTEST_TX_FLAGS, flags);
        transport->write64(transport->ctx, SB_ATTEST_TX_LEN, frame_len);
        transport->write64(transport->ctx, SB_ATTEST_TX_SUBMIT, 1u);
        for (uint32_t poll = 0u; poll < transport->max_polls; ++poll) {
            if ((stop = budget_check(transport, &budget)) != SB_ATTEST_OK)
                return stop;
            status = transport->read64(transport->ctx, SB_ATTEST_STATUS);
            if ((status & SB_ATTEST_STATUS_ERROR) != 0u)
                return SB_ATTEST_HW_ERROR;
            if ((status & SB_ATTEST_STATUS_D2H_PENDING) == 0u) {
                consumed = 1;
                break;
            }
            if (transport->relax != 0)
                transport->relax(transport->ctx);
        }
        if (!consumed)
            return SB_ATTEST_TIMEOUT;
        tx_offset += frame_len;
    }
    return budget_check(transport, &budget);
}

sb_attestation_result_t sb_attestation_recv_send(
    const sb_attestation_transport_t *transport,
    uint8_t *request,
    uint32_t *request_len,
    const uint8_t *response,
    uint32_t response_len)
{
    sb_attestation_result_t result =
        sb_attestation_receive(transport, request, request_len);
    if (result != SB_ATTEST_OK)
        return result;
    return sb_attestation_send(transport, response, response_len);
}
