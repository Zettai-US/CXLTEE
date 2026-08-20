#ifndef CXLTEE_SB_PMP_H
#define CXLTEE_SB_PMP_H

#include <stdint.h>

#define SB_PMP_ENTRY_COUNT 8u

#define SB_PMP_R   0x01u
#define SB_PMP_W   0x02u
#define SB_PMP_X   0x04u
#define SB_PMP_RW  (SB_PMP_R | SB_PMP_W)
#define SB_PMP_RX  (SB_PMP_R | SB_PMP_X)
#define SB_PMP_RWX (SB_PMP_R | SB_PMP_W | SB_PMP_X)

typedef enum {
    SB_PMP_OK = 0,
    SB_PMP_ERR_ARGUMENT,
    SB_PMP_ERR_SIZE,
    SB_PMP_ERR_ALIGNMENT,
    SB_PMP_ERR_OVERLAP,
    SB_PMP_ERR_PERMISSION,
    SB_PMP_ERR_PRELOCKED,
    SB_PMP_ERR_CSR,
    SB_PMP_ERR_READBACK
} sb_pmp_status_t;

typedef struct {
    uint64_t base;
    uint64_t size;
    uint8_t permissions;
} sb_pmp_region_t;

typedef struct {
    sb_pmp_region_t runtime;
    sb_pmp_region_t workspace;
    sb_pmp_region_t shared_ciphertext;
    sb_pmp_region_t safe_mmio;
} sb_pmp_policy_t;

typedef struct {
    uint64_t pmpaddr[SB_PMP_ENTRY_COUNT];
    uint64_t pmpcfg0;
    uint8_t active_entries;
} sb_pmp_plan_t;

typedef struct {
    int (*write_addr)(void *ctx, unsigned index, uint64_t value);
    int (*read_addr)(void *ctx, unsigned index, uint64_t *value);
    int (*write_cfg0)(void *ctx, uint64_t value);
    int (*read_cfg0)(void *ctx, uint64_t *value);
    void (*fence)(void *ctx);
    void *ctx;
} sb_pmp_csr_io_t;

sb_pmp_status_t sb_pmp_build_plan(const sb_pmp_policy_t *policy,
                                  sb_pmp_plan_t *plan);
sb_pmp_status_t sb_pmp_apply_plan(const sb_pmp_plan_t *plan,
                                  const sb_pmp_csr_io_t *io);
sb_pmp_status_t sb_pmp_apply_riscv(const sb_pmp_plan_t *plan);

#endif
