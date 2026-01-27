/*
 * vortex_cxl_driver.c
 * Userspace driver for Vortex GPU over CXL Type-2
 *
 * This example shows how to:
 * 1. Open CXL device and map device memory (HDM)
 * 2. Map BAR0 for MMIO/CSR access
 * 3. Upload kernel binary to device memory
 * 4. Configure Vortex GPU and launch kernel
 * 5. Wait for completion and read results
 *
 * Compile: gcc -O2 -o vortex_cxl vortex_cxl_driver.c -lrt
 * Usage:   sudo ./vortex_cxl /path/to/kernel.vxbin
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <time.h>
#include <errno.h>

/*============================================================================
 * CXL Device Configuration
 *============================================================================*/

/* CXL Type-2 device paths (adjust for your system) */
#define CXL_MEM_DEV     "/dev/cxl/mem0"          /* CXL.mem device (HDM) */
#define CXL_PCIE_DEV    "/sys/bus/pci/devices/0000:01:00.0"  /* PCIe BDF */
#define BAR0_RESOURCE   "/sys/bus/pci/devices/0000:01:00.0/resource0"

/* Alternative: Use dax device for CXL memory */
#define DAX_DEV         "/dev/dax0.0"

/* Device Memory Map */
#define HDM_BASE        0x0000000080000000ULL   /* Host-managed Device Memory base */
#define HDM_SIZE        0x0000000040000000ULL   /* 1GB HDM */

/* Memory regions within HDM */
#define KERNEL_REGION   0x0000000000000000ULL   /* Kernel code: HDM + 0 */
#define DATA_REGION     0x0000000010000000ULL   /* Data: HDM + 256MB */
#define STACK_REGION    0x0000000020000000ULL   /* Stack: HDM + 512MB */
#define RESULT_REGION   0x0000000030000000ULL   /* Results: HDM + 768MB */

/*============================================================================
 * Vortex GPU Register Map (BAR0 offsets)
 *============================================================================*/

/* CSR Base offset in BAR0 */
#define VORTEX_CSR_BASE         0x0090

/* Kernel Configuration Registers */
#define VORTEX_REG_KERNEL_ADDR_LO   (VORTEX_CSR_BASE + 0x070)  /* Kernel address low */
#define VORTEX_REG_KERNEL_ADDR_HI   (VORTEX_CSR_BASE + 0x074)  /* Kernel address high */
#define VORTEX_REG_KERNEL_ARGS_LO   (VORTEX_CSR_BASE + 0x078)  /* Args pointer low */
#define VORTEX_REG_KERNEL_ARGS_HI   (VORTEX_CSR_BASE + 0x07C)  /* Args pointer high */
#define VORTEX_REG_GRID_DIM_X       (VORTEX_CSR_BASE + 0x080)  /* Grid X */
#define VORTEX_REG_GRID_DIM_Y       (VORTEX_CSR_BASE + 0x084)  /* Grid Y */
#define VORTEX_REG_GRID_DIM_Z       (VORTEX_CSR_BASE + 0x088)  /* Grid Z */
#define VORTEX_REG_BLOCK_DIM_X      (VORTEX_CSR_BASE + 0x08C)  /* Block X */
#define VORTEX_REG_BLOCK_DIM_Y      (VORTEX_CSR_BASE + 0x090)  /* Block Y */
#define VORTEX_REG_BLOCK_DIM_Z      (VORTEX_CSR_BASE + 0x094)  /* Block Z */
#define VORTEX_REG_LAUNCH           (VORTEX_CSR_BASE + 0x098)  /* Launch trigger */
#define VORTEX_REG_STATUS           (VORTEX_CSR_BASE + 0x09C)  /* Status */
#define VORTEX_REG_CYCLE_LO         (VORTEX_CSR_BASE + 0x0A0)  /* Cycle count low */
#define VORTEX_REG_CYCLE_HI         (VORTEX_CSR_BASE + 0x0A4)  /* Cycle count high */
#define VORTEX_REG_INSTR_LO         (VORTEX_CSR_BASE + 0x0A8)  /* Instruction count low */
#define VORTEX_REG_INSTR_HI         (VORTEX_CSR_BASE + 0x0AC)  /* Instruction count high */

