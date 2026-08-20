// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vtb_hdm_authenticated_decrypt.h for the primary calling header

#ifndef VERILATED_VTB_HDM_AUTHENTICATED_DECRYPT___024ROOT_H_
#define VERILATED_VTB_HDM_AUTHENTICATED_DECRYPT___024ROOT_H_  // guard

#include "verilated.h"
#include "verilated_timing.h"


class Vtb_hdm_authenticated_decrypt__Syms;

class alignas(VL_CACHE_LINE_BYTES) Vtb_hdm_authenticated_decrypt___024root final : public VerilatedModule {
  public:

    // DESIGN SPECIFIC STATE
    // Anonymous structures to workaround compiler member-count bugs
    struct {
        CData/*0:0*/ tb_hdm_authenticated_decrypt__DOT__clk;
        CData/*0:0*/ tb_hdm_authenticated_decrypt__DOT__rst_n;
        CData/*0:0*/ tb_hdm_authenticated_decrypt__DOT__clear_error;
        CData/*0:0*/ tb_hdm_authenticated_decrypt__DOT__keys_valid;
        CData/*0:0*/ tb_hdm_authenticated_decrypt__DOT__session_valid;
        CData/*0:0*/ tb_hdm_authenticated_decrypt__DOT__direction;
        CData/*0:0*/ tb_hdm_authenticated_decrypt__DOT__in_valid;
        CData/*0:0*/ tb_hdm_authenticated_decrypt__DOT__out_ready;
        CData/*0:0*/ tb_hdm_authenticated_decrypt__DOT__record_accepted;
        CData/*0:0*/ tb_hdm_authenticated_decrypt__DOT__record_rejected;
        CData/*3:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__state;
        CData/*5:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__decrypt_chunk_index;
        CData/*2:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__aad_index;
        CData/*2:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__plaintext_word_index;
        CData/*7:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__parser_errors;
        CData/*0:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__aes_ready;
        CData/*0:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__aes_auth_fail;
        CData/*0:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__aes_auth_valid;
        CData/*0:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__aes_data_last;
        CData/*0:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__aes_data_out_valid;
        CData/*0:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__gate_record_ready;
        CData/*0:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__gate_data_last;
        CData/*0:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__gate_auth_ready;
        CData/*7:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__gate_errors;
        CData/*0:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__key_ready;
        CData/*0:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__parser_record_fire;
        CData/*0:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__parser_cipher_fire;
        CData/*0:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__parser_tag_fire;
        CData/*0:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__aes_data_fire;
        CData/*0:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__aes_aad_fire;
        CData/*0:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__gate_data_fire;
        CData/*2:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_parser__DOT__state;
        CData/*2:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_parser__DOT__header_index;
        CData/*0:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_parser__DOT__in_fire;
        CData/*0:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_parser__DOT__header_fields_valid;
        CData/*0:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_parser__DOT__length_valid;
        CData/*3:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__state;
        CData/*3:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__key_round;
        CData/*0:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__key_expanded;
        CData/*3:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_cnt;
        CData/*0:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__mode_encrypt;
        CData/*0:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__is_last_block;
        CData/*2:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__data_blocks_reg;
        CData/*2:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_release_gate__DOT__state;
        CData/*0:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_release_gate__DOT__session_active;
        CData/*0:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_release_gate__DOT__active_direction;
        CData/*7:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_release_gate__DOT__expected_final_keep;
        CData/*0:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_release_gate__DOT__session_fire;
        CData/*0:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_release_gate__DOT__auth_fire;
        CData/*0:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_release_gate__DOT__out_fire;
        CData/*0:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_release_gate__DOT__metadata_session_ok;
        CData/*0:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_release_gate__DOT__metadata_sequence_ok;
        CData/*0:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_release_gate__DOT__metadata_length_ok;
        CData/*0:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_release_gate__DOT__metadata_nonce_ok;
        CData/*3:0*/ __Vdly__tb_hdm_authenticated_decrypt__DOT__dut__DOT__state;
        CData/*2:0*/ __Vdly__tb_hdm_authenticated_decrypt__DOT__dut__DOT__aad_index;
        CData/*2:0*/ __Vdly__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_parser__DOT__state;
        CData/*2:0*/ __Vdly__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_parser__DOT__header_index;
        CData/*2:0*/ __VdlyDim0__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_parser__DOT__header_word__v8;
        CData/*0:0*/ __Vdly__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__key_expanded;
        CData/*3:0*/ __VdlyDim0__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys__v2;
        CData/*3:0*/ __VdlyDim0__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys__v3;
        CData/*0:0*/ __Vdly__tb_hdm_authenticated_decrypt__DOT__dut__DOT__aes_data_out_valid;
        CData/*3:0*/ __Vdly__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__state;
    };
    struct {
        CData/*3:0*/ __Vdly__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_cnt;
        CData/*0:0*/ __VdlySet__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_parser__DOT__header_word__v0;
        CData/*0:0*/ __VdlySet__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_parser__DOT__header_word__v8;
        CData/*0:0*/ __VdlySet__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_parser__DOT__header_word__v9;
        CData/*0:0*/ __VdlySet__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys__v0;
        CData/*0:0*/ __VdlySet__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys__v1;
        CData/*0:0*/ __VdlySet__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys__v2;
        CData/*0:0*/ __VdlySet__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys__v3;
        CData/*0:0*/ __VdlySet__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys__v4;
        CData/*0:0*/ __VdlySet__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v0;
        CData/*0:0*/ __VdlySet__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out__v0;
        CData/*0:0*/ __VdlySet__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v1;
        CData/*0:0*/ __VdlySet__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v2;
        CData/*0:0*/ __VdlySet__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v3;
        CData/*0:0*/ __VdlySet__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v4;
        CData/*0:0*/ __VdlySet__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v5;
        CData/*0:0*/ __VdlySet__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out__v1;
        CData/*0:0*/ __VdlySet__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out__v2;
        CData/*0:0*/ __VdlySet__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out__v3;
        CData/*0:0*/ __VdlySet__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out__v4;
        CData/*0:0*/ __VdlySet__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v6;
        CData/*0:0*/ __VdlySet__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v7;
        CData/*0:0*/ __VdlySet__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v8;
        CData/*0:0*/ __VdlySet__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v9;
        CData/*0:0*/ __VdlySet__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out__v5;
        CData/*0:0*/ __VdlySet__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out__v6;
        CData/*0:0*/ __VdlySet__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out__v7;
        CData/*0:0*/ __VdlySet__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out__v8;
        CData/*0:0*/ __VdlySet__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v10;
        CData/*0:0*/ __VdlySet__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v14;
        CData/*0:0*/ __VdlySet__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v15;
        CData/*0:0*/ __VdlySet__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v16;
        CData/*0:0*/ __VdlySet__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v17;
        CData/*0:0*/ __VstlFirstIteration;
        CData/*0:0*/ __Vtrigprevexpr___TOP__tb_hdm_authenticated_decrypt__DOT__clk__0;
        CData/*0:0*/ __Vtrigprevexpr___TOP__tb_hdm_authenticated_decrypt__DOT__rst_n__0;
        CData/*0:0*/ __Vtrigprevexpr_h982cb61e__0;
        CData/*0:0*/ __Vtrigprevexpr_h70d14270__0;
        CData/*0:0*/ __Vtrigprevexpr_h1e8d25ba__0;
        CData/*0:0*/ __VactDidInit;
        CData/*0:0*/ __VactContinue;
        SData/*15:0*/ tb_hdm_authenticated_decrypt__DOT__stream_id;
        SData/*15:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__cipher_word_index;
        SData/*15:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__record_chunks;
        SData/*15:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_parser__DOT__cipher_words_remaining;
        SData/*15:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_release_gate__DOT__active_stream_id;
        SData/*15:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_release_gate__DOT__expected_beats;
        SData/*15:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_release_gate__DOT__captured_beats;
        SData/*15:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_release_gate__DOT__release_index;
        SData/*15:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_release_gate__DOT__scrub_index;
        SData/*15:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_release_gate__DOT__scrub_count;
        SData/*15:0*/ __Vdly__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_parser__DOT__cipher_words_remaining;
        VlWide<8>/*255:0*/ tb_hdm_authenticated_decrypt__DOT__k1_key;
        IData/*31:0*/ tb_hdm_authenticated_decrypt__DOT__epoch;
        IData/*31:0*/ tb_hdm_authenticated_decrypt__DOT__received_count;
        IData/*31:0*/ tb_hdm_authenticated_decrypt__DOT__accepted_count;
        IData/*31:0*/ tb_hdm_authenticated_decrypt__DOT__rejected_count;
        VlWide<16>/*511:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__plaintext_chunk;
        VlWide<16>/*511:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__record_aad_latched;
        VlWide<4>/*127:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__record_tag_latched;
        VlWide<3>/*95:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__record_nonce_latched;
        VlWide<3>/*95:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__parser_nonce;
        VlWide<16>/*511:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__aes_data_in;
        VlWide<16>/*511:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__aes_data_out;
    };
    struct {
        VlWide<4>/*127:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_parser__DOT__captured_tag;
        VlWide<4>/*127:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__tag_out;
        VlWide<4>/*127:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__counter;
        VlWide<4>/*127:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__ghash_state;
        VlWide<4>/*127:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__hash_subkey;
        VlWide<16>/*511:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__data_reg;
        IData/*31:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__unnamedblk12__DOT__w0;
        IData/*31:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__unnamedblk12__DOT__w1;
        IData/*31:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__unnamedblk12__DOT__w2;
        IData/*31:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__unnamedblk12__DOT__w3;
        IData/*31:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__unnamedblk12__DOT__w4;
        IData/*31:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__unnamedblk12__DOT__w5;
        IData/*31:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__unnamedblk12__DOT__w6;
        IData/*31:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__unnamedblk12__DOT__w7;
        IData/*31:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__unnamedblk12__DOT__new_w0;
        IData/*31:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__unnamedblk12__DOT__new_w1;
        IData/*31:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__unnamedblk12__DOT__new_w2;
        IData/*31:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__unnamedblk12__DOT__new_w3;
        IData/*31:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__unnamedblk12__DOT__temp_word;
        IData/*31:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__unnamedblk12__DOT__unnamedblk13__DOT__sub_w3;
        VlWide<16>/*511:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__unnamedblk18__DOT__keystream;
        VlWide<16>/*511:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__unnamedblk18__DOT__ciphertext;
        VlWide<16>/*511:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__unnamedblk21__DOT__keystream;
        VlWide<16>/*511:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__unnamedblk21__DOT__plaintext;
        VlWide<4>/*127:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__unnamedblk22__DOT__len_block;
        VlWide<4>/*127:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT____Vlvbound_h28787bdf__0;
        VlWide<4>/*127:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT____Vlvbound_h4bf16d47__0;
        IData/*31:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_release_gate__DOT__active_epoch;
        IData/*31:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_release_gate__DOT__unnamedblk1__DOT__i;
        VlWide<4>/*127:0*/ __Vdly__tb_hdm_authenticated_decrypt__DOT__dut__DOT__record_tag_latched;
        VlWide<16>/*511:0*/ __Vdly__tb_hdm_authenticated_decrypt__DOT__dut__DOT__record_aad_latched;
        VlWide<3>/*95:0*/ __Vdly__tb_hdm_authenticated_decrypt__DOT__dut__DOT__record_nonce_latched;
        VlWide<4>/*127:0*/ __VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys__v0;
        VlWide<4>/*127:0*/ __VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys__v1;
        VlWide<4>/*127:0*/ __VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys__v2;
        VlWide<4>/*127:0*/ __VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys__v3;
        VlWide<4>/*127:0*/ __VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v0;
        VlWide<4>/*127:0*/ __VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out__v0;
        VlWide<4>/*127:0*/ __Vdly__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__ghash_state;
        VlWide<4>/*127:0*/ __VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v1;
        VlWide<4>/*127:0*/ __VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v2;
        VlWide<4>/*127:0*/ __VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v3;
        VlWide<4>/*127:0*/ __VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v4;
        VlWide<4>/*127:0*/ __VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v5;
        VlWide<4>/*127:0*/ __VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out__v1;
        VlWide<4>/*127:0*/ __VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out__v2;
        VlWide<4>/*127:0*/ __VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out__v3;
        VlWide<4>/*127:0*/ __VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out__v4;
        VlWide<4>/*127:0*/ __VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v6;
        VlWide<4>/*127:0*/ __VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v7;
        VlWide<4>/*127:0*/ __VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v8;
        VlWide<4>/*127:0*/ __VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v9;
        VlWide<4>/*127:0*/ __VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out__v5;
        VlWide<4>/*127:0*/ __VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out__v6;
        VlWide<4>/*127:0*/ __VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out__v7;
        VlWide<4>/*127:0*/ __VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out__v8;
        VlWide<4>/*127:0*/ __VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v10;
        VlWide<4>/*127:0*/ __VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v11;
        VlWide<4>/*127:0*/ __VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v12;
        VlWide<4>/*127:0*/ __VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v13;
        VlWide<4>/*127:0*/ __Vdly__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__counter;
        VlWide<4>/*127:0*/ __VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v14;
        VlWide<4>/*127:0*/ __VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v15;
        VlWide<4>/*127:0*/ __VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v16;
    };
    struct {
        IData/*31:0*/ __VactIterCount;
        QData/*63:0*/ tb_hdm_authenticated_decrypt__DOT__session_id;
        QData/*63:0*/ tb_hdm_authenticated_decrypt__DOT__initial_sequence;
        QData/*63:0*/ tb_hdm_authenticated_decrypt__DOT__in_data;
        QData/*63:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__expected_sequence_unused;
        QData/*63:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aad_len;
        QData/*63:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__cipher_len;
        QData/*63:0*/ tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_release_gate__DOT__active_session_id;
        QData/*63:0*/ __VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_parser__DOT__header_word__v8;
        QData/*63:0*/ __Vdly__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__cipher_len;
        VlUnpacked<QData/*63:0*/, 8> tb_hdm_authenticated_decrypt__DOT__header;
        VlUnpacked<QData/*63:0*/, 8> tb_hdm_authenticated_decrypt__DOT__ciphertext;
        VlUnpacked<QData/*63:0*/, 8> tb_hdm_authenticated_decrypt__DOT__plaintext;
        VlUnpacked<QData/*63:0*/, 8> tb_hdm_authenticated_decrypt__DOT__received;
        VlUnpacked<VlWide<16>/*511:0*/, 64> tb_hdm_authenticated_decrypt__DOT__dut__DOT__cipher_chunks;
        VlUnpacked<QData/*63:0*/, 8> tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_parser__DOT__header_word;
        VlUnpacked<CData/*7:0*/, 256> tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__sbox;
        VlUnpacked<CData/*7:0*/, 15> tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__rcon;
        VlUnpacked<VlWide<4>/*127:0*/, 15> tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys;
        VlUnpacked<VlWide<4>/*127:0*/, 4> tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state;
        VlUnpacked<VlWide<4>/*127:0*/, 4> tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out;
        VlUnpacked<QData/*63:0*/, 512> tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_release_gate__DOT__record_data;
    };
    VlNBACommitQueue<VlUnpacked<QData/*63:0*/, 512>, false, QData/*63:0*/, 1> __VdlyCommitQueue__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_release_gate__DOT__record_data__v0;
    VlNBACommitQueue<VlUnpacked<CData/*7:0*/, 512>, false, CData/*7:0*/, 1> __VdlyCommitQueue__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_release_gate__DOT__record_keep__v0;
    VlDelayScheduler __VdlySched;
    VlTriggerScheduler __VtrigSched_h551dc88b__0;
    VlTriggerScheduler __VtrigSched_h551dc84c__0;
    VlTriggerScheduler __VtrigSched_h101be9eb__0;
    VlTriggerScheduler __VtrigSched_hf4777c41__0;
    VlTriggerScheduler __VtrigSched_h8a3b5a17__0;
    VlTriggerVec<1> __VstlTriggered;
    VlTriggerVec<7> __VactTriggered;
    VlTriggerVec<7> __VnbaTriggered;

    // INTERNAL VARIABLES
    Vtb_hdm_authenticated_decrypt__Syms* const vlSymsp;

    // CONSTRUCTORS
    Vtb_hdm_authenticated_decrypt___024root(Vtb_hdm_authenticated_decrypt__Syms* symsp, const char* v__name);
    ~Vtb_hdm_authenticated_decrypt___024root();
    VL_UNCOPYABLE(Vtb_hdm_authenticated_decrypt___024root);

    // INTERNAL METHODS
    void __Vconfigure(bool first);
};


#endif  // guard
