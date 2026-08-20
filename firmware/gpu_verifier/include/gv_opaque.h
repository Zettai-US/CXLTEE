/* gv_opaque.h — parser for the attestation report's OpaqueData field.
 *
 * OpaqueData is a flat list of little-endian TLVs:  type(2) size(2) data(size).
 * Field types (GpuOpaqueDataType, NVIDIA C++ SDK): DRIVER_VERSION=3, VBIOS=6,
 * FWID=20, CHIP_INFO=35, NVDEC0_STATUS=11, ... Bounds-checked; no allocation.
 */
#ifndef GV_OPAQUE_H
#define GV_OPAQUE_H

#include <stddef.h>
#include <stdint.h>
#include "gv_status.h"

enum {
    GV_OPAQUE_DRIVER_VERSION = 3,
    GV_OPAQUE_VBIOS_VERSION  = 6,
    GV_OPAQUE_NVDEC0_STATUS  = 11,
    GV_OPAQUE_FWID           = 20,
    GV_OPAQUE_CHIP_INFO      = 35,
};

/* Find the first TLV of `type` in the opaque blob; return its data pointer
 * (aliases the input) and size. GV_OK / GV_ERR_NOT_FOUND / GV_ERR_TRUNCATED. */
gv_status_t gv_opaque_find(const uint8_t *opaque, size_t len, uint16_t type,
                           const uint8_t **out_data, uint16_t *out_size);

#endif /* GV_OPAQUE_H */
