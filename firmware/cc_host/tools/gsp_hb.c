/* gsp_hb.c — GSP host-courier bring-up probe (WS-6a, M2a increment 1).
 *
 * This is the first running piece of the transport that will one day be the
 * real cc_platform_t::send_recv: it opens the GPU's BAR0 through sysfs and
 * speaks the same register window the courier (and later the Rocket
 * doorbell writer) must speak.
 *
 * Subcommands:
 *   probe [--bdf DD:BB:DD.F]   read-only register dump of the GSP/FSP boot
 *                              interface. Safe with the NVIDIA driver loaded:
 *                              it performs no writes and no engine interaction.
 *   fwsec | boot | rpc | spdm  not implemented in this increment; each prints
 *                              the contract it will follow. These will REQUIRE
 *                              the NVIDIA driver to be unloaded and will be
 *                              gated behind --i-own-the-gpu.
 *
 * Contract sources (open-gpu-kernel-modules 575.57.08, read-only reference):
 *   - NV_PGSP_FALCON_MAILBOX0/1 = 0x110040/0x110044 (BAR0-relative)
 *       src/common/inc/swref/published/blackwell/gb100/dev_gsp.h:27-30
 *       (hopper/gh100/dev_gsp.h carries the same values)
 *   - On GB202 (RTX PRO 6000) the GSP boots through the FSP, and the
 *     FSP-facing scratch groups live at 0x8f0320..0x8f033f:
 *       src/common/inc/swref/published/blackwell/gb202/dev_fsp_pri.h
 *   - FMC error codes logged in MAILBOX0 during GSP boot:
 *       src/nvidia/src/kernel/gpu/gsp/arch/hopper/kernel_gsp_gh100.c:502-547
 *   - Falcon v4 generic window (MAILBOX0/1 at +0x40/+0x44 from the engine
 *     base): src/common/inc/swref/published/blackwell/gb100/dev_falcon_v4.h
 *
 * Build (host, no repo dependencies — POSIX only):
 *   make -C firmware/cc_host gsp-probe
 */

#include <errno.h>
#include <fcntl.h>
#include <dirent.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

#define NVIDIA_PCI_VENDOR_ID 0x10de

/* BAR0-relative offsets (see header comment for provenance). */
#define PGSP_FALCON_WINDOW_BASE 0x110000u
#define PGSP_FALCON_MAILBOX0    0x110040u
#define PGSP_FALCON_MAILBOX1    0x110044u
#define PFSP_SCRATCH_GROUP_2    0x008f0320u /* 4 regs */
#define PFSP_SCRATCH_GROUP_3    0x008f0330u /* 4 regs */
#define THERM_I2CS_SCRATCH      0x00ad00bcu
#define FSP_BOOT_SUCCESS        0x000000ffu

struct bar0 {
    int fd;
    void *base;
    size_t len;
};

static void bar0_close(struct bar0 *b)
{
    if (b->base != MAP_FAILED && b->base != NULL)
        munmap(b->base, b->len);
    if (b->fd >= 0)
        close(b->fd);
    b->base = NULL;
    b->fd = -1;
}

static int bar0_open(struct bar0 *b, const char *bdf)
{
    char path[256];
    struct stat st;

    memset(b, 0, sizeof *b);
    b->fd = -1;
    b->base = MAP_FAILED;
    snprintf(path, sizeof path,
             "/sys/bus/pci/devices/%s/resource0", bdf);
    b->fd = open(path, O_RDONLY | O_SYNC);
    if (b->fd < 0) {
        fprintf(stderr, "open %s: %s\n", path, strerror(errno));
        return -1;
    }
    if (fstat(b->fd, &st) < 0 || st.st_size <= 0) {
        fprintf(stderr, "stat %s: %s\n", path, strerror(errno));
        bar0_close(b);
        return -1;
    }
    b->len = (size_t)st.st_size;
    b->base = mmap(NULL, b->len, PROT_READ, MAP_SHARED, b->fd, 0);
    if (b->base == MAP_FAILED) {
        fprintf(stderr, "mmap %s: %s\n", path, strerror(errno));
        bar0_close(b);
        return -1;
    }
    return 0;
}

static uint32_t rd32(const struct bar0 *b, uint32_t off)
{
    return *(volatile uint32_t *)((uint8_t *)b->base + off);
}

/* Find the first NVIDIA display/3D controller; prefer an explicit --bdf. */
static int find_gpu_bdf(char *out, size_t out_len)
{
    static const char *pref[] = { "8a:00.0", NULL };
    char path[512], line[64];
    FILE *f;

    for (int i = 0; pref[i] != NULL; i++) {
        snprintf(path, sizeof path,
                 "/sys/bus/pci/devices/%s/vendor", pref[i]);
        f = fopen(path, "r");
        if (!f)
            continue;
        if (fgets(line, sizeof line, f) &&
            (uint32_t)strtoul(line, NULL, 0) == NVIDIA_PCI_VENDOR_ID) {
            fclose(f);
            snprintf(out, out_len, "%s", pref[i]);
            return 0;
        }
        fclose(f);
    }
    DIR *d = opendir("/sys/bus/pci/devices");
    if (!d)
        return -1;
    struct dirent *e;
    while ((e = readdir(d)) != NULL) {
        if (e->d_name[0] == '.')
            continue;
        snprintf(path, sizeof path,
                 "/sys/bus/pci/devices/%s/vendor", e->d_name);
        f = fopen(path, "r");
        if (!f || !fgets(line, sizeof line, f) ||
            (uint32_t)strtoul(line, NULL, 0) != NVIDIA_PCI_VENDOR_ID) {
            if (f) fclose(f);
            continue;
        }
        fclose(f);
        snprintf(path, sizeof path,
                 "/sys/bus/pci/devices/%s/class", e->d_name);
        f = fopen(path, "r");
        if (f && fgets(line, sizeof line, f) &&
            strncmp(line, "0x03", 3) == 0) {
            fclose(f);
            closedir(d);
            (void)snprintf(out, out_len, "%s", e->d_name);
            return 0;
        }
        if (f)
            fclose(f);
    }
    closedir(d);
    return -1;
}

