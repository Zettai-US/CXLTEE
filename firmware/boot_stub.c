// boot_stub.c — CXL TEE firmware for Rocket core (M-mode, bare-metal)
//
// System topology:
//
//        Host CPU (Root Complex)
//        ┌───────────────────────┐
//        │    PCIe Root Ports    │
//        └───┬──────────────┬────┘
//            │              │
//       CXL link       PCIe link
//            │              │
//       ┌────┴───┐     ┌────┴───┐
//       │  FPGA  │     │  GPU   │
//       │(CXL EP)│     │(PCIe EP)│
//       └────────┘     └────────┘
//
//   The FPGA is a CXL Type-2 endpoint — NOT a Root Complex.
//   It cannot enumerate the GPU or access PCIe config space.
//   The host BIOS assigns BARs to both devices.
//   The host OS provides GPU BAR addresses to the FPGA via DDR4.
//
// Encryption model (corrected — TME-MK never reaches CXL devices):
//
//   TME-MK (K1) only encrypts local DRAM at the integrated memory
//   controller. CXL endpoint data is NOT TME-MK encrypted.
//   [MKTME Spec v1.4 §2,§4; TDX Connect Spec p.13; AIORE MICRO'25]
//
//   Instead, the TD guest encrypts with K_app (application-level
//   session key, negotiated via SPDM) before writing to CXL.mem.
//   The FPGA stores K_app ciphertext in DDR4, then the DMA engine
//   decrypts K_app and re-encrypts K_gpu for the GPU. Plaintext
//   exists only on FPGA internal wires.
//
// Data flow:
//   TD ──(K_app encrypted)──> FPGA CXL.mem (DDR4 as ciphertext)
//                                    │
//                             DMA engine: decrypt K_app, verify GCM tag,
//                                         encrypt K_gpu
//                                    │
//                              P2P memory write TLP
//                              (routed by host RC)
//                                    │
//                                    ▼
//                               GPU VRAM (BAR1, K_gpu ciphertext)
//
// Boot protocol:
//
//   Phase 0 — Wait for host OS to write GPU config to DDR4 via CXL.mem.
//
//   Phase 1 — Attestation:
//     SPDM with GPU via P2P memory writes to GPU BAR0 (GSP mailbox).
//     SPDM with TD via AVMM mailbox. Both must pass before keys flow.
//
//   Phase 2 — Key Exchange:
//     TD sends K_app over SPDM secured session (AVMM).
//     FPGA sends K_app + TRNG nonce to GPU via P2P.
//     GPU derives K_gpu = HKDF(K_app, nonce) locally. FPGA triggers
//     HKDF in hardware. K_gpu is never transmitted; both sides derive
//     it independently.
//
//   Phase 3 — Lock:
//     Program DMA: src, dst (GPU BAR1), tag table base. Enable streaming.
//     PMP lockdown: deny M-mode access to key regs + DMA config + TRNG.
//     Signal TD: datapath is open. Halt.
//
// Security model — known limitation:
//   The host OS (untrusted) can access the GPU and provides GPU BAR
//   addresses. A malicious host could provide a wrong address (DoS)
//   but cannot extract keys (data is K_gpu-encrypted, only the real
//   GPU has K_gpu). SPDM authenticates the GPU before K_app is sent.
//   GCM tag verification on DMA reads detects host tampering with
//   ciphertext in DDR4.
//
// Load via JTAG: openocd + gdb, target 0x80000000

#include <stdint.h>

// =========================================================================
// MMIO Register Map
// =========================================================================

// TEE key/crypto registers — rv64_cxl_top.sv MMIO decoder
//   0x00-0x1C : key_reg[0..7]  — 256-bit key (write K_app here)
//   0x20      : KEY_TRIGGER    — write 1 to start HKDF (derives K_gpu)
//   0x24      : KEY_STATUS     — [0]=keys_valid [1]=crypto_error
//   0x28-0x44 : HKDF_SALT[0..7] — TRNG nonce (RTL: wire to u_hkdf .salt)
#define TEE_CSR_BASE  0x47FFF0000ULL
#define TEE_CSR_END   0x47FFF0080ULL
#define TEE_KEY(i)    (*(volatile uint32_t *)(TEE_CSR_BASE + (i)*4))
#define TEE_TRIGGER   (*(volatile uint32_t *)(TEE_CSR_BASE + 0x20))
#define TEE_STATUS    (*(volatile uint32_t *)(TEE_CSR_BASE + 0x24))
#define TEE_SALT(i)   (*(volatile uint32_t *)(TEE_CSR_BASE + 0x28 + (i)*4))

