/* SPDX-License-Identifier: MIT */
#ifndef CXLTEE_AUTHORITY_H
#define CXLTEE_AUTHORITY_H
#include "transport.h"

/* Public challenges/signatures only. No keys or caller-supplied verdicts.
 * All fields are little endian, with no native struct/padding on the wire:
 * "CTAU0001", kind:u32, payload_bytes:u32, sequence:u64, payload.
 * TD payload: generation:u64, nonce[32], policy[48], runtime[48],
 * reportdata[64], channel_binding[48], ephemeral_endpoint_point[97]. */
#define CTA_HEADER 24u
#define CTA_TIME 1u
#define CTA_TD 2u
#define CTA_TIME_REQUEST 136u
#define CTA_TD_REQUEST 345u
#define CTA_TIME_REPLY 240u
#define CTA_TD_REPLY 208u
#define CTA_MAX_REQUEST (CTA_HEADER + CTA_TD_REQUEST)
#define CTA_MAX_REPLY (CTA_HEADER + CTA_TIME_REPLY)
enum { CTA_IDLE, CTA_QUEUED, CTA_DELIVERED, CTA_REPLIED, CTA_FAILED };
struct cta_state {
    ctmb_u64 sequence;
    ctmb_u32 kind, phase;
    size_t request_length, reply_length;
    ctmb_u8 request[CTA_MAX_REQUEST], reply[CTA_TIME_REPLY];
};
/* Private, zero initialized state, serialized by the Linux wrapper. Buffers
 * are disjoint from state. Each request may be read/replied/taken exactly once.
 * Rejected packets and cancellation are terminal; short read buffers are not.
 * Success means delivery only: TD and FPGA independently verify signatures. */
int cta_begin(struct cta_state *, ctmb_u32, const ctmb_u8 *, size_t);
int cta_read(struct cta_state *, ctmb_u8 *, size_t *);
int cta_reply(struct cta_state *, const ctmb_u8 *, size_t);
int cta_take(struct cta_state *, ctmb_u8 *, size_t *);
void cta_abort(struct cta_state *);
#endif
