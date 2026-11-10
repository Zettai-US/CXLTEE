#include "td_profile.h"
/* Unprovisioned deployment boundary: no approved measured TD or trusted clock
 * is available for this board. These strong definitions intentionally deny.
 * Replace through audited deployment provisioning, never with test fixtures. */
int cxltee_td_policy_load(td_admission_policy_t *policy)
{
    if(policy)*policy=(td_admission_policy_t){0};
    return 0;
}
int cxltee_runtime_trusted_clock(uint64_t *unix_seconds,uint64_t *monotonic_ticks)
{
    if(unix_seconds)*unix_seconds=0;
    if(monotonic_ticks)*monotonic_ticks=0;
    return 0;
}
