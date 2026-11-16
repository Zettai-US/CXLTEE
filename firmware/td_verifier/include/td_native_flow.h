#ifndef CXLTEE_TD_NATIVE_FLOW_H
#define CXLTEE_TD_NATIVE_FLOW_H
#include "td_rm_service.h"
#include "cc_ingress.h"
enum { TD_NATIVE_FLOW_READY = 1, TD_NATIVE_FLOW_BUSY, TD_NATIVE_FLOW_QUARANTINED };
typedef struct {
    /* All callbacks run inside the admitted TD, serialized with RM. acquire
     * validates/pins source+destination mappings without publishing input.
     * Descriptor nonce comes from the actual RM CE IV allocator and
     * is consumed forever, including failed/ambiguous calls. */
    cc_status_t (*acquire)(void *, const td_rm_native_reservation_t *);
    /* Submit exactly one native CE decrypt using the bound RM channel and
     * FPGA output addresses. Never software-encrypt/replace FPGA output. */
    cc_status_t (*submit)(void *, const td_rm_native_reservation_t *);
    /* 0 pending, 1 authenticated success, negative failure. Read-only polling
     * of a GPU completion covering this exact reservation, not a host flag. */
    int (*completed)(void *, const td_rm_native_reservation_t *);
    /* Synchronous bounded fence: GPU can no longer access these mappings.
     * Drain by itself does not establish successful authentication. */
    cc_status_t (*drain)(void *, const td_rm_native_reservation_t *);
    void (*release)(void *, const td_rm_native_reservation_t *);
    /* Terminal: stop submissions/revoke, retain mappings and IV/key ownership.
     * Only separately established teardown may subsequently release them. */
    void (*quarantine)(void *, const td_rm_native_reservation_t *);
    void *ctx;
    uint32_t max_polls;
    /* Required, called only AFTER authenticated RESERVE is accepted. Copy
     * ONLY the sealed record to the reserved writable ingress range and finish
     * its visibility fence before returning. run_page supplies the record;
     * run supplies NULL and this callback must use a previously sealed record
     * owned by its private context, or fail. Never publish during acquire:
     * the FPGA accepts input only while this reservation is active.
     * No CPU plaintext may reach shared CXL.
     * The private record is borrowed for this call only and then erased. */
    cc_status_t (*publish_ingress)(void *, const td_rm_native_reservation_t *,
                                   const uint8_t record[CC_INGRESS_RECORD_BYTES]);
} td_native_flow_ops_t;
typedef struct {
    td_rm_client_t *client;
    td_native_flow_ops_t ops;
    td_rm_native_reservation_t active;
    uint64_t cookie, generation, last_reservation;
    uint32_t phase;
} td_native_flow_t;
/* Private disjoint objects, one owner, nonreentrant callbacks; init only after
 * authenticated RM bind. This coordinator does not implement a GPU driver or
 * assert real completions: the deployed native RM backend must supply ops. */
cc_status_t td_native_flow_init(td_native_flow_t *, td_rm_client_t *, uint64_t cookie,
                                uint64_t generation, const td_native_flow_ops_t *);
cc_status_t td_native_flow_run(td_native_flow_t *, const td_rm_native_reservation_t *);
/* Integrated TD KV-page path. Private, disjoint plaintext and scratch; scratch
 * holds 4352 bytes and is erased before returning. A real mapping/publication,
 * CE submit and authenticated completion/drain backend is still required. */
cc_status_t td_native_flow_run_page(td_native_flow_t *, const td_rm_native_reservation_t *,
    const uint8_t plaintext[CC_INGRESS_PAGE_BYTES], uint8_t scratch[CC_INGRESS_RECORD_BYTES]);
#endif
