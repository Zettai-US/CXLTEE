/* interop_libspdm.c — run our SPDM requester against DMTF's reference responder.
 *
 * Everything else validating the handshake compares us against a model or a
 * peer we also wrote. This compares us against the reference implementation,
 * which is the only way to turn "our transcript rules are argued correct" into
 * "demonstrated correct". See specs/2026-08-06-libspdm-interop.md.
 *
 * The success criterion is not "the handshake completed" — it is that **both
 * sides independently derive the same export master secret**. Everything the
 * CC key schedule produces hangs off that one value, so agreement on it means
 * our VCA transcript, certificate-chain hashing, bin_str construction and key
 * schedule all match the reference byte for byte.
 *
 * libspdm is a TEST ORACLE, not a dependency: it is built out-of-tree and only
 * this file links against it. Nothing in firmware/ does.
 *
 * Build/run:  make -C firmware/cc_host interop LIBSPDM=/path/to/libspdm
 */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

/* our stack */
#include "cc_session.h"
#include "cc_spdm_kdf.h"

/* the oracle */
#include "hal/base.h"
#include "library/spdm_common_lib.h"
#include "library/spdm_responder_lib.h"
#include "library/spdm_secured_message_lib.h"
#include "industry_standard/spdm_secured_message.h"
#include "internal/libspdm_common_lib.h"
#include "internal/libspdm_device_secret_lib.h"

/* Our own bound on a single SPDM message for this harness. */
#define IOP_MSG_MAX 4224
#define IOP_RECORD_HEADROOM 8   /* session_id(4) + length(2) + cipher hdr(2) */

/* libspdm's sample device-secret library reads its certificates and keys from
 * files and expects the APPLICATION to provide the file primitives. Supplying
 * them here (rather than linking another stub) keeps the oracle's sample keys
 * working without pulling in its unit-test scaffolding. */
bool libspdm_read_input_file(const char *file_name, void **file_data,
                             size_t *file_size);
bool libspdm_write_output_file(const char *file_name, const void *file_data,
                               size_t file_size);

bool libspdm_read_input_file(const char *file_name, void **file_data, size_t *file_size)
{
    FILE *f = fopen(file_name, "rb");
    if (!f) { *file_data = NULL; *file_size = 0; return false; }
    fseek(f, 0, SEEK_END); long sz = ftell(f); fseek(f, 0, SEEK_SET);
    void *buf = malloc((size_t)sz ? (size_t)sz : 1);
    if (!buf) { fclose(f); return false; }
    size_t got = fread(buf, 1, (size_t)sz, f);
    fclose(f);
    *file_data = buf; *file_size = got;
    return got == (size_t)sz;
}

void libspdm_dump_hex_str(const uint8_t *buffer, size_t buffer_size);
void libspdm_dump_hex_str(const uint8_t *buffer, size_t buffer_size)
{
    for (size_t i = 0; i < buffer_size; i++) printf("%02x", buffer[i]);
}

bool libspdm_write_output_file(const char *file_name, const void *file_data, size_t file_size)
{
    FILE *f = fopen(file_name, "wb");
    if (!f) return false;
    size_t n = file_size ? fwrite(file_data, 1, file_size, f) : 0;
    fclose(f);
    return n == file_size;
}

/* Secured-message binding parameters. These MUST mirror cc_spdm_record's
 * choices or the two framings disagree — which is precisely one of the
 * mismatches this harness exists to catch:
 *   - sequence number carried in the header: 0 bytes (both sides track it)
 *   - random padding: none, so records are deterministic
 */
