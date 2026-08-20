/* cc_status.c — human-readable status strings (diagnostics only). */
#include "cc_status.h"

const char *cc_status_str(cc_status_t s)
{
    switch (s) {
    case CC_OK:              return "OK";
    case CC_ERR_NULL:        return "null argument";
    case CC_ERR_SIZE:        return "bad length / buffer size";
    case CC_ERR_IV_OVERFLOW: return "message counter exhausted (rekey required)";
    case CC_ERR_AUTH:        return "GCM tag mismatch (not authentic)";
    case CC_ERR_WEAK_KEY:    return "derived key is all-zero";
    case CC_ERR_UNSUPPORTED: return "unsupported parameter / algorithm";
    case CC_ERR_RESP_CODE:   return "wrong SPDM response code";
    case CC_ERR_TRAILING:    return "unexpected trailing bytes";
    case CC_ERR_SPDM_ERROR:  return "peer returned SPDM ERROR";
    case CC_ERR_STATE:       return "wrong session state for this operation";
    case CC_ERR_VERIFY:      return "transcript signature/HMAC did not verify";
    case CC_ERR_INTERNAL:    return "internal invariant violated";
    default:                 return "unknown";
    }
}
