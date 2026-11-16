/* SPDX-License-Identifier: MIT */
#ifndef CXLTEE_INGRESS_BOUNDS_H
#define CXLTEE_INGRESS_BOUNDS_H
#ifdef __KERNEL__
#include <linux/types.h>
typedef u64 cti_u64;
typedef u8 cti_u8;
#else
#include <stdint.h>
typedef uint64_t cti_u64;
typedef uint8_t cti_u8;
#endif
#define CTI_DPA_BASE 2097152ULL
#define CTI_APERTURE_BYTES 2097152ULL
#define CTI_RECORD_BYTES 4352U
#define CTI_STORE_BYTES 64U
static inline int cti_range_valid(cti_u64 dpa)
{
    return dpa >= CTI_DPA_BASE &&
           dpa <= CTI_DPA_BASE + CTI_APERTURE_BYTES - CTI_RECORD_BYTES &&
           !(dpa & (CTI_STORE_BYTES - 1));
}
/* Public envelope and padding only. This does NOT authenticate ciphertext. */
static inline int cti_record_shape_valid(const cti_u8 *p)
{
    static const cti_u8 magic[8] = {'C','X','L','T','C','0','0','1'};
    static const cti_u8 iv[12] = {'C','X','L','S',0,0,0,0,0,0,0,0};
    unsigned i;
    cti_u8 sequence = 0;
    if (!p) return 0;
    for (i=0;i<8;++i) if (p[i]!=magic[i]) return 0;
    for (i=40;i<48;++i) sequence |= p[i];
    if (!sequence || p[56] || p[57] || p[58]!=0x10 || p[59]) return 0;
    for (i=48;i<56;++i) if (p[i]) return 0;
    for (i=0;i<12;++i) if (p[60+i]!=iv[i]) return 0;
    for (i=72;i<128;++i) if (p[i]) return 0;
    for (i=4240;i<CTI_RECORD_BYTES;++i) if (p[i]) return 0;
    return 1;
}
#endif