static uint8_t interop_get_sequence_number(uint64_t seq, uint8_t *seq_out)
{
    (void)seq; (void)seq_out;
    return 0;                      /* == cc_spdm_record_ctx_t.seq_hdr_len */
}
static uint32_t interop_get_max_random_number_count(void) { return 0; }
static spdm_version_number_t interop_get_secured_spdm_version(spdm_version_number_t v)
{
    /* Return the negotiated secured-message version in spdm_version_number_t
     * encoding (major<<12 | minor<<8). libspdm computes (v >> 8) >> 4 and
     * requires major == 1, so returning the bare 0x10 constant fails. Passing
     * the context's value through is correct now that our KEY_EXCHANGE carries
     * the version-selection OpaqueData that makes the responder negotiate one. */
    return v;
}
static const libspdm_secured_message_callbacks_t m_test_callbacks = {
    LIBSPDM_SECURED_MESSAGE_CALLBACKS_VERSION,
    interop_get_sequence_number,
    interop_get_max_random_number_count,
    interop_get_secured_spdm_version,
};

#define ALIGN_8(x) (((x) + 7u) & ~(size_t)7u)

static int fails = 0;
#define CHECK(c,m) do{ if(c)printf("  ok   %s\n",m); else {printf("  FAIL %s\n",m);fails++;} }while(0)

/* ---- the wire between the two implementations --------------------------- */
/* Our requester is synchronous: send_recv() must produce a full response before
 * returning. libspdm's responder is also synchronous but inverted — it pulls a
 * request via a callback and pushes a response via another. These buffers are
 * the join. */
static uint8_t  req_buf[IOP_MSG_MAX];
static size_t   req_len;
static uint8_t  rsp_buf[IOP_MSG_MAX];
static size_t   rsp_len;

/* ---- pass-through transport ---------------------------------------------
 * The unit-test transport prepends a header, which our requester does not
 * emit. Registering header/tail sizes of 0 with these two callbacks makes
 * libspdm speak bare SPDM — for secured messages we hand off to libspdm's own
 * secured-message layer, so THIS is the point where its framing meets ours. */

static libspdm_return_t xport_encode(void *ctx, const uint32_t *session_id,
                                     bool is_app_message, bool is_request_message,
                                     size_t message_size, void *message,
                                     size_t *transport_message_size,
                                     void **transport_message)
{
    (void)is_app_message; (void)is_request_message;

    if (session_id == NULL) {
        /* Plain handshake message: emit it verbatim, from wherever libspdm
         * placed it (headroom bytes into the buffer). */
        if (*transport_message_size < message_size) return LIBSPDM_STATUS_BUFFER_TOO_SMALL;
        *transport_message = message;
        *transport_message_size = message_size;
        return LIBSPDM_STATUS_SUCCESS;
    }

    /* Secured message: let libspdm seal it, with no transport wrapper. */
    void *session_info = libspdm_get_session_info_via_session_id(ctx, *session_id);
    if (session_info == NULL) return LIBSPDM_STATUS_SEND_FAIL;
    void *secured = libspdm_get_secured_message_context_via_session_id(ctx, *session_id);
    if (secured == NULL) return LIBSPDM_STATUS_SEND_FAIL;

    printf("    [trace] responder seals %zu B: code=0x%02x%s\n", message_size,
           message_size >= 2 ? ((uint8_t *)message)[1] : 0,
           (message_size >= 2 && ((uint8_t *)message)[1] == 0x7F) ? "  <-- SPDM ERROR" : "");
    if (message_size >= 4 && ((uint8_t *)message)[1] == 0x7F)
        printf("    [trace] error code=0x%02x data=0x%02x\n",
               ((uint8_t *)message)[2], ((uint8_t *)message)[3]);
    /* libspdm owns this buffer: `message` already sits IOP_RECORD_HEADROOM bytes
     * into it, and the record is built in place around it. Write the record at
     * the buffer start and leave *transport_message alone — overwriting it made
     * libspdm send from a different pointer than it wrote, which surfaced as the
     * app-message bytes reading back as zeros. */
    uint8_t *rec = (uint8_t *)*transport_message;
    size_t out = *transport_message_size;
    libspdm_return_t st = libspdm_encode_secured_message(
        secured, *session_id, is_request_message, message_size, message,
        &out, rec, &m_test_callbacks);
    if (LIBSPDM_STATUS_IS_ERROR(st)) return st;
    *transport_message_size = out;
    return LIBSPDM_STATUS_SUCCESS;
}

