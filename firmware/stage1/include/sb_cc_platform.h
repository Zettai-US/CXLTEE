#ifndef CXLTEE_SB_CC_PLATFORM_H
#define CXLTEE_SB_CC_PLATFORM_H

#include <stdint.h>

#include "cc_platform.h"
#include "sb_attestation_transport.h"
#include "sb_entropy.h"
#include "sb_sdm_rng.h"
#include "sb_sdm_signer.h"
#include "sb_trust_mmio.h"

/* Logical slots exposed through cc_platform_t. The fabric ratchet always
 * derives the active H2D/D2H pair; later generations are staged and atomically
 * promoted by RTL without changing these logical IDs. */
#define SB_CC_SLOT_H2D_ACTIVE 0u
#define SB_CC_SLOT_D2H_ACTIVE 1u
#define SB_CC_SLOT_H2D_NEXT   2u
#define SB_CC_SLOT_D2H_NEXT   3u
#define SB_CC_SLOT_PRODUCER_ACTIVE 4u
#define SB_CC_SLOT_PRODUCER_NEXT   5u

typedef uint32_t (*sb_cc_read32_fn)(void *ctx, uint32_t offset);
typedef void (*sb_cc_write32_fn)(void *ctx, uint32_t offset, uint32_t value);
typedef uint64_t (*sb_cc_now_ms_fn)(void *ctx);

typedef struct {
    sb_attestation_transport_t *attestation;
    sb_entropy_provider_t entropy_provider;
    sb_entropy_state_t entropy_state;
    sb_sdm_rng_t sdm_rng;
    sb_sdm_signer_t signer;
    sb_cc_read32_fn trust_read32;
    sb_cc_write32_fn trust_write32;
    void *trust_ctx;
    uint32_t max_polls;
    sb_cc_now_ms_fn now_ms;
    void *now_ctx;
} sb_cc_platform_ctx_t;

/* Configure the Rocket-local Stage 1 trust page as volatile 32-bit MMIO. */
void sb_cc_platform_set_trust_mmio(sb_cc_platform_ctx_t *ctx,
                                   uintptr_t trust_base,
                                   uint32_t max_polls);

/* Bind cc_platform_t::random to the generated Agilex SDM Mailbox Client. */
void sb_cc_platform_set_sdm_rng(sb_cc_platform_ctx_t *ctx,
                                sb_sdm_rng_read32_fn read32,
                                sb_sdm_rng_write32_fn write32,
                                void *io_ctx,
                                uint32_t max_polls);

/* Production Rocket binding for the SDM mailbox MMIO aperture. */
void sb_cc_platform_set_sdm_rng_mmio(sb_cc_platform_ctx_t *ctx,
                                     uintptr_t mailbox_base,
                                     uint32_t max_polls);

/* Import and bind an SDM-wrapped P-384 identity key. The local challenge
 * prevents a provisioned key UID/object mismatch from reaching SPDM. */
cc_status_t sb_cc_platform_open_device_signer(
    sb_cc_platform_ctx_t *ctx,
    const uint8_t *wrapped_key_object,
    size_t wrapped_key_object_len,
    uint32_t key_uid,
    uint32_t first_context_id,
    const uint8_t leaf_public_key[SB_SDM_SIGNER_P384_PUBLIC_BYTES],
    size_t leaf_public_key_len);

cc_status_t sb_cc_platform_close_device_signer(sb_cc_platform_ctx_t *ctx);

/* Bind the requester/responder stack to the frozen Rocket-local contract.
 * sign remains NULL until the explicitly provisioned signer passes its local
 * key-to-certificate binding test. */
cc_status_t sb_cc_platform_bind(cc_platform_t *platform,
                                sb_cc_platform_ctx_t *ctx);

#endif
