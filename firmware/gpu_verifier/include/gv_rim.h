/* gv_rim.h — runtime measurement vs golden-value comparison (the RIM "health
 * check").
 *
 * Design: the RIM's XML-DSig is verified ONCE at provisioning/build time on a
 * host; the extracted golden digests are baked into the authenticated device
 * firmware (in the TCB, like the NVIDIA root cert). At runtime the device only
 * does the comparison below — NO XML on-device. (Future: on-device CoRIM/CBOR
 * when NVIDIA ships it.)
 *
 * Semantics mirror the NVIDIA C++ SDK (verify.cpp): each active golden index
 * must equal the report's measurement at that index under ANY of its
 * alternatives; MSR index 35 is skipped when NVDEC0 is disabled.
 */
#ifndef GV_RIM_H
#define GV_RIM_H

#include <stddef.h>
#include <stdint.h>
#include "gv_status.h"
#include "gv_report.h"

#define GV_RIM_MAX_ALTS 4
#define GV_RIM_MEAS_MAX 64      /* max measurement value size (SHA-384 = 48) */
#define GV_MSR_NVDEC0_INDEX 35

/* One golden measurement: index (0-based), whether it's active/required, the
 * value size, and up to N acceptable "alternative" digests. */
typedef struct {
    uint8_t index;
    uint8_t active;
    uint8_t size;
    uint8_t n_alts;
    uint8_t alt[GV_RIM_MAX_ALTS][GV_RIM_MEAS_MAX];
} gv_golden_t;

typedef struct { const gv_golden_t *g; size_t n; } gv_golden_set_t;

/* GV_OK iff every active golden matches the report's measurement at its index
 * (size + any alternative). `nvdec0_disabled` (opaque NVDEC0_STATUS == 0x55)
 * skips golden index 35. Fail-closed: missing measurement or no-match => error. */
gv_status_t gv_rim_verify(const gv_report_t *rep, const gv_golden_set_t *goldens,
                          int nvdec0_disabled);

#endif /* GV_RIM_H */