static libspdm_return_t xport_decode(void *ctx, uint32_t **session_id,
                                     bool *is_app_message, bool is_request_message,
                                     size_t transport_message_size,
                                     void *transport_message,
                                     size_t *message_size, void **message)
{
    (void)is_request_message;
    static uint32_t sid_storage;

    /* Byte 1 of an SPDM message is the request/response code; a secured record
     * instead begins with a 4-byte session id. Distinguish by asking whether a
     * session with that id exists. */
    if (transport_message_size >= 4) {
        uint32_t maybe_sid;
        memcpy(&maybe_sid, transport_message, 4);
        void *secured = libspdm_get_secured_message_context_via_session_id(ctx, maybe_sid);
        printf("    [trace decode] len=%zu sid=0x%08x secured=%s\n",
               transport_message_size, maybe_sid, secured ? "FOUND" : "not found");
        if (secured != NULL) {
            sid_storage = maybe_sid;
            *session_id = &sid_storage;
            *is_app_message = false;
            size_t out = *message_size;
            libspdm_return_t st = libspdm_decode_secured_message(
                secured, maybe_sid, is_request_message, transport_message_size,
                transport_message, &out, message, &m_test_callbacks);
            printf("    [trace decode] libspdm_decode_secured_message -> 0x%x (out=%zu)\n",
                   (unsigned)st, out);
            if (LIBSPDM_STATUS_IS_ERROR(st)) return st;
            *message_size = out;
            return LIBSPDM_STATUS_SUCCESS;
        }
    }

    *session_id = NULL;
    *is_app_message = false;
    *message = transport_message;
    *message_size = transport_message_size;
    return LIBSPDM_STATUS_SUCCESS;
}

/* ---- device IO: hand the responder our request, capture its reply -------- */

static libspdm_return_t dev_receive(void *ctx, size_t *message_size,
                                    void **message, uint64_t timeout)
{
    (void)ctx; (void)timeout;
    if (req_len == 0) return LIBSPDM_STATUS_RECEIVE_FAIL;
    if (*message_size < req_len) return LIBSPDM_STATUS_BUFFER_TOO_SMALL;
    memcpy(*message, req_buf, req_len);
    *message_size = req_len;
    req_len = 0;
    return LIBSPDM_STATUS_SUCCESS;
}

static libspdm_return_t dev_send(void *ctx, size_t message_size,
                                 const void *message, uint64_t timeout)
{
    (void)ctx; (void)timeout;
    if (message_size > sizeof rsp_buf) return LIBSPDM_STATUS_SEND_FAIL;
    memcpy(rsp_buf, message, message_size);
    rsp_len = message_size;
    return LIBSPDM_STATUS_SUCCESS;
}

static libspdm_return_t dev_acquire_sender(void *ctx, void **msg_buf)
{
    (void)ctx;
    static uint8_t sender[IOP_MSG_MAX];
    *msg_buf = sender;
    return LIBSPDM_STATUS_SUCCESS;
}
static void dev_release_sender(void *ctx, const void *msg_buf) { (void)ctx; (void)msg_buf; }
static libspdm_return_t dev_acquire_receiver(void *ctx, void **msg_buf)
{
    (void)ctx;
    static uint8_t receiver[IOP_MSG_MAX];
    *msg_buf = receiver;
    return LIBSPDM_STATUS_SUCCESS;
}
static void dev_release_receiver(void *ctx, const void *msg_buf) { (void)ctx; (void)msg_buf; }

/* ---- our platform: every send_recv drives one responder dispatch --------- */

static void *g_spdm_ctx;

