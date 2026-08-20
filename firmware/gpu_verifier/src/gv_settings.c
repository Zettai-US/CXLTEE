/* gv_settings.c — architecture constant tables.
 *
 * SOURCE OF TRUTH: NVIDIA attestation C++ SDK (NVIDIA/attestation-sdk),
 * GpuArchitectureData::create() in nv-attestation-sdk-cpp/src/gpu/evidence.cpp.
 * The deprecated Python nvtrust (Hopper-only) is retained as a cross-check for
 * the Hopper vector we already validate.
 *
 * Key result from the C++ SDK: Blackwell and Hopper are IDENTICAL at the
 * report/crypto level — SHA-384, 96-byte raw r||s ECDSA on P-384, SPDM 1.1,
 * DMTF measurement spec, 37-byte request prefix, same signed-bytes rule, same
 * 5-cert leaf-first chain, same "NVIDIA Device Identity CA" root, same SWID/XML
 * RIM. The ONLY Blackwell deltas live in later stages, not the report parser:
 *   - FWID cert-extension OID 2.23.133.5.4.1.1 (vs .1)   -> cert stage
 *   - driver-RIM-id from opaque CHIP_INFO(35)            -> RIM stage
 *   - higher opaque field IDs (34..36) populated          -> opaque parser
 */
#include "gv_settings.h"

/* Hopper — evidence.cpp:59-64; validated vs nvtrust hopperAttestationReport. */
const gv_settings_t GV_SETTINGS_HOPPER = {
    .name             = "HOPPER",
    .complete         = 1,
    .spdm_version     = 0x11,
    .measurements_code= 0x60,
    .meas_spec_dmtf   = 1,
    .signature_length = 96,
    .curve            = GV_CURVE_P384,
    .hash             = GV_HASH_SHA384,
    .fwid_type        = GV_FWID_2_23_133_5_4_1,
    .max_blocks       = 128,
};

/* Blackwell — evidence.cpp:65-70; validated vs the SDK's shipped
 * blackwellAttestationReport sample (4121 B, 64 blocks). Report/crypto constants
 * are confirmed identical to Hopper; only fwid_type differs. */
const gv_settings_t GV_SETTINGS_BLACKWELL = {
    .name             = "BLACKWELL",
    .complete         = 1,
    .spdm_version     = 0x11,
    .measurements_code= 0x60,
    .meas_spec_dmtf   = 1,
    .signature_length = 96,
    .curve            = GV_CURVE_P384,
    .hash             = GV_HASH_SHA384,
    .fwid_type        = GV_FWID_2_23_133_5_4_1_1,
    .max_blocks       = 256,
};