/* Doorbell register (triggers queue processing) */
#define VORTEX_REG_DOORBELL         0x0040

/* Status values */
#define VORTEX_STATUS_IDLE      0x00
#define VORTEX_STATUS_RUNNING   0x01
#define VORTEX_STATUS_DONE      0x02
#define VORTEX_STATUS_ERROR     0xFF

/*============================================================================
 * Vortex Binary Header (from .vxbin format)
 *============================================================================*/

typedef struct {
    uint64_t entry_point;    /* Program entry point address */
    uint64_t end_addr;       /* Program end address */
} vxbin_header_t;

/*============================================================================
 * Device Context
 *============================================================================*/

typedef struct {
    /* File descriptors */
    int mem_fd;              /* CXL memory device fd */
    int bar0_fd;             /* BAR0 resource fd */

    /* Memory mappings */
    void *hdm_base;          /* HDM base virtual address */
    size_t hdm_size;         /* HDM size */
    volatile uint32_t *bar0; /* BAR0 MMIO base */
    size_t bar0_size;        /* BAR0 size */

    /* Kernel info */
    uint64_t kernel_addr;    /* Kernel address in HDM */
    uint64_t data_addr;      /* Data address in HDM */
    size_t kernel_size;      /* Kernel binary size */
} vortex_ctx_t;

/*============================================================================
 * MMIO Access Functions
 *============================================================================*/

static inline void mmio_write32(volatile uint32_t *base, uint32_t offset, uint32_t value)
{
    *(volatile uint32_t *)((uint8_t *)base + offset) = value;
    __asm__ __volatile__("" ::: "memory");  /* Memory barrier */
}

static inline uint32_t mmio_read32(volatile uint32_t *base, uint32_t offset)
{
    __asm__ __volatile__("" ::: "memory");  /* Memory barrier */
    return *(volatile uint32_t *)((uint8_t *)base + offset);
}

static inline void mmio_write64(volatile uint32_t *base, uint32_t offset, uint64_t value)
{
    mmio_write32(base, offset, (uint32_t)(value & 0xFFFFFFFF));
    mmio_write32(base, offset + 4, (uint32_t)(value >> 32));
}

static inline uint64_t mmio_read64(volatile uint32_t *base, uint32_t offset)
{
    uint64_t lo = mmio_read32(base, offset);
    uint64_t hi = mmio_read32(base, offset + 4);
    return (hi << 32) | lo;
}

/*============================================================================
 * Device Initialization
 *============================================================================*/

