#include "sb_sdm_flash.h"

#include <stddef.h>
#include <stdint.h>

static void secure_clear(void *memory, size_t length)
{
    volatile uint8_t *bytes = (volatile uint8_t *)memory;
    while (length-- != 0u)
        *bytes++ = 0u;
}

static sb_sdm_flash_status_t no_response_command(
    sb_sdm_flash_t *flash, uint16_t command,
    const uint32_t *arguments, size_t argument_count)
{
    size_t response_count = 0u;
    if (sb_sdm_mailbox_command(flash->mailbox, command,
                               arguments, argument_count,
                               NULL, 0u, &response_count) !=
            SB_SDM_MAILBOX_OK || response_count != 0u)
        return SB_SDM_FLASH_MAILBOX;
    return SB_SDM_FLASH_OK;
}

void sb_sdm_flash_init(sb_sdm_flash_t *flash, sb_sdm_mailbox_t *mailbox,
                       uint32_t slot_base, uint32_t slot_size,
                       uint8_t chip_select)
{
    if (flash == NULL)
        return;
    secure_clear(flash, sizeof *flash);
    flash->mailbox = mailbox;
    flash->slot_base = slot_base;
    flash->slot_size = slot_size;
    flash->chip_select = chip_select;
}

sb_sdm_flash_status_t sb_sdm_flash_open(sb_sdm_flash_t *flash)
{
    uint32_t select_argument;

    if (flash == NULL || flash->mailbox == NULL || flash->slot_size == 0u ||
        flash->chip_select > 3u || (flash->slot_base & 3u) != 0u ||
        flash->slot_size > UINT32_MAX - flash->slot_base)
        return SB_SDM_FLASH_ARGUMENT;
    if (flash->open)
        return SB_SDM_FLASH_STATE;
    secure_clear(flash->scratch, sizeof flash->scratch);
    if (no_response_command(flash, SB_SDM_QSPI_OPEN, NULL, 0u) !=
        SB_SDM_FLASH_OK)
        return SB_SDM_FLASH_MAILBOX;

    /* Ownership is held after OPEN even if selecting the device fails. */
    flash->open = 1u;
    select_argument = (uint32_t)flash->chip_select << 28;
    if (no_response_command(flash, SB_SDM_QSPI_SET_CS,
                            &select_argument, 1u) != SB_SDM_FLASH_OK) {
        (void)sb_sdm_flash_close(flash);
        return SB_SDM_FLASH_MAILBOX;
    }
    return SB_SDM_FLASH_OK;
}

sb_sdm_flash_status_t sb_sdm_flash_close(sb_sdm_flash_t *flash)
{
    sb_sdm_flash_status_t status;

    if (flash == NULL || flash->mailbox == NULL)
        return SB_SDM_FLASH_ARGUMENT;
    if (!flash->open)
        return SB_SDM_FLASH_STATE;
    status = no_response_command(flash, SB_SDM_QSPI_CLOSE, NULL, 0u);
    flash->open = 0u;
    secure_clear(flash->scratch, sizeof flash->scratch);
    return status;
}

static sb_media_status_t fail_read(sb_sdm_flash_t *flash,
                                   void *destination, uint32_t length,
                                   sb_media_status_t status)
{
    if (destination != NULL)
        secure_clear(destination, length);
    if (flash != NULL)
        secure_clear(flash->scratch, sizeof flash->scratch);
    return status;
}

sb_media_status_t sb_sdm_flash_read_exact(void *ctx, uint32_t slot_offset,
                                          void *destination,
                                          uint32_t length)
{
    sb_sdm_flash_t *flash = (sb_sdm_flash_t *)ctx;
    uint8_t *output = (uint8_t *)destination;
    uint32_t remaining = length;
    uint32_t copied = 0u;
    uint32_t address;

    if (flash == NULL || destination == NULL || length == 0u)
        return fail_read(flash, destination, length, SB_MEDIA_BOUNDS);
    if (!flash->open || flash->mailbox == NULL)
        return fail_read(flash, destination, length, SB_MEDIA_IO);
    if ((slot_offset & 3u) != 0u || slot_offset > flash->slot_size ||
        length > flash->slot_size - slot_offset ||
        slot_offset > UINT32_MAX - flash->slot_base)
        return fail_read(flash, destination, length, SB_MEDIA_BOUNDS);
    address = flash->slot_base + slot_offset;

    while (remaining != 0u) {
        uint32_t chunk_bytes = remaining;
        uint32_t words;
        uint32_t arguments[2];
        size_t response_count = 0u;

        if (chunk_bytes > SB_SDM_QSPI_MAX_READ_WORDS * 4u)
            chunk_bytes = SB_SDM_QSPI_MAX_READ_WORDS * 4u;
        words = (chunk_bytes + 3u) / 4u;
        arguments[0] = address;
        arguments[1] = words;
        secure_clear(flash->scratch, sizeof flash->scratch);
        if (sb_sdm_mailbox_command(flash->mailbox, SB_SDM_QSPI_READ,
                                   arguments, 2u, flash->scratch, words,
                                   &response_count) != SB_SDM_MAILBOX_OK ||
            response_count != words) {
            secure_clear(arguments, sizeof arguments);
            return fail_read(flash, destination, length, SB_MEDIA_IO);
        }
        for (uint32_t byte = 0u; byte < chunk_bytes; ++byte) {
            output[copied + byte] =
                (uint8_t)(flash->scratch[byte / 4u] >>
                          ((byte & 3u) * 8u));
        }
        secure_clear(arguments, sizeof arguments);
        secure_clear(flash->scratch, sizeof flash->scratch);
        copied += chunk_bytes;
        remaining -= chunk_bytes;
        if (remaining != 0u) {
            if (address > UINT32_MAX - words * 4u)
                return fail_read(flash, destination, length,
                                 SB_MEDIA_BOUNDS);
            address += words * 4u;
        }
    }
    return SB_MEDIA_OK;
}
