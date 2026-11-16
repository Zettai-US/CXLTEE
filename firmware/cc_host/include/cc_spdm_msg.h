/* cc_spdm_msg.h — SPDM handshake message layout: builders and parsers.
 *
 * Every message the requester needs to reach a keyed session, as explicit wire
 * layout. All multi-byte fields are little-endian, and every parser is bounds
 * checked against attacker-controlled lengths — the responder is not trusted
 * until FINISH completes, and even then a buggy one must not walk our buffers.
 *
 * The flow this covers:
 *
 *   GET_VERSION            -> VERSION
 *   GET_CAPABILITIES       -> CAPABILITIES
 *   NEGOTIATE_ALGORITHMS   -> ALGORITHMS
 *   GET_CERTIFICATE (xN)   -> CERTIFICATE
 *   KEY_EXCHANGE           -> KEY_EXCHANGE_RSP
 *   FINISH                 -> FINISH_RSP
 *
 * Contract source: DSP0274 as implemented by libspdm 3.5.0 inside NVIDIA
 * open-gpu-kernel-modules (read-only reference); reimplemented, no code copied.
 *
 * Freestanding: no allocation, no libc, no globals.
 */
#ifndef CC_SPDM_MSG_H
#define CC_SPDM_MSG_H

#include <stddef.h>
#include <stdint.h>
#include "cc_status.h"
#include "cc_hkdf.h"

/* ---- request / response codes ----------------------------------------- */
#define CC_SPDM_GET_VERSION            0x84
#define CC_SPDM_VERSION                0x04
#define CC_SPDM_GET_CAPABILITIES       0xE1
#define CC_SPDM_CAPABILITIES           0x61
#define CC_SPDM_NEGOTIATE_ALGORITHMS   0xE3
#define CC_SPDM_ALGORITHMS             0x63
#define CC_SPDM_GET_CERTIFICATE        0x82
#define CC_SPDM_CERTIFICATE            0x02
#define CC_SPDM_KEY_EXCHANGE           0xE4
#define CC_SPDM_KEY_EXCHANGE_RSP       0x64
#define CC_SPDM_FINISH                 0xE5
#define CC_SPDM_FINISH_RSP             0x65
#define CC_SPDM_HEARTBEAT              0xE8
#define CC_SPDM_HEARTBEAT_ACK          0x68
#define CC_SPDM_KEY_UPDATE             0xE9
#define CC_SPDM_KEY_UPDATE_ACK         0x69
#define CC_SPDM_ERROR_CODE             0x7F

/* ---- algorithm identifiers (the ones this stack supports) -------------- */
#define CC_SPDM_ASYM_ECDSA_P384        0x00000080u
#define CC_SPDM_HASH_SHA_256           0x00000001u
#define CC_SPDM_HASH_SHA_384           0x00000002u
#define CC_SPDM_DHE_SECP384R1          0x0010u
#define CC_SPDM_AEAD_AES_256_GCM       0x0002u
#define CC_SPDM_KEY_SCHEDULE_HMAC_HASH 0x0001u
#define CC_SPDM_MEAS_SPEC_DMTF         0x01u

/* AlgStructure types inside NEGOTIATE_ALGORITHMS. */
#define CC_SPDM_ALG_TYPE_DHE           2
#define CC_SPDM_ALG_TYPE_AEAD          3
#define CC_SPDM_ALG_TYPE_REQ_BASE_ASYM 4
#define CC_SPDM_ALG_TYPE_KEY_SCHEDULE  5

/* ---- capability flags we assert as a requester ------------------------- */
#define CC_SPDM_CAP_CERT      0x00000002u
#define CC_SPDM_CAP_ENCRYPT   0x00000040u
#define CC_SPDM_CAP_MAC       0x00000080u
#define CC_SPDM_CAP_KEY_EX    0x00000200u
#define CC_SPDM_CAP_HBEAT     0x00002000u
#define CC_SPDM_CAP_KEY_UPD   0x00004000u

/* KEY_EXCHANGE Param1: which measurement summary we want in the response. */
#define CC_SPDM_KEX_NO_MEAS_SUMMARY   0x00
#define CC_SPDM_KEX_ALL_MEAS_SUMMARY  0xFF

