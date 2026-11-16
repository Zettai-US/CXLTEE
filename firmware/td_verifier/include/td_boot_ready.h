#ifndef CXLTEE_TD_BOOT_READY_H
#define CXLTEE_TD_BOOT_READY_H
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#define TD_BOOT_READY_BYTES 104u

/* Public rendezvous only. It does not authenticate a TD or authorize data.
 * Start the fresh signed-time challenge AFTER receiving this request, so VM
 * boot/driver loading is not charged to the challenge's round-trip bound.
 * All subsequent signed time, device identity and TD admission checks remain.
 */
static inline void td_boot_ready_encode(uint8_t out[TD_BOOT_READY_BYTES],
                                       const uint8_t runtime[48], const uint8_t policy[48])
{
    memcpy(out, "CTREADY1", 8);
    memcpy(out + 8, runtime, 48);
    memcpy(out + 56, policy, 48);
}

static inline int td_boot_ready_matches(const uint8_t *in, size_t n,
                                       const uint8_t runtime[48], const uint8_t policy[48])
{
    return in && runtime && policy && n == TD_BOOT_READY_BYTES &&
           !memcmp(in, "CTREADY1", 8) && !memcmp(in + 8, runtime, 48) &&
           !memcmp(in + 56, policy, 48);
}
#endif
