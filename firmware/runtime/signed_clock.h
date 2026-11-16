#ifndef CXLTEE_SIGNED_CLOCK_H
#define CXLTEE_SIGNED_CLOCK_H
#include <stddef.h>
#include <stdint.h>

#define CXLTEE_TIME_REQUEST_BYTES 136u
#define CXLTEE_TIME_RESPONSE_BYTES 240u
typedef struct {
    uint8_t authority[97]; /* Immutable P-384 SEC1 point in signed runtime. */
    uint64_t minimum_hz, maximum_hz, max_roundtrip_ticks, max_age_ticks;
} cxltee_time_config_t;
typedef struct {
    cxltee_time_config_t config;
    uint8_t request[CXLTEE_TIME_REQUEST_BYTES];
    uint64_t sent, received, issued, last_ticks;
    uint32_t phase;
} cxltee_signed_clock_t;

/* Private, serialized, boot-local state. The counter must run continuously
 * within the signed frequency bounds, including during transport/verification.
 * Reset or counter loss invalidates the entire runtime. Host/TD TSC is NOT a
 * valid counter. The independent authority signs UTC within one second.
 * One challenge/response per boot; any failed accept/read is terminal.
 * All arguments must be disjoint private snapshots. No heap or key custody. */
int cxltee_time_begin(cxltee_signed_clock_t *, const cxltee_time_config_t *,
                      const uint8_t nonce[32], const uint8_t runtime[48], const uint8_t policy[48],
                      uint64_t ticks, uint8_t request[CXLTEE_TIME_REQUEST_BYTES]);
int cxltee_time_accept(cxltee_signed_clock_t *, const uint8_t response[CXLTEE_TIME_RESPONSE_BYTES],
                       uint64_t ticks);
int cxltee_time_read(cxltee_signed_clock_t *, uint64_t ticks, uint64_t *earliest, uint64_t *latest);
#endif
