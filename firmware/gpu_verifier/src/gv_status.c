/* gv_status.c — human-readable status strings (diagnostics only). */
#include "gv_status.h"

const char *gv_status_str(gv_status_t s)
{
    switch (s) {
    case GV_OK:              return "OK";
    case GV_ERR_NULL:        return "null argument";
    case GV_ERR_TRUNCATED:   return "truncated / read past end";
    case GV_ERR_TRAILING:    return "unexpected trailing bytes";
    case GV_ERR_TOO_LARGE:   return "length exceeds cap";
    case GV_ERR_RESP_CODE:   return "bad SPDM response code";
    case GV_ERR_SPDM_VERSION:return "bad SPDM version";
    case GV_ERR_MEAS_SPEC:   return "measurement spec != DMTF";
    case GV_ERR_BLOCK_COUNT: return "bad block count";
    case GV_ERR_DMTF_SIZE:   return "DMTF size mismatch";
    case GV_ERR_SIG_LEN:     return "signature length error";
    case GV_ERR_CERT_DECODE: return "certificate decode failed";
    case GV_ERR_KEYTYPE:     return "public key is not EC";
    case GV_ERR_CURVE:       return "EC key not expected curve (P-384)";
    case GV_ERR_SIG_VERIFY:  return "ECDSA signature did not verify";
    case GV_ERR_CERT_CHAIN:  return "certificate chain did not validate to root";
    case GV_ERR_NOT_FOUND:   return "opaque field / cert extension not found";
    case GV_ERR_FWID_MISMATCH:return "report FWID != cert DICE FWID";
    case GV_ERR_MEAS_MISMATCH:return "runtime measurement != golden (RIM)";
    case GV_ERR_NONCE_MISMATCH:return "report nonce != issued nonce (not fresh)";
    case GV_ERR_INTERNAL:    return "internal invariant violated";
    default:                 return "unknown";
    }
}