static cc_status_t plat_send_recv(void *c, const uint8_t *req, size_t rl,
                                  uint8_t *resp, size_t *resp_len_io)
{
    (void)c;
    if (rl > sizeof req_buf) return CC_ERR_SIZE;
    memcpy(req_buf, req, rl);
    req_len = rl;
    rsp_len = 0;

    libspdm_return_t st = libspdm_responder_dispatch_message(g_spdm_ctx);
    printf("    [trace wire] req code=0x%02x len=%zu  ->  rsp code=0x%02x len=%zu (libspdm 0x%x)\n",
           rl >= 2 ? req[1] : 0, rl,
           rsp_len >= 2 ? rsp_buf[1] : 0, rsp_len, (unsigned)st);
    if (rsp_len >= 4 && rsp_buf[1] == 0x7F)
        printf("    [trace wire] SPDM ERROR code=0x%02x data=0x%02x\n", rsp_buf[2], rsp_buf[3]);
    if (LIBSPDM_STATUS_IS_ERROR(st) && rsp_len == 0) return CC_ERR_INTERNAL;
    if (rsp_len == 0) return CC_ERR_SIZE;
    if (rsp_len > *resp_len_io) return CC_ERR_SIZE;
    memcpy(resp, rsp_buf, rsp_len);
    *resp_len_io = rsp_len;
    return CC_OK;
}

/* Modelled fabric key slot: data-path keys are required to have somewhere to
 * go, and the engine refuses a platform without one. */
/* Required by cc_platform_check since the custody hardening. The oracle here is
 * libspdm's handshake, not the CC key schedule, so these need only exist. */
static cc_status_t plat_kdf_seed(void *c, const uint8_t *emk, size_t n)
{ (void)c; (void)emk; (void)n; return CC_OK; }
static cc_status_t plat_kdf_derive(void *c, unsigned h2d, unsigned d2h, uint32_t *gen)
{ (void)c; (void)h2d; (void)d2h; static uint32_t g; if (gen) *gen = ++g; return CC_OK; }

static cc_status_t plat_key_install(void *c, unsigned slot,
                                    const uint8_t *key, size_t key_len)
{
    (void)c; (void)slot; (void)key;
    return (key_len == 32) ? CC_OK : CC_ERR_SIZE;
}

static cc_status_t plat_random(void *c, uint8_t *out, size_t len)
{
    (void)c;
    /* Deterministic: a reproducible interop run is worth more than a random one,
     * and the DHE key's secrecy is irrelevant against a local test oracle. */
    static uint32_t s = 0x12345678u;
    for (size_t i = 0; i < len; i++) { s = s * 1103515245u + 12345u; out[i] = (uint8_t)(s >> 16); }
    return CC_OK;
}