int vortex_init(vortex_ctx_t *ctx)
{
    struct stat st;

    memset(ctx, 0, sizeof(*ctx));

    printf("[INIT] Opening CXL device...\n");

    /* Try DAX device first (common for CXL memory) */
    ctx->mem_fd = open(DAX_DEV, O_RDWR);
    if (ctx->mem_fd < 0) {
        /* Fallback to CXL mem device */
        ctx->mem_fd = open(CXL_MEM_DEV, O_RDWR);
        if (ctx->mem_fd < 0) {
            /* Last resort: use /dev/mem with HDM physical address */
            printf("[INIT] Using /dev/mem for HDM access\n");
            ctx->mem_fd = open("/dev/mem", O_RDWR | O_SYNC);
            if (ctx->mem_fd < 0) {
                perror("Failed to open memory device");
                return -1;
            }

            /* Map HDM region from physical address */
            ctx->hdm_size = HDM_SIZE;
            ctx->hdm_base = mmap(NULL, ctx->hdm_size,
                                 PROT_READ | PROT_WRITE,
                                 MAP_SHARED,
                                 ctx->mem_fd, HDM_BASE);
        } else {
            /* CXL device: map entire device */
            if (fstat(ctx->mem_fd, &st) == 0) {
                ctx->hdm_size = st.st_size > 0 ? st.st_size : HDM_SIZE;
            } else {
                ctx->hdm_size = HDM_SIZE;
            }
            ctx->hdm_base = mmap(NULL, ctx->hdm_size,
                                 PROT_READ | PROT_WRITE,
                                 MAP_SHARED, ctx->mem_fd, 0);
        }
    } else {
        /* DAX device */
        if (fstat(ctx->mem_fd, &st) == 0) {
            ctx->hdm_size = st.st_size;
        } else {
            ctx->hdm_size = HDM_SIZE;
        }
        ctx->hdm_base = mmap(NULL, ctx->hdm_size,
                             PROT_READ | PROT_WRITE,
                             MAP_SHARED, ctx->mem_fd, 0);
    }

    if (ctx->hdm_base == MAP_FAILED) {
        perror("Failed to mmap HDM");
        close(ctx->mem_fd);
        return -1;
    }

    printf("[INIT] HDM mapped at %p, size %zu MB\n",
           ctx->hdm_base, ctx->hdm_size / (1024 * 1024));

    /* Open BAR0 for MMIO access */
    ctx->bar0_fd = open(BAR0_RESOURCE, O_RDWR | O_SYNC);
    if (ctx->bar0_fd < 0) {
        /* Fallback: use /dev/mem with BAR0 physical address */
        /* You need to read BAR0 address from PCI config space */
        printf("[INIT] BAR0 resource not available, using simulated MMIO\n");
        ctx->bar0 = NULL;
        ctx->bar0_size = 0;
    } else {
        if (fstat(ctx->bar0_fd, &st) == 0) {
            ctx->bar0_size = st.st_size;
        } else {
            ctx->bar0_size = 64 * 1024;  /* Default 64KB */
        }

        ctx->bar0 = mmap(NULL, ctx->bar0_size,
                         PROT_READ | PROT_WRITE,
                         MAP_SHARED, ctx->bar0_fd, 0);
        if (ctx->bar0 == MAP_FAILED) {
            perror("Failed to mmap BAR0");
            ctx->bar0 = NULL;
        } else {
            printf("[INIT] BAR0 mapped at %p, size %zu KB\n",
                   ctx->bar0, ctx->bar0_size / 1024);
        }
    }

    /* Set default addresses */
    ctx->kernel_addr = KERNEL_REGION;
    ctx->data_addr = DATA_REGION;

    printf("[INIT] Vortex CXL device initialized successfully\n");
    return 0;
}

void vortex_cleanup(vortex_ctx_t *ctx)
{
    if (ctx->hdm_base && ctx->hdm_base != MAP_FAILED) {
        munmap(ctx->hdm_base, ctx->hdm_size);
    }
    if (ctx->bar0 && ctx->bar0 != MAP_FAILED) {
        munmap((void *)ctx->bar0, ctx->bar0_size);
    }
    if (ctx->mem_fd >= 0) {
        close(ctx->mem_fd);
    }
    if (ctx->bar0_fd >= 0) {
        close(ctx->bar0_fd);
    }
}

/*============================================================================
 * Kernel Loading
 *============================================================================*/

int vortex_load_kernel(vortex_ctx_t *ctx, const char *kernel_path)
{
    FILE *fp;
    size_t file_size;
    vxbin_header_t header;
    uint8_t *kernel_dest;

    printf("[LOAD] Loading kernel: %s\n", kernel_path);

    /* Open kernel file */
    fp = fopen(kernel_path, "rb");
    if (!fp) {
        perror("Failed to open kernel file");
        return -1;
    }

    /* Get file size */
    fseek(fp, 0, SEEK_END);
    file_size = ftell(fp);
    fseek(fp, 0, SEEK_SET);

    printf("[LOAD] Kernel file size: %zu bytes\n", file_size);

    /* Read header */
    if (fread(&header, sizeof(header), 1, fp) != 1) {
        perror("Failed to read kernel header");
        fclose(fp);
        return -1;
    }

    printf("[LOAD] Entry point: 0x%lx\n", header.entry_point);
    printf("[LOAD] End address: 0x%lx\n", header.end_addr);

    /* Calculate destination address in HDM */
    kernel_dest = (uint8_t *)ctx->hdm_base + ctx->kernel_addr;

    /* Read kernel code (skip header) */
    fseek(fp, sizeof(header), SEEK_SET);
    ctx->kernel_size = file_size - sizeof(header);

    if (fread(kernel_dest, 1, ctx->kernel_size, fp) != ctx->kernel_size) {
        perror("Failed to read kernel code");
        fclose(fp);
        return -1;
    }

    fclose(fp);

    /* Memory barrier to ensure writes are visible */
    __sync_synchronize();

    printf("[LOAD] Kernel loaded to HDM at offset 0x%lx (%zu bytes)\n",
           ctx->kernel_addr, ctx->kernel_size);

    return 0;
}

