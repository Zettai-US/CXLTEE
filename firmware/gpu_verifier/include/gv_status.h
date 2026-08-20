/* gv_status.h — fail-closed status codes for the GPU attestation verifier.
 *
 * Every verifier function returns gv_status_t. GV_OK is the ONLY success value;
 * a caller must treat anything non-zero as "GPU NOT trusted" and refuse to open
 * the data path. There is deliberately no partial-success state.
 */
#ifndef GV_STATUS_H
#define GV_STATUS_H

typedef enum {
    GV_OK = 0,

    /* input / framing */
    GV_ERR_NULL,             /* NULL argument */
    GV_ERR_TRUNCATED,        /* read past end of buffer (attacker-truncated) */
    GV_ERR_TRAILING,         /* unexpected bytes remain after a region */
    GV_ERR_TOO_LARGE,        /* a length field exceeds a hard cap */

    /* SPDM response framing */
    GV_ERR_RESP_CODE,        /* RequestResponseCode != MEASUREMENTS(0x60) */
    GV_ERR_SPDM_VERSION,     /* SPDMVersion mismatch vs settings */
    GV_ERR_MEAS_SPEC,        /* MeasurementSpecification != DMTF(1) */
    GV_ERR_BLOCK_COUNT,      /* NumberOfBlocks mismatch / exceeds cap */
    GV_ERR_DMTF_SIZE,        /* MeasurementSize != DMTFValueSize + 3 */
    GV_ERR_SIG_LEN,          /* signature region shorter than settings sig_len */

    /* crypto / certificate (attestation-report signature stage) */
    GV_ERR_CERT_DECODE,      /* leaf/chain certificate failed to decode */
    GV_ERR_KEYTYPE,          /* certificate public key is not EC */
    GV_ERR_CURVE,            /* EC key is not the expected curve (P-384) */
    GV_ERR_SIG_VERIFY,       /* ECDSA signature over the report did NOT verify */
    GV_ERR_CERT_CHAIN,       /* certificate chain did NOT validate to the trust root */
    GV_ERR_NOT_FOUND,        /* expected opaque field / cert extension absent */
    GV_ERR_FWID_MISMATCH,    /* report FWID != leaf-cert DICE FWID (device binding failed) */
    GV_ERR_MEAS_MISMATCH,    /* a runtime measurement does not match any golden (RIM) */
    GV_ERR_NONCE_MISMATCH,   /* report request-nonce != the nonce we issued (not fresh) */

    GV_ERR_INTERNAL          /* invariant violated — must never happen */
} gv_status_t;

const char *gv_status_str(gv_status_t s);

#endif /* GV_STATUS_H */