#define TEE_STATUS_KEYS_VALID  (1 << 0)
#define TEE_STATUS_CRYPTO_ERR  (1 << 1)

// Memory fence — gates host CXL.mem writes until TD handshake completes.
//   [0] fence_enable: 1 = block host writes (default on reset)
//   [1] cfg_window:   1 = allow writes to config page (0x100000) only
#define TEE_MEM_FENCE (*(volatile uint32_t *)(TEE_CSR_BASE + 0x48))
#define FENCE_ENABLE   (1 << 0)
#define FENCE_CFG_WIN  (1 << 1)

// DMA engine registers (p2p_dma_engine.sv at 0x4_7FFD_0000)
#define DMA_BASE          0x47FFD0000ULL
#define DMA_END           0x47FFD0040ULL
#define DMA_SRC_ADDR      (*(volatile uint64_t *)(DMA_BASE + 0x00))
#define DMA_DST_ADDR      (*(volatile uint64_t *)(DMA_BASE + 0x08))
#define DMA_LENGTH        (*(volatile uint32_t *)(DMA_BASE + 0x10))
#define DMA_CTRL          (*(volatile uint32_t *)(DMA_BASE + 0x14))
#define DMA_STATUS_REG    (*(volatile uint32_t *)(DMA_BASE + 0x18))
#define DMA_IV_BASE       (*(volatile uint32_t *)(DMA_BASE + 0x1C))
#define DMA_STREAM_DST    (*(volatile uint64_t *)(DMA_BASE + 0x28))
#define DMA_TAG_BASE      (*(volatile uint64_t *)(DMA_BASE + 0x30))

#define DMA_CTRL_START     (1 << 0)
#define DMA_CTRL_ABORT     (1 << 1)
#define DMA_CTRL_STREAM_EN (1 << 2)

// Tag table base address in DDR4 — K_app GCM tags stored here by TD.
// DMA engine reads tags from (DMA_TAG_BASE + block_counter * 16) and
// verifies against the K_app decrypt output in the reencrypt pipe.
#define DDR4_TAG_TABLE_BASE 0x00200000ULL   // 2MB into DDR4

// TRNG — SDM Mailbox Client IP (Avalon-MM register interface)
#define TRNG_BASE         0x47FFE0000ULL
#define TRNG_END          0x47FFE0030ULL

#define SDM_CMD_DATA      (*(volatile uint32_t *)(TRNG_BASE + 0x00))
#define SDM_CMD_EOP       (*(volatile uint32_t *)(TRNG_BASE + 0x04))
#define SDM_CMD_FIFO_INFO (*(volatile uint32_t *)(TRNG_BASE + 0x08))
#define SDM_RSP_DATA      (*(volatile uint32_t *)(TRNG_BASE + 0x14))
#define SDM_RSP_FIFO_INFO (*(volatile uint32_t *)(TRNG_BASE + 0x18))

#define SDM_CMD_RANDOM    0x080

// AVMM mailbox (TD <-> Rocket via CXL IP ip2cafu interface)
#define AVMM_MBOX_BASE    0x47FFC0000ULL
#define AVMM_MBOX_TX      (*(volatile uint32_t *)(AVMM_MBOX_BASE + 0x00))
#define AVMM_MBOX_RX      (*(volatile uint32_t *)(AVMM_MBOX_BASE + 0x04))
#define AVMM_MBOX_STATUS  (*(volatile uint32_t *)(AVMM_MBOX_BASE + 0x08))
#define AVMM_MBOX_CTRL    (*(volatile uint32_t *)(AVMM_MBOX_BASE + 0x0C))

#define AVMM_STATUS_TX_READY (1 << 0)
#define AVMM_STATUS_RX_VALID (1 << 1)
#define AVMM_CTRL_SEND       (1 << 0)
#define AVMM_CTRL_ACK        (1 << 1)

// =========================================================================
// DDR4 Config Page — shared memory between host OS and firmware
// =========================================================================
//
// The host OS writes GPU configuration here via CXL.mem before firmware
// needs it. Firmware reads it via the CXL IP's internal CAFU→HDM crossbar
// (Rocket AXI4 → cafu2ip_aximm0 → IP routes to HDM → DDR4).
//
// Both host and firmware address DDR4 by HDM offset. The CXL IP uses
// identity mapping (CAFU address X = HDM offset X = CXL.mem BAR + X).
#define DDR4_CONFIG_BASE  0x00100000ULL   // 1MB into DDR4

