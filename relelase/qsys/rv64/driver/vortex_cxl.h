/*
 * vortex_cxl.h
 * Header file for Vortex GPU CXL Type-2 userspace driver
 */

#ifndef VORTEX_CXL_H
#define VORTEX_CXL_H

#include <stdint.h>
#include <stddef.h>

/*============================================================================
 * CXL Device Configuration
 *============================================================================*/

/* Device Memory Map */
#define VORTEX_HDM_BASE        0x0000000080000000ULL   /* HDM physical base */
#define VORTEX_HDM_SIZE        0x0000000040000000ULL   /* 1GB */

/* Memory regions within HDM */
#define VORTEX_KERNEL_OFFSET   0x0000000000000000ULL   /* Kernel code */
#define VORTEX_DATA_OFFSET     0x0000000010000000ULL   /* Data (256MB) */
#define VORTEX_STACK_OFFSET    0x0000000020000000ULL   /* Stack (512MB) */
#define VORTEX_RESULT_OFFSET   0x0000000030000000ULL   /* Results (768MB) */

/*============================================================================
 * Vortex GPU Register Map (BAR0 offsets)
 * These must match rv64_cxl_vortex_top.sv and vortex_gpu_wrapper.sv
 *============================================================================*/

/* Doorbell register */
#define VORTEX_REG_DOORBELL         0x0040

/* Configuration registers (base 0x100) */
#define VORTEX_REG_KERNEL_ADDR_LO   0x0100  /* Kernel entry point (low 32 bits) */
#define VORTEX_REG_KERNEL_ADDR_HI   0x0104  /* Kernel entry point (high 32 bits) */
#define VORTEX_REG_KERNEL_ARGS_LO   0x0108  /* Kernel args pointer (low 32 bits) */
#define VORTEX_REG_KERNEL_ARGS_HI   0x010C  /* Kernel args pointer (high 32 bits) */
#define VORTEX_REG_GRID_DIM_X       0x0110  /* Grid dimension X */
#define VORTEX_REG_GRID_DIM_Y       0x0114  /* Grid dimension Y */
#define VORTEX_REG_GRID_DIM_Z       0x0118  /* Grid dimension Z */
#define VORTEX_REG_BLOCK_DIM_X      0x011C  /* Block dimension X */
#define VORTEX_REG_BLOCK_DIM_Y      0x0120  /* Block dimension Y */
#define VORTEX_REG_BLOCK_DIM_Z      0x0124  /* Block dimension Z */
#define VORTEX_REG_LAUNCH           0x0128  /* Write 1 to launch kernel */
#define VORTEX_REG_STATUS           0x012C  /* Status register (read-only) */
#define VORTEX_REG_CYCLE_LO         0x0130  /* Cycle counter (low 32 bits) */
#define VORTEX_REG_CYCLE_HI         0x0134  /* Cycle counter (high 32 bits) */
#define VORTEX_REG_INSTR_LO         0x0138  /* Instruction counter (low 32 bits) */
#define VORTEX_REG_INSTR_HI         0x013C  /* Instruction counter (high 32 bits) */

/* Status values */
#define VORTEX_STATUS_IDLE          0x00
#define VORTEX_STATUS_RUNNING       0x01
#define VORTEX_STATUS_DONE          0x02
#define VORTEX_STATUS_ERROR         0xFF

/*============================================================================
 * Data Structures
 *============================================================================*/

/* Vortex binary header */
typedef struct {
    uint64_t entry_point;
    uint64_t end_addr;
} vortex_vxbin_header_t;

/* Device context */
typedef struct {
    int mem_fd;
    int bar0_fd;
    void *hdm_base;
    size_t hdm_size;
    volatile uint32_t *bar0;
    size_t bar0_size;
    uint64_t kernel_addr;
    uint64_t data_addr;
    size_t kernel_size;
} vortex_device_t;

/* Kernel configuration */
typedef struct {
    uint32_t grid_dim[3];    /* Grid dimensions (x, y, z) */
    uint32_t block_dim[3];   /* Block dimensions (x, y, z) */
    void *args;              /* Kernel arguments */
    size_t args_size;        /* Arguments size */
    uint32_t timeout_ms;     /* Execution timeout */
} vortex_kernel_config_t;

/* Kernel execution result */
typedef struct {
    int status;              /* 0 = success, -1 = error */
    uint64_t cycles;         /* Execution cycles */
    uint64_t instructions;   /* Instructions executed */
    double ipc;              /* Instructions per cycle */
} vortex_result_t;

/*============================================================================
 * API Functions
 *============================================================================*/

/* Device management */
int vortex_device_open(vortex_device_t *dev, const char *cxl_dev, const char *bar0_dev);
void vortex_device_close(vortex_device_t *dev);

/* Memory operations */
void *vortex_alloc(vortex_device_t *dev, size_t size, uint64_t *phys_addr);
int vortex_memcpy_to_device(vortex_device_t *dev, uint64_t offset, const void *src, size_t size);
int vortex_memcpy_from_device(vortex_device_t *dev, void *dst, uint64_t offset, size_t size);

/* Kernel operations */
int vortex_load_kernel(vortex_device_t *dev, const char *kernel_path);
int vortex_launch(vortex_device_t *dev, const vortex_kernel_config_t *config);
int vortex_wait(vortex_device_t *dev, uint32_t timeout_ms, vortex_result_t *result);

/* Convenience function */
int vortex_run_kernel(vortex_device_t *dev, const char *kernel_path,
                      const vortex_kernel_config_t *config, vortex_result_t *result);

/*============================================================================
 * MMIO Helpers (inline)
 *============================================================================*/

static inline void vortex_mmio_write32(volatile uint32_t *base, uint32_t offset, uint32_t val)
{
    *(volatile uint32_t *)((uint8_t *)base + offset) = val;
    __asm__ __volatile__("" ::: "memory");
}

static inline uint32_t vortex_mmio_read32(volatile uint32_t *base, uint32_t offset)
{
    __asm__ __volatile__("" ::: "memory");
    return *(volatile uint32_t *)((uint8_t *)base + offset);
}

static inline void vortex_mmio_write64(volatile uint32_t *base, uint32_t offset, uint64_t val)
{
    vortex_mmio_write32(base, offset, (uint32_t)(val & 0xFFFFFFFF));
    vortex_mmio_write32(base, offset + 4, (uint32_t)(val >> 32));
}

static inline uint64_t vortex_mmio_read64(volatile uint32_t *base, uint32_t offset)
{
    uint64_t lo = vortex_mmio_read32(base, offset);
    uint64_t hi = vortex_mmio_read32(base, offset + 4);
    return (hi << 32) | lo;
}

#endif /* VORTEX_CXL_H */
