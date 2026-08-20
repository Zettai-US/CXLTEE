/* gv_settings.h — per-GPU-architecture verification constants.
 *
 * Mirrors nvtrust's HopperSettings/… design: the verification *machinery* is
 * architecture-agnostic, but a handful of constants (signature length/curve,
 * SPDM version, hash) differ per GPU generation. Keeping them in one table means
 * adding Blackwell support is filling in a struct, not forking the parser.
 *
 * SOURCE OF TRUTH:
 *   - Hopper values are extracted from nvtrust 1.3.0 (local_gpu_verifier,
 *     HopperSettings in config.py) and validated against the shipped
 *     hopperAttestationReport sample.
 *   - Blackwell values are NOT in nvtrust 1.3.0 (Hopper-only). They must be
 *     filled from nv-local-gpu-verifier >= 2.7 and/or a live Blackwell report.
 *     Until then GV_SETTINGS_BLACKWELL is marked incomplete and the verifier
 *     must refuse to run with it (fail-closed).
 */
#ifndef GV_SETTINGS_H
#define GV_SETTINGS_H

#include <stdint.h>

typedef enum { GV_CURVE_P384 = 0, GV_CURVE_UNKNOWN = 0xff } gv_curve_t;
typedef enum { GV_HASH_SHA384 = 0, GV_HASH_UNKNOWN = 0xff } gv_hash_t;

/* DICE FWID cert-extension OID variant (used by the cert-chain stage, not the
 * report parser). Hopper = 2.23.133.5.4.1 (raw 48-byte SHA-384);
 * Blackwell = 2.23.133.5.4.1.1 (TCG DICE multi-FWID SEQUENCE, elem[6], first). */
typedef enum { GV_FWID_2_23_133_5_4_1 = 0, GV_FWID_2_23_133_5_4_1_1 = 1 } gv_fwid_type_t;

typedef struct {
    const char *name;

    uint8_t  complete;          /* 0 => constants unverified; verifier refuses */

    /* SPDM framing */
    uint8_t  spdm_version;      /* expected SPDMVersion byte, e.g. 0x11 (SPDM 1.1) */
    uint8_t  measurements_code; /* MEASUREMENTS response code, 0x60 */
    uint8_t  meas_spec_dmtf;    /* required MeasurementSpecification, 1 = DMTF */

    /* signature */
    uint16_t signature_length;  /* bytes; Hopper/Blackwell = 96 (raw r||s, 48+48) */
    gv_curve_t curve;           /* ECDSA curve of the leaf key */
    gv_hash_t  hash;            /* transcript hash */
    gv_fwid_type_t fwid_type;   /* DICE FWID OID variant (cert stage) */

    /* sanity caps (bound attacker-controlled counts before allocation-free parse) */
    uint16_t max_blocks;        /* refuse NumberOfBlocks above this */
} gv_settings_t;

/* Hopper — verified against nvtrust 1.3.0 sample. */
extern const gv_settings_t GV_SETTINGS_HOPPER;

/* Blackwell — complete: extracted from NVIDIA's C++ attestation SDK and
 * validated end-to-end against a real RTX PRO 6000 Blackwell report
 * (signature, cert chain, FWID and measurements all verify). */
extern const gv_settings_t GV_SETTINGS_BLACKWELL;

#endif /* GV_SETTINGS_H */