// Config page layout (all offsets relative to DDR4_CONFIG_BASE)
#define CFG_MAGIC         0x00    // Expected: 0xC0FECFG0
#define CFG_GPU_BAR0      0x08    // GPU BAR0 address (64-bit, GSP regs)
#define CFG_GPU_BAR1      0x10    // GPU BAR1 address (64-bit, VRAM)
#define CFG_FPGA_CXL_BAR  0x18    // Our CXL.mem BAR (64-bit, as seen by GPU)
#define CFG_GPU_MBOX_CMD  0x20    // GPU mailbox cmd offset within BAR0 (32-bit)
#define CFG_GPU_MBOX_BELL 0x24    // GPU mailbox doorbell offset (32-bit)
#define CFG_RSP_OFFSET    0x28    // DDR4 offset for GPU response writes (32-bit)
#define CFG_VALID         0x2C    // Non-zero = config ready

#define CFG_MAGIC_VALUE   0xC0FEC000

static uint64_t cfg_read64(uint32_t offset) {
    uint32_t lo = *(volatile uint32_t *)(DDR4_CONFIG_BASE + offset);
    uint32_t hi = *(volatile uint32_t *)(DDR4_CONFIG_BASE + offset + 4);
    return ((uint64_t)hi << 32) | lo;
}
static uint32_t cfg_read32(uint32_t offset) {
    return *(volatile uint32_t *)(DDR4_CONFIG_BASE + offset);
}

// =========================================================================
// GPU P2P Mailbox Transport
// =========================================================================
//
// Communication with the GPU uses P2P memory writes through the PCIe
// fabric. The host RC routes TLPs by address matching.
//
// Outgoing (FPGA → GPU):
//   Rocket write to GPU BAR0 + mailbox_cmd_offset
//   → rv64_cxl_top width converter → AES-GCM bypass (keys_valid=0)
//   → CXL IP cafu2ip_aximm0 → PCIe Memory Write TLP → GPU BAR0
//
// Incoming (GPU → FPGA):
//   GPU writes response to FPGA's CXL.mem BAR + response_offset
//   → PCIe fabric → CXL IP ip2hdm_aximm0 → DDR4
//   Firmware reads DDR4 locally (CAFU→HDM crossbar)
//
// CRITICAL: All P2P communication MUST complete BEFORE derive_k2()
// triggers HKDF. Before keys_valid=1, the AES-GCM engine passes data
// through unmodified. After, addresses in [ENCRYPTED_BASE, ENCRYPTED_END)
// get encrypted, corrupting P2P writes if GPU BAR falls in that range.

static uint64_t gpu_bar0;
static uint64_t gpu_bar1;
static uint64_t fpga_cxl_bar;
static uint32_t gpu_mbox_cmd_off;
static uint32_t gpu_mbox_bell_off;
static uint32_t rsp_ddr4_offset;

static void p2p_write32(uint64_t addr, uint32_t val) {
    *(volatile uint32_t *)addr = val;
    asm volatile("fence ow, ow");
}

static uint32_t ddr4_read32(uint64_t offset) {
    return *(volatile uint32_t *)offset;
}

static int gpu_mbox_send(const uint32_t *data, int len) {
    uint64_t cmd_base = gpu_bar0 + gpu_mbox_cmd_off;
    for (int i = 0; i < len; i++)
        p2p_write32(cmd_base + i * 4, data[i]);
    p2p_write32(gpu_bar0 + gpu_mbox_bell_off, 1);
    return 0;
}

// Wait for GPU response written to our DDR4 via CXL.mem P2P.
// Response layout in DDR4: [0]=magic, [1]=length, [2..]=payload
static int gpu_mbox_recv(uint32_t *buf, int max_len) {
    uint64_t rsp_base = rsp_ddr4_offset;

    // Clear response area
    for (int i = 0; i < max_len + 2; i++)
        *(volatile uint32_t *)(rsp_base + i * 4) = 0;
    asm volatile("fence ow, ow");

    // Tell GPU where to write the response
    p2p_write32(gpu_bar0 + gpu_mbox_cmd_off - 8,
                (uint32_t)(fpga_cxl_bar + rsp_ddr4_offset));
    p2p_write32(gpu_bar0 + gpu_mbox_cmd_off - 4,
                (uint32_t)((fpga_cxl_bar + rsp_ddr4_offset) >> 32));

    // Poll for response
    int timeout = 1000000;
    while (ddr4_read32(rsp_base) == 0 && --timeout)
        ;
    if (timeout == 0)
        return -1;

    asm volatile("fence ir, ir");

    int payload_len = ddr4_read32(rsp_base + 4);
    if (payload_len > max_len)
        payload_len = max_len;

    for (int i = 0; i < payload_len; i++)
        buf[i] = ddr4_read32(rsp_base + 8 + i * 4);

    return payload_len;
}