int main(void)
{
    printf("== interop: our requester vs DMTF libspdm responder ==\n");

    /* ---- stand up the reference responder ------------------------------- */
    size_t ctx_size = libspdm_get_context_size();
    void *spdm = malloc(ctx_size);
    if (!spdm) { printf("alloc failed\n"); return 2; }
    libspdm_init_context(spdm);
    g_spdm_ctx = spdm;

    libspdm_register_device_io_func(spdm, dev_send, dev_receive);
    /* Header size is NOT zero even though our framing has no transport header:
     * libspdm builds the secured record around the app message IN PLACE and
     * writes the 2-byte cipher header *before* it, so the message needs
     * headroom. Reserve our full record header (session_id 4 + length 2) plus
     * that cipher header. Registering 0 makes libspdm write behind its own
     * buffer — ASan catches it immediately, silence would not. */
    libspdm_register_transport_layer_func(spdm, IOP_MSG_MAX,
                                          IOP_RECORD_HEADROOM,
                                          0 /* no transport tail */,
                                          xport_encode, xport_decode);
    libspdm_register_device_buffer_func(spdm,
                                        IOP_MSG_MAX, IOP_MSG_MAX,
                                        dev_acquire_sender, dev_release_sender,
                                        dev_acquire_receiver, dev_release_receiver);

    size_t scratch_size = libspdm_get_sizeof_required_scratch_buffer(spdm);
    void *scratch = malloc(scratch_size);
    libspdm_set_scratch_buffer(spdm, scratch, scratch_size);

    libspdm_data_parameter_t p;
    memset(&p, 0, sizeof p);
    p.location = LIBSPDM_DATA_LOCATION_LOCAL;

    /* Offer exactly what our requester offers, so a mismatch is a real finding
     * and not a negotiation artefact. SHA-256 is the choice that makes the
     * export master secret 32 bytes — the size the CC key schedule needs. */
    spdm_version_number_t ver = 0x1100;
    libspdm_set_data(spdm, LIBSPDM_DATA_SPDM_VERSION, &p, &ver, sizeof ver);

    uint32_t caps = SPDM_GET_CAPABILITIES_RESPONSE_FLAGS_CERT_CAP |
                    SPDM_GET_CAPABILITIES_RESPONSE_FLAGS_KEY_EX_CAP |
                    SPDM_GET_CAPABILITIES_RESPONSE_FLAGS_ENCRYPT_CAP |
                    SPDM_GET_CAPABILITIES_RESPONSE_FLAGS_MAC_CAP |
                    SPDM_GET_CAPABILITIES_RESPONSE_FLAGS_MEAS_CAP_SIG;
    libspdm_set_data(spdm, LIBSPDM_DATA_CAPABILITY_FLAGS, &p, &caps, sizeof caps);
    uint8_t ct = 0;
    libspdm_set_data(spdm, LIBSPDM_DATA_CAPABILITY_CT_EXPONENT, &p, &ct, sizeof ct);

    /* Not on the wire in SPDM 1.1, but libspdm still clamps every decoded
     * message to its LOCAL data_transfer_size — leaving it at the default 0
     * silently truncates everything to zero bytes and surfaces as
     * UNSUPPORTED_CAP deep in dispatch. */
    uint32_t xfer = IOP_MSG_MAX;
    libspdm_set_data(spdm, LIBSPDM_DATA_CAPABILITY_DATA_TRANSFER_SIZE, &p, &xfer, sizeof xfer);
    libspdm_set_data(spdm, LIBSPDM_DATA_CAPABILITY_MAX_SPDM_MSG_SIZE, &p, &xfer, sizeof xfer);

    uint8_t  meas_spec = SPDM_MEASUREMENT_SPECIFICATION_DMTF;
    uint32_t asym = SPDM_ALGORITHMS_BASE_ASYM_ALGO_TPM_ALG_ECDSA_ECC_NIST_P384;
    uint32_t hash = SPDM_ALGORITHMS_BASE_HASH_ALGO_TPM_ALG_SHA_256;
    uint16_t dhe  = SPDM_ALGORITHMS_DHE_NAMED_GROUP_SECP_384_R1;
    uint16_t aead = SPDM_ALGORITHMS_AEAD_CIPHER_SUITE_AES_256_GCM;
    uint16_t ks   = SPDM_ALGORITHMS_KEY_SCHEDULE_SPDM;
    uint32_t meas_hash = SPDM_ALGORITHMS_MEASUREMENT_HASH_ALGO_TPM_ALG_SHA_384;
    libspdm_set_data(spdm, LIBSPDM_DATA_MEASUREMENT_SPEC, &p, &meas_spec, sizeof meas_spec);
    libspdm_set_data(spdm, LIBSPDM_DATA_MEASUREMENT_HASH_ALGO, &p, &meas_hash, sizeof meas_hash);
    libspdm_set_data(spdm, LIBSPDM_DATA_BASE_ASYM_ALGO, &p, &asym, sizeof asym);
    libspdm_set_data(spdm, LIBSPDM_DATA_BASE_HASH_ALGO, &p, &hash, sizeof hash);
    libspdm_set_data(spdm, LIBSPDM_DATA_DHE_NAME_GROUP, &p, &dhe, sizeof dhe);
    libspdm_set_data(spdm, LIBSPDM_DATA_AEAD_CIPHER_SUITE, &p, &aead, sizeof aead);
    libspdm_set_data(spdm, LIBSPDM_DATA_KEY_SCHEDULE, &p, &ks, sizeof ks);
    uint8_t other = 0;
    libspdm_set_data(spdm, LIBSPDM_DATA_OTHER_PARAMS_SUPPORT, &p, &other, sizeof other);

    /* The sample device-secret library supplies the responder's certificate
     * chain and signing key, so we do not hand-build an SPDM chain buffer. */
    void *cert_chain = NULL; size_t cert_chain_size = 0;
    if (!libspdm_read_responder_public_certificate_chain(hash, asym,
                                                         &cert_chain, &cert_chain_size,
                                                         NULL, NULL)) {
        printf("  FAIL could not load the sample responder certificate chain\n");
        return 1;
    }
    p.additional_data[0] = 0;   /* slot 0 */
    libspdm_set_data(spdm, LIBSPDM_DATA_LOCAL_PUBLIC_CERT_CHAIN, &p,
                     cert_chain, cert_chain_size);
    uint8_t slot_mask = 0x01;
    libspdm_set_data(spdm, LIBSPDM_DATA_LOCAL_SUPPORTED_SLOT_MASK, &p,
                     &slot_mask, sizeof slot_mask);
    printf("  responder ready (cert chain %zu B, SPDM 1.1, ECDSA-P384/SHA-256,\n"
           "                   secp384r1, AES-256-GCM)\n", cert_chain_size);

    /* ---- drive our requester against it --------------------------------- */
    cc_platform_t plat = {
        .send_recv = plat_send_recv, .random = plat_random,
        .key_install = plat_key_install,
        /* required since the custody hardening — cc_platform.h §5 */
        .kdf_seed = plat_kdf_seed, .kdf_derive = plat_kdf_derive,
        .now_ms = NULL, .ctx = NULL
    };
    static cc_session_t s;
    CHECK(cc_session_init(&s, &plat) == CC_OK, "session bound to the libspdm-backed platform");

    cc_status_t st = cc_session_open(&s, 0x11, CC_SPDM_HASH_SHA_256, 0);
    printf("  cc_session_open -> %s\n", cc_status_str(st));
    CHECK(st == CC_OK, "handshake completes against the REFERENCE responder");
    CHECK(cc_session_state(&s) == CC_SESSION_ESTABLISHED, "session state ESTABLISHED");

    if (st == CC_OK) {
        /* The criterion that actually matters. */
        uint32_t sid = s.session_id;
        void *sec = libspdm_get_secured_message_context_via_session_id(spdm, sid);
        CHECK(sec != NULL, "libspdm agrees a session with our session id exists");
        if (sec != NULL) {
            uint8_t ref_emk[64]; size_t ref_len = 32;
            bool ok = libspdm_secured_message_export_master_secret(sec, ref_emk, &ref_len);
            CHECK(ok, "reference export master secret retrieved");
            if (ok) {
                uint8_t our_emk[CC_MASTER_KEY_LEN];
                CHECK(cc_spdm_export_master_key(&s.secrets, our_emk, sizeof our_emk) == CC_OK,
                      "our export master secret retrieved");
                CHECK(ref_len == CC_MASTER_KEY_LEN &&
                      memcmp(ref_emk, our_emk, CC_MASTER_KEY_LEN) == 0,
                      "*** EXPORT MASTER SECRETS MATCH — transcript + key schedule "
                      "agree with the reference ***");
            }
        }
    }

    cc_session_close(&s);
    free(scratch); free(spdm);
    printf(fails ? "\nINTEROP FAILED (%d)\n" : "\nINTEROP PASSED\n", fails);
    return fails ? 1 : 0;
}