/*============================================================================
 * Kernel Arguments Setup
 *============================================================================*/

int vortex_setup_args(vortex_ctx_t *ctx, void *args, size_t args_size)
{
    uint8_t *args_dest;

    printf("[ARGS] Setting up kernel arguments (%zu bytes)\n", args_size);

    /* Copy arguments to data region */
    args_dest = (uint8_t *)ctx->hdm_base + ctx->data_addr;
    memcpy(args_dest, args, args_size);

    /* Memory barrier */
    __sync_synchronize();

    printf("[ARGS] Arguments copied to HDM at offset 0x%lx\n", ctx->data_addr);

    return 0;
}

/*============================================================================
 * Kernel Launch
 *============================================================================*/

int vortex_launch_kernel(vortex_ctx_t *ctx,
                         uint32_t grid_x, uint32_t grid_y, uint32_t grid_z,
                         uint32_t block_x, uint32_t block_y, uint32_t block_z)
{
    uint64_t kernel_phys_addr;
    uint64_t args_phys_addr;

    printf("[LAUNCH] Configuring kernel launch...\n");
    printf("[LAUNCH] Grid: (%u, %u, %u)\n", grid_x, grid_y, grid_z);
    printf("[LAUNCH] Block: (%u, %u, %u)\n", block_x, block_y, block_z);

    if (!ctx->bar0) {
        printf("[LAUNCH] WARNING: BAR0 not mapped, simulating MMIO\n");
        printf("[LAUNCH] In real hardware, MMIO writes would configure GPU\n");
        return 0;
    }

    /* Calculate physical addresses */
    kernel_phys_addr = HDM_BASE + ctx->kernel_addr;
    args_phys_addr = HDM_BASE + ctx->data_addr;

    printf("[LAUNCH] Kernel phys addr: 0x%lx\n", kernel_phys_addr);
    printf("[LAUNCH] Args phys addr: 0x%lx\n", args_phys_addr);

    /* Configure kernel address */
    mmio_write64(ctx->bar0, VORTEX_REG_KERNEL_ADDR_LO, kernel_phys_addr);

    /* Configure arguments pointer */
    mmio_write64(ctx->bar0, VORTEX_REG_KERNEL_ARGS_LO, args_phys_addr);

    /* Configure grid dimensions */
    mmio_write32(ctx->bar0, VORTEX_REG_GRID_DIM_X, grid_x);
    mmio_write32(ctx->bar0, VORTEX_REG_GRID_DIM_Y, grid_y);
    mmio_write32(ctx->bar0, VORTEX_REG_GRID_DIM_Z, grid_z);

    /* Configure block dimensions */
    mmio_write32(ctx->bar0, VORTEX_REG_BLOCK_DIM_X, block_x);
    mmio_write32(ctx->bar0, VORTEX_REG_BLOCK_DIM_Y, block_y);
    mmio_write32(ctx->bar0, VORTEX_REG_BLOCK_DIM_Z, block_z);

    /* Memory barrier before launch */
    __sync_synchronize();

    /* Trigger kernel launch */
    printf("[LAUNCH] Triggering kernel execution...\n");
    mmio_write32(ctx->bar0, VORTEX_REG_LAUNCH, 1);

    return 0;
}