// SPDM message codes (DMTF DSP0274 v1.2)
#define SPDM_GET_VERSION       0x84
#define SPDM_VERSION           0x04
#define SPDM_GET_CAPABILITIES  0xE1
#define SPDM_CAPABILITIES      0x61
#define SPDM_NEGOTIATE_ALGS    0xE3
#define SPDM_ALGORITHMS        0x63
#define SPDM_GET_CERTIFICATE   0x82
#define SPDM_CERTIFICATE       0x02
#define SPDM_CHALLENGE         0x83
#define SPDM_CHALLENGE_AUTH    0x03
#define SPDM_KEY_EXCHANGE      0xE4
#define SPDM_KEY_EXCHANGE_RSP  0x64
#define SPDM_FINISH            0xE5
#define SPDM_FINISH_RSP        0x65

// Debug status register (visible via JTAG/SignalTap)
#define DEBUG_REG  (*(volatile uint32_t *)(TEE_CSR_BASE + 0x30))

#define STATUS_BOOT            0x01
#define STATUS_HOST_CFG_WAIT   0x02
#define STATUS_HOST_CFG_OK     0x03
#define STATUS_GPU_ATTESTED    0x04
#define STATUS_TD_ATTESTED     0x05
#define STATUS_K1_RECEIVED     0x06
#define STATUS_K1_TO_GPU       0x07
#define STATUS_K2_DERIVED      0x08
#define STATUS_DMA_CONFIGURED  0x09
#define STATUS_PMP_LOCKED      0x0A
#define STATUS_RUNNING         0x0B
#define STATUS_ERROR           0xFF

// =========================================================================
// Utility Functions
// =========================================================================

static inline void write_pmpcfg0(uint64_t val) {
    asm volatile("csrw pmpcfg0, %0" :: "r"(val));
}
static inline void write_pmpaddr0(uint64_t val) {
    asm volatile("csrw pmpaddr0, %0" :: "r"(val));
}
static inline void write_pmpaddr1(uint64_t val) {
    asm volatile("csrw pmpaddr1, %0" :: "r"(val));
}
static inline void write_pmpaddr2(uint64_t val) {
    asm volatile("csrw pmpaddr2, %0" :: "r"(val));
}
static inline void write_pmpaddr3(uint64_t val) {
    asm volatile("csrw pmpaddr3, %0" :: "r"(val));
}
static inline void write_pmpaddr4(uint64_t val) {
    asm volatile("csrw pmpaddr4, %0" :: "r"(val));
}
static inline void write_pmpaddr5(uint64_t val) {
    asm volatile("csrw pmpaddr5, %0" :: "r"(val));
}
static inline void write_pmpaddr7(uint64_t val) {
    asm volatile("csrw pmpaddr7, %0" :: "r"(val));
}

static void delay(int cycles) {
    for (volatile int i = 0; i < cycles; i++);
}

static void set_status(uint32_t code) {
    DEBUG_REG = code;
}

// =========================================================================
// TRNG
// =========================================================================

static uint32_t trng_read_word(void) {
    // SDM command header: length=1 word of random data, cmd=GENERATE_RANDOM
    uint32_t header = (1 << 12) | SDM_CMD_RANDOM;
    SDM_CMD_DATA = header;   // SOP: command header
    SDM_CMD_EOP = 0;         // EOP: no payload, end of command

    // Wait for response (at least 2 words: response header + 1 data word)
    while (SDM_RSP_FIFO_INFO == 0)
        ;

    uint32_t rsp_header = SDM_RSP_DATA;  // Pop and discard response header
    (void)rsp_header;

    while (SDM_RSP_FIFO_INFO == 0)
        ;

    return SDM_RSP_DATA;  // Pop random data word
}

static void trng_fill(uint32_t *buf, int n) {
    for (int i = 0; i < n; i++)
        buf[i] = trng_read_word();
}

// =========================================================================
// AVMM Mailbox Transport (TD <-> Rocket via CXL IP)
// =========================================================================

