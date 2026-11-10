#ifndef CC_NV_SPDM_TRANSPORT_H
#define CC_NV_SPDM_TRANSPORT_H
#include "cc_platform.h"
#define CC_NV_SPDM_HEADER_BYTES 12u
#define CC_NV_SPDM_MAX_FRAME 0x1200u
#define CC_NV_SPDM_MAX_PAYLOAD (CC_NV_SPDM_MAX_FRAME-CC_NV_SPDM_HEADER_BYTES)
#define CC_NV_SPDM_VERSION 0x10u
typedef struct { const uint8_t *payload;size_t length; } cc_nv_spdm_view_t;

/* Exact NVIDIA 590.48.01 descriptor: LE32(type,length,version). This builds only
 * the header; the caller appends the unchanged SPDM message/record privately.
 * Failure clears all 12 output bytes; NULL output is a no-write error. */
cc_status_t cc_nv_spdm_header(cc_spdm_transport_type_t type,size_t payload_len,uint8_t out[12]);
/* Immutable private snapshot required. Validate exact descriptor and expected
 * type, returning a borrowed payload view. This is framing, not authentication:
 * TD transport and GPU SPDM must perform their own cryptographic verification.
 * Failure clears the view. NULL view / overlapping frame-view are no-write
 * errors (alias returns UNSUPPORTED); retain frame lifetime while using view. */
cc_status_t cc_nv_spdm_parse(const uint8_t *frame,size_t frame_len,
    cc_spdm_transport_type_t expected,cc_nv_spdm_view_t *out);
#endif
