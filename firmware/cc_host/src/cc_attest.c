/* cc_attest.c — GET_MEASUREMENTS request/evidence framing (see cc_attest.h). */
#include "cc_attest.h"

static void cc_memcpy(uint8_t *d, const uint8_t *s, size_t n)
{
    for (size_t i = 0; i < n; i++) d[i] = s[i];
}

cc_status_t cc_attest_build_request(uint8_t spdm_version, uint8_t slot_id,
                                    const uint8_t nonce[CC_ATTEST_NONCE_LEN],
                                    uint8_t out[CC_ATTEST_REQ_LEN])
{
    if (nonce == NULL || out == NULL) return CC_ERR_NULL;
    if (slot_id > 7) return CC_ERR_UNSUPPORTED;   /* SPDM has 8 cert slots */

    out[0] = spdm_version;
    out[1] = CC_SPDM_GET_MEASUREMENTS;
    out[2] = CC_MEAS_ATTR_SIGNED;      /* we always want a signed report */
    out[3] = CC_MEAS_OP_ALL_BLOCKS;
    cc_memcpy(out + CC_ATTEST_REQ_NONCE_OFF, nonce, CC_ATTEST_NONCE_LEN);
    out[CC_ATTEST_REQ_SLOT_OFF] = slot_id;
    return CC_OK;
}

cc_status_t cc_attest_check_response(const uint8_t *resp, size_t resp_len,
                                     uint8_t spdm_version)
{
    if (resp == NULL) return CC_ERR_NULL;
    /* Version, code, Param1, Param2, NumberOfBlocks, MeasurementRecordLength. */
    if (resp_len < 8) return CC_ERR_SIZE;
    if (resp[0] != spdm_version) return CC_ERR_UNSUPPORTED;
    if (resp[1] != CC_SPDM_MEASUREMENTS) return CC_ERR_AUTH;   /* ERROR, or wrong message */
    return CC_OK;
}

cc_status_t cc_attest_assemble(const uint8_t req[CC_ATTEST_REQ_LEN],
                               const uint8_t *resp, size_t resp_len,
                               uint8_t *out, size_t *out_len)
{
    if (req == NULL || resp == NULL || out == NULL || out_len == NULL)
        return CC_ERR_NULL;
    if (resp_len == 0) return CC_ERR_SIZE;

    size_t total = CC_ATTEST_REQ_LEN + resp_len;
    if (total < resp_len) return CC_ERR_SIZE;          /* overflow guard */
    if (*out_len < total) { *out_len = total; return CC_ERR_SIZE; }

    cc_memcpy(out, req, CC_ATTEST_REQ_LEN);
    cc_memcpy(out + CC_ATTEST_REQ_LEN, resp, resp_len);
    *out_len = total;
    return CC_OK;
}