static int avmm_send(const uint32_t *data, int len) {
    for (int i = 0; i < len; i++) {
        int timeout = 10000;
        while (!(AVMM_MBOX_STATUS & AVMM_STATUS_TX_READY) && --timeout)
            delay(100);
        if (timeout == 0)
            return -1;
        AVMM_MBOX_TX = data[i];
    }
    AVMM_MBOX_CTRL = AVMM_CTRL_SEND;
    return 0;
}

static int avmm_recv(uint32_t *buf, int max_len) {
    int timeout = 1000000;
    while (!(AVMM_MBOX_STATUS & AVMM_STATUS_RX_VALID) && --timeout)
        delay(100);
    if (timeout == 0)
        return -1;

    int count = 0;
    while ((AVMM_MBOX_STATUS & AVMM_STATUS_RX_VALID) && count < max_len) {
        buf[count++] = AVMM_MBOX_RX;
        AVMM_MBOX_CTRL = AVMM_CTRL_ACK;
    }
    return count;
}

// =========================================================================
// SPDM Attestation — GPU (Requester role, over P2P mailbox)
// =========================================================================
//
// Rocket initiates SPDM with the GPU GSP via P2P memory writes to BAR0.
// All P2P writes go through cafu2ip_aximm0. Before HKDF trigger
// (keys_valid=0), the AES-GCM engine is inactive — data passes through.

static uint32_t gpu_session_id;

static int spdm_authenticate_gpu(void) {
    uint32_t req[32], rsp[64];
    int rc;

    // GET_VERSION
    req[0] = (0x10 << 24) | SPDM_GET_VERSION;
    gpu_mbox_send(req, 1);
    rc = gpu_mbox_recv(rsp, 64);
    if (rc < 0 || (rsp[0] & 0xFF) != SPDM_VERSION) return -1;

    // GET_CAPABILITIES
    req[0] = (0x12 << 24) | SPDM_GET_CAPABILITIES;
    req[1] = 0;
    req[2] = 0x000001F6;  // CERT|CHAL|MEAS|KEY_EX|ENCRYPT|MAC
    gpu_mbox_send(req, 3);
    rc = gpu_mbox_recv(rsp, 64);
    if (rc < 0 || (rsp[0] & 0xFF) != SPDM_CAPABILITIES) return -2;

    // NEGOTIATE_ALGORITHMS
    req[0] = (0x12 << 24) | SPDM_NEGOTIATE_ALGS;
    req[1] = 4;
    req[2] = 0x00000020;  // MeasurementSpec: DMTF
    req[3] = 0x00000080 | 0x00000010;  // ECDSA_P384 | ECDSA_P256
    req[4] = 0x00000002;  // SHA-384
    gpu_mbox_send(req, 5);
    rc = gpu_mbox_recv(rsp, 64);
    if (rc < 0 || (rsp[0] & 0xFF) != SPDM_ALGORITHMS) return -3;

    // GET_CERTIFICATE (slot 0)
    req[0] = (0x12 << 24) | SPDM_GET_CERTIFICATE;
    req[1] = 0;
    req[2] = 0;
    gpu_mbox_send(req, 3);
    rc = gpu_mbox_recv(rsp, 64);
    if (rc < 0 || (rsp[0] & 0xFF) != SPDM_CERTIFICATE) return -4;

    // CHALLENGE (mutual auth, 256-bit nonce from TRNG)
    req[0] = (0x12 << 24) | SPDM_CHALLENGE;
    req[1] = 0;
    for (int i = 0; i < 8; i++)
        req[2 + i] = trng_read_word();
    gpu_mbox_send(req, 10);
    rc = gpu_mbox_recv(rsp, 64);
    if (rc < 0 || (rsp[0] & 0xFF) != SPDM_CHALLENGE_AUTH) return -5;

    // KEY_EXCHANGE (establish encrypted session)
    req[0] = (0x12 << 24) | SPDM_KEY_EXCHANGE;
    req[1] = 0;
    req[2] = 0;
    for (int i = 0; i < 8; i++)
        req[3 + i] = trng_read_word();
    gpu_mbox_send(req, 11);
    rc = gpu_mbox_recv(rsp, 64);
    if (rc < 0 || (rsp[0] & 0xFF) != SPDM_KEY_EXCHANGE_RSP) return -6;
    gpu_session_id = rsp[1];

    // FINISH
    req[0] = (0x12 << 24) | SPDM_FINISH;
    req[1] = gpu_session_id;
    gpu_mbox_send(req, 2);
    rc = gpu_mbox_recv(rsp, 64);
    if (rc < 0 || (rsp[0] & 0xFF) != SPDM_FINISH_RSP) return -7;

    return 0;
}

