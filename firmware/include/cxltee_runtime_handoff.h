#ifndef CXLTEE_RUNTIME_HANDOFF_H
#define CXLTEE_RUNTIME_HANDOFF_H

#include <stdint.h>

#define CXLTEE_HANDOFF_MAGIC UINT64_C(0x43584c544545484f)
#define CXLTEE_HANDOFF_VERSION UINT32_C(1)
#define CXLTEE_SHA384_SIZE 48u

typedef struct {
    uint64_t magic;
    uint32_t version;
    uint32_t security_version;
    uint8_t runtime_measurement[CXLTEE_SHA384_SIZE];
} cxltee_runtime_handoff_t;

_Static_assert(sizeof(cxltee_runtime_handoff_t) == 64u,
               "Runtime handoff ABI must remain 64 bytes");

#endif
