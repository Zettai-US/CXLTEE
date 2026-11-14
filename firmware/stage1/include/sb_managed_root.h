#ifndef CXLTEE_SB_MANAGED_ROOT_H
#define CXLTEE_SB_MANAGED_ROOT_H
#include "sb_sdm_root_verify.h"
/* Operator-controlled loading is the trust anchor for this opt-in profile.
 * Local SDM bytes are NOT manufacturer-authenticated remote evidence. */
int sb_managed_root_load_uid(uint8_t uid_le[8]);
sb_sdm_root_status_t sb_managed_root_collect(sb_sdm_spdm_transport_t *transport,
                                             const uint8_t expected_uid_le[8],
                                             sb_sdm_root_evidence_t *evidence);
#endif