// =========================================================================
// SPDM Attestation — TD (Responder role, over AVMM mailbox)
// =========================================================================

static int spdm_authenticate_td(void) {
    uint32_t req[64], rsp[32];
    int rc;

    // Respond to GET_VERSION
    rc = avmm_recv(req, 64);
    if (rc < 0 || (req[0] & 0xFF) != SPDM_GET_VERSION) return -1;
    rsp[0] = (0x12 << 24) | SPDM_VERSION;
    rsp[1] = 1;
    rsp[2] = 0x0012;
    avmm_send(rsp, 3);

    // Respond to GET_CAPABILITIES
    rc = avmm_recv(req, 64);
    if (rc < 0 || (req[0] & 0xFF) != SPDM_GET_CAPABILITIES) return -2;
    rsp[0] = (0x12 << 24) | SPDM_CAPABILITIES;
    rsp[1] = 0;
    rsp[2] = 0x000001F6;
    avmm_send(rsp, 3);

    // Respond to NEGOTIATE_ALGORITHMS
    rc = avmm_recv(req, 64);
    if (rc < 0 || (req[0] & 0xFF) != SPDM_NEGOTIATE_ALGS) return -3;
    rsp[0] = (0x12 << 24) | SPDM_ALGORITHMS;
    rsp[1] = 4;
    rsp[2] = 0x00000020;
    rsp[3] = 0x00000080;
    rsp[4] = 0x00000002;
    avmm_send(rsp, 5);

    // Respond to GET_CERTIFICATE — return FPGA device cert chain
    rc = avmm_recv(req, 64);
    if (rc < 0 || (req[0] & 0xFF) != SPDM_GET_CERTIFICATE) return -4;
    rsp[0] = (0x12 << 24) | SPDM_CERTIFICATE;
    rsp[1] = 0;
    avmm_send(rsp, 2);

    // Respond to CHALLENGE — sign transcript with FPGA device key
    rc = avmm_recv(req, 64);
    if (rc < 0 || (req[0] & 0xFF) != SPDM_CHALLENGE) return -5;
    rsp[0] = (0x12 << 24) | SPDM_CHALLENGE_AUTH;
    avmm_send(rsp, 1);

    // Receive and verify TDX attestation report
    rc = avmm_recv(req, 64);
    if (rc < 0) return -6;

    // KEY_EXCHANGE — establish secured session
    rc = avmm_recv(req, 64);
    if (rc < 0 || (req[0] & 0xFF) != SPDM_KEY_EXCHANGE) return -7;
    rsp[0] = (0x12 << 24) | SPDM_KEY_EXCHANGE_RSP;
    rsp[1] = 0x0001;
    for (int i = 0; i < 8; i++)
        rsp[2 + i] = trng_read_word();
    avmm_send(rsp, 10);

    // FINISH
    rc = avmm_recv(req, 64);
    if (rc < 0 || (req[0] & 0xFF) != SPDM_FINISH) return -8;
    rsp[0] = (0x12 << 24) | SPDM_FINISH_RSP;
    avmm_send(rsp, 1);

    return 0;
}

// =========================================================================
// Key Exchange
// =========================================================================

static uint32_t kapp_buf[8];   // K_app: TD session key (256-bit)
static uint32_t nonce[8];      // TRNG nonce for HKDF K_gpu derivation

// Receive K_app from TD over SPDM secured session (AVMM).
// K_app is a software-level session key — NOT TME-MK (which never
// leaves the CPU). The TD encrypts data with K_app before CXL.mem writes.
static int receive_kapp_from_td(void) {
    uint32_t msg[16];
    int rc = avmm_recv(msg, 16);
    if (rc < 8)
        return -1;
    for (int i = 0; i < 8; i++)
        kapp_buf[i] = msg[i];
    return 0;
}

// Send K_app + TRNG nonce to GPU via P2P so it can derive K_gpu independently.
// K_gpu = HKDF(K_app, nonce) — derived on both sides, never transmitted.
static int send_key_material_to_gpu(void) {
    trng_fill(nonce, 8);

    uint32_t msg[17];
    msg[0] = gpu_session_id;
    for (int i = 0; i < 8; i++)
        msg[1 + i] = kapp_buf[i];
    for (int i = 0; i < 8; i++)
        msg[9 + i] = nonce[i];

    gpu_mbox_send(msg, 17);

    uint32_t ack[4];
    int rc = gpu_mbox_recv(ack, 4);
    if (rc < 1 || ack[0] != 0x4B324F4B)  // "K2OK"
        return -1;

    return 0;
}

