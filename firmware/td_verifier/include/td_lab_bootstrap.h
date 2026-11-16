#ifndef CXLTEE_TD_LAB_BOOTSTRAP_H
#define CXLTEE_TD_LAB_BOOTSTRAP_H
#include "td_fpga_client.h"
#include "td_gpu_maintenance.h"
#include "td_lab_client.h"

#ifdef CXLTEE_OPERATOR_LAB_PROFILE
typedef struct {
    td_fpga_identity_policy_t device;
    td_admission_policy_t admission;
    uint8_t runtime_sha384[48];
    uint8_t time_authority[97];
} td_lab_bootstrap_policy_t;

typedef struct {
    const cc_platform_t *platform;
    const td_gpu_bootstrap_io_t *mailbox;
    td_fpga_time_fn certificate_clock;
    td_lab_clock_fn admission_clock;
    void *clock_context;
    /* Public requests and signatures only. The independent operator retains
     * its private keys. These callbacks may return malicious bytes; the TD
     * and FPGA verify their signatures and exact session/runtime bindings. */
    cc_status_t (*time_authorization)(void *, const uint8_t request[136], uint8_t reply[240]);
    cc_status_t (*td_authorization)(void *, const td_lab_client_challenge_t *, uint8_t reply[208]);
    void *authority_context;
} td_lab_bootstrap_services_t;

/* Private TD storage, never serialized, copied/restored, or populated by the
 * host. Components are deliberately separate to preserve their buffer/record
 * ownership contracts. Initialize all bytes to zero; keep policies/services
 * and their callback contexts outside this allocation and immutable. */
typedef struct {
    cc_plat_send_recv_fn backend;
    void *context;
    uint32_t session_id;
} td_lab_gpu_bridge_t;

typedef struct {
    cc_session_t session;
    td_lab_client_t enrollment;
    td_rm_client_t rm;
    td_gpu_peer_t peer;
    td_gpu_maintenance_client_t maintenance;
    uint8_t tx[TD_GPU_RECORD_CAPACITY], rx[TD_GPU_RECORD_CAPACITY];
    td_lab_gpu_bridge_t gpu;
    uint32_t phase, step; /* Public failure location; contains no key material. */
    const td_lab_bootstrap_policy_t *prepared_policy;
    const td_lab_bootstrap_services_t *prepared_services;
} td_lab_bootstrap_t;
enum { TD_LAB_BOOTSTRAP_OPENING = 1, TD_LAB_BOOTSTRAP_READY, TD_LAB_BOOTSTRAP_FAILED,
       TD_LAB_BOOTSTRAP_PREPARED, TD_LAB_BOOTSTRAP_BOOT_KEYS };
enum { TD_LAB_STEP_TIME = 1, TD_LAB_STEP_IDENTITY, TD_LAB_STEP_ADMISSION,
       TD_LAB_STEP_GPU, TD_LAB_STEP_MAINTENANCE };

/* Run the complete TD-side bootstrap: signed boot time, authenticated FPGA
 * identity, operator + ephemeral TD endpoint signatures, GPU relay through the
 * supplied REAL GSP backend, authenticated HANDOFF, then RM/maintenance setup.
 * No GPU key, exporter, policy verdict or reusable TD token is an input.
 * Success exposes the observed GPU session ID only after firmware's verified
 * handoff; firmware alone authenticates/authorizes the GPU. This is the
 * explicitly selected laboratory profile, not Intel TD attestation.
 *
 * Callbacks are synchronous, bounded/cancelable, private and nonreentrant.
 * No RM/native command is allowed during open. After success the trusted driver
 * exclusively owns rm and maintenance and obeys their reentry contracts.
 * Operational failure is terminal. Caller performs hardware revoke/quarantine;
 * this function cannot certify remote erasure, GPU completion or DMA drain.
 */
/* Authenticate time and FPGA before starting the GPU's bounded boot handshake.
 * PREPARED does not admit the TD, establish a GPU session, or enable RM/native
 * commands. Open must use the same immutable policy/services and private state.
 * Close also cancels a prepared endpoint. No state may be copied or restored. */
cc_status_t td_lab_bootstrap_prepare(td_lab_bootstrap_t *, const td_lab_bootstrap_policy_t *,
                                     const td_lab_bootstrap_services_t *);
cc_status_t td_lab_bootstrap_open(td_lab_bootstrap_t *, const td_lab_bootstrap_policy_t *,
                                  const td_lab_bootstrap_services_t *,
                                  cc_plat_send_recv_fn gpu_backend, void *gpu_context,
                                  uint32_t *gpu_session_id);
/* Boot-only variant. After GSP RPC is ready, authorize requests fresh FPGA
 * verification; only its authenticated receipt transitions to READY. */
cc_status_t td_lab_bootstrap_open_boot(td_lab_bootstrap_t *, const td_lab_bootstrap_policy_t *,
    const td_lab_bootstrap_services_t *,cc_plat_send_recv_fn,void *,uint32_t *);
cc_status_t td_lab_bootstrap_authorize(td_lab_bootstrap_t *);
/* Only after callbacks have returned. Local erasure; never a drain receipt. */
void td_lab_bootstrap_close(td_lab_bootstrap_t *);
#endif
#endif
