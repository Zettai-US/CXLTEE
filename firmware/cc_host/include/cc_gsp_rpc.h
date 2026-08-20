/* cc_gsp_rpc.h — the confidential control channel to the GSP.
 *
 * Once a CC session exists, the GPU's control plane runs as RPCs between the CC
 * host and the GSP, each one sealed with CCSL under keys derived from the
 * `exportMasterKey`. This is the channel that carries `DERIVE_LCE_KEYS` — the
 * RPC that programs the copy engines' hardware key slots — so it is the last
 * link between "we established a session" and "the GPU encrypts with keys we
 * derived".
 *
 * Scope, stated honestly. This module owns the parts that are OURS and that we
 * can validate: the two-direction CCSL channel (key derivation, IV discipline,
 * seal/open) and the RPC message framing. It does NOT reimplement NVIDIA's
 * Resource Manager — the GSP boot handshake and the DMA ring that carries these
 * messages are transport, belong to the platform, and are supplied through
 * `cc_platform_t::send_recv` exactly as the SPDM transport is.
 *
 * That split is deliberate: the confidentiality and replay properties live
 * here, where they are testable on a host, and the plumbing lives behind the
 * one hardware boundary the rest of the stack already uses.
 *
 * Key derivation (cc_kdf labels, wire format):
 *   CPU->GSP : "cpu_gsp_locked_rpc"
 *   GSP->CPU : "gsp_cpu_locked_rpc"
 *
 * Freestanding: no allocation, no globals.
 */
#ifndef CC_GSP_RPC_H
#define CC_GSP_RPC_H

#include <stddef.h>
#include <stdint.h>
#include "cc_status.h"
#include "cc_platform.h"
#include "cc_ccsl.h"
#include "cc_kdf.h"

/* RPC message header (RM's rpc_message_header_v03_00 prefix), little-endian.
 * Only the fields a CC host must set or read are named; the union/payload
 * follows. */
#define CC_RPC_HDR_LEN        32
#define CC_RPC_SIGNATURE      0x43505256u   /* 'CPRV' — RM's RPC signature */
#define CC_RPC_HDR_VERSION    0x03000000u

/* The RPC we actually need: program the copy engines' key slots. */
#define CC_RPC_FUNC_DERIVE_LCE_KEYS 0x00000055u

#ifndef CC_RPC_MAX_MSG
#define CC_RPC_MAX_MSG 2048
#endif

typedef struct {
    cc_channel_t tx;          /* CPU -> GSP */
    cc_channel_t rx;          /* GSP -> CPU */
    uint32_t     sequence;    /* RPC sequence, echoed by the GSP */
    int          ready;
} cc_gsp_rpc_t;

/* Derive both RPC directions from this session's export master secret.
 * `emk` is CC_MASTER_KEY_LEN bytes; the caller wipes its copy afterwards. */
cc_status_t cc_gsp_rpc_init(cc_gsp_rpc_t *r, const uint8_t *emk);

void cc_gsp_rpc_wipe(cc_gsp_rpc_t *r);

/* Build an RPC message: header + payload, ready to be sealed. */
cc_status_t cc_gsp_rpc_build(cc_gsp_rpc_t *r, uint32_t function,
                             const uint8_t *payload, size_t payload_len,
                             uint8_t *out, size_t *out_len);

/* Seal an RPC for the GSP. `out` receives the message; `tag` the GCM tag.
 * The message counter advances, so a replayed RPC cannot be re-sealed. */
cc_status_t cc_gsp_rpc_seal(cc_gsp_rpc_t *r,
                            const uint8_t *msg, size_t msg_len,
                            uint8_t *out, uint8_t tag[CC_TAG_LEN]);

/* Open a GSP response. Returns CC_ERR_AUTH (and zeroes `out`) if it does not
 * authenticate, and CC_ERR_RESP_CODE if the sequence does not match the RPC we
 * sent — a stale or reordered reply must not be mistaken for the current one. */
cc_status_t cc_gsp_rpc_open(cc_gsp_rpc_t *r,
                            const uint8_t *msg, size_t msg_len,
                            const uint8_t tag[CC_TAG_LEN],
                            uint8_t *out, size_t *out_len,
                            uint32_t *rpc_result);

/* One full exchange over the platform transport: build, seal, send, open. */
cc_status_t cc_gsp_rpc_call(cc_gsp_rpc_t *r, const cc_platform_t *plat,
                            uint32_t function,
                            const uint8_t *payload, size_t payload_len,
                            uint8_t *resp, size_t *resp_len,
                            uint32_t *rpc_result);

#endif /* CC_GSP_RPC_H */