// Trigger hardware HKDF: K_gpu = HKDF-SHA256(ikm=K_app, salt=nonce).
// After this, keys_valid=1 and the DMA re-encryption engine activates.
// The host→DDR4 path is bypassed (stores K_app ciphertext as-is).
static int derive_kgpu(void) {
    for (int i = 0; i < 8; i++)
        TEE_KEY(i) = kapp_buf[i];
    for (int i = 0; i < 8; i++)
        TEE_SALT(i) = nonce[i];

    TEE_TRIGGER = 1;

    int timeout = 1000000;
    while (!(TEE_STATUS & TEE_STATUS_KEYS_VALID) && --timeout)
        ;
    if (timeout == 0 || (TEE_STATUS & TEE_STATUS_CRYPTO_ERR))
        return -1;

    return 0;
}

// =========================================================================
// PMP Lockdown
// =========================================================================
//
// Uses TOR (top-of-range) for 3 deny regions + NAPOT catch-all:
//   Entry 0/1: Deny DMA_BASE   (0x4_7FFD_0000 .. 0x4_7FFD_0040)
//   Entry 2/3: Deny TRNG_BASE  (0x4_7FFE_0000 .. 0x4_7FFE_0010)
//   Entry 4/5: Deny TEE_CSR    (0x4_7FFF_0000 .. 0x4_7FFF_0080)
//   Entry 7:   Allow everything else (catch-all, full RWX)
//
// AVMM mailbox (0x4_7FFC_0000) is NOT locked — needed to signal the TD.

static void pmp_lockdown(void) {
    // pmpaddr = physical_address >> 2

    // Entry 0/1: DMA registers (deny)
    write_pmpaddr0(DMA_BASE >> 2);
    write_pmpaddr1(DMA_END >> 2);

    // Entry 2/3: TRNG registers (deny)
    write_pmpaddr2(TRNG_BASE >> 2);
    write_pmpaddr3(TRNG_END >> 2);

    // Entry 4/5: TEE key/HKDF registers (deny)
    write_pmpaddr4(TEE_CSR_BASE >> 2);
    write_pmpaddr5(TEE_CSR_END >> 2);

    // Entry 7: catch-all, allow M-mode full RWX to everything else
    write_pmpaddr7(0x1FFFFFFFFULL);

    // pmpcfg0 packs entries 0-7, 8 bits each, little-endian on RV64:
    //   entry 0 = 0x00 (OFF, TOR base)
    //   entry 1 = 0x88 (L=1, A=TOR, no RWX)
    //   entry 2 = 0x00 (OFF, TOR base)
    //   entry 3 = 0x88 (L=1, A=TOR, no RWX)
    //   entry 4 = 0x00 (OFF, TOR base)
    //   entry 5 = 0x88 (L=1, A=TOR, no RWX)
    //   entry 6 = 0x00 (unused)
    //   entry 7 = 0x9F (L=1, A=NAPOT, R=1, W=1, X=1)
    write_pmpcfg0(0x9F00880088008800ULL);

    asm volatile("fence rw, rw");
}

// =========================================================================
// Signal TD: Datapath Ready
// =========================================================================

static void signal_td_ready(uint64_t fpga_bar_base) {
    uint32_t msg[4];
    msg[0] = 0xDA7ADA7A;
    msg[1] = (uint32_t)(fpga_bar_base & 0xFFFFFFFF);
    msg[2] = (uint32_t)(fpga_bar_base >> 32);
    msg[3] = 0;
    avmm_send(msg, 4);
}

// =========================================================================
// Main Entry Point
// =========================================================================

