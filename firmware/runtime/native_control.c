#include "native_control.h"
#include <stddef.h>

/* Serialized by one trusted runtime owner. These checks do not replace the
 * hardware authority checks or the driver's key/IV and mapping lifetimes. */
static int valid_io(const cxltee_native_io_t *io)
{
    return io && io->mmio.read32 && io->mmio.write32 && io->mmio.fence &&
           io->mmio.max_polls;
}

static int cancelled(const cxltee_native_io_t *io)
{
    return io->cancelled && io->cancelled(io->mmio.ctx);
}

static uint32_t read_word(const cxltee_native_io_t *io, unsigned word)
{
    return io->mmio.read32(io->mmio.ctx,
                          (uintptr_t)(CXLTEE_NATIVE_BASE + 4u * word));
}

static void write_word(const cxltee_native_io_t *io, unsigned word, uint32_t v)
{
    io->mmio.write32(io->mmio.ctx,
                    (uintptr_t)(CXLTEE_NATIVE_BASE + 4u * word), v);
}

static void write_u64(const cxltee_native_io_t *io, unsigned word, uint64_t v)
{
    write_word(io, word, (uint32_t)v);
    write_word(io, word + 1u, (uint32_t)(v >> 32));
}

static void write_bytes(const cxltee_native_io_t *io, unsigned word,
                        const uint8_t *bytes, unsigned count)
{
    for (unsigned n = 0; n < count; n += 4u) {
        uint32_t v = ((uint32_t)bytes[n] << 24) |
                     ((uint32_t)bytes[n + 1u] << 16) |
                     ((uint32_t)bytes[n + 2u] << 8) | bytes[n + 3u];
        write_word(io, word + n / 4u, v);
    }
}

static void command(const cxltee_native_io_t *io, uint32_t value)
{
    io->mmio.fence(io->mmio.ctx);
    write_word(io, 0, value);
    io->mmio.fence(io->mmio.ctx);
}

static cxltee_native_status_t idle_status(uint32_t status)
{
    if (status & CXLTEE_NATIVE_QUARANTINE_BIT)
        return CXLTEE_NATIVE_QUARANTINED;
    if (status & CXLTEE_NATIVE_RESULT_VALID)
        return CXLTEE_NATIVE_RESULT_PENDING;
    if (status & CXLTEE_NATIVE_BUSY_BIT)
        return CXLTEE_NATIVE_BUSY;
    /* The controller clears an earlier command error on a new valid command.
     * Never mask an error observed after submission of the current command. */
    return CXLTEE_NATIVE_OK;
}

static int overlaps(uint64_t a, uint64_t an, uint64_t b, uint64_t bn)
{
    return a < b + bn && b < a + an;
}

static int valid_reservation(const cxltee_native_reservation_t *r)
{
    const uint64_t physical_limit = UINT64_C(1) << 52;
    const uint64_t hdm_limit = UINT64_C(1) << 34;
    if (!r || !r->generation || !r->session || !r->reservation ||
        r->length != 4096u || !r->input_address || !r->cipher_address ||
        !r->tag_address || (r->input_address & 63u) ||
        (r->cipher_address & 4095u) || (r->tag_address & 4095u) ||
        r->input_address > physical_limit - 4352u ||
        r->cipher_address > hdm_limit - 4096u ||
        r->tag_address > hdm_limit - 4096u)
        return 0;
    return !overlaps(r->cipher_address, 4096u, r->tag_address, 4096u) &&
           !overlaps(r->input_address, 4352u, r->cipher_address, 4096u) &&
           !overlaps(r->input_address, 4352u, r->tag_address, 4096u);
}

cxltee_native_status_t cxltee_native_install(const cxltee_native_io_t *io,
    uint64_t generation, uint64_t session, const uint8_t key[32])
{
    if (!valid_io(io) || !generation || !session || !key)
        return CXLTEE_NATIVE_INVALID;
    if (cancelled(io))
        return CXLTEE_NATIVE_CANCELLED;
    uint32_t initial = read_word(io, 1);
    cxltee_native_status_t ready = idle_status(initial);
    if (ready != CXLTEE_NATIVE_OK)
        return ready;
    /* An old installed bit is not acknowledgment of a replacement key.
     * Require explicit revoke and observed uninstalled/idle before installing.
     * No implicit rekey or retry is safe for outstanding GPU reservations. */
    if (initial & CXLTEE_NATIVE_INSTALLED)
        return CXLTEE_NATIVE_BUSY;
    write_u64(io, 2, generation);
    write_u64(io, 6, session);
    write_bytes(io, 28, key, 32);
    command(io, 4);
    for (uint32_t n = 0; n < io->mmio.max_polls; ++n) {
        if (cancelled(io))
            return CXLTEE_NATIVE_CANCELLED;
        uint32_t s = read_word(io, 1);
        if (s & CXLTEE_NATIVE_QUARANTINE_BIT)
            return CXLTEE_NATIVE_QUARANTINED;
        if (s & CXLTEE_NATIVE_COMMAND_ERROR_BIT)
            return CXLTEE_NATIVE_COMMAND_ERROR;
        if (s & CXLTEE_NATIVE_RESULT_VALID)
            return CXLTEE_NATIVE_RESULT_PENDING;
        if ((s & (CXLTEE_NATIVE_INSTALLED | CXLTEE_NATIVE_BUSY_BIT)) ==
            CXLTEE_NATIVE_INSTALLED)
            return CXLTEE_NATIVE_OK;
    }
    return CXLTEE_NATIVE_TIMEOUT;
}

