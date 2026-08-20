// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_hdm_authenticated_decrypt.h for the primary calling header

#include "Vtb_hdm_authenticated_decrypt__pch.h"
#include "Vtb_hdm_authenticated_decrypt___024root.h"

VL_INLINE_OPT void Vtb_hdm_authenticated_decrypt___024root___nba_sequent__TOP__2(Vtb_hdm_authenticated_decrypt___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_authenticated_decrypt__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_authenticated_decrypt___024root___nba_sequent__TOP__2\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_parser__DOT__header_index 
        = vlSelfRef.__Vdly__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_parser__DOT__header_index;
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_parser__DOT__cipher_words_remaining 
        = vlSelfRef.__Vdly__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_parser__DOT__cipher_words_remaining;
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_parser__DOT__state 
        = vlSelfRef.__Vdly__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_parser__DOT__state;
    if (vlSelfRef.__VdlySet__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_parser__DOT__header_word__v0) {
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_parser__DOT__header_word[0U] = 0ULL;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_parser__DOT__header_word[1U] = 0ULL;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_parser__DOT__header_word[2U] = 0ULL;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_parser__DOT__header_word[3U] = 0ULL;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_parser__DOT__header_word[4U] = 0ULL;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_parser__DOT__header_word[5U] = 0ULL;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_parser__DOT__header_word[6U] = 0ULL;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_parser__DOT__header_word[7U] = 0ULL;
    }
    if (vlSelfRef.__VdlySet__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_parser__DOT__header_word__v8) {
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_parser__DOT__header_word[vlSelfRef.__VdlyDim0__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_parser__DOT__header_word__v8] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_parser__DOT__header_word__v8;
    }
    if (vlSelfRef.__VdlySet__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_parser__DOT__header_word__v9) {
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_parser__DOT__header_word[0U] = 0ULL;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_parser__DOT__header_word[1U] = 0ULL;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_parser__DOT__header_word[2U] = 0ULL;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_parser__DOT__header_word[3U] = 0ULL;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_parser__DOT__header_word[4U] = 0ULL;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_parser__DOT__header_word[5U] = 0ULL;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_parser__DOT__header_word[6U] = 0ULL;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_parser__DOT__header_word[7U] = 0ULL;
    }
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__record_tag_latched[0U] 
        = vlSelfRef.__Vdly__tb_hdm_authenticated_decrypt__DOT__dut__DOT__record_tag_latched[0U];
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__record_tag_latched[1U] 
        = vlSelfRef.__Vdly__tb_hdm_authenticated_decrypt__DOT__dut__DOT__record_tag_latched[1U];
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__record_tag_latched[2U] 
        = vlSelfRef.__Vdly__tb_hdm_authenticated_decrypt__DOT__dut__DOT__record_tag_latched[2U];
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__record_tag_latched[3U] 
        = vlSelfRef.__Vdly__tb_hdm_authenticated_decrypt__DOT__dut__DOT__record_tag_latched[3U];
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__record_nonce_latched[0U] 
        = vlSelfRef.__Vdly__tb_hdm_authenticated_decrypt__DOT__dut__DOT__record_nonce_latched[0U];
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__record_nonce_latched[1U] 
        = vlSelfRef.__Vdly__tb_hdm_authenticated_decrypt__DOT__dut__DOT__record_nonce_latched[1U];
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__record_nonce_latched[2U] 
        = vlSelfRef.__Vdly__tb_hdm_authenticated_decrypt__DOT__dut__DOT__record_nonce_latched[2U];
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__record_aad_latched[0U] 
        = vlSelfRef.__Vdly__tb_hdm_authenticated_decrypt__DOT__dut__DOT__record_aad_latched[0U];
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__record_aad_latched[1U] 
        = vlSelfRef.__Vdly__tb_hdm_authenticated_decrypt__DOT__dut__DOT__record_aad_latched[1U];
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__record_aad_latched[2U] 
        = vlSelfRef.__Vdly__tb_hdm_authenticated_decrypt__DOT__dut__DOT__record_aad_latched[2U];
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__record_aad_latched[3U] 
        = vlSelfRef.__Vdly__tb_hdm_authenticated_decrypt__DOT__dut__DOT__record_aad_latched[3U];
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__record_aad_latched[4U] 
        = vlSelfRef.__Vdly__tb_hdm_authenticated_decrypt__DOT__dut__DOT__record_aad_latched[4U];
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__record_aad_latched[5U] 
        = vlSelfRef.__Vdly__tb_hdm_authenticated_decrypt__DOT__dut__DOT__record_aad_latched[5U];
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__record_aad_latched[6U] 
        = vlSelfRef.__Vdly__tb_hdm_authenticated_decrypt__DOT__dut__DOT__record_aad_latched[6U];
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__record_aad_latched[7U] 
        = vlSelfRef.__Vdly__tb_hdm_authenticated_decrypt__DOT__dut__DOT__record_aad_latched[7U];
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__record_aad_latched[8U] 
        = vlSelfRef.__Vdly__tb_hdm_authenticated_decrypt__DOT__dut__DOT__record_aad_latched[8U];
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__record_aad_latched[9U] 
        = vlSelfRef.__Vdly__tb_hdm_authenticated_decrypt__DOT__dut__DOT__record_aad_latched[9U];
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__record_aad_latched[0xaU] 
        = vlSelfRef.__Vdly__tb_hdm_authenticated_decrypt__DOT__dut__DOT__record_aad_latched[0xaU];
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__record_aad_latched[0xbU] 
        = vlSelfRef.__Vdly__tb_hdm_authenticated_decrypt__DOT__dut__DOT__record_aad_latched[0xbU];
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__record_aad_latched[0xcU] 
        = vlSelfRef.__Vdly__tb_hdm_authenticated_decrypt__DOT__dut__DOT__record_aad_latched[0xcU];
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__record_aad_latched[0xdU] 
        = vlSelfRef.__Vdly__tb_hdm_authenticated_decrypt__DOT__dut__DOT__record_aad_latched[0xdU];
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__record_aad_latched[0xeU] 
        = vlSelfRef.__Vdly__tb_hdm_authenticated_decrypt__DOT__dut__DOT__record_aad_latched[0xeU];
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__record_aad_latched[0xfU] 
        = vlSelfRef.__Vdly__tb_hdm_authenticated_decrypt__DOT__dut__DOT__record_aad_latched[0xfU];
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__aes_data_out_valid 
        = vlSelfRef.__Vdly__tb_hdm_authenticated_decrypt__DOT__dut__DOT__aes_data_out_valid;
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_cnt 
        = vlSelfRef.__Vdly__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_cnt;
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__ghash_state[0U] 
        = vlSelfRef.__Vdly__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__ghash_state[0U];
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__ghash_state[1U] 
        = vlSelfRef.__Vdly__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__ghash_state[1U];
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__ghash_state[2U] 
        = vlSelfRef.__Vdly__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__ghash_state[2U];
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__ghash_state[3U] 
        = vlSelfRef.__Vdly__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__ghash_state[3U];
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__cipher_len 
        = vlSelfRef.__Vdly__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__cipher_len;
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__aes_data_in[0U] 
        = vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__cipher_chunks
        [vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__decrypt_chunk_index][0U];
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__aes_data_in[1U] 
        = vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__cipher_chunks
        [vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__decrypt_chunk_index][1U];
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__aes_data_in[2U] 
        = vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__cipher_chunks
        [vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__decrypt_chunk_index][2U];
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__aes_data_in[3U] 
        = vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__cipher_chunks
        [vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__decrypt_chunk_index][3U];
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__aes_data_in[4U] 
        = vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__cipher_chunks
        [vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__decrypt_chunk_index][4U];
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__aes_data_in[5U] 
        = vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__cipher_chunks
        [vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__decrypt_chunk_index][5U];
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__aes_data_in[6U] 
        = vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__cipher_chunks
        [vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__decrypt_chunk_index][6U];
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__aes_data_in[7U] 
        = vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__cipher_chunks
        [vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__decrypt_chunk_index][7U];
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__aes_data_in[8U] 
        = vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__cipher_chunks
        [vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__decrypt_chunk_index][8U];
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__aes_data_in[9U] 
        = vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__cipher_chunks
        [vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__decrypt_chunk_index][9U];
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__aes_data_in[0xaU] 
        = vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__cipher_chunks
        [vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__decrypt_chunk_index][0xaU];
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__aes_data_in[0xbU] 
        = vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__cipher_chunks
        [vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__decrypt_chunk_index][0xbU];
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__aes_data_in[0xcU] 
        = vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__cipher_chunks
        [vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__decrypt_chunk_index][0xcU];
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__aes_data_in[0xdU] 
        = vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__cipher_chunks
        [vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__decrypt_chunk_index][0xdU];
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__aes_data_in[0xeU] 
        = vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__cipher_chunks
        [vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__decrypt_chunk_index][0xeU];
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__aes_data_in[0xfU] 
        = vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__cipher_chunks
        [vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__decrypt_chunk_index][0xfU];
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__counter[0U] 
        = vlSelfRef.__Vdly__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__counter[0U];
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__counter[1U] 
        = vlSelfRef.__Vdly__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__counter[1U];
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__counter[2U] 
        = vlSelfRef.__Vdly__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__counter[2U];
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__counter[3U] 
        = vlSelfRef.__Vdly__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__counter[3U];
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__aad_index 
        = vlSelfRef.__Vdly__tb_hdm_authenticated_decrypt__DOT__dut__DOT__aad_index;
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__key_expanded 
        = vlSelfRef.__Vdly__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__key_expanded;
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__aes_data_last 
        = ((IData)(vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__decrypt_chunk_index) 
           == (0x3fU & ((IData)(vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__record_chunks) 
                        - (IData)(1U))));
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__state 
        = vlSelfRef.__Vdly__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__state;
    if (vlSelfRef.__VdlySet__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys__v0) {
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[0U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys__v0[0U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[0U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys__v0[1U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[0U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys__v0[2U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[0U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys__v0[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys__v1) {
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[1U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys__v1[0U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[1U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys__v1[1U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[1U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys__v1[2U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[1U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys__v1[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys__v2) {
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[vlSelfRef.__VdlyDim0__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys__v2][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys__v2[0U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[vlSelfRef.__VdlyDim0__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys__v2][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys__v2[1U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[vlSelfRef.__VdlyDim0__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys__v2][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys__v2[2U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[vlSelfRef.__VdlyDim0__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys__v2][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys__v2[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys__v3) {
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[vlSelfRef.__VdlyDim0__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys__v3][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys__v3[0U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[vlSelfRef.__VdlyDim0__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys__v3][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys__v3[1U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[vlSelfRef.__VdlyDim0__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys__v3][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys__v3[2U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[vlSelfRef.__VdlyDim0__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys__v3][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys__v3[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys__v4) {
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[0U][0U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[0U][1U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[0U][2U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[0U][3U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[1U][0U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[1U][1U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[1U][2U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[1U][3U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[2U][0U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[2U][1U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[2U][2U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[2U][3U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[3U][0U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[3U][1U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[3U][2U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[3U][3U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[4U][0U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[4U][1U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[4U][2U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[4U][3U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[5U][0U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[5U][1U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[5U][2U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[5U][3U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[6U][0U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[6U][1U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[6U][2U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[6U][3U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[7U][0U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[7U][1U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[7U][2U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[7U][3U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[8U][0U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[8U][1U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[8U][2U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[8U][3U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[9U][0U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[9U][1U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[9U][2U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[9U][3U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[0xaU][0U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[0xaU][1U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[0xaU][2U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[0xaU][3U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[0xbU][0U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[0xbU][1U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[0xbU][2U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[0xbU][3U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[0xcU][0U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[0xcU][1U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[0xcU][2U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[0xcU][3U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[0xdU][0U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[0xdU][1U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[0xdU][2U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[0xdU][3U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[0xeU][0U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[0xeU][1U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[0xeU][2U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__round_keys[0xeU][3U] = 0U;
    }
    if (vlSelfRef.__VdlySet__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out__v0) {
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out[0U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out__v0[0U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out[0U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out__v0[1U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out[0U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out__v0[2U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out[0U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out__v0[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out__v1) {
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out[0U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out__v1[0U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out[0U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out__v1[1U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out[0U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out__v1[2U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out[0U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out__v1[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out__v2) {
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out[1U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out__v2[0U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out[1U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out__v2[1U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out[1U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out__v2[2U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out[1U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out__v2[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out__v3) {
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out[2U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out__v3[0U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out[2U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out__v3[1U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out[2U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out__v3[2U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out[2U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out__v3[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out__v4) {
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out[3U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out__v4[0U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out[3U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out__v4[1U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out[3U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out__v4[2U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out[3U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out__v4[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out__v5) {
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out[0U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out__v5[0U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out[0U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out__v5[1U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out[0U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out__v5[2U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out[0U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out__v5[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out__v6) {
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out[1U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out__v6[0U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out[1U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out__v6[1U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out[1U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out__v6[2U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out[1U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out__v6[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out__v7) {
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out[2U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out__v7[0U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out[2U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out__v7[1U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out[2U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out__v7[2U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out[2U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out__v7[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out__v8) {
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out[3U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out__v8[0U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out[3U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out__v8[1U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out[3U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out__v8[2U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out[3U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out__v8[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v0) {
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[0U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v0[0U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[0U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v0[1U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[0U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v0[2U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[0U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v0[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v1) {
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[0U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v1[0U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[0U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v1[1U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[0U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v1[2U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[0U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v1[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v2) {
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[0U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v2[0U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[0U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v2[1U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[0U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v2[2U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[0U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v2[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v3) {
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[1U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v3[0U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[1U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v3[1U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[1U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v3[2U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[1U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v3[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v4) {
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[2U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v4[0U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[2U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v4[1U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[2U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v4[2U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[2U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v4[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v5) {
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[3U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v5[0U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[3U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v5[1U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[3U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v5[2U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[3U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v5[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v6) {
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[0U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v6[0U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[0U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v6[1U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[0U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v6[2U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[0U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v6[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v7) {
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[1U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v7[0U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[1U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v7[1U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[1U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v7[2U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[1U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v7[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v8) {
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[2U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v8[0U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[2U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v8[1U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[2U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v8[2U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[2U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v8[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v9) {
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[3U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v9[0U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[3U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v9[1U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[3U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v9[2U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[3U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v9[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v10) {
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[0U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v10[0U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[0U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v10[1U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[0U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v10[2U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[0U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v10[3U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[1U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v11[0U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[1U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v11[1U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[1U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v11[2U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[1U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v11[3U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[2U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v12[0U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[2U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v12[1U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[2U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v12[2U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[2U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v12[3U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[3U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v13[0U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[3U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v13[1U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[3U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v13[2U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[3U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v13[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v14) {
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[0U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v14[0U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[0U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v14[1U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[0U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v14[2U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[0U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v14[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v15) {
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[0U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v15[0U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[0U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v15[1U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[0U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v15[2U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[0U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v15[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v16) {
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[0U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v16[0U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[0U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v16[1U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[0U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v16[2U];
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[0U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v16[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state__v17) {
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out[0U][0U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out[0U][1U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out[0U][2U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out[0U][3U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out[1U][0U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out[1U][1U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out[1U][2U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out[1U][3U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out[2U][0U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out[2U][1U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out[2U][2U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out[2U][3U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out[3U][0U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out[3U][1U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out[3U][2U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_out[3U][3U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[0U][0U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[0U][1U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[0U][2U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[0U][3U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[1U][0U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[1U][1U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[1U][2U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[1U][3U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[2U][0U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[2U][1U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[2U][2U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[2U][3U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[3U][0U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[3U][1U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[3U][2U] = 0U;
        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__aes_state[3U][3U] = 0U;
    }
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__state 
        = vlSelfRef.__Vdly__tb_hdm_authenticated_decrypt__DOT__dut__DOT__state;
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_parser__DOT__header_fields_valid 
        = ((0x43584c54U == (IData)(vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_parser__DOT__header_word
                                   [0U])) & ((1U == 
                                              (0xffU 
                                               & (IData)(
                                                         (vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_parser__DOT__header_word
                                                          [0U] 
                                                          >> 0x20U)))) 
                                             & ((8U 
                                                 == 
                                                 (0xffU 
                                                  & (IData)(
                                                            (vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_parser__DOT__header_word
                                                             [0U] 
                                                             >> 0x28U)))) 
                                                & ((0U 
                                                    == 
                                                    (0xffffU 
                                                     & (IData)(
                                                               (vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_parser__DOT__header_word
                                                                [0U] 
                                                                >> 0x30U)))) 
                                                   & ((0U 
                                                       == 
                                                       (0x7fffU 
                                                        & (IData)(
                                                                  (vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_parser__DOT__header_word
                                                                   [2U] 
                                                                   >> 0x31U)))) 
                                                      & ((0U 
                                                          == (IData)(
                                                                     (vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_parser__DOT__header_word
                                                                      [4U] 
                                                                      >> 0x20U))) 
                                                         & (0U 
                                                            == (IData)(
                                                                       (vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_parser__DOT__header_word
                                                                        [6U] 
                                                                        >> 0x20U)))))))));
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_parser__DOT__length_valid 
        = ((0U != (IData)(vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_parser__DOT__header_word
                          [4U])) & ((0x1000U >= (IData)(
                                                        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_parser__DOT__header_word
                                                        [4U])) 
                                    & (0U == (0x3fU 
                                              & (IData)(
                                                        vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_parser__DOT__header_word
                                                        [4U])))));
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_release_gate__DOT__metadata_length_ok 
        = ((0U != (0xffffU & (IData)(vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_parser__DOT__header_word
                                     [4U]))) & VL_GTES_III(32, 0x1000U, 
                                                           (0xffffU 
                                                            & (IData)(
                                                                      vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_parser__DOT__header_word
                                                                      [4U]))));
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_release_gate__DOT__metadata_sequence_ok 
        = (vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__expected_sequence_unused 
           == vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_parser__DOT__header_word
           [3U]);
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_release_gate__DOT__metadata_session_ok 
        = ((vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_release_gate__DOT__active_session_id 
            == vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_parser__DOT__header_word
            [1U]) & ((vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_release_gate__DOT__active_epoch 
                      == (IData)(vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_parser__DOT__header_word
                                 [2U])) & (((IData)(vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_release_gate__DOT__active_direction) 
                                            == (1U 
                                                & (IData)(
                                                          (vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_parser__DOT__header_word
                                                           [2U] 
                                                           >> 0x20U)))) 
                                           & ((IData)(vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_release_gate__DOT__active_stream_id) 
                                              == (0xffffU 
                                                  & (IData)(
                                                            (vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_parser__DOT__header_word
                                                             [2U] 
                                                             >> 0x21U)))))));
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__parser_nonce[0U] 
        = (IData)(vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_parser__DOT__header_word
                  [5U]);
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__parser_nonce[1U] 
        = (IData)((vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_parser__DOT__header_word
                   [5U] >> 0x20U));
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__parser_nonce[2U] 
        = (IData)(vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_parser__DOT__header_word
                  [6U]);
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__gate_data_last 
        = ((IData)(vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__aes_data_last) 
           & (7U == (IData)(vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__plaintext_word_index)));
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__parser_tag_fire 
        = ((5U == (IData)(vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_parser__DOT__state)) 
           & (3U == (IData)(vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__state)));
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__aes_aad_fire 
        = ((5U == (IData)(vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__state)) 
           & (3U == (IData)(vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__state)));
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__aes_data_fire 
        = ((6U == (IData)(vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__state)) 
           & (4U == (IData)(vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_k1_decrypt__DOT__state)));
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__gate_data_fire 
        = ((8U == (IData)(vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__state)) 
           & ((1U == (IData)(vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_release_gate__DOT__state)) 
              | (4U == (IData)(vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_release_gate__DOT__state))));
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_release_gate__DOT__auth_fire 
        = (((IData)(vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__aes_auth_valid) 
            & (9U == (IData)(vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__state))) 
           & (IData)(vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__gate_auth_ready));
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__key_ready 
        = ((0U != (IData)(vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__state)) 
           & (1U != (IData)(vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__state)));
    vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_release_gate__DOT__metadata_nonce_ok 
        = (0U == (((vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__parser_nonce[0U] 
                    ^ (IData)(vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_parser__DOT__header_word
                              [3U])) | (vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__parser_nonce[1U] 
                                        ^ (IData)((
                                                   vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_parser__DOT__header_word
                                                   [3U] 
                                                   >> 0x20U)))) 
                  | (vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__parser_nonce[2U] 
                     ^ vlSelfRef.tb_hdm_authenticated_decrypt__DOT__dut__DOT__u_release_gate__DOT__active_epoch)));
}

void Vtb_hdm_authenticated_decrypt___024root___timing_resume(Vtb_hdm_authenticated_decrypt___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_authenticated_decrypt__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_authenticated_decrypt___024root___timing_resume\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1ULL & vlSelfRef.__VactTriggered.word(0U))) {
        vlSelfRef.__VtrigSched_h551dc88b__0.resume(
                                                   "@(posedge tb_hdm_authenticated_decrypt.clk)");
    }
    if ((4ULL & vlSelfRef.__VactTriggered.word(0U))) {
        vlSelfRef.__VtrigSched_h551dc84c__0.resume(
                                                   "@(negedge tb_hdm_authenticated_decrypt.clk)");
    }
    if ((8ULL & vlSelfRef.__VactTriggered.word(0U))) {
        vlSelfRef.__VtrigSched_h101be9eb__0.resume(
                                                   "@([changed] (32'sh1 == tb_hdm_authenticated_decrypt.accepted_count))");
    }
    if ((0x10ULL & vlSelfRef.__VactTriggered.word(0U))) {
        vlSelfRef.__VtrigSched_hf4777c41__0.resume(
                                                   "@([changed] (32'sh8 == tb_hdm_authenticated_decrypt.received_count))");
    }
    if ((0x20ULL & vlSelfRef.__VactTriggered.word(0U))) {
        vlSelfRef.__VtrigSched_h8a3b5a17__0.resume(
                                                   "@([changed] (32'sh1 == tb_hdm_authenticated_decrypt.rejected_count))");
    }
    if ((0x40ULL & vlSelfRef.__VactTriggered.word(0U))) {
        vlSelfRef.__VdlySched.resume();
    }
}

void Vtb_hdm_authenticated_decrypt___024root___timing_commit(Vtb_hdm_authenticated_decrypt___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_authenticated_decrypt__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_authenticated_decrypt___024root___timing_commit\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((! (1ULL & vlSelfRef.__VactTriggered.word(0U)))) {
        vlSelfRef.__VtrigSched_h551dc88b__0.commit(
                                                   "@(posedge tb_hdm_authenticated_decrypt.clk)");
    }
    if ((! (4ULL & vlSelfRef.__VactTriggered.word(0U)))) {
        vlSelfRef.__VtrigSched_h551dc84c__0.commit(
                                                   "@(negedge tb_hdm_authenticated_decrypt.clk)");
    }
    if ((! (8ULL & vlSelfRef.__VactTriggered.word(0U)))) {
        vlSelfRef.__VtrigSched_h101be9eb__0.commit(
                                                   "@([changed] (32'sh1 == tb_hdm_authenticated_decrypt.accepted_count))");
    }
    if ((! (0x10ULL & vlSelfRef.__VactTriggered.word(0U)))) {
        vlSelfRef.__VtrigSched_hf4777c41__0.commit(
                                                   "@([changed] (32'sh8 == tb_hdm_authenticated_decrypt.received_count))");
    }
    if ((! (0x20ULL & vlSelfRef.__VactTriggered.word(0U)))) {
        vlSelfRef.__VtrigSched_h8a3b5a17__0.commit(
                                                   "@([changed] (32'sh1 == tb_hdm_authenticated_decrypt.rejected_count))");
    }
}

void Vtb_hdm_authenticated_decrypt___024root___eval_triggers__act(Vtb_hdm_authenticated_decrypt___024root* vlSelf);
void Vtb_hdm_authenticated_decrypt___024root___eval_act(Vtb_hdm_authenticated_decrypt___024root* vlSelf);

bool Vtb_hdm_authenticated_decrypt___024root___eval_phase__act(Vtb_hdm_authenticated_decrypt___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_authenticated_decrypt__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_authenticated_decrypt___024root___eval_phase__act\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Init
    VlTriggerVec<7> __VpreTriggered;
    CData/*0:0*/ __VactExecute;
    // Body
    Vtb_hdm_authenticated_decrypt___024root___eval_triggers__act(vlSelf);
    Vtb_hdm_authenticated_decrypt___024root___timing_commit(vlSelf);
    __VactExecute = vlSelfRef.__VactTriggered.any();
    if (__VactExecute) {
        __VpreTriggered.andNot(vlSelfRef.__VactTriggered, vlSelfRef.__VnbaTriggered);
        vlSelfRef.__VnbaTriggered.thisOr(vlSelfRef.__VactTriggered);
        Vtb_hdm_authenticated_decrypt___024root___timing_resume(vlSelf);
        Vtb_hdm_authenticated_decrypt___024root___eval_act(vlSelf);
    }
    return (__VactExecute);
}

void Vtb_hdm_authenticated_decrypt___024root___eval_nba(Vtb_hdm_authenticated_decrypt___024root* vlSelf);

bool Vtb_hdm_authenticated_decrypt___024root___eval_phase__nba(Vtb_hdm_authenticated_decrypt___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_authenticated_decrypt__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_authenticated_decrypt___024root___eval_phase__nba\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Init
    CData/*0:0*/ __VnbaExecute;
    // Body
    __VnbaExecute = vlSelfRef.__VnbaTriggered.any();
    if (__VnbaExecute) {
        Vtb_hdm_authenticated_decrypt___024root___eval_nba(vlSelf);
        vlSelfRef.__VnbaTriggered.clear();
    }
    return (__VnbaExecute);
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_hdm_authenticated_decrypt___024root___dump_triggers__nba(Vtb_hdm_authenticated_decrypt___024root* vlSelf);
#endif  // VL_DEBUG
#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_hdm_authenticated_decrypt___024root___dump_triggers__act(Vtb_hdm_authenticated_decrypt___024root* vlSelf);
#endif  // VL_DEBUG

void Vtb_hdm_authenticated_decrypt___024root___eval(Vtb_hdm_authenticated_decrypt___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_authenticated_decrypt__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_authenticated_decrypt___024root___eval\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Init
    IData/*31:0*/ __VnbaIterCount;
    CData/*0:0*/ __VnbaContinue;
    // Body
    __VnbaIterCount = 0U;
    __VnbaContinue = 1U;
    while (__VnbaContinue) {
        if (VL_UNLIKELY((0x64U < __VnbaIterCount))) {
#ifdef VL_DEBUG
            Vtb_hdm_authenticated_decrypt___024root___dump_triggers__nba(vlSelf);
#endif
            VL_FATAL_MT("tb/tb_hdm_authenticated_decrypt.sv", 6, "", "NBA region did not converge.");
        }
        __VnbaIterCount = ((IData)(1U) + __VnbaIterCount);
        __VnbaContinue = 0U;
        vlSelfRef.__VactIterCount = 0U;
        vlSelfRef.__VactContinue = 1U;
        while (vlSelfRef.__VactContinue) {
            if (VL_UNLIKELY((0x64U < vlSelfRef.__VactIterCount))) {
#ifdef VL_DEBUG
                Vtb_hdm_authenticated_decrypt___024root___dump_triggers__act(vlSelf);
#endif
                VL_FATAL_MT("tb/tb_hdm_authenticated_decrypt.sv", 6, "", "Active region did not converge.");
            }
            vlSelfRef.__VactIterCount = ((IData)(1U) 
                                         + vlSelfRef.__VactIterCount);
            vlSelfRef.__VactContinue = 0U;
            if (Vtb_hdm_authenticated_decrypt___024root___eval_phase__act(vlSelf)) {
                vlSelfRef.__VactContinue = 1U;
            }
        }
        if (Vtb_hdm_authenticated_decrypt___024root___eval_phase__nba(vlSelf)) {
            __VnbaContinue = 1U;
        }
    }
}

#ifdef VL_DEBUG
void Vtb_hdm_authenticated_decrypt___024root___eval_debug_assertions(Vtb_hdm_authenticated_decrypt___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_authenticated_decrypt__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_authenticated_decrypt___024root___eval_debug_assertions\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
}
#endif  // VL_DEBUG
