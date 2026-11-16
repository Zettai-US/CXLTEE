/* SPDX-License-Identifier: MIT */
#ifndef CXLTEE_INGRESS_API_H
#define CXLTEE_INGRESS_API_H
#include <linux/types.h>

/* Trusted TD-kernel caller only. No user mmap/write/ioctl or key interface.
 * The caller must authenticate FPGA/TD/GPU admission, seal K1 in private RAM,
 * obtain an authenticated RESERVE reply for these exact DPA bytes, and retain
 * this lease until completion or separately established revoke/drain.
 * A successful publish is only a CPU-store fence, never FPGA/GPU acceptance.
 * Only the fixed DPA [2 MiB, 4 MiB) ciphertext ingress aperture is mapped. */
int cxltee_ingress_acquire(const void *owner);
int cxltee_ingress_publish(const void *owner, u64 reservation, u64 dpa,
                           const u8 private_record[4352]);
void cxltee_ingress_release(const void *owner);
#endif
