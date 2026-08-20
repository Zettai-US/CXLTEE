/* gv_report.h — parsed NVIDIA GPU attestation report (SPDM MEASUREMENTS).
 *
 * The "attestation report" returned by NVML is:
 *     [ 37-byte SPDM GET_MEASUREMENTS request ] [ SPDM MEASUREMENTS response ]
 *
 * Response layout (little-endian length fields), from nvtrust
 * spdm_msrt_resp_msg.py:
 *     off  field                     size
 *     0    SPDMVersion               1
 *     1    RequestResponseCode       1     (0x60 = MEASUREMENTS)
 *     2    Param1                    1
 *     3    Param2                    1
 *     4    NumberOfBlocks            1
 *     5    MeasurementRecordLength   3     (LE)
 *     8    MeasurementRecord         L1
 *     8+L1 Nonce                     32    (GPU/response nonce, NOT checked)
 *     40+L1 OpaqueLength             2     (LE)
 *     42+L1 OpaqueData               L2
 *     42+L1+L2 Signature             sig_len   (settings; Hopper=96, raw r||s)
 *
 * The ECDSA signature covers: report[0 .. total_len - sig_len]  i.e. the full
 * request+response with the trailing Signature field removed. gv_report_parse
 * exposes that exact region as {signed_data, signed_len} so the crypto layer
 * never has to recompute offsets.
 */
#ifndef GV_REPORT_H
#define GV_REPORT_H

#include <stddef.h>
#include <stdint.h>
#include "gv_status.h"
#include "gv_settings.h"

#define GV_REQ_LEN      37      /* SPDM GET_MEASUREMENTS request length */
#define GV_NONCE_LEN    32
#define GV_REQ_NONCE_OFF 4      /* nonce offset within the request */
#define GV_MAX_BLOCKS   256     /* hard cap on measurement blocks (storage) */

/* One DMTF measurement block. `value` aliases the report buffer (no copy). */
typedef struct {
    uint8_t        index;           /* 1-based block index from the wire */
    uint8_t        dmtf_value_type; /* DMTFSpecMeasurementValueType */
    uint16_t       value_size;      /* DMTFSpecMeasurementValueSize */
    const uint8_t *value;           /* DMTFSpecMeasurementValue (value_size B) */
} gv_measurement_t;

typedef struct {
    /* request */
    const uint8_t *req_nonce;       /* 32 B: the requester nonce we must match */

    /* response header */
    uint8_t        spdm_version;
    uint8_t        response_code;
    uint8_t        number_of_blocks;
    uint32_t       meas_record_len;

    /* response body (all pointers alias the input buffer) */
    const uint8_t *resp_nonce;      /* 32 B GPU nonce (not security-relevant) */
    uint16_t       opaque_len;
    const uint8_t *opaque;
    const uint8_t *signature;
    uint16_t       signature_len;

    /* measurements */
    gv_measurement_t blocks[GV_MAX_BLOCKS];
    uint16_t         num_blocks;    /* == number_of_blocks on success */

    /* exact bytes the signature is computed over */
    const uint8_t *signed_data;
    size_t         signed_len;
} gv_report_t;

/* Parse `buf`/`len` under architecture `s` into `out`. Pure framing + bounds:
 * no crypto, no allocation, no globals. Returns GV_OK only if every field is
 * present, in-bounds, and self-consistent (block count, DMTF sizes, exact
 * consumption of the measurement record). Any inconsistency => fail-closed. */
gv_status_t gv_report_parse(const uint8_t *buf, size_t len,
                            const gv_settings_t *s, gv_report_t *out);

#endif /* GV_REPORT_H */
