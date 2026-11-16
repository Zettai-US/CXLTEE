#ifndef CXLTEE_TD_GPU_BOOTSTRAP_H
#define CXLTEE_TD_GPU_BOOTSTRAP_H
#include "td_gpu_relay.h"
#include "td_rm_service.h"
typedef struct {
    cc_status_t (*receive)(void *, uint8_t *, size_t *);
    cc_status_t (*send)(void *, const uint8_t *, size_t);
    cc_plat_send_recv_fn rm_exchange;
    void *ctx;
    uint32_t max_records;
} td_gpu_bootstrap_io_t;
/* TD-side dispatcher after successful admission ownership release. peer is
 * initialized with the actual GPU/GSP backend. rm is zero. rx/tx each have
 * TD_GPU_RECORD_CAPACITY private bytes; all arguments and borrowed contexts
 * are disjoint, stable, serialized and nonreentrant. Transport is bounded and
 * cancelable, carries ciphertext only. Success means a verified FPGA handed
 * over to RM; it does NOT mean native GPU consumption has been measured. */
cc_status_t td_gpu_bootstrap_run(td_gpu_peer_t *, td_rm_client_t *, const td_gpu_bootstrap_io_t *,
                                 uint8_t *rx, uint8_t *tx);
/* Accepts only BOOT_HANDOFF; requires subsequent fresh GPU authorization. */
cc_status_t td_gpu_bootstrap_run_boot(td_gpu_peer_t *, td_rm_client_t *, const td_gpu_bootstrap_io_t *,
                                      uint8_t *rx, uint8_t *tx);
#endif
