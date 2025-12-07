/*
 * test_vortex_cxl.c
 * Simple test program for Vortex CXL driver
 * Tests basic memory mapping and MMIO access
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>
#include "vortex_cxl.h"

/* Test configuration */
#define TEST_SIZE       4096    /* 4KB test region */
#define TEST_PATTERN    0xDEADBEEF

int test_hdm_access(void)
{
    int fd;
    void *hdm;
    volatile uint32_t *test_addr;
    uint32_t read_val;
    int ret = 0;

    printf("\n=== Test 1: HDM Memory Access ===\n");

    /* Try to open DAX device */
    fd = open("/dev/dax0.0", O_RDWR);
    if (fd < 0) {
        fd = open("/dev/mem", O_RDWR | O_SYNC);
        if (fd < 0) {
            perror("Cannot open memory device");
            return -1;
        }
        printf("Using /dev/mem (need root)\n");

        hdm = mmap(NULL, TEST_SIZE, PROT_READ | PROT_WRITE,
                   MAP_SHARED, fd, VORTEX_HDM_BASE);
    } else {
        printf("Using /dev/dax0.0\n");
        hdm = mmap(NULL, TEST_SIZE, PROT_READ | PROT_WRITE,
                   MAP_SHARED, fd, 0);
    }

    if (hdm == MAP_FAILED) {
        perror("mmap failed");
        close(fd);
        return -1;
    }

    printf("HDM mapped at virtual address: %p\n", hdm);

    /* Test write */
    test_addr = (volatile uint32_t *)hdm;
    printf("Writing 0x%08X to HDM...\n", TEST_PATTERN);
    *test_addr = TEST_PATTERN;
    __sync_synchronize();

    /* Test read */
    read_val = *test_addr;
    printf("Read back: 0x%08X\n", read_val);

    if (read_val == TEST_PATTERN) {
        printf("HDM read/write test PASSED\n");
    } else {
        printf("HDM read/write test FAILED\n");
        ret = -1;
    }

    munmap(hdm, TEST_SIZE);
    close(fd);
    return ret;
}

int test_bar0_access(void)
{
    int fd;
    volatile uint32_t *bar0;
    uint32_t status;
    size_t bar0_size = 64 * 1024;  /* 64KB typical BAR0 size */

    printf("\n=== Test 2: BAR0 MMIO Access ===\n");

    /* Try sysfs resource file */
    fd = open("/sys/bus/pci/devices/0000:01:00.0/resource0", O_RDWR | O_SYNC);
    if (fd < 0) {
        printf("Cannot open BAR0 resource (device may not be present)\n");
        printf("Skipping BAR0 test\n");
        return 0;  /* Not a failure if device not present */
    }

    bar0 = mmap(NULL, bar0_size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (bar0 == MAP_FAILED) {
        perror("mmap BAR0 failed");
        close(fd);
        return -1;
    }

    printf("BAR0 mapped at virtual address: %p\n", bar0);

    /* Read status register */
    printf("Reading Vortex status register...\n");
    status = vortex_mmio_read32(bar0, VORTEX_REG_STATUS);
    printf("Status: 0x%08X\n", status);

    switch (status) {
    case VORTEX_STATUS_IDLE:
        printf("GPU Status: IDLE\n");
        break;
    case VORTEX_STATUS_RUNNING:
        printf("GPU Status: RUNNING\n");
        break;
    case VORTEX_STATUS_DONE:
        printf("GPU Status: DONE\n");
        break;
    case VORTEX_STATUS_ERROR:
        printf("GPU Status: ERROR\n");
        break;
    default:
        printf("GPU Status: UNKNOWN (0x%02X)\n", status);
    }

    printf("BAR0 access test completed\n");

    munmap((void *)bar0, bar0_size);
    close(fd);
    return 0;
}

int test_kernel_load(const char *kernel_path)
{
    FILE *fp;
    vortex_vxbin_header_t header;
    size_t file_size;

    printf("\n=== Test 3: Kernel Binary Parsing ===\n");

    if (!kernel_path) {
        kernel_path = "/root/CXLMemUring/vortex/tests/regression/basic/kernel.vxbin";
    }

    printf("Opening kernel: %s\n", kernel_path);

    fp = fopen(kernel_path, "rb");
    if (!fp) {
        perror("Cannot open kernel file");
        return -1;
    }

    /* Get file size */
    fseek(fp, 0, SEEK_END);
    file_size = ftell(fp);
    fseek(fp, 0, SEEK_SET);

    printf("Kernel file size: %zu bytes\n", file_size);

    /* Read header */
    if (fread(&header, sizeof(header), 1, fp) != 1) {
        perror("Failed to read header");
        fclose(fp);
        return -1;
    }

    printf("Entry point:  0x%016lx\n", header.entry_point);
    printf("End address:  0x%016lx\n", header.end_addr);
    printf("Code size:    %zu bytes\n", file_size - sizeof(header));

    fclose(fp);
    printf("Kernel parsing test PASSED\n");
    return 0;
}

void print_system_info(void)
{
    printf("\n=== System Information ===\n");

    /* Check CXL devices */
    printf("\nCXL Devices:\n");
    system("ls -la /dev/cxl/ 2>/dev/null || echo '  No CXL devices found'");

    /* Check DAX devices */
    printf("\nDAX Devices:\n");
    system("ls -la /dev/dax* 2>/dev/null || echo '  No DAX devices found'");

    /* Check PCIe devices with CXL */
    printf("\nPCIe CXL Devices:\n");
    system("lspci -d ::0502 2>/dev/null || echo '  No CXL Type-2 devices found'");

    /* Memory info */
    printf("\nCXL Memory Regions:\n");
    system("cat /proc/iomem | grep -i cxl 2>/dev/null || echo '  No CXL memory regions'");
}

int main(int argc, char *argv[])
{
    const char *kernel_path = NULL;
    int failures = 0;

    printf("============================================\n");
    printf("  Vortex CXL Type-2 Driver Test Suite\n");
    printf("============================================\n");

    if (argc > 1) {
        kernel_path = argv[1];
    }

    print_system_info();

    /* Run tests */
    if (test_hdm_access() != 0) {
        failures++;
    }

    if (test_bar0_access() != 0) {
        failures++;
    }

    if (test_kernel_load(kernel_path) != 0) {
        failures++;
    }

    /* Summary */
    printf("\n============================================\n");
    if (failures == 0) {
        printf("  All tests PASSED\n");
    } else {
        printf("  %d test(s) FAILED\n", failures);
    }
    printf("============================================\n");

    return failures > 0 ? 1 : 0;
}
