#include "native_control.h"

static uint32_t native_read32(void *ctx, uintptr_t address)
{
    (void)ctx;
    __asm__ volatile("fence iorw, iorw" ::: "memory");
    uint32_t value = *(volatile uint32_t *)address;
    __asm__ volatile("fence iorw, iorw" ::: "memory");
    return value;
}

static void native_write32(void *ctx, uintptr_t address, uint32_t value)
{
    (void)ctx;
    __asm__ volatile("fence iorw, iorw" ::: "memory");
    *(volatile uint32_t *)address = value;
    __asm__ volatile("fence iorw, iorw" ::: "memory");
}

static void native_fence(void *ctx)
{
    (void)ctx;
    __asm__ volatile("fence iorw, iorw" ::: "memory");
}

cxltee_native_io_t cxltee_native_riscv_io(void *ctx, uint32_t max_polls,
                                        int (*cancel)(void *))
{
    cxltee_native_io_t io = {
        {native_read32, native_write32, native_fence, ctx, max_polls}, cancel
    };
    return io;
}
