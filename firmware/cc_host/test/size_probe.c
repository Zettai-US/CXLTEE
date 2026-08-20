/* Link-size probe: pull in the real entry points the Rocket firmware calls.
 * NOTE: `void * volatile` (volatile POINTER) — `volatile void *` would be a
 * pointer-to-volatile and every store but the last gets dead-store eliminated. */
#include "gv_verify.h"
#include "cc_kdf.h"
#include "cc_ccsl.h"
#include "cc_spdm_kdf.h"
#include "cc_spdm_record.h"
#include "cc_session.h"
#include "cc_responder.h"
#include "cc_gsp_rpc.h"
#include "cc_gsp_msgq.h"
void * volatile sink;
void _start(void);
void _start(void)
{
    sink = (void *)&gv_verify;
    sink = (void *)&gv_x509_verify_chain;
    sink = (void *)&gv_x509_dice_fwid;
    sink = (void *)&gv_report_parse;
    sink = (void *)&gv_rim_verify;
    sink = (void *)&cc_keyseed_init;
    sink = (void *)&cc_keyseed_next;
    sink = (void *)&cc_derive_global_key;
    sink = (void *)&cc_ccsl_encrypt;
    sink = (void *)&cc_ccsl_decrypt;
    sink = (void *)&cc_spdm_derive_handshake_secrets;
    sink = (void *)&cc_spdm_derive_data_secrets;
    sink = (void *)&cc_spdm_derive_aead_key_iv;
    sink = (void *)&cc_spdm_derive_finished_key;
    sink = (void *)&cc_spdm_export_master_key;
    sink = (void *)&cc_spdm_record_encode;
    sink = (void *)&cc_spdm_record_decode;
    sink = (void *)&cc_session_init;
    sink = (void *)&cc_session_open;
    sink = (void *)&cc_session_attest;
    sink = (void *)&cc_session_cc_keys;
    sink = (void *)&cc_session_exchange;
    sink = (void *)&cc_responder_init;
    sink = (void *)&cc_responder_handle;
    sink = (void *)&cc_responder_export_master_key;
    sink = (void *)&cc_gsp_rpc_init;
    sink = (void *)&cc_gsp_rpc_call;
    sink = (void *)&cc_msgq_init_producer;
    sink = (void *)&cc_msgq_attach_consumer;
    sink = (void *)&cc_msgq_push;
    sink = (void *)&cc_msgq_pop;
    for(;;){}
}