static int cmd_probe(const char *bdf)
{
    struct bar0 b;
    uint32_t v;

    if (bar0_open(&b, bdf) != 0)
        return 1;
    printf("GPU %s: BAR0 %zu bytes\n", bdf, b.len);

    printf("GSP falcon window (0x%06x..):\n", PGSP_FALCON_WINDOW_BASE);
    v = rd32(&b, PGSP_FALCON_MAILBOX0);
    printf("  NV_PGSP_FALCON_MAILBOX0 = 0x%08x", v);
    if (v != 0)
        printf("  (nonzero: GSP-FMC/ACR error code, see "
               "kernel_gsp_gh100.c:521)");
    putchar('\n');
    printf("  NV_PGSP_FALCON_MAILBOX1 = 0x%08x\n",
           rd32(&b, PGSP_FALCON_MAILBOX1));

    printf("FSP boot state (GB202: bootfsm starts the FSP out of chip\n"
           "reset; success is 0xFF in NV_THERM_I2CS_SCRATCH —\n"
           "kern_fsp_gb202.c:45-57):\n");
    v = rd32(&b, THERM_I2CS_SCRATCH);
    printf("  NV_THERM_I2CS_SCRATCH   = 0x%08x  [%s]\n", v,
           v == FSP_BOOT_SUCCESS ? "FSP BOOT COMPLETE"
                                 : v == 0 ? "not started / FAILED"
                                          : "in progress");
    v = rd32(&b, PFSP_SCRATCH_GROUP_3 + 4u); /* GFW FSP ucode version */
    printf("  GFW_FSP_UCODE_VERSION   = 0x%08x  (v%u.%u)\n", v,
           v >> 16, v & 0xffffu);

    printf("FSP scratch groups (error/debug state):\n");
    for (int g = 0; g < 4; g++)
        printf("  PFSP_SCRATCH_GROUP_2[%d] = 0x%08x\n", g,
               rd32(&b, PFSP_SCRATCH_GROUP_2 + 4u * (unsigned)g));
    for (int g = 0; g < 4; g++)
        printf("  PFSP_SCRATCH_GROUP_3[%d] = 0x%08x\n", g,
               rd32(&b, PFSP_SCRATCH_GROUP_3 + 4u * (unsigned)g));

    bar0_close(&b);
    return 0;
}

static int cmd_stub(const char *what)
{
    printf("'%s' is not implemented in increment 1.\n", what);
    if (strcmp(what, "fwsec") == 0) {
        printf("Planned: load the FWSEC bundle over the FSP/GSP boot\n"
               "interface per src/nvidia/src/kernel/gpu/gsp/kernel_gsp_fwsec.c\n"
               "and the GB202 FSP sequence in src/nvidia/src/kernel/gpu/fsp/.\n");
    } else if (strcmp(what, "boot") == 0) {
        printf("Planned: GSP-RM firmware image load + boot handshake per\n"
               "src/nvidia/src/kernel/gpu/gsp/kernel_gsp.c "
               "(_kgspLoadAndExecuteGspFirmware),\n"
               "with the RPC ring allocated in pinned sysmem.\n");
    } else if (strcmp(what, "rpc") == 0) {
        printf("Planned: message-queue RPC (msgq) per "
               "message_queue_cpu.c; the ring\n"
               "layout is already implemented in firmware "
               "(cc_gsp_msgq.c, contract\n"
               "msgq_priv.h) and CCSL-sealed RPCs in cc_gsp_rpc.c.\n");
    } else if (strcmp(what, "spdm") == 0) {
        printf("Planned: drive the existing cc_session requester "
               "(GET_VERSION..FINISH)\n"
               "over the RPC transport, then DERIVE_LCE_KEYS via "
               "cc_gsp_rpc —\n"
               "the exact sequence the open RM performs in\n"
               "src/nvidia/src/kernel/gpu/spdm/.\n");
    }
    return 2;
}

int main(int argc, char **argv)
{
    const char *cmd = "probe";
    const char *bdf = NULL;
    char found[32];

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--bdf") == 0 && i + 1 < argc) {
            bdf = argv[++i];
        } else {
            cmd = argv[i];
        }
    }
    if (bdf == NULL) {
        if (find_gpu_bdf(found, sizeof found) != 0) {
            fprintf(stderr, "no NVIDIA display device found; "
                            "pass --bdf DD:BB:DD.F\n");
            return 1;
        }
        bdf = found;
    }
    if (strcmp(cmd, "probe") == 0)
        return cmd_probe(bdf);
    return cmd_stub(cmd);
}