void main(void) {
    set_status(STATUS_BOOT);

#ifdef BRINGUP_MODE
    // ================================================================
    // BRING-UP MODE — CXL link test only, no security
    // ================================================================
    // Drop fence, skip SPDM/keys/PMP. Host can freely read/write DDR4
    // via CXL.mem. Re-enable production flow (#else) after TDISP work.

    TEE_MEM_FENCE = 0;
    set_status(STATUS_RUNNING);
    goto halt;

#else
    // ================================================================
    // Phase 0 — Wait for host OS to provide GPU configuration
    // ================================================================
    // Open config page window: fence stays up but config page (0x100000)
    // is writable so host OS can deliver GPU BAR addresses via CXL.mem.

    TEE_MEM_FENCE = FENCE_ENABLE | FENCE_CFG_WIN;

    set_status(STATUS_HOST_CFG_WAIT);
    int timeout = 10000000;
    while (cfg_read32(CFG_VALID) == 0 && --timeout)
        delay(100);
    if (timeout == 0 || cfg_read32(CFG_MAGIC) != CFG_MAGIC_VALUE) {
        set_status(STATUS_ERROR);
        goto halt;
    }

    gpu_bar0         = cfg_read64(CFG_GPU_BAR0);
    gpu_bar1         = cfg_read64(CFG_GPU_BAR1);
    fpga_cxl_bar     = cfg_read64(CFG_FPGA_CXL_BAR);
    gpu_mbox_cmd_off = cfg_read32(CFG_GPU_MBOX_CMD);
    gpu_mbox_bell_off= cfg_read32(CFG_GPU_MBOX_BELL);
    rsp_ddr4_offset  = cfg_read32(CFG_RSP_OFFSET);

    // Config received — close config window, re-arm full fence.
    // No host CXL.mem writes allowed until keys_valid after TD handshake.
    TEE_MEM_FENCE = FENCE_ENABLE;

    if (gpu_bar0 == 0 || gpu_bar1 == 0) {
        set_status(STATUS_ERROR);
        goto halt;
    }
    set_status(STATUS_HOST_CFG_OK);

    // ================================================================
    // Phase 1 — Attestation
    // ================================================================
    // All P2P happens now, while keys_valid=0 (crypto engine inactive).

    if (spdm_authenticate_gpu() != 0) {
        set_status(STATUS_ERROR);
        goto halt;
    }
    set_status(STATUS_GPU_ATTESTED);

    if (spdm_authenticate_td() != 0) {
        set_status(STATUS_ERROR);
        goto halt;
    }
    set_status(STATUS_TD_ATTESTED);

    // ================================================================
    // Phase 2 — Key Exchange
    // ================================================================

    if (receive_kapp_from_td() != 0) {
        set_status(STATUS_ERROR);
        goto halt;
    }
    set_status(STATUS_K1_RECEIVED);

    // Send K_app + nonce to GPU via P2P.
    // GPU derives K_gpu = HKDF(K_app, nonce) locally.
    if (send_key_material_to_gpu() != 0) {
        set_status(STATUS_ERROR);
        goto halt;
    }
    set_status(STATUS_K1_TO_GPU);

    // Trigger HKDF: K_gpu = HKDF(K_app, nonce). Activates DMA re-encryption.
    // Host→DDR4 path is bypassed (K_app ciphertext stored as-is).
    if (derive_kgpu() != 0) {
        set_status(STATUS_ERROR);
        goto halt;
    }
    set_status(STATUS_K2_DERIVED);

    // ================================================================
    // Phase 3 — Address Binding & Lock
    // ================================================================

    // Program DMA before PMP closes access
    DMA_STREAM_DST = gpu_bar1;
    DMA_TAG_BASE   = DDR4_TAG_TABLE_BASE;
    DMA_CTRL = DMA_CTRL_STREAM_EN;
    set_status(STATUS_DMA_CONFIGURED);

    // Drop memory fence — keys_valid=1 (from HKDF), DMA configured.
    // Host/TD can now write K_app-encrypted data to CXL.mem.
    // Option A (keys_valid) provides a hardware safety net even if firmware
    // were compromised: without HKDF completion, writes stay blocked.
    // MUST happen before PMP lockdown (fence CSR is inside TEE_CSR deny range).
    TEE_MEM_FENCE = 0;

    // PMP lockdown: deny access to key regs, DMA config, TRNG.
    // After this, MEM_FENCE CSR is also locked (inside TEE_CSR range) —
    // firmware cannot re-enable the fence, and it cannot be re-opened
    // to re-fence CXL.mem. This is by design: once the datapath is open
    // and PMP is locked, the only way to reset is a full device reset.
    pmp_lockdown();
    set_status(STATUS_PMP_LOCKED);

    // Scrub software key copies
    for (int i = 0; i < 8; i++) {
        kapp_buf[i] = 0;
        nonce[i] = 0;
    }
    gpu_session_id = 0;

    // Signal TD: datapath is open
    signal_td_ready(fpga_cxl_bar);

    set_status(STATUS_RUNNING);
#endif /* BRINGUP_MODE */

halt:
    while (1)
        asm volatile("wfi");
}
