#ifndef CXLTEE_NATIVE_RM_BINDING_H
#define CXLTEE_NATIVE_RM_BINDING_H

#include "native_control.h"
#include "cc_session.h"

/* Internal trusted-runtime operation. The caller must authenticate and
 * authorize the TD RM endpoint and verify that rm_keyout was obtained from
 * the actual live GPU CE channel. The host is never a plaintext caller.
 * Installs only the C-derived H2D key; this does not enable the data plane.
 * Any mismatch or ambiguous hardware result revokes the native controller
 * and terminates the GPU session. Revocation is not DMA-drain evidence. */
cc_status_t cxltee_native_bind_rm_h2d(cc_session_t *gpu,
                                      const cxltee_native_io_t *io,
                                      uint64_t cookie, uint64_t generation,
                                      uint64_t native_session,
                                      const uint8_t rm_keyout[32]);

#endif
