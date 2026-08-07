#include "sb_pmp.h"

static int riscv_write_addr(void *ctx, unsigned index, uint64_t value)
{
    (void)ctx;
    switch (index) {
        case 0: __asm__ volatile("csrw pmpaddr0, %0" :: "r"(value)); break;
        case 1: __asm__ volatile("csrw pmpaddr1, %0" :: "r"(value)); break;
        case 2: __asm__ volatile("csrw pmpaddr2, %0" :: "r"(value)); break;
        case 3: __asm__ volatile("csrw pmpaddr3, %0" :: "r"(value)); break;
        case 4: __asm__ volatile("csrw pmpaddr4, %0" :: "r"(value)); break;
        case 5: __asm__ volatile("csrw pmpaddr5, %0" :: "r"(value)); break;
        case 6: __asm__ volatile("csrw pmpaddr6, %0" :: "r"(value)); break;
        case 7: __asm__ volatile("csrw pmpaddr7, %0" :: "r"(value)); break;
        default: return 0;
    }
    return 1;
}

static int riscv_read_addr(void *ctx, unsigned index, uint64_t *value)
{
    (void)ctx;
    switch (index) {
        case 0: __asm__ volatile("csrr %0, pmpaddr0" : "=r"(*value)); break;
        case 1: __asm__ volatile("csrr %0, pmpaddr1" : "=r"(*value)); break;
        case 2: __asm__ volatile("csrr %0, pmpaddr2" : "=r"(*value)); break;
        case 3: __asm__ volatile("csrr %0, pmpaddr3" : "=r"(*value)); break;
        case 4: __asm__ volatile("csrr %0, pmpaddr4" : "=r"(*value)); break;
        case 5: __asm__ volatile("csrr %0, pmpaddr5" : "=r"(*value)); break;
        case 6: __asm__ volatile("csrr %0, pmpaddr6" : "=r"(*value)); break;
        case 7: __asm__ volatile("csrr %0, pmpaddr7" : "=r"(*value)); break;
        default: return 0;
    }
    return 1;
}

static int riscv_write_cfg0(void *ctx, uint64_t value)
{
    (void)ctx;
    __asm__ volatile("csrw pmpcfg0, %0" :: "r"(value));
    return 1;
}

static int riscv_read_cfg0(void *ctx, uint64_t *value)
{
    (void)ctx;
    __asm__ volatile("csrr %0, pmpcfg0" : "=r"(*value));
    return 1;
}

static void riscv_fence(void *ctx)
{
    (void)ctx;
    __asm__ volatile("fence rw, rw\n\tfence.i" ::: "memory");
}

sb_pmp_status_t sb_pmp_apply_riscv(const sb_pmp_plan_t *plan)
{
    const sb_pmp_csr_io_t io = {
        .write_addr = riscv_write_addr,
        .read_addr = riscv_read_addr,
        .write_cfg0 = riscv_write_cfg0,
        .read_cfg0 = riscv_read_cfg0,
        .fence = riscv_fence,
        .ctx = 0
    };
    return sb_pmp_apply_plan(plan, &io);
}