cxltee_native_status_t cxltee_native_reserve(const cxltee_native_io_t *io,
    const cxltee_native_reservation_t *r)
{
    if (!valid_io(io) || !valid_reservation(r))
        return CXLTEE_NATIVE_INVALID;
    if (cancelled(io))
        return CXLTEE_NATIVE_CANCELLED;
    uint32_t s = read_word(io, 1);
    cxltee_native_status_t ready = idle_status(s);
    if (ready != CXLTEE_NATIVE_OK)
        return ready;
    if (!(s & CXLTEE_NATIVE_INSTALLED))
        return CXLTEE_NATIVE_NOT_INSTALLED;
    write_u64(io, 2, r->generation);
    write_u64(io, 4, r->reservation);
    write_u64(io, 6, r->session);
    write_u64(io, 8, r->input_address);
    write_u64(io, 10, r->cipher_address);
    write_u64(io, 12, r->tag_address);
    write_word(io, 14, r->length);
    write_bytes(io, 16, r->nonce, sizeof r->nonce);
    write_bytes(io, 20, r->k1, sizeof r->k1);
    write_bytes(io, 36, r->header, sizeof r->header);
    command(io, 1);
    s = read_word(io, 1);
    if (s & CXLTEE_NATIVE_COMMAND_ERROR_BIT)
        return CXLTEE_NATIVE_COMMAND_ERROR;
    if (s & CXLTEE_NATIVE_QUARANTINE_BIT)
        return CXLTEE_NATIVE_QUARANTINED;
    return CXLTEE_NATIVE_QUEUED;
}

static uint64_t result_id(const cxltee_native_io_t *io)
{
    /* Retained result is immutable until this single owner acknowledges it. */
    uint64_t low = read_word(io, 68);
    return low | ((uint64_t)read_word(io, 69) << 32);
}

cxltee_native_status_t cxltee_native_wait_result(const cxltee_native_io_t *io,
    uint64_t reservation, cxltee_native_result_t *result)
{
    if (!valid_io(io) || !reservation || !result)
        return CXLTEE_NATIVE_INVALID;
    for (uint32_t n = 0; n < io->mmio.max_polls; ++n) {
        if (cancelled(io))
            return CXLTEE_NATIVE_CANCELLED;
        uint32_t s = read_word(io, 1);
        if (s & CXLTEE_NATIVE_RESULT_VALID) {
            uint64_t id = result_id(io);
            if (id != reservation)
                return CXLTEE_NATIVE_RESULT_MISMATCH;
            result->reservation = id;
            result->error = (uint8_t)read_word(io, 70);
            result->success = !!(s & CXLTEE_NATIVE_RESULT_SUCCESS);
            return CXLTEE_NATIVE_OK;
        }
        if (s & CXLTEE_NATIVE_QUARANTINE_BIT)
            return CXLTEE_NATIVE_QUARANTINED;
        if (s & CXLTEE_NATIVE_COMMAND_ERROR_BIT)
            return CXLTEE_NATIVE_COMMAND_ERROR;
    }
    return CXLTEE_NATIVE_TIMEOUT;
}

cxltee_native_status_t cxltee_native_ack_result(const cxltee_native_io_t *io,
    uint64_t reservation)
{
    if (!valid_io(io) || !reservation)
        return CXLTEE_NATIVE_INVALID;
    if (!(read_word(io, 1) & CXLTEE_NATIVE_RESULT_VALID))
        return CXLTEE_NATIVE_RESULT_PENDING;
    if (result_id(io) != reservation)
        return CXLTEE_NATIVE_RESULT_MISMATCH;
    command(io, 8);
    for (uint32_t n = 0; n < io->mmio.max_polls; ++n) {
        uint32_t s = read_word(io, 1);
        if (s & CXLTEE_NATIVE_COMMAND_ERROR_BIT)
            return CXLTEE_NATIVE_COMMAND_ERROR;
        if (!(s & CXLTEE_NATIVE_RESULT_VALID))
            return CXLTEE_NATIVE_OK;
    }
    return CXLTEE_NATIVE_TIMEOUT;
}

cxltee_native_status_t cxltee_native_revoke(const cxltee_native_io_t *io)
{
    if (!valid_io(io))
        return CXLTEE_NATIVE_INVALID;
    command(io, 2);
    return CXLTEE_NATIVE_OK;
}
