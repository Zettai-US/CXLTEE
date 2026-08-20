#ifndef CXLTEE_SB_SDM_FLASH_H
#define CXLTEE_SB_SDM_FLASH_H

#include "sb_sdm_mailbox.h"
#include "sb_stage1.h"

#include <stddef.h>
#include <stdint.h>

#define SB_SDM_QSPI_OPEN    0x032u
#define SB_SDM_QSPI_CLOSE   0x033u
#define SB_SDM_QSPI_SET_CS  0x034u
#define SB_SDM_QSPI_READ    0x03au
#define SB_SDM_QSPI_MAX_READ_WORDS 1024u

typedef enum {
    SB_SDM_FLASH_OK = 0,
    SB_SDM_FLASH_ARGUMENT,
    SB_SDM_FLASH_STATE,
    SB_SDM_FLASH_MAILBOX
} sb_sdm_flash_status_t;

typedef struct {
    sb_sdm_mailbox_t *mailbox;
    uint32_t slot_base;
    uint32_t slot_size;
    uint8_t chip_select;
    uint8_t open;
    uint32_t scratch[SB_SDM_QSPI_MAX_READ_WORDS];
} sb_sdm_flash_t;

void sb_sdm_flash_init(sb_sdm_flash_t *flash, sb_sdm_mailbox_t *mailbox,
                       uint32_t slot_base, uint32_t slot_size,
                       uint8_t chip_select);

sb_sdm_flash_status_t sb_sdm_flash_open(sb_sdm_flash_t *flash);
sb_sdm_flash_status_t sb_sdm_flash_close(sb_sdm_flash_t *flash);

/* sb_boot_media_t-compatible exact reader; the flash must already be open. */
sb_media_status_t sb_sdm_flash_read_exact(void *ctx, uint32_t slot_offset,
                                          void *destination,
                                          uint32_t length);

#endif