/* ---- secured-message version negotiation (DSP0277 OpaqueData) ----------
 * KEY_EXCHANGE must carry a DMTF opaque-data table announcing which SECURED
 * message versions we speak. Omitting it leaves the peer with no negotiated
 * secured-message version, and every subsequent secured record is rejected —
 * which is what the DMTF reference responder does, and what real GSP silicon
 * would do. */
#define CC_SPDM_OPAQUE_SPEC_ID        0x444D5446u  /* "DMTF" */
#define CC_SPDM_OPAQUE_VERSION        0x01
#define CC_SPDM_REGISTRY_ID_DMTF      0x00
#define CC_SPDM_SMDATA_VERSION        0x01
#define CC_SPDM_SMDATA_ID_SUPPORTED   0x01         /* supported-version list */
#define CC_SPDM_SECURED_VERSION_10    0x1000u      /* major<<12 | minor<<8 */

/* Exactly one supported version, padded to 4: 8 + 4 + 3 + 2 = 17 -> 20. */
#define CC_SPDM_OPAQUE_VERSEL_LEN 20

/* Build the supported-secured-version opaque table for KEY_EXCHANGE.
 * `*out_len` is capacity on entry, bytes written on return. */
cc_status_t cc_spdm_build_opaque_version(uint8_t *out, size_t *out_len);

#define CC_SPDM_HDR_LEN        4
#define CC_SPDM_RANDOM_LEN    32
#define CC_SPDM_P384_PUBKEY_LEN 96   /* raw X||Y, as SPDM carries ECDHE keys */

/* Map an SPDM BaseHashAlgo identifier onto this stack's hash enum / size.
 * Returns CC_ERR_UNSUPPORTED (resp. 0) for anything we do not implement. */
cc_status_t cc_hash_from_algo(uint32_t base_hash_algo, cc_hash_t *out);
size_t      cc_hash_size_of_algo(uint32_t base_hash_algo);

/* ---- generic header ---------------------------------------------------- */
typedef struct {
    uint8_t version;
    uint8_t code;
    uint8_t param1;
    uint8_t param2;
} cc_spdm_hdr_t;

/* Parse the 4-byte header. If the message is an SPDM ERROR, returns
 * CC_ERR_SPDM_ERROR and reports the error/extended codes via `hdr`
 * (param1 = ErrorCode, param2 = ErrorData). */
cc_status_t cc_spdm_parse_hdr(const uint8_t *msg, size_t len, cc_spdm_hdr_t *hdr);

/* ---- negotiated connection parameters ---------------------------------- */
typedef struct {
    uint8_t  version;            /* on-wire version byte, e.g. 0x11 */
    uint32_t base_hash_algo;
    uint32_t base_asym_algo;
    uint16_t dhe_group;
    uint16_t aead_suite;
    uint16_t key_schedule;
    uint8_t  meas_spec;
    uint32_t responder_flags;    /* CAPABILITIES flags the responder returned */
} cc_spdm_conn_t;

/* ---- GET_VERSION / VERSION --------------------------------------------- */
cc_status_t cc_spdm_build_get_version(uint8_t *out, size_t *out_len);
/* Confirms `want_version` is offered; VERSION is always exchanged at 0x10. */
cc_status_t cc_spdm_parse_version(const uint8_t *msg, size_t len,
                                  uint8_t want_version, int *supported);

/* ---- GET_CAPABILITIES / CAPABILITIES ----------------------------------- */
cc_status_t cc_spdm_build_get_capabilities(uint8_t version, uint8_t ct_exponent,
                                           uint32_t flags, uint32_t data_transfer_size,
                                           uint32_t max_msg_size,
                                           uint8_t *out, size_t *out_len);
cc_status_t cc_spdm_parse_capabilities(const uint8_t *msg, size_t len,
                                       uint8_t version, cc_spdm_conn_t *conn);

/* ---- NEGOTIATE_ALGORITHMS / ALGORITHMS --------------------------------- */
/* Offers exactly what this stack implements: ECDSA-P384, the requested hash,
 * secp384r1 DHE, AES-256-GCM, HMAC-Hash key schedule, DMTF measurements. */
