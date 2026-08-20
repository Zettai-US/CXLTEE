/* gv_rim.c — measurement vs golden comparison (see gv_rim.h). */
#include "gv_rim.h"

/* local byte-equal (no <string.h> — this file is in the freestanding rv64 core) */
static int gv_bytes_eq(const uint8_t *a, const uint8_t *b, uint8_t n)
{
    for (uint8_t i = 0; i < n; i++) if (a[i] != b[i]) return 0;
    return 1;
}

/* Find the report measurement block whose 1-based wire index == idx0 + 1
 * (get_measurements() stores block Index k at list position k-1). */
static const gv_measurement_t *find_block(const gv_report_t *rep, uint8_t idx0)
{
    for (uint16_t i = 0; i < rep->num_blocks; i++)
        if (rep->blocks[i].index == (uint8_t)(idx0 + 1))
            return &rep->blocks[i];
    return NULL;
}

gv_status_t gv_rim_verify(const gv_report_t *rep, const gv_golden_set_t *goldens,
                          int nvdec0_disabled)
{
    if (rep == NULL || goldens == NULL || goldens->g == NULL) return GV_ERR_NULL;

    for (size_t k = 0; k < goldens->n; k++) {
        const gv_golden_t *g = &goldens->g[k];
        if (!g->active) continue;
        if (g->index == GV_MSR_NVDEC0_INDEX && nvdec0_disabled) continue; /* MSR 35 skip */
        if (g->size == 0 || g->size > GV_RIM_MEAS_MAX) return GV_ERR_INTERNAL;

        const gv_measurement_t *b = find_block(rep, g->index);
        if (b == NULL) return GV_ERR_NOT_FOUND;                 /* no runtime measurement */
        if (b->value == NULL) return GV_ERR_INTERNAL;
        if (b->value_size != g->size) return GV_ERR_MEAS_MISMATCH;

        int matched = 0;
        for (uint8_t a = 0; a < g->n_alts && a < GV_RIM_MAX_ALTS; a++) {
            if (gv_bytes_eq(b->value, g->alt[a], g->size)) { matched = 1; break; }
        }
        if (!matched) return GV_ERR_MEAS_MISMATCH;
    }
    return GV_OK;
}
