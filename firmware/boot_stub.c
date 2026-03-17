// boot_stub.c - CXL TEE boot stub for Rocket core (M-mode, bare-metal)
// Loads pre-provisioned key into AES-GCM via MMIO, configures PMP, halts.
// Load via JTAG: openocd + gdb, target 0x80000000

#include <stdint.h>

// TEE MMIO register base (top of Rocket's 16GB address space)
#define TEE_CSR_BASE  0x47FFF0000ULL
#define TEE_KEY(i)    (*(volatile uint32_t *)(TEE_CSR_BASE + (i)*4))  // i=0..7
#define TEE_TRIGGER   (*(volatile uint32_t *)(TEE_CSR_BASE + 0x20))
#define TEE_STATUS    (*(volatile uint32_t *)(TEE_CSR_BASE + 0x24))

// Status bits
#define STATUS_KEYS_VALID  (1 << 0)
#define STATUS_CRYPTO_ERR  (1 << 1)

// Pre-provisioned 256-bit root key (replace with real key for deployment)
static const uint32_t root_key[8] = {
    0xDEADBEEF, 0xCAFEBABE, 0x01234567, 0x89ABCDEF,
    0xFEDCBA98, 0x76543210, 0x11112222, 0x33334444
};

// PMP CSR helpers (inline assembly, M-mode only)
static inline void write_pmpcfg0(uint64_t val) {
    asm volatile("csrw pmpcfg0, %0" :: "r"(val));
}

static inline void write_pmpaddr0(uint64_t val) {
    asm volatile("csrw pmpaddr0, %0" :: "r"(val));
}

static inline void write_pmpaddr1(uint64_t val) {
    asm volatile("csrw pmpaddr1, %0" :: "r"(val));
}

void main(void) {
    // 1. Load root key into MMIO registers
    for (int i = 0; i < 8; i++)
        TEE_KEY(i) = root_key[i];

    // 2. Trigger HKDF key derivation
    TEE_TRIGGER = 1;

    // 3. Wait for AES-GCM keys to be derived
    while (!(TEE_STATUS & STATUS_KEYS_VALID))
        ;

    // 4. Configure PMP: lock MMIO key registers as M-mode only
    //    PMP entry 0: MMIO region (0x47FFF0000 - 0x47FFF0040) = no access from S/U
    //    PMP addr uses 4-byte granularity, shifted right by 2
    write_pmpaddr0(0x47FFF0000ULL >> 2);   // bottom of MMIO
    write_pmpaddr1(0x47FFF0040ULL >> 2);   // top of MMIO

    //    pmpcfg0[7:0]  = entry 0: TOR (top-of-range), no R/W/X = locked for M-mode only
    //    pmpcfg0[15:8] = entry 1: TOR, match range [addr0, addr1)
    //    Bit 7 (L) = 1: lock this entry
    //    Bits [4:3] = 01: TOR addressing mode
    //    Bits [2:0] = 000: no R/W/X (M-mode can still access, S/U cannot)
    write_pmpcfg0(
        (0x88ULL << 8) |  // entry 1: L=1, TOR, no RWX
        (0x00ULL << 0)    // entry 0: disabled (TOR base)
    );

    // 5. Halt — data path runs in hardware from here
    while (1)
        asm volatile("wfi");
}