/*============================================================================
 * Wait for Completion
 *============================================================================*/

int vortex_wait_completion(vortex_ctx_t *ctx, uint32_t timeout_ms)
{
    uint32_t status;
    uint64_t cycles, instructions;
    uint32_t elapsed_ms = 0;
    struct timespec ts = {0, 1000000};  /* 1ms */

    printf("[WAIT] Waiting for kernel completion (timeout: %u ms)...\n", timeout_ms);

    if (!ctx->bar0) {
        printf("[WAIT] BAR0 not mapped, simulating completion\n");
        usleep(100000);  /* Simulate 100ms execution */
        printf("[WAIT] Simulated kernel completed\n");
        return 0;
    }

    while (elapsed_ms < timeout_ms) {
        status = mmio_read32(ctx->bar0, VORTEX_REG_STATUS);

        if (status == VORTEX_STATUS_DONE) {
            /* Read performance counters */
            cycles = mmio_read64(ctx->bar0, VORTEX_REG_CYCLE_LO);
            instructions = mmio_read64(ctx->bar0, VORTEX_REG_INSTR_LO);

            printf("[WAIT] Kernel completed successfully!\n");
            printf("[WAIT] Cycles: %lu\n", cycles);
            printf("[WAIT] Instructions: %lu\n", instructions);
            if (cycles > 0) {
                printf("[WAIT] IPC: %.2f\n", (double)instructions / cycles);
            }
            return 0;
        }

        if (status == VORTEX_STATUS_ERROR) {
            printf("[WAIT] Kernel execution ERROR!\n");
            return -1;
        }

        nanosleep(&ts, NULL);
        elapsed_ms++;
    }

    printf("[WAIT] Timeout waiting for kernel completion\n");
    return -1;
}

/*============================================================================
 * Example: Vector Addition Kernel Arguments
 *============================================================================*/

typedef struct {
    uint64_t a_ptr;      /* Pointer to input vector A */
    uint64_t b_ptr;      /* Pointer to input vector B */
    uint64_t c_ptr;      /* Pointer to output vector C */
    uint32_t n;          /* Vector length */
    uint32_t pad;        /* Padding for alignment */
} vecadd_args_t;

int run_vecadd_test(vortex_ctx_t *ctx, uint32_t n)
{
    vecadd_args_t args;
    float *a, *b, *c;
    size_t vec_size = n * sizeof(float);
    uint64_t a_offset, b_offset, c_offset;
    int i, errors = 0;

    printf("\n=== Running Vector Addition Test (n=%u) ===\n", n);

    /* Allocate vectors in HDM data region */
    a_offset = ctx->data_addr + 4096;  /* After args */
    b_offset = a_offset + vec_size;
    c_offset = b_offset + vec_size;

    a = (float *)((uint8_t *)ctx->hdm_base + a_offset);
    b = (float *)((uint8_t *)ctx->hdm_base + b_offset);
    c = (float *)((uint8_t *)ctx->hdm_base + c_offset);

    /* Initialize input vectors */
    printf("[TEST] Initializing vectors...\n");
    for (i = 0; i < n; i++) {
        a[i] = (float)i;
        b[i] = (float)(n - i);
        c[i] = 0.0f;
    }

    /* Setup kernel arguments */
    args.a_ptr = HDM_BASE + a_offset;
    args.b_ptr = HDM_BASE + b_offset;
    args.c_ptr = HDM_BASE + c_offset;
    args.n = n;
    args.pad = 0;

    vortex_setup_args(ctx, &args, sizeof(args));

    /* Launch kernel */
    /* Grid: 1 block, Block: n threads (or adjust based on kernel) */
    uint32_t threads_per_block = 32;
    uint32_t num_blocks = (n + threads_per_block - 1) / threads_per_block;

    vortex_launch_kernel(ctx, num_blocks, 1, 1, threads_per_block, 1, 1);

    /* Wait for completion */
    if (vortex_wait_completion(ctx, 10000) != 0) {
        printf("[TEST] Kernel execution failed\n");
        return -1;
    }

    /* Verify results */
    printf("[TEST] Verifying results...\n");
    __sync_synchronize();  /* Ensure we see updated values */

    for (i = 0; i < n; i++) {
        float expected = a[i] + b[i];  /* Should be n for all elements */
        if (c[i] != expected) {
            if (errors < 10) {
                printf("[TEST] Mismatch at %d: got %.1f, expected %.1f\n",
                       i, c[i], expected);
            }
            errors++;
        }
    }

    if (errors == 0) {
        printf("[TEST] Vector addition PASSED!\n");
    } else {
        printf("[TEST] Vector addition FAILED (%d errors)\n", errors);
    }

    return errors > 0 ? -1 : 0;
}