cc_status_t cc_spdm_build_negotiate_algorithms(uint8_t version, uint32_t base_hash_algo,
                                               uint8_t *out, size_t *out_len);
/* Records the responder's selections into `conn`, rejecting anything we did
 * not offer — a responder must not be able to steer us onto a weaker suite. */
cc_status_t cc_spdm_parse_algorithms(const uint8_t *msg, size_t len,
                                     uint8_t version, cc_spdm_conn_t *conn);

/* ---- GET_CERTIFICATE / CERTIFICATE ------------------------------------- */
cc_status_t cc_spdm_build_get_certificate(uint8_t version, uint8_t slot_id,
                                          uint16_t offset, uint16_t length,
                                          uint8_t *out, size_t *out_len);
/* Reports this chunk's payload and how much the responder says remains. */
cc_status_t cc_spdm_parse_certificate(const uint8_t *msg, size_t len,
                                      uint8_t version, uint8_t slot_id,
                                      const uint8_t **portion, uint16_t *portion_len,
                                      uint16_t *remainder_len);

/* ---- KEY_EXCHANGE / KEY_EXCHANGE_RSP ----------------------------------- */
cc_status_t cc_spdm_build_key_exchange(uint8_t version, uint8_t meas_summary,
                                       uint8_t slot_id, uint16_t req_session_id,
                                       uint8_t session_policy,
                                       const uint8_t random[CC_SPDM_RANDOM_LEN],
                                       const uint8_t *exchange_data, size_t exchange_len,
                                       const uint8_t *opaque, uint16_t opaque_len,
                                       uint8_t *out, size_t *out_len);

/* Everything the requester must pull out of KEY_EXCHANGE_RSP, including the
 * byte offsets the transcript rules depend on:
 *   `signed_len`   — bytes to append to the transcript before verifying the
 *                    signature (i.e. the response up to the Signature field);
 *   `sig`/`sig_len`— the responder's signature over that transcript;
 *   `verify_data`  — ResponderVerifyData (HMAC over TH1), present when the
 *                    session uses HMAC; NULL otherwise. */
typedef struct {
    uint16_t       rsp_session_id;
    uint8_t        mut_auth_requested;
    uint8_t        req_slot_id_param;
    const uint8_t *random;
    const uint8_t *exchange_data;   size_t   exchange_len;
    const uint8_t *meas_summary;    size_t   meas_summary_len;
    const uint8_t *opaque;          uint16_t opaque_len;
    const uint8_t *sig;             size_t   sig_len;
    const uint8_t *verify_data;     size_t   verify_data_len;
    size_t         signed_len;      /* prefix covered by the signature */
} cc_spdm_kex_rsp_t;

cc_status_t cc_spdm_parse_key_exchange_rsp(const uint8_t *msg, size_t len,
                                           const cc_spdm_conn_t *conn,
                                           size_t exchange_len, size_t sig_len,
                                           size_t hmac_len, int want_meas_summary,
                                           cc_spdm_kex_rsp_t *out);

/* ---- FINISH / FINISH_RSP ------------------------------------------------ */
/* Builds FINISH with a zeroed RequesterVerifyData; the caller fills the HMAC
 * in place after hashing the preceding bytes into the transcript. The HMAC
 * offset is returned so no offset arithmetic escapes this module. */
cc_status_t cc_spdm_build_finish(uint8_t version, int mut_auth, uint8_t slot_id,
                                 size_t hmac_len,
                                 uint8_t *out, size_t *out_len, size_t *hmac_off);
/* FINISH_RSP carries ResponderVerifyData ONLY when the handshake ran in the
 * clear. In an encrypted session the record's own AEAD tag already
 * authenticates the message, so the responder omits it and FINISH_RSP is just
 * the 4-byte header — pass hmac_len = 0 for that case. `*verify_data` is set to
 * NULL when absent. */
cc_status_t cc_spdm_parse_finish_rsp(const uint8_t *msg, size_t len,
                                     uint8_t version, size_t hmac_len,
                                     const uint8_t **verify_data, size_t *header_len);

#endif /* CC_SPDM_MSG_H */
