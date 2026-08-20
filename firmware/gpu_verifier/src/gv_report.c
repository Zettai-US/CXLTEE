/* gv_report.c — SPDM MEASUREMENTS attestation-report parser.
 *
 * Framing + bounds only. Everything the signature covers is captured as
 * {signed_data, signed_len}. No crypto, no allocation. Fail-closed: the first
 * inconsistency returns an error and `out` must be treated as invalid.
 */
#include "gv_report.h"
#include "gv_reader.h"

/* Parse the MeasurementRecord region (its own sub-buffer) into out->blocks.
 * Must consume EXACTLY the whole region and yield exactly n_blocks blocks. */
static gv_status_t parse_measurement_record(gv_reader_t *mr, uint8_t n_blocks,
                                            const gv_settings_t *s,
                                            gv_report_t *out)
{
    for (uint8_t i = 0; i < n_blocks; i++) {
        gv_measurement_t *b = &out->blocks[i];

        b->index = gv_rd_u8(mr);
        uint8_t meas_spec = gv_rd_u8(mr);
        uint16_t meas_size = gv_rd_le16(mr);
        if (!gv_rd_ok(mr)) return GV_ERR_TRUNCATED;

        /* Only the DMTF measurement specification is defined here. */
        if (meas_spec != s->meas_spec_dmtf) return GV_ERR_MEAS_SPEC;

        /* DMTF value: type(1) size(2,LE) value(size). MeasurementSize must
         * equal DMTFValueSize + 3 (the 3-byte DMTF header). */
        b->dmtf_value_type = gv_rd_u8(mr);
        uint16_t dmtf_size = gv_rd_le16(mr);
        if (!gv_rd_ok(mr)) return GV_ERR_TRUNCATED;
        if ((uint32_t)dmtf_size + 3u != (uint32_t)meas_size) return GV_ERR_DMTF_SIZE;

        b->value_size = dmtf_size;
        b->value = gv_rd_bytes(mr, dmtf_size);
        if (!gv_rd_ok(mr)) return GV_ERR_TRUNCATED;
    }

    /* The record must be fully consumed — no trailing/hidden bytes. */
    if (gv_rd_remaining(mr) != 0) return GV_ERR_TRAILING;
    return GV_OK;
}

gv_status_t gv_report_parse(const uint8_t *buf, size_t len,
                            const gv_settings_t *s, gv_report_t *out)
{
    if (buf == NULL || s == NULL || out == NULL) return GV_ERR_NULL;

    /* Refuse to run with an unverified architecture table (fail-closed). */
    if (!s->complete) return GV_ERR_INTERNAL;

    /* zero-init so a rejected report never leaks stale pointers to a caller */
    for (size_t i = 0; i < sizeof(*out); i++) ((uint8_t *)out)[i] = 0;

    if (s->signature_length == 0) return GV_ERR_SIG_LEN;
    if (s->max_blocks > GV_MAX_BLOCKS) return GV_ERR_INTERNAL;

    gv_reader_t r;
    gv_reader_init(&r, buf, len);

    /* ---- request (37 B); extract the requester nonce at offset 4 ---- */
    const uint8_t *req = gv_rd_bytes(&r, GV_REQ_LEN);
    if (!gv_rd_ok(&r)) return GV_ERR_TRUNCATED;
    out->req_nonce = req + GV_REQ_NONCE_OFF;   /* 32 B, within the 37 */

    /* ---- response header (8 B) ---- */
    out->spdm_version     = gv_rd_u8(&r);
    out->response_code    = gv_rd_u8(&r);
    (void)gv_rd_u8(&r);                        /* Param1 */
    (void)gv_rd_u8(&r);                        /* Param2 */
    out->number_of_blocks = gv_rd_u8(&r);
    out->meas_record_len  = gv_rd_le24(&r);
    if (!gv_rd_ok(&r)) return GV_ERR_TRUNCATED;

    if (out->spdm_version != s->spdm_version)     return GV_ERR_SPDM_VERSION;
    if (out->response_code != s->measurements_code) return GV_ERR_RESP_CODE;
    if (out->number_of_blocks > s->max_blocks)    return GV_ERR_BLOCK_COUNT;

    /* ---- measurement record (length-delimited sub-buffer) ---- */
    gv_reader_t mr = gv_rd_subreader(&r, out->meas_record_len);
    if (!gv_rd_ok(&r)) return GV_ERR_TRUNCATED;
    gv_status_t st = parse_measurement_record(&mr, out->number_of_blocks, s, out);
    if (st != GV_OK) return st;
    out->num_blocks = out->number_of_blocks;

    /* ---- nonce / opaque / signature ---- */
    out->resp_nonce = gv_rd_bytes(&r, GV_NONCE_LEN);
    out->opaque_len = gv_rd_le16(&r);
    if (!gv_rd_ok(&r)) return GV_ERR_TRUNCATED;
    out->opaque = gv_rd_bytes(&r, out->opaque_len);
    if (!gv_rd_ok(&r)) return GV_ERR_TRUNCATED;

    out->signature_len = s->signature_length;
    out->signature = gv_rd_bytes(&r, out->signature_len);
    if (!gv_rd_ok(&r)) return GV_ERR_TRUNCATED;

    /* Nothing may remain after the signature. */
    if (gv_rd_remaining(&r) != 0) return GV_ERR_TRAILING;

    /* ---- signed region = everything except the trailing signature ---- */
    if (len < out->signature_len) return GV_ERR_SIG_LEN;   /* unreachable given above */
    out->signed_data = buf;
    out->signed_len  = len - out->signature_len;

    return GV_OK;
}