/*============================================================================
 * Main
 *============================================================================*/

void print_usage(const char *prog)
{
    printf("Usage: %s [options] <kernel.vxbin>\n", prog);
    printf("\nOptions:\n");
    printf("  -g X,Y,Z    Grid dimensions (default: 1,1,1)\n");
    printf("  -b X,Y,Z    Block dimensions (default: 32,1,1)\n");
    printf("  -t MS       Timeout in milliseconds (default: 10000)\n");
    printf("  -v          Run vector addition test\n");
    printf("  -h          Show this help\n");
    printf("\nExamples:\n");
    printf("  %s /root/CXLMemUring/vortex/tests/regression/basic/kernel.vxbin\n", prog);
    printf("  %s -g 4,4,1 -b 16,16,1 /path/to/sgemm.vxbin\n", prog);
    printf("  %s -v  # Run built-in vector addition test\n", prog);
}

int main(int argc, char *argv[])
{
    vortex_ctx_t ctx;
    const char *kernel_path = NULL;
    uint32_t grid[3] = {1, 1, 1};
    uint32_t block[3] = {32, 1, 1};
    uint32_t timeout_ms = 10000;
    int run_vecadd = 0;
    int opt;
    int ret = 0;

    printf("============================================\n");
    printf("  Vortex GPU CXL Type-2 Userspace Driver\n");
    printf("============================================\n\n");

    /* Parse arguments */
    while ((opt = getopt(argc, argv, "g:b:t:vh")) != -1) {
        switch (opt) {
        case 'g':
            sscanf(optarg, "%u,%u,%u", &grid[0], &grid[1], &grid[2]);
            break;
        case 'b':
            sscanf(optarg, "%u,%u,%u", &block[0], &block[1], &block[2]);
            break;
        case 't':
            timeout_ms = atoi(optarg);
            break;
        case 'v':
            run_vecadd = 1;
            break;
        case 'h':
        default:
            print_usage(argv[0]);
            return opt == 'h' ? 0 : 1;
        }
    }

    if (!run_vecadd && optind >= argc) {
        print_usage(argv[0]);
        return 1;
    }

    if (optind < argc) {
        kernel_path = argv[optind];
    }

    /* Initialize device */
    if (vortex_init(&ctx) != 0) {
        fprintf(stderr, "Failed to initialize Vortex device\n");
        return 1;
    }

    /* Run test or kernel */
    if (run_vecadd) {
        ret = run_vecadd_test(&ctx, 1024);
    } else if (kernel_path) {
        /* Load kernel */
        if (vortex_load_kernel(&ctx, kernel_path) != 0) {
            fprintf(stderr, "Failed to load kernel\n");
            ret = 1;
            goto cleanup;
        }

        /* Launch kernel */
        if (vortex_launch_kernel(&ctx,
                                  grid[0], grid[1], grid[2],
                                  block[0], block[1], block[2]) != 0) {
            fprintf(stderr, "Failed to launch kernel\n");
            ret = 1;
            goto cleanup;
        }

        /* Wait for completion */
        if (vortex_wait_completion(&ctx, timeout_ms) != 0) {
            fprintf(stderr, "Kernel execution failed\n");
            ret = 1;
            goto cleanup;
        }

        printf("\n=== Kernel execution completed successfully ===\n");
    }

cleanup:
    vortex_cleanup(&ctx);
    return ret;
}
