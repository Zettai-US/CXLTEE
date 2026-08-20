// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_hdm_secure_record_translator.h for the primary calling header

#include "Vtb_hdm_secure_record_translator__pch.h"
#include "Vtb_hdm_secure_record_translator___024root.h"

extern const VlWide<16>/*511:0*/ Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0;

VL_INLINE_OPT void Vtb_hdm_secure_record_translator___024root___nba_sequent__TOP__4(Vtb_hdm_secure_record_translator___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_secure_record_translator__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_secure_record_translator___024root___nba_sequent__TOP__4\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Init
    QData/*63:0*/ __VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks__v0;
    __VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks__v0 = 0;
    SData/*8:0*/ __VdlyLsb__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks__v0;
    __VdlyLsb__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks__v0 = 0;
    CData/*5:0*/ __VdlyDim0__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks__v0;
    __VdlyDim0__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks__v0 = 0;
    QData/*63:0*/ __VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word__v8;
    __VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word__v8 = 0;
    CData/*2:0*/ __VdlyDim0__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word__v8;
    __VdlyDim0__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word__v8 = 0;
    // Body
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_cnt 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_cnt;
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__ghash_state[0U] 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__ghash_state[0U];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__ghash_state[1U] 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__ghash_state[1U];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__ghash_state[2U] 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__ghash_state[2U];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__ghash_state[3U] 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__ghash_state[3U];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__cipher_len 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__cipher_len;
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__counter[0U] 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__counter[0U];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__counter[1U] 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__counter[1U];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__counter[2U] 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__counter[2U];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__counter[3U] 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__counter[3U];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__key_expanded 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__key_expanded;
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__state 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__state;
    if (vlSelfRef.__VdlySet__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys__v0) {
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[0U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys__v0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[0U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys__v0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[0U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys__v0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[0U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys__v0[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys__v1) {
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[1U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys__v1[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[1U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys__v1[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[1U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys__v1[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[1U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys__v1[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys__v2) {
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[vlSelfRef.__VdlyDim0__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys__v2][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys__v2[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[vlSelfRef.__VdlyDim0__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys__v2][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys__v2[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[vlSelfRef.__VdlyDim0__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys__v2][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys__v2[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[vlSelfRef.__VdlyDim0__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys__v2][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys__v2[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys__v3) {
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[vlSelfRef.__VdlyDim0__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys__v3][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys__v3[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[vlSelfRef.__VdlyDim0__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys__v3][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys__v3[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[vlSelfRef.__VdlyDim0__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys__v3][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys__v3[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[vlSelfRef.__VdlyDim0__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys__v3][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys__v3[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys__v4) {
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[0U][0U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[0U][1U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[0U][2U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[0U][3U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[1U][0U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[1U][1U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[1U][2U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[1U][3U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[2U][0U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[2U][1U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[2U][2U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[2U][3U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[3U][0U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[3U][1U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[3U][2U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[3U][3U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[4U][0U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[4U][1U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[4U][2U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[4U][3U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[5U][0U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[5U][1U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[5U][2U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[5U][3U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[6U][0U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[6U][1U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[6U][2U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[6U][3U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[7U][0U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[7U][1U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[7U][2U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[7U][3U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[8U][0U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[8U][1U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[8U][2U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[8U][3U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[9U][0U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[9U][1U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[9U][2U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[9U][3U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[0xaU][0U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[0xaU][1U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[0xaU][2U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[0xaU][3U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[0xbU][0U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[0xbU][1U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[0xbU][2U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[0xbU][3U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[0xcU][0U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[0xcU][1U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[0xcU][2U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[0xcU][3U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[0xdU][0U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[0xdU][1U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[0xdU][2U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[0xdU][3U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[0xeU][0U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[0xeU][1U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[0xeU][2U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__round_keys[0xeU][3U] = 0U;
    }
    if (vlSelfRef.__VdlySet__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out__v0) {
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out[0U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out__v0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out[0U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out__v0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out[0U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out__v0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out[0U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out__v0[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out__v1) {
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out[0U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out__v1[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out[0U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out__v1[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out[0U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out__v1[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out[0U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out__v1[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out__v2) {
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out[1U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out__v2[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out[1U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out__v2[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out[1U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out__v2[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out[1U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out__v2[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out__v3) {
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out[2U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out__v3[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out[2U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out__v3[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out[2U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out__v3[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out[2U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out__v3[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out__v4) {
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out[3U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out__v4[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out[3U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out__v4[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out[3U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out__v4[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out[3U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out__v4[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out__v5) {
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out[0U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out__v5[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out[0U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out__v5[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out[0U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out__v5[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out[0U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out__v5[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out__v6) {
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out[1U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out__v6[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out[1U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out__v6[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out[1U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out__v6[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out[1U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out__v6[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out__v7) {
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out[2U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out__v7[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out[2U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out__v7[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out[2U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out__v7[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out[2U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out__v7[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out__v8) {
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out[3U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out__v8[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out[3U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out__v8[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out[3U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out__v8[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out[3U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out__v8[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v0) {
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[0U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[0U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[0U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[0U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v0[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v1) {
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[0U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v1[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[0U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v1[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[0U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v1[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[0U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v1[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v2) {
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[0U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v2[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[0U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v2[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[0U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v2[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[0U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v2[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v3) {
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[1U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v3[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[1U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v3[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[1U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v3[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[1U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v3[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v4) {
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[2U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v4[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[2U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v4[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[2U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v4[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[2U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v4[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v5) {
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[3U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v5[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[3U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v5[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[3U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v5[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[3U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v5[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v6) {
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[0U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v6[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[0U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v6[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[0U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v6[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[0U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v6[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v7) {
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[1U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v7[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[1U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v7[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[1U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v7[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[1U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v7[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v8) {
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[2U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v8[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[2U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v8[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[2U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v8[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[2U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v8[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v9) {
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[3U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v9[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[3U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v9[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[3U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v9[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[3U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v9[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v10) {
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[0U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v10[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[0U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v10[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[0U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v10[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[0U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v10[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[1U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v11[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[1U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v11[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[1U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v11[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[1U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v11[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[2U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v12[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[2U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v12[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[2U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v12[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[2U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v12[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[3U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v13[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[3U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v13[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[3U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v13[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[3U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v13[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v14) {
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[0U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v14[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[0U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v14[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[0U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v14[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[0U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v14[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v15) {
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[0U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v15[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[0U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v15[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[0U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v15[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[0U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v15[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v16) {
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[0U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v16[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[0U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v16[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[0U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v16[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[0U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v16[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state__v17) {
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out[0U][0U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out[0U][1U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out[0U][2U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out[0U][3U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out[1U][0U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out[1U][1U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out[1U][2U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out[1U][3U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out[2U][0U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out[2U][1U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out[2U][2U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out[2U][3U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out[3U][0U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out[3U][1U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out[3U][2U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_out[3U][3U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[0U][0U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[0U][1U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[0U][2U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[0U][3U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[1U][0U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[1U][1U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[1U][2U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[1U][3U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[2U][0U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[2U][1U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[2U][2U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[2U][3U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[3U][0U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[3U][1U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[3U][2U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__aes_state[3U][3U] = 0U;
    }
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__nonce_latched[0U] 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__nonce_latched[0U];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__nonce_latched[1U] 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__nonce_latched[1U];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__nonce_latched[2U] 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__nonce_latched[2U];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__aes_data_out_valid 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__aes_data_out_valid;
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_cnt 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_cnt;
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__ghash_state[0U] 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__ghash_state[0U];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__ghash_state[1U] 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__ghash_state[1U];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__ghash_state[2U] 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__ghash_state[2U];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__ghash_state[3U] 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__ghash_state[3U];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__cipher_len 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__cipher_len;
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__chunks 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__chunks;
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__counter[0U] 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__counter[0U];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__counter[1U] 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__counter[1U];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__counter[2U] 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__counter[2U];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__counter[3U] 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__counter[3U];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__aad_latched[0U] 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__aad_latched[0U];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__aad_latched[1U] 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__aad_latched[1U];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__aad_latched[2U] 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__aad_latched[2U];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__aad_latched[3U] 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__aad_latched[3U];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__aad_latched[4U] 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__aad_latched[4U];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__aad_latched[5U] 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__aad_latched[5U];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__aad_latched[6U] 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__aad_latched[6U];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__aad_latched[7U] 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__aad_latched[7U];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__aad_latched[8U] 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__aad_latched[8U];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__aad_latched[9U] 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__aad_latched[9U];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__aad_latched[0xaU] 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__aad_latched[0xaU];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__aad_latched[0xbU] 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__aad_latched[0xbU];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__aad_latched[0xcU] 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__aad_latched[0xcU];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__aad_latched[0xdU] 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__aad_latched[0xdU];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__aad_latched[0xeU] 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__aad_latched[0xeU];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__aad_latched[0xfU] 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__aad_latched[0xfU];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__aad_index 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__aad_index;
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__key_expanded 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__key_expanded;
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__crypto_chunk_index 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__crypto_chunk_index;
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__state 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__state;
    if (vlSelfRef.__VdlySet__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys__v0) {
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[0U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys__v0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[0U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys__v0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[0U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys__v0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[0U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys__v0[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys__v1) {
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[1U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys__v1[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[1U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys__v1[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[1U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys__v1[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[1U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys__v1[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys__v2) {
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[vlSelfRef.__VdlyDim0__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys__v2][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys__v2[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[vlSelfRef.__VdlyDim0__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys__v2][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys__v2[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[vlSelfRef.__VdlyDim0__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys__v2][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys__v2[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[vlSelfRef.__VdlyDim0__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys__v2][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys__v2[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys__v3) {
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[vlSelfRef.__VdlyDim0__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys__v3][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys__v3[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[vlSelfRef.__VdlyDim0__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys__v3][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys__v3[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[vlSelfRef.__VdlyDim0__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys__v3][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys__v3[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[vlSelfRef.__VdlyDim0__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys__v3][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys__v3[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys__v4) {
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[0U][0U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[0U][1U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[0U][2U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[0U][3U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[1U][0U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[1U][1U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[1U][2U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[1U][3U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[2U][0U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[2U][1U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[2U][2U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[2U][3U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[3U][0U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[3U][1U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[3U][2U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[3U][3U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[4U][0U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[4U][1U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[4U][2U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[4U][3U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[5U][0U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[5U][1U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[5U][2U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[5U][3U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[6U][0U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[6U][1U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[6U][2U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[6U][3U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[7U][0U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[7U][1U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[7U][2U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[7U][3U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[8U][0U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[8U][1U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[8U][2U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[8U][3U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[9U][0U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[9U][1U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[9U][2U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[9U][3U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[0xaU][0U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[0xaU][1U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[0xaU][2U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[0xaU][3U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[0xbU][0U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[0xbU][1U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[0xbU][2U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[0xbU][3U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[0xcU][0U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[0xcU][1U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[0xcU][2U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[0xcU][3U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[0xdU][0U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[0xdU][1U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[0xdU][2U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[0xdU][3U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[0xeU][0U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[0xeU][1U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[0xeU][2U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__round_keys[0xeU][3U] = 0U;
    }
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__state 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__state;
    if (vlSelfRef.__VdlySet__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out__v0) {
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out[0U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out__v0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out[0U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out__v0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out[0U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out__v0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out[0U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out__v0[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out__v1) {
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out[0U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out__v1[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out[0U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out__v1[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out[0U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out__v1[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out[0U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out__v1[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out__v2) {
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out[1U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out__v2[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out[1U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out__v2[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out[1U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out__v2[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out[1U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out__v2[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out__v3) {
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out[2U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out__v3[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out[2U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out__v3[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out[2U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out__v3[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out[2U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out__v3[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out__v4) {
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out[3U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out__v4[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out[3U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out__v4[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out[3U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out__v4[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out[3U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out__v4[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out__v5) {
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out[0U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out__v5[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out[0U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out__v5[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out[0U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out__v5[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out[0U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out__v5[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out__v6) {
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out[1U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out__v6[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out[1U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out__v6[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out[1U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out__v6[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out[1U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out__v6[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out__v7) {
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out[2U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out__v7[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out[2U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out__v7[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out[2U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out__v7[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out[2U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out__v7[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out__v8) {
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out[3U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out__v8[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out[3U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out__v8[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out[3U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out__v8[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out[3U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out__v8[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v0) {
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[0U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[0U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[0U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[0U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v0[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v1) {
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[0U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v1[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[0U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v1[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[0U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v1[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[0U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v1[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v2) {
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[0U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v2[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[0U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v2[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[0U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v2[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[0U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v2[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v3) {
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[1U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v3[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[1U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v3[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[1U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v3[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[1U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v3[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v4) {
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[2U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v4[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[2U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v4[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[2U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v4[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[2U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v4[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v5) {
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[3U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v5[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[3U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v5[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[3U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v5[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[3U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v5[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v6) {
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[0U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v6[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[0U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v6[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[0U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v6[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[0U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v6[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v7) {
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[1U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v7[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[1U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v7[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[1U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v7[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[1U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v7[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v8) {
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[2U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v8[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[2U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v8[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[2U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v8[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[2U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v8[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v9) {
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[3U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v9[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[3U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v9[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[3U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v9[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[3U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v9[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v10) {
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[0U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v10[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[0U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v10[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[0U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v10[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[0U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v10[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[1U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v11[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[1U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v11[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[1U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v11[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[1U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v11[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[2U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v12[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[2U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v12[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[2U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v12[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[2U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v12[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[3U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v13[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[3U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v13[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[3U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v13[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[3U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v13[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v14) {
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[0U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v14[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[0U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v14[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[0U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v14[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[0U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v14[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v15) {
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[0U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v15[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[0U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v15[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[0U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v15[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[0U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v15[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v16) {
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[0U][0U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v16[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[0U][1U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v16[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[0U][2U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v16[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[0U][3U] 
            = vlSelfRef.__VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v16[3U];
    }
    if (vlSelfRef.__VdlySet__tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state__v17) {
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out[0U][0U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out[0U][1U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out[0U][2U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out[0U][3U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out[1U][0U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out[1U][1U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out[1U][2U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out[1U][3U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out[2U][0U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out[2U][1U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out[2U][2U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out[2U][3U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out[3U][0U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out[3U][1U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out[3U][2U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_out[3U][3U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[0U][0U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[0U][1U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[0U][2U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[0U][3U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[1U][0U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[1U][1U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[1U][2U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[1U][3U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[2U][0U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[2U][1U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[2U][2U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[2U][3U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[3U][0U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[3U][1U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[3U][2U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__aes_state[3U][3U] = 0U;
    }
    if (vlSelfRef.tb_hdm_secure_record_translator__DOT__rst_n) {
        if ((8U & (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__state))) {
            if ((4U & (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__state))) {
                vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__state = 0U;
            } else if ((2U & (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__state))) {
                vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__state = 0U;
            } else if ((1U & (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__state))) {
                if (((IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_auth_valid) 
                     & (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__gate_auth_ready))) {
                    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__record_tag_latched[0U] = 0U;
                    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__record_tag_latched[1U] = 0U;
                    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__record_tag_latched[2U] = 0U;
                    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__record_tag_latched[3U] = 0U;
                    vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__state = 2U;
                }
            } else if (vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__gate_data_fire) {
                if ((7U == (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__plaintext_word_index))) {
                    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__plaintext_chunk[0U] 
                        = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0U];
                    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__plaintext_chunk[1U] 
                        = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[1U];
                    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__plaintext_chunk[2U] 
                        = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[2U];
                    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__plaintext_chunk[3U] 
                        = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[3U];
                    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__plaintext_chunk[4U] 
                        = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[4U];
                    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__plaintext_chunk[5U] 
                        = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[5U];
                    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__plaintext_chunk[6U] 
                        = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[6U];
                    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__plaintext_chunk[7U] 
                        = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[7U];
                    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__plaintext_chunk[8U] 
                        = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[8U];
                    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__plaintext_chunk[9U] 
                        = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[9U];
                    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__plaintext_chunk[0xaU] 
                        = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xaU];
                    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__plaintext_chunk[0xbU] 
                        = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xbU];
                    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__plaintext_chunk[0xcU] 
                        = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xcU];
                    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__plaintext_chunk[0xdU] 
                        = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xdU];
                    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__plaintext_chunk[0xeU] 
                        = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xeU];
                    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__plaintext_chunk[0xfU] 
                        = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xfU];
                    vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__plaintext_word_index = 0U;
                    if (((IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__decrypt_chunk_index) 
                         == (0x3fU & ((IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__record_chunks) 
                                      - (IData)(1U))))) {
                        vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__state = 9U;
                    } else {
                        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__decrypt_chunk_index 
                            = (0x3fU & ((IData)(1U) 
                                        + (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__decrypt_chunk_index)));
                        vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__state = 6U;
                    }
                } else {
                    vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__plaintext_word_index 
                        = (7U & ((IData)(1U) + (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__plaintext_word_index)));
                }
            }
        } else if ((4U & (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__state))) {
            if ((2U & (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__state))) {
                if ((1U & (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__state))) {
                    if (vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_out_valid) {
                        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__plaintext_chunk[0U] 
                            = vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_out[0U];
                        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__plaintext_chunk[1U] 
                            = vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_out[1U];
                        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__plaintext_chunk[2U] 
                            = vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_out[2U];
                        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__plaintext_chunk[3U] 
                            = vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_out[3U];
                        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__plaintext_chunk[4U] 
                            = vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_out[4U];
                        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__plaintext_chunk[5U] 
                            = vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_out[5U];
                        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__plaintext_chunk[6U] 
                            = vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_out[6U];
                        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__plaintext_chunk[7U] 
                            = vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_out[7U];
                        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__plaintext_chunk[8U] 
                            = vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_out[8U];
                        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__plaintext_chunk[9U] 
                            = vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_out[9U];
                        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__plaintext_chunk[0xaU] 
                            = vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_out[0xaU];
                        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__plaintext_chunk[0xbU] 
                            = vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_out[0xbU];
                        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__plaintext_chunk[0xcU] 
                            = vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_out[0xcU];
                        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__plaintext_chunk[0xdU] 
                            = vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_out[0xdU];
                        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__plaintext_chunk[0xeU] 
                            = vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_out[0xeU];
                        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__plaintext_chunk[0xfU] 
                            = vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_out[0xfU];
                        vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__plaintext_word_index = 0U;
                        vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__state = 8U;
                    }
                } else if (vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_fire) {
                    vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__state = 7U;
                }
            } else if ((1U & (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__state))) {
                if (vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_aad_fire) {
                    if ((3U == (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aad_index))) {
                        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__decrypt_chunk_index = 0U;
                        vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__state = 6U;
                    } else {
                        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aad_index 
                            = (7U & ((IData)(1U) + (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aad_index)));
                    }
                }
            } else if (vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_ready) {
                vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aad_index = 0U;
                vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__state = 5U;
            }
        } else if ((2U & (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__state))) {
            if ((1U & (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__state))) {
                if (vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__parser_cipher_fire) {
                    __VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks__v0 
                        = vlSelfRef.tb_hdm_secure_record_translator__DOT__in_data;
                    __VdlyLsb__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks__v0 
                        = (0x1ffU & VL_SHIFTL_III(9,32,32, 
                                                  (7U 
                                                   & (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_word_index)), 6U));
                    __VdlyDim0__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks__v0 
                        = (0x3fU & ((IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_word_index) 
                                    >> 3U));
                    vlSelfRef.__VdlySet__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks__v0 = 1U;
                    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_word_index 
                        = (0xffffU & ((IData)(1U) + (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_word_index)));
                }
                if (vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__parser_tag_fire) {
                    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__record_tag_latched[0U] 
                        = vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__captured_tag[0U];
                    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__record_tag_latched[1U] 
                        = vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__captured_tag[1U];
                    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__record_tag_latched[2U] 
                        = vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__captured_tag[2U];
                    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__record_tag_latched[3U] 
                        = vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__captured_tag[3U];
                    vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__state = 4U;
                }
            } else {
                vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_word_index = 0U;
                vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__decrypt_chunk_index = 0U;
                vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aad_index = 0U;
                vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__plaintext_word_index = 0U;
                if (vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__parser_record_fire) {
                    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__record_aad_latched[0U] 
                        = (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word
                                  [0U]);
                    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__record_aad_latched[1U] 
                        = (IData)((vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word
                                   [0U] >> 0x20U));
                    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__record_aad_latched[2U] 
                        = (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word
                                  [1U]);
                    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__record_aad_latched[3U] 
                        = (IData)((vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word
                                   [1U] >> 0x20U));
                    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__record_aad_latched[4U] 
                        = (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word
                                  [2U]);
                    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__record_aad_latched[5U] 
                        = (IData)((vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word
                                   [2U] >> 0x20U));
                    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__record_aad_latched[6U] 
                        = (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word
                                  [3U]);
                    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__record_aad_latched[7U] 
                        = (IData)((vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word
                                   [3U] >> 0x20U));
                    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__record_aad_latched[8U] 
                        = (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word
                                  [4U]);
                    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__record_aad_latched[9U] 
                        = (IData)((vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word
                                   [4U] >> 0x20U));
                    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__record_aad_latched[0xaU] 
                        = (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word
                                  [5U]);
                    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__record_aad_latched[0xbU] 
                        = (IData)((vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word
                                   [5U] >> 0x20U));
                    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__record_aad_latched[0xcU] 
                        = (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word
                                  [6U]);
                    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__record_aad_latched[0xdU] 
                        = (IData)((vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word
                                   [6U] >> 0x20U));
                    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__record_aad_latched[0xeU] 
                        = (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word
                                  [7U]);
                    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__record_aad_latched[0xfU] 
                        = (IData)((vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word
                                   [7U] >> 0x20U));
                    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__record_nonce_latched[0U] 
                        = vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__parser_nonce[0U];
                    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__record_nonce_latched[1U] 
                        = vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__parser_nonce[1U];
                    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__record_nonce_latched[2U] 
                        = vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__parser_nonce[2U];
                    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__record_chunks 
                        = (0xffffU & VL_SHIFTR_III(16,16,32, 
                                                   (0xffffU 
                                                    & (IData)(
                                                              vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word
                                                              [4U])), 6U));
                    vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__state = 3U;
                }
            }
        } else if ((1U & (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__state))) {
            if (vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_ready) {
                vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__state = 2U;
            }
        } else if (vlSelfRef.tb_hdm_secure_record_translator__DOT__keys_valid) {
            vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__state = 1U;
        }
        if (vlSelfRef.tb_hdm_secure_record_translator__DOT__clear_error) {
            vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__state = 0U;
            vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_index = 0U;
            vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__cipher_words_remaining = 0U;
            vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__captured_tag[0U] = 0U;
            vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__captured_tag[1U] = 0U;
            vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__captured_tag[2U] = 0U;
            vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__captured_tag[3U] = 0U;
            vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__parser_errors = 0U;
            vlSelfRef.__VdlySet__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word__v0 = 1U;
        } else if ((4U & (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__state))) {
            if ((2U & (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__state))) {
                if ((1U & (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__state))) {
                    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__parser_errors 
                        = (4U | (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__parser_errors));
                    vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__state = 6U;
                } else {
                    vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__state = 6U;
                }
            } else if ((1U & (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__state))) {
                if (vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__parser_tag_fire) {
                    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__captured_tag[0U] = 0U;
                    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__captured_tag[1U] = 0U;
                    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__captured_tag[2U] = 0U;
                    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__captured_tag[3U] = 0U;
                    vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__state = 0U;
                }
            } else if (vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__in_fire) {
                vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__captured_tag[2U] 
                    = (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__in_data);
                vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__captured_tag[3U] 
                    = (IData)((vlSelfRef.tb_hdm_secure_record_translator__DOT__in_data 
                               >> 0x20U));
                vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__state = 5U;
            }
        } else if ((2U & (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__state))) {
            if ((1U & (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__state))) {
                if (vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__in_fire) {
                    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__captured_tag[0U] 
                        = (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__in_data);
                    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__captured_tag[1U] 
                        = (IData)((vlSelfRef.tb_hdm_secure_record_translator__DOT__in_data 
                                   >> 0x20U));
                    vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__state = 4U;
                }
            } else if (vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__parser_cipher_fire) {
                if ((1U == (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__cipher_words_remaining))) {
                    vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__cipher_words_remaining = 0U;
                    vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__state = 3U;
                } else {
                    vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__cipher_words_remaining 
                        = (0xffffU & ((IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__cipher_words_remaining) 
                                      - (IData)(1U)));
                }
            }
        } else if ((1U & (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__state))) {
            if (vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__parser_record_fire) {
                vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__state = 2U;
            }
        } else if (vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__in_fire) {
            __VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word__v8 
                = vlSelfRef.tb_hdm_secure_record_translator__DOT__in_data;
            __VdlyDim0__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word__v8 
                = vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_index;
            vlSelfRef.__VdlySet__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word__v8 = 1U;
            if ((7U == (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_index))) {
                vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_index = 0U;
                if ((1U & (((~ (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_fields_valid)) 
                            | (0ULL != vlSelfRef.tb_hdm_secure_record_translator__DOT__in_data)) 
                           | (~ (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__length_valid))))) {
                    if ((1U & ((~ (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_fields_valid)) 
                               | (0ULL != vlSelfRef.tb_hdm_secure_record_translator__DOT__in_data)))) {
                        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__parser_errors 
                            = (1U | (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__parser_errors));
                    }
                    vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__state = 6U;
                    if ((1U & (~ (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__length_valid)))) {
                        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__parser_errors 
                            = (2U | (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__parser_errors));
                    }
                } else {
                    vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__cipher_words_remaining 
                        = (0xffffU & (IData)((vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word
                                              [4U] 
                                              >> 3U)));
                    vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__state = 1U;
                }
            } else {
                vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_index 
                    = (7U & ((IData)(1U) + (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_index)));
            }
        }
    } else {
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_word_index = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__decrypt_chunk_index = 0U;
        vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__state = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__plaintext_chunk[0U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__plaintext_chunk[1U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__plaintext_chunk[2U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__plaintext_chunk[3U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__plaintext_chunk[4U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[4U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__plaintext_chunk[5U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[5U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__plaintext_chunk[6U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[6U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__plaintext_chunk[7U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[7U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__plaintext_chunk[8U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[8U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__plaintext_chunk[9U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[9U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__plaintext_chunk[0xaU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__plaintext_chunk[0xbU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__plaintext_chunk[0xcU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__plaintext_chunk[0xdU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__plaintext_chunk[0xeU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__plaintext_chunk[0xfU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xfU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__record_aad_latched[0U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__record_aad_latched[1U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__record_aad_latched[2U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__record_aad_latched[3U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__record_aad_latched[4U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[4U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__record_aad_latched[5U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[5U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__record_aad_latched[6U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[6U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__record_aad_latched[7U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[7U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__record_aad_latched[8U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[8U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__record_aad_latched[9U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[9U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__record_aad_latched[0xaU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__record_aad_latched[0xbU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__record_aad_latched[0xcU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__record_aad_latched[0xdU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__record_aad_latched[0xeU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__record_aad_latched[0xfU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xfU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__record_tag_latched[0U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__record_tag_latched[1U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__record_tag_latched[2U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__record_tag_latched[3U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__record_nonce_latched[0U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__record_nonce_latched[1U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__record_nonce_latched[2U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__record_chunks = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aad_index = 0U;
        vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__plaintext_word_index = 0U;
        vlSelfRef.__VdlySet__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks__v1 = 1U;
        vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__state = 0U;
        vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_index = 0U;
        vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__cipher_words_remaining = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__captured_tag[0U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__captured_tag[1U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__captured_tag[2U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__captured_tag[3U] = 0U;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__parser_errors = 0U;
        vlSelfRef.__VdlySet__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word__v9 = 1U;
    }
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT____Vcellinp__u_k2_encrypt__data_in[0U] 
        = vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__plaintext_chunks
        [vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__crypto_chunk_index][0U];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT____Vcellinp__u_k2_encrypt__data_in[1U] 
        = vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__plaintext_chunks
        [vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__crypto_chunk_index][1U];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT____Vcellinp__u_k2_encrypt__data_in[2U] 
        = vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__plaintext_chunks
        [vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__crypto_chunk_index][2U];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT____Vcellinp__u_k2_encrypt__data_in[3U] 
        = vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__plaintext_chunks
        [vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__crypto_chunk_index][3U];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT____Vcellinp__u_k2_encrypt__data_in[4U] 
        = vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__plaintext_chunks
        [vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__crypto_chunk_index][4U];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT____Vcellinp__u_k2_encrypt__data_in[5U] 
        = vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__plaintext_chunks
        [vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__crypto_chunk_index][5U];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT____Vcellinp__u_k2_encrypt__data_in[6U] 
        = vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__plaintext_chunks
        [vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__crypto_chunk_index][6U];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT____Vcellinp__u_k2_encrypt__data_in[7U] 
        = vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__plaintext_chunks
        [vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__crypto_chunk_index][7U];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT____Vcellinp__u_k2_encrypt__data_in[8U] 
        = vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__plaintext_chunks
        [vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__crypto_chunk_index][8U];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT____Vcellinp__u_k2_encrypt__data_in[9U] 
        = vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__plaintext_chunks
        [vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__crypto_chunk_index][9U];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT____Vcellinp__u_k2_encrypt__data_in[0xaU] 
        = vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__plaintext_chunks
        [vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__crypto_chunk_index][0xaU];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT____Vcellinp__u_k2_encrypt__data_in[0xbU] 
        = vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__plaintext_chunks
        [vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__crypto_chunk_index][0xbU];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT____Vcellinp__u_k2_encrypt__data_in[0xcU] 
        = vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__plaintext_chunks
        [vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__crypto_chunk_index][0xcU];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT____Vcellinp__u_k2_encrypt__data_in[0xdU] 
        = vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__plaintext_chunks
        [vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__crypto_chunk_index][0xdU];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT____Vcellinp__u_k2_encrypt__data_in[0xeU] 
        = vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__plaintext_chunks
        [vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__crypto_chunk_index][0xeU];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT____Vcellinp__u_k2_encrypt__data_in[0xfU] 
        = vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__plaintext_chunks
        [vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__crypto_chunk_index][0xfU];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__encrypt_record_ready 
        = ((2U == (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__state)) 
           & ((0U != (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__state)) 
              & (1U != (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__state))));
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__data_fire 
        = ((3U == (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_release_gate__DOT__state)) 
           & (3U == (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__state)));
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__aes_aad_fire 
        = ((5U == (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__state)) 
           & (3U == (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__state)));
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__aes_data_fire 
        = ((6U == (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__state)) 
           & (4U == (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__u_k2_encrypt__DOT__state)));
    vlSelfRef.tb_hdm_secure_record_translator__DOT__out_valid 
        = ((9U == (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__state)) 
           | ((0xaU == (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__state)) 
              | ((0xbU == (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__state)) 
                 | (0xcU == (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_encrypt__DOT__state)))));
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_out[0U] 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_out[0U];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_out[1U] 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_out[1U];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_out[2U] 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_out[2U];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_out[3U] 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_out[3U];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_out[4U] 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_out[4U];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_out[5U] 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_out[5U];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_out[6U] 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_out[6U];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_out[7U] 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_out[7U];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_out[8U] 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_out[8U];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_out[9U] 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_out[9U];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_out[0xaU] 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_out[0xaU];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_out[0xbU] 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_out[0xbU];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_out[0xcU] 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_out[0xcU];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_out[0xdU] 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_out[0xdU];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_out[0xeU] 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_out[0xeU];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_out[0xfU] 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_out[0xfU];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_ready 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_ready;
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_out_valid 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_out_valid;
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_auth_valid 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_auth_valid;
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__gate_auth_ready 
        = ((2U == (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_release_gate__DOT__state)) 
           | (5U == (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_release_gate__DOT__state)));
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__plaintext_word_index 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__plaintext_word_index;
    if (vlSelfRef.__VdlySet__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks__v0) {
        VL_ASSIGNSEL_WQ(512,64,(IData)(__VdlyLsb__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks__v0), 
                        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks
                        [__VdlyDim0__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks__v0], __VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks__v0);
    }
    if (vlSelfRef.__VdlySet__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks__v1) {
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0U][0U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0U][1U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0U][2U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0U][3U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0U][4U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[4U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0U][5U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[5U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0U][6U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[6U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0U][7U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[7U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0U][8U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[8U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0U][9U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[9U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0U][0xaU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0U][0xbU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0U][0xcU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0U][0xdU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0U][0xeU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0U][0xfU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xfU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[1U][0U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[1U][1U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[1U][2U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[1U][3U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[1U][4U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[4U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[1U][5U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[5U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[1U][6U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[6U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[1U][7U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[7U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[1U][8U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[8U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[1U][9U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[9U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[1U][0xaU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[1U][0xbU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[1U][0xcU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[1U][0xdU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[1U][0xeU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[1U][0xfU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xfU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[2U][0U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[2U][1U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[2U][2U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[2U][3U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[2U][4U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[4U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[2U][5U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[5U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[2U][6U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[6U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[2U][7U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[7U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[2U][8U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[8U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[2U][9U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[9U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[2U][0xaU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[2U][0xbU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[2U][0xcU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[2U][0xdU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[2U][0xeU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[2U][0xfU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xfU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[3U][0U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[3U][1U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[3U][2U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[3U][3U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[3U][4U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[4U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[3U][5U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[5U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[3U][6U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[6U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[3U][7U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[7U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[3U][8U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[8U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[3U][9U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[9U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[3U][0xaU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[3U][0xbU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[3U][0xcU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[3U][0xdU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[3U][0xeU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[3U][0xfU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xfU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[4U][0U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[4U][1U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[4U][2U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[4U][3U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[4U][4U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[4U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[4U][5U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[5U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[4U][6U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[6U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[4U][7U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[7U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[4U][8U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[8U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[4U][9U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[9U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[4U][0xaU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[4U][0xbU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[4U][0xcU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[4U][0xdU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[4U][0xeU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[4U][0xfU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xfU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[5U][0U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[5U][1U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[5U][2U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[5U][3U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[5U][4U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[4U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[5U][5U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[5U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[5U][6U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[6U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[5U][7U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[7U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[5U][8U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[8U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[5U][9U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[9U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[5U][0xaU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[5U][0xbU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[5U][0xcU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[5U][0xdU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[5U][0xeU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[5U][0xfU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xfU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[6U][0U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[6U][1U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[6U][2U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[6U][3U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[6U][4U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[4U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[6U][5U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[5U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[6U][6U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[6U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[6U][7U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[7U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[6U][8U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[8U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[6U][9U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[9U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[6U][0xaU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[6U][0xbU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[6U][0xcU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[6U][0xdU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[6U][0xeU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[6U][0xfU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xfU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[7U][0U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[7U][1U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[7U][2U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[7U][3U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[7U][4U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[4U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[7U][5U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[5U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[7U][6U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[6U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[7U][7U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[7U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[7U][8U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[8U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[7U][9U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[9U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[7U][0xaU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[7U][0xbU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[7U][0xcU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[7U][0xdU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[7U][0xeU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[7U][0xfU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xfU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[8U][0U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[8U][1U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[8U][2U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[8U][3U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[8U][4U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[4U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[8U][5U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[5U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[8U][6U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[6U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[8U][7U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[7U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[8U][8U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[8U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[8U][9U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[9U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[8U][0xaU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[8U][0xbU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[8U][0xcU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[8U][0xdU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[8U][0xeU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[8U][0xfU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xfU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[9U][0U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[9U][1U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[9U][2U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[9U][3U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[9U][4U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[4U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[9U][5U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[5U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[9U][6U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[6U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[9U][7U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[7U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[9U][8U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[8U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[9U][9U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[9U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[9U][0xaU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[9U][0xbU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[9U][0xcU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[9U][0xdU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[9U][0xeU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[9U][0xfU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xfU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xaU][0U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xaU][1U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xaU][2U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xaU][3U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xaU][4U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[4U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xaU][5U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[5U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xaU][6U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[6U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xaU][7U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[7U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xaU][8U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[8U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xaU][9U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[9U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xaU][0xaU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xaU][0xbU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xaU][0xcU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xaU][0xdU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xaU][0xeU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xaU][0xfU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xfU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xbU][0U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xbU][1U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xbU][2U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xbU][3U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xbU][4U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[4U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xbU][5U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[5U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xbU][6U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[6U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xbU][7U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[7U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xbU][8U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[8U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xbU][9U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[9U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xbU][0xaU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xbU][0xbU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xbU][0xcU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xbU][0xdU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xbU][0xeU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xbU][0xfU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xfU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xcU][0U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xcU][1U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xcU][2U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xcU][3U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xcU][4U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[4U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xcU][5U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[5U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xcU][6U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[6U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xcU][7U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[7U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xcU][8U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[8U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xcU][9U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[9U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xcU][0xaU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xcU][0xbU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xcU][0xcU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xcU][0xdU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xcU][0xeU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xcU][0xfU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xfU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xdU][0U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xdU][1U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xdU][2U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xdU][3U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xdU][4U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[4U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xdU][5U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[5U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xdU][6U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[6U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xdU][7U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[7U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xdU][8U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[8U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xdU][9U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[9U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xdU][0xaU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xdU][0xbU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xdU][0xcU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xdU][0xdU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xdU][0xeU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xdU][0xfU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xfU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xeU][0U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xeU][1U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xeU][2U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xeU][3U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xeU][4U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[4U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xeU][5U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[5U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xeU][6U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[6U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xeU][7U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[7U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xeU][8U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[8U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xeU][9U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[9U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xeU][0xaU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xeU][0xbU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xeU][0xcU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xeU][0xdU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xeU][0xeU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xeU][0xfU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xfU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xfU][0U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xfU][1U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xfU][2U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xfU][3U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xfU][4U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[4U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xfU][5U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[5U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xfU][6U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[6U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xfU][7U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[7U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xfU][8U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[8U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xfU][9U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[9U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xfU][0xaU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xfU][0xbU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xfU][0xcU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xfU][0xdU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xfU][0xeU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0xfU][0xfU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xfU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x10U][0U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x10U][1U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x10U][2U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x10U][3U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x10U][4U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[4U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x10U][5U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[5U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x10U][6U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[6U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x10U][7U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[7U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x10U][8U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[8U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x10U][9U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[9U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x10U][0xaU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x10U][0xbU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x10U][0xcU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x10U][0xdU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x10U][0xeU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x10U][0xfU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xfU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x11U][0U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x11U][1U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x11U][2U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x11U][3U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x11U][4U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[4U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x11U][5U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[5U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x11U][6U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[6U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x11U][7U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[7U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x11U][8U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[8U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x11U][9U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[9U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x11U][0xaU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x11U][0xbU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x11U][0xcU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x11U][0xdU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x11U][0xeU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x11U][0xfU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xfU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x12U][0U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x12U][1U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x12U][2U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x12U][3U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x12U][4U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[4U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x12U][5U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[5U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x12U][6U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[6U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x12U][7U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[7U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x12U][8U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[8U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x12U][9U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[9U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x12U][0xaU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x12U][0xbU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x12U][0xcU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x12U][0xdU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x12U][0xeU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x12U][0xfU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xfU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x13U][0U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x13U][1U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x13U][2U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x13U][3U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x13U][4U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[4U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x13U][5U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[5U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x13U][6U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[6U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x13U][7U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[7U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x13U][8U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[8U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x13U][9U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[9U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x13U][0xaU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x13U][0xbU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x13U][0xcU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x13U][0xdU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x13U][0xeU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x13U][0xfU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xfU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x14U][0U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x14U][1U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x14U][2U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x14U][3U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x14U][4U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[4U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x14U][5U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[5U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x14U][6U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[6U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x14U][7U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[7U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x14U][8U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[8U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x14U][9U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[9U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x14U][0xaU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x14U][0xbU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x14U][0xcU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x14U][0xdU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x14U][0xeU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x14U][0xfU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xfU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x15U][0U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x15U][1U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x15U][2U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x15U][3U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x15U][4U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[4U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x15U][5U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[5U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x15U][6U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[6U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x15U][7U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[7U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x15U][8U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[8U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x15U][9U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[9U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x15U][0xaU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x15U][0xbU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x15U][0xcU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x15U][0xdU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x15U][0xeU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x15U][0xfU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xfU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x16U][0U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x16U][1U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x16U][2U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x16U][3U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x16U][4U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[4U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x16U][5U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[5U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x16U][6U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[6U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x16U][7U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[7U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x16U][8U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[8U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x16U][9U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[9U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x16U][0xaU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x16U][0xbU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x16U][0xcU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x16U][0xdU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x16U][0xeU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x16U][0xfU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xfU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x17U][0U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x17U][1U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x17U][2U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x17U][3U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x17U][4U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[4U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x17U][5U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[5U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x17U][6U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[6U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x17U][7U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[7U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x17U][8U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[8U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x17U][9U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[9U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x17U][0xaU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x17U][0xbU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x17U][0xcU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x17U][0xdU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x17U][0xeU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x17U][0xfU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xfU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x18U][0U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x18U][1U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x18U][2U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x18U][3U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x18U][4U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[4U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x18U][5U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[5U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x18U][6U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[6U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x18U][7U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[7U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x18U][8U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[8U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x18U][9U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[9U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x18U][0xaU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x18U][0xbU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x18U][0xcU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x18U][0xdU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x18U][0xeU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x18U][0xfU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xfU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x19U][0U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x19U][1U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x19U][2U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x19U][3U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x19U][4U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[4U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x19U][5U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[5U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x19U][6U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[6U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x19U][7U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[7U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x19U][8U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[8U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x19U][9U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[9U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x19U][0xaU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x19U][0xbU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x19U][0xcU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x19U][0xdU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x19U][0xeU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x19U][0xfU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xfU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1aU][0U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1aU][1U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1aU][2U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1aU][3U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1aU][4U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[4U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1aU][5U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[5U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1aU][6U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[6U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1aU][7U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[7U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1aU][8U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[8U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1aU][9U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[9U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1aU][0xaU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1aU][0xbU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1aU][0xcU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1aU][0xdU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1aU][0xeU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1aU][0xfU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xfU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1bU][0U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1bU][1U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1bU][2U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1bU][3U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1bU][4U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[4U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1bU][5U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[5U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1bU][6U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[6U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1bU][7U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[7U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1bU][8U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[8U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1bU][9U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[9U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1bU][0xaU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1bU][0xbU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1bU][0xcU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1bU][0xdU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1bU][0xeU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1bU][0xfU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xfU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1cU][0U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1cU][1U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1cU][2U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1cU][3U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1cU][4U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[4U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1cU][5U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[5U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1cU][6U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[6U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1cU][7U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[7U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1cU][8U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[8U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1cU][9U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[9U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1cU][0xaU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1cU][0xbU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1cU][0xcU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1cU][0xdU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1cU][0xeU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1cU][0xfU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xfU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1dU][0U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1dU][1U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1dU][2U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1dU][3U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1dU][4U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[4U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1dU][5U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[5U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1dU][6U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[6U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1dU][7U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[7U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1dU][8U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[8U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1dU][9U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[9U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1dU][0xaU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1dU][0xbU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1dU][0xcU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1dU][0xdU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1dU][0xeU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1dU][0xfU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xfU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1eU][0U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1eU][1U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1eU][2U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1eU][3U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1eU][4U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[4U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1eU][5U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[5U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1eU][6U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[6U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1eU][7U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[7U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1eU][8U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[8U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1eU][9U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[9U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1eU][0xaU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1eU][0xbU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1eU][0xcU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1eU][0xdU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1eU][0xeU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1eU][0xfU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xfU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1fU][0U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1fU][1U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1fU][2U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1fU][3U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1fU][4U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[4U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1fU][5U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[5U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1fU][6U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[6U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1fU][7U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[7U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1fU][8U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[8U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1fU][9U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[9U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1fU][0xaU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1fU][0xbU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1fU][0xcU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1fU][0xdU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1fU][0xeU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x1fU][0xfU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xfU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x20U][0U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x20U][1U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x20U][2U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x20U][3U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x20U][4U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[4U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x20U][5U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[5U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x20U][6U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[6U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x20U][7U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[7U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x20U][8U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[8U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x20U][9U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[9U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x20U][0xaU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x20U][0xbU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x20U][0xcU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x20U][0xdU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x20U][0xeU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x20U][0xfU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xfU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x21U][0U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x21U][1U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x21U][2U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x21U][3U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x21U][4U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[4U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x21U][5U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[5U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x21U][6U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[6U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x21U][7U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[7U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x21U][8U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[8U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x21U][9U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[9U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x21U][0xaU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x21U][0xbU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x21U][0xcU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x21U][0xdU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x21U][0xeU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x21U][0xfU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xfU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x22U][0U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x22U][1U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x22U][2U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x22U][3U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x22U][4U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[4U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x22U][5U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[5U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x22U][6U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[6U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x22U][7U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[7U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x22U][8U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[8U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x22U][9U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[9U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x22U][0xaU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x22U][0xbU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x22U][0xcU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x22U][0xdU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x22U][0xeU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x22U][0xfU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xfU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x23U][0U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x23U][1U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x23U][2U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x23U][3U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x23U][4U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[4U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x23U][5U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[5U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x23U][6U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[6U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x23U][7U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[7U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x23U][8U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[8U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x23U][9U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[9U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x23U][0xaU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x23U][0xbU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x23U][0xcU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x23U][0xdU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x23U][0xeU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x23U][0xfU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xfU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x24U][0U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x24U][1U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x24U][2U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x24U][3U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x24U][4U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[4U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x24U][5U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[5U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x24U][6U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[6U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x24U][7U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[7U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x24U][8U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[8U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x24U][9U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[9U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x24U][0xaU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x24U][0xbU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x24U][0xcU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x24U][0xdU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x24U][0xeU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x24U][0xfU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xfU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x25U][0U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x25U][1U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x25U][2U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x25U][3U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x25U][4U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[4U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x25U][5U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[5U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x25U][6U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[6U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x25U][7U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[7U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x25U][8U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[8U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x25U][9U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[9U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x25U][0xaU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x25U][0xbU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x25U][0xcU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x25U][0xdU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x25U][0xeU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x25U][0xfU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xfU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x26U][0U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x26U][1U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x26U][2U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x26U][3U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x26U][4U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[4U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x26U][5U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[5U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x26U][6U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[6U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x26U][7U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[7U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x26U][8U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[8U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x26U][9U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[9U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x26U][0xaU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x26U][0xbU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x26U][0xcU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x26U][0xdU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x26U][0xeU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x26U][0xfU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xfU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x27U][0U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x27U][1U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x27U][2U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x27U][3U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x27U][4U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[4U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x27U][5U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[5U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x27U][6U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[6U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x27U][7U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[7U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x27U][8U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[8U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x27U][9U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[9U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x27U][0xaU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x27U][0xbU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x27U][0xcU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x27U][0xdU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x27U][0xeU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x27U][0xfU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xfU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x28U][0U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x28U][1U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x28U][2U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x28U][3U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x28U][4U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[4U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x28U][5U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[5U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x28U][6U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[6U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x28U][7U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[7U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x28U][8U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[8U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x28U][9U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[9U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x28U][0xaU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x28U][0xbU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x28U][0xcU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x28U][0xdU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x28U][0xeU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x28U][0xfU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xfU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x29U][0U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x29U][1U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x29U][2U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x29U][3U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x29U][4U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[4U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x29U][5U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[5U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x29U][6U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[6U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x29U][7U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[7U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x29U][8U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[8U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x29U][9U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[9U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x29U][0xaU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x29U][0xbU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x29U][0xcU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x29U][0xdU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x29U][0xeU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x29U][0xfU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xfU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2aU][0U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2aU][1U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2aU][2U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2aU][3U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2aU][4U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[4U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2aU][5U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[5U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2aU][6U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[6U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2aU][7U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[7U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2aU][8U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[8U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2aU][9U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[9U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2aU][0xaU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2aU][0xbU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2aU][0xcU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2aU][0xdU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2aU][0xeU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2aU][0xfU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xfU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2bU][0U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2bU][1U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2bU][2U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2bU][3U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2bU][4U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[4U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2bU][5U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[5U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2bU][6U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[6U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2bU][7U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[7U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2bU][8U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[8U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2bU][9U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[9U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2bU][0xaU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2bU][0xbU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2bU][0xcU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2bU][0xdU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2bU][0xeU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2bU][0xfU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xfU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2cU][0U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2cU][1U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2cU][2U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2cU][3U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2cU][4U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[4U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2cU][5U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[5U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2cU][6U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[6U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2cU][7U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[7U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2cU][8U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[8U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2cU][9U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[9U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2cU][0xaU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2cU][0xbU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2cU][0xcU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2cU][0xdU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2cU][0xeU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2cU][0xfU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xfU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2dU][0U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2dU][1U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2dU][2U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2dU][3U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2dU][4U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[4U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2dU][5U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[5U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2dU][6U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[6U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2dU][7U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[7U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2dU][8U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[8U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2dU][9U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[9U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2dU][0xaU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2dU][0xbU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2dU][0xcU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2dU][0xdU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2dU][0xeU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2dU][0xfU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xfU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2eU][0U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2eU][1U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2eU][2U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2eU][3U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2eU][4U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[4U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2eU][5U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[5U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2eU][6U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[6U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2eU][7U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[7U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2eU][8U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[8U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2eU][9U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[9U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2eU][0xaU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2eU][0xbU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2eU][0xcU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2eU][0xdU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2eU][0xeU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2eU][0xfU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xfU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2fU][0U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2fU][1U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2fU][2U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2fU][3U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2fU][4U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[4U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2fU][5U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[5U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2fU][6U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[6U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2fU][7U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[7U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2fU][8U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[8U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2fU][9U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[9U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2fU][0xaU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2fU][0xbU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2fU][0xcU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2fU][0xdU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2fU][0xeU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x2fU][0xfU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xfU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x30U][0U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x30U][1U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x30U][2U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x30U][3U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x30U][4U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[4U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x30U][5U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[5U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x30U][6U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[6U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x30U][7U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[7U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x30U][8U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[8U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x30U][9U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[9U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x30U][0xaU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x30U][0xbU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x30U][0xcU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x30U][0xdU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x30U][0xeU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x30U][0xfU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xfU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x31U][0U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x31U][1U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x31U][2U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x31U][3U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x31U][4U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[4U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x31U][5U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[5U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x31U][6U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[6U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x31U][7U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[7U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x31U][8U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[8U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x31U][9U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[9U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x31U][0xaU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x31U][0xbU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x31U][0xcU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x31U][0xdU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x31U][0xeU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x31U][0xfU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xfU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x32U][0U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x32U][1U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x32U][2U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x32U][3U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x32U][4U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[4U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x32U][5U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[5U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x32U][6U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[6U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x32U][7U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[7U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x32U][8U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[8U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x32U][9U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[9U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x32U][0xaU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x32U][0xbU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x32U][0xcU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x32U][0xdU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x32U][0xeU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x32U][0xfU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xfU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x33U][0U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x33U][1U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x33U][2U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x33U][3U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x33U][4U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[4U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x33U][5U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[5U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x33U][6U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[6U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x33U][7U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[7U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x33U][8U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[8U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x33U][9U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[9U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x33U][0xaU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x33U][0xbU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x33U][0xcU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x33U][0xdU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x33U][0xeU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x33U][0xfU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xfU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x34U][0U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x34U][1U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x34U][2U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x34U][3U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x34U][4U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[4U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x34U][5U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[5U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x34U][6U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[6U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x34U][7U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[7U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x34U][8U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[8U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x34U][9U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[9U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x34U][0xaU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x34U][0xbU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x34U][0xcU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x34U][0xdU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x34U][0xeU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x34U][0xfU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xfU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x35U][0U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x35U][1U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x35U][2U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x35U][3U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x35U][4U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[4U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x35U][5U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[5U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x35U][6U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[6U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x35U][7U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[7U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x35U][8U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[8U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x35U][9U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[9U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x35U][0xaU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x35U][0xbU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x35U][0xcU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x35U][0xdU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x35U][0xeU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x35U][0xfU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xfU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x36U][0U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x36U][1U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x36U][2U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x36U][3U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x36U][4U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[4U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x36U][5U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[5U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x36U][6U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[6U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x36U][7U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[7U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x36U][8U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[8U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x36U][9U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[9U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x36U][0xaU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x36U][0xbU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x36U][0xcU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x36U][0xdU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x36U][0xeU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x36U][0xfU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xfU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x37U][0U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x37U][1U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x37U][2U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x37U][3U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x37U][4U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[4U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x37U][5U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[5U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x37U][6U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[6U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x37U][7U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[7U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x37U][8U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[8U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x37U][9U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[9U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x37U][0xaU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x37U][0xbU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x37U][0xcU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x37U][0xdU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x37U][0xeU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x37U][0xfU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xfU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x38U][0U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x38U][1U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x38U][2U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x38U][3U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x38U][4U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[4U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x38U][5U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[5U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x38U][6U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[6U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x38U][7U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[7U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x38U][8U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[8U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x38U][9U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[9U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x38U][0xaU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x38U][0xbU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x38U][0xcU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x38U][0xdU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x38U][0xeU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x38U][0xfU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xfU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x39U][0U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x39U][1U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x39U][2U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x39U][3U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x39U][4U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[4U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x39U][5U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[5U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x39U][6U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[6U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x39U][7U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[7U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x39U][8U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[8U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x39U][9U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[9U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x39U][0xaU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x39U][0xbU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x39U][0xcU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x39U][0xdU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x39U][0xeU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x39U][0xfU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xfU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3aU][0U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3aU][1U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3aU][2U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3aU][3U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3aU][4U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[4U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3aU][5U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[5U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3aU][6U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[6U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3aU][7U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[7U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3aU][8U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[8U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3aU][9U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[9U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3aU][0xaU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3aU][0xbU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3aU][0xcU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3aU][0xdU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3aU][0xeU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3aU][0xfU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xfU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3bU][0U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3bU][1U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3bU][2U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3bU][3U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3bU][4U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[4U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3bU][5U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[5U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3bU][6U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[6U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3bU][7U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[7U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3bU][8U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[8U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3bU][9U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[9U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3bU][0xaU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3bU][0xbU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3bU][0xcU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3bU][0xdU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3bU][0xeU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3bU][0xfU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xfU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3cU][0U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3cU][1U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3cU][2U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3cU][3U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3cU][4U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[4U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3cU][5U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[5U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3cU][6U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[6U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3cU][7U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[7U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3cU][8U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[8U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3cU][9U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[9U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3cU][0xaU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3cU][0xbU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3cU][0xcU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3cU][0xdU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3cU][0xeU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3cU][0xfU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xfU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3dU][0U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3dU][1U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3dU][2U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3dU][3U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3dU][4U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[4U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3dU][5U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[5U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3dU][6U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[6U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3dU][7U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[7U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3dU][8U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[8U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3dU][9U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[9U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3dU][0xaU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3dU][0xbU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3dU][0xcU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3dU][0xdU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3dU][0xeU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3dU][0xfU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xfU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3eU][0U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3eU][1U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3eU][2U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3eU][3U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3eU][4U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[4U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3eU][5U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[5U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3eU][6U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[6U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3eU][7U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[7U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3eU][8U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[8U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3eU][9U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[9U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3eU][0xaU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3eU][0xbU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3eU][0xcU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3eU][0xdU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3eU][0xeU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3eU][0xfU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xfU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3fU][0U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3fU][1U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[1U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3fU][2U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[2U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3fU][3U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[3U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3fU][4U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[4U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3fU][5U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[5U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3fU][6U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[6U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3fU][7U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[7U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3fU][8U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[8U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3fU][9U] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[9U];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3fU][0xaU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3fU][0xbU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3fU][0xcU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3fU][0xdU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3fU][0xeU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks[0x3fU][0xfU] 
            = Vtb_hdm_secure_record_translator__ConstPool__CONST_h93e1b771_0[0xfU];
    }
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__state 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__state;
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_in[0U] 
        = vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks
        [vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__decrypt_chunk_index][0U];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_in[1U] 
        = vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks
        [vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__decrypt_chunk_index][1U];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_in[2U] 
        = vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks
        [vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__decrypt_chunk_index][2U];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_in[3U] 
        = vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks
        [vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__decrypt_chunk_index][3U];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_in[4U] 
        = vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks
        [vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__decrypt_chunk_index][4U];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_in[5U] 
        = vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks
        [vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__decrypt_chunk_index][5U];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_in[6U] 
        = vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks
        [vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__decrypt_chunk_index][6U];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_in[7U] 
        = vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks
        [vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__decrypt_chunk_index][7U];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_in[8U] 
        = vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks
        [vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__decrypt_chunk_index][8U];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_in[9U] 
        = vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks
        [vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__decrypt_chunk_index][9U];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_in[0xaU] 
        = vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks
        [vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__decrypt_chunk_index][0xaU];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_in[0xbU] 
        = vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks
        [vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__decrypt_chunk_index][0xbU];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_in[0xcU] 
        = vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks
        [vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__decrypt_chunk_index][0xcU];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_in[0xdU] 
        = vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks
        [vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__decrypt_chunk_index][0xdU];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_in[0xeU] 
        = vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks
        [vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__decrypt_chunk_index][0xeU];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_in[0xfU] 
        = vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__cipher_chunks
        [vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__decrypt_chunk_index][0xfU];
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_last 
        = ((IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__decrypt_chunk_index) 
           == (0x3fU & ((IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__record_chunks) 
                        - (IData)(1U))));
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_aad_fire 
        = ((5U == (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__state)) 
           & (3U == (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__state)));
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_fire 
        = ((6U == (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__state)) 
           & (4U == (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_k1_decrypt__DOT__state)));
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__gate_data_fire 
        = ((8U == (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__state)) 
           & ((1U == (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_release_gate__DOT__state)) 
              | (4U == (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_release_gate__DOT__state))));
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_release_gate__DOT__auth_fire 
        = (((IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_auth_valid) 
            & (9U == (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__state))) 
           & (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__gate_auth_ready));
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__key_ready 
        = ((0U != (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__state)) 
           & (1U != (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__state)));
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__gate_data_last 
        = ((IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__aes_data_last) 
           & (7U == (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__plaintext_word_index)));
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_index 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_index;
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__cipher_words_remaining 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__cipher_words_remaining;
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__state 
        = vlSelfRef.__Vdly__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__state;
    if (vlSelfRef.__VdlySet__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word__v0) {
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word[0U] = 0ULL;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word[1U] = 0ULL;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word[2U] = 0ULL;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word[3U] = 0ULL;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word[4U] = 0ULL;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word[5U] = 0ULL;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word[6U] = 0ULL;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word[7U] = 0ULL;
    }
    if (vlSelfRef.__VdlySet__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word__v8) {
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word[__VdlyDim0__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word__v8] 
            = __VdlyVal__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word__v8;
    }
    if (vlSelfRef.__VdlySet__tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word__v9) {
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word[0U] = 0ULL;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word[1U] = 0ULL;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word[2U] = 0ULL;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word[3U] = 0ULL;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word[4U] = 0ULL;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word[5U] = 0ULL;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word[6U] = 0ULL;
        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word[7U] = 0ULL;
    }
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__parser_tag_fire 
        = ((5U == (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__state)) 
           & (3U == (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__state)));
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_fields_valid 
        = ((0x43584c54U == (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word
                                   [0U])) & ((1U == 
                                              (0xffU 
                                               & (IData)(
                                                         (vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word
                                                          [0U] 
                                                          >> 0x20U)))) 
                                             & ((8U 
                                                 == 
                                                 (0xffU 
                                                  & (IData)(
                                                            (vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word
                                                             [0U] 
                                                             >> 0x28U)))) 
                                                & ((0U 
                                                    == 
                                                    (0xffffU 
                                                     & (IData)(
                                                               (vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word
                                                                [0U] 
                                                                >> 0x30U)))) 
                                                   & ((0U 
                                                       == 
                                                       (0x7fffU 
                                                        & (IData)(
                                                                  (vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word
                                                                   [2U] 
                                                                   >> 0x31U)))) 
                                                      & ((0U 
                                                          == (IData)(
                                                                     (vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word
                                                                      [4U] 
                                                                      >> 0x20U))) 
                                                         & (0U 
                                                            == (IData)(
                                                                       (vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word
                                                                        [6U] 
                                                                        >> 0x20U)))))))));
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__length_valid 
        = ((0U != (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word
                          [4U])) & ((0x1000U >= (IData)(
                                                        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word
                                                        [4U])) 
                                    & (0U == (0x3fU 
                                              & (IData)(
                                                        vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word
                                                        [4U])))));
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_release_gate__DOT__metadata_length_ok 
        = ((0U != (0xffffU & (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word
                                     [4U]))) & VL_GTES_III(32, 0x1000U, 
                                                           (0xffffU 
                                                            & (IData)(
                                                                      vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word
                                                                      [4U]))));
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_release_gate__DOT__metadata_sequence_ok 
        = (vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__expected_sequence_unused 
           == vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word
           [3U]);
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_release_gate__DOT__metadata_session_ok 
        = ((vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_release_gate__DOT__active_session_id 
            == vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word
            [1U]) & ((vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_release_gate__DOT__active_epoch 
                      == (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word
                                 [2U])) & (((IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_release_gate__DOT__active_direction) 
                                            == (1U 
                                                & (IData)(
                                                          (vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word
                                                           [2U] 
                                                           >> 0x20U)))) 
                                           & ((IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_release_gate__DOT__active_stream_id) 
                                              == (0xffffU 
                                                  & (IData)(
                                                            (vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word
                                                             [2U] 
                                                             >> 0x21U)))))));
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__parser_nonce[0U] 
        = (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word
                  [5U]);
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__parser_nonce[1U] 
        = (IData)((vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word
                   [5U] >> 0x20U));
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__parser_nonce[2U] 
        = (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word
                  [6U]);
    vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_release_gate__DOT__metadata_nonce_ok 
        = (0U == (((vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__parser_nonce[0U] 
                    ^ (IData)(vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word
                              [3U])) | (vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__parser_nonce[1U] 
                                        ^ (IData)((
                                                   vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_parser__DOT__header_word
                                                   [3U] 
                                                   >> 0x20U)))) 
                  | (vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__parser_nonce[2U] 
                     ^ vlSelfRef.tb_hdm_secure_record_translator__DOT__dut__DOT__u_decrypt__DOT__u_release_gate__DOT__active_epoch)));
}

void Vtb_hdm_secure_record_translator___024root___timing_resume(Vtb_hdm_secure_record_translator___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_secure_record_translator__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_secure_record_translator___024root___timing_resume\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1ULL & vlSelfRef.__VactTriggered.word(0U))) {
        vlSelfRef.__VtrigSched_h08512b11__0.resume(
                                                   "@(posedge tb_hdm_secure_record_translator.clk)");
    }
    if ((4ULL & vlSelfRef.__VactTriggered.word(0U))) {
        vlSelfRef.__VtrigSched_h08512ad2__0.resume(
                                                   "@(negedge tb_hdm_secure_record_translator.clk)");
    }
    if ((8ULL & vlSelfRef.__VactTriggered.word(0U))) {
        vlSelfRef.__VtrigSched_hed18f82e__0.resume(
                                                   "@([changed] (32'sh1 == tb_hdm_secure_record_translator.done_count))");
    }
    if ((0x10ULL & vlSelfRef.__VactTriggered.word(0U))) {
        vlSelfRef.__VtrigSched_h3e8c0212__0.resume(
                                                   "@([changed] (32'sh1 == tb_hdm_secure_record_translator.rejected_count))");
    }
    if ((0x20ULL & vlSelfRef.__VactTriggered.word(0U))) {
        vlSelfRef.__VdlySched.resume();
    }
}

void Vtb_hdm_secure_record_translator___024root___timing_commit(Vtb_hdm_secure_record_translator___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_secure_record_translator__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_secure_record_translator___024root___timing_commit\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((! (1ULL & vlSelfRef.__VactTriggered.word(0U)))) {
        vlSelfRef.__VtrigSched_h08512b11__0.commit(
                                                   "@(posedge tb_hdm_secure_record_translator.clk)");
    }
    if ((! (4ULL & vlSelfRef.__VactTriggered.word(0U)))) {
        vlSelfRef.__VtrigSched_h08512ad2__0.commit(
                                                   "@(negedge tb_hdm_secure_record_translator.clk)");
    }
    if ((! (8ULL & vlSelfRef.__VactTriggered.word(0U)))) {
        vlSelfRef.__VtrigSched_hed18f82e__0.commit(
                                                   "@([changed] (32'sh1 == tb_hdm_secure_record_translator.done_count))");
    }
    if ((! (0x10ULL & vlSelfRef.__VactTriggered.word(0U)))) {
        vlSelfRef.__VtrigSched_h3e8c0212__0.commit(
                                                   "@([changed] (32'sh1 == tb_hdm_secure_record_translator.rejected_count))");
    }
}

void Vtb_hdm_secure_record_translator___024root___eval_triggers__act(Vtb_hdm_secure_record_translator___024root* vlSelf);
void Vtb_hdm_secure_record_translator___024root___eval_act(Vtb_hdm_secure_record_translator___024root* vlSelf);

bool Vtb_hdm_secure_record_translator___024root___eval_phase__act(Vtb_hdm_secure_record_translator___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_secure_record_translator__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_secure_record_translator___024root___eval_phase__act\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Init
    VlTriggerVec<6> __VpreTriggered;
    CData/*0:0*/ __VactExecute;
    // Body
    Vtb_hdm_secure_record_translator___024root___eval_triggers__act(vlSelf);
    Vtb_hdm_secure_record_translator___024root___timing_commit(vlSelf);
    __VactExecute = vlSelfRef.__VactTriggered.any();
    if (__VactExecute) {
        __VpreTriggered.andNot(vlSelfRef.__VactTriggered, vlSelfRef.__VnbaTriggered);
        vlSelfRef.__VnbaTriggered.thisOr(vlSelfRef.__VactTriggered);
        Vtb_hdm_secure_record_translator___024root___timing_resume(vlSelf);
        Vtb_hdm_secure_record_translator___024root___eval_act(vlSelf);
    }
    return (__VactExecute);
}

void Vtb_hdm_secure_record_translator___024root___eval_nba(Vtb_hdm_secure_record_translator___024root* vlSelf);

bool Vtb_hdm_secure_record_translator___024root___eval_phase__nba(Vtb_hdm_secure_record_translator___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_secure_record_translator__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_secure_record_translator___024root___eval_phase__nba\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Init
    CData/*0:0*/ __VnbaExecute;
    // Body
    __VnbaExecute = vlSelfRef.__VnbaTriggered.any();
    if (__VnbaExecute) {
        Vtb_hdm_secure_record_translator___024root___eval_nba(vlSelf);
        vlSelfRef.__VnbaTriggered.clear();
    }
    return (__VnbaExecute);
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_hdm_secure_record_translator___024root___dump_triggers__nba(Vtb_hdm_secure_record_translator___024root* vlSelf);
#endif  // VL_DEBUG
#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_hdm_secure_record_translator___024root___dump_triggers__act(Vtb_hdm_secure_record_translator___024root* vlSelf);
#endif  // VL_DEBUG

void Vtb_hdm_secure_record_translator___024root___eval(Vtb_hdm_secure_record_translator___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_secure_record_translator__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_secure_record_translator___024root___eval\n"); );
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
            Vtb_hdm_secure_record_translator___024root___dump_triggers__nba(vlSelf);
#endif
            VL_FATAL_MT("tb/tb_hdm_secure_record_translator.sv", 3, "", "NBA region did not converge.");
        }
        __VnbaIterCount = ((IData)(1U) + __VnbaIterCount);
        __VnbaContinue = 0U;
        vlSelfRef.__VactIterCount = 0U;
        vlSelfRef.__VactContinue = 1U;
        while (vlSelfRef.__VactContinue) {
            if (VL_UNLIKELY((0x64U < vlSelfRef.__VactIterCount))) {
#ifdef VL_DEBUG
                Vtb_hdm_secure_record_translator___024root___dump_triggers__act(vlSelf);
#endif
                VL_FATAL_MT("tb/tb_hdm_secure_record_translator.sv", 3, "", "Active region did not converge.");
            }
            vlSelfRef.__VactIterCount = ((IData)(1U) 
                                         + vlSelfRef.__VactIterCount);
            vlSelfRef.__VactContinue = 0U;
            if (Vtb_hdm_secure_record_translator___024root___eval_phase__act(vlSelf)) {
                vlSelfRef.__VactContinue = 1U;
            }
        }
        if (Vtb_hdm_secure_record_translator___024root___eval_phase__nba(vlSelf)) {
            __VnbaContinue = 1U;
        }
    }
}

#ifdef VL_DEBUG
void Vtb_hdm_secure_record_translator___024root___eval_debug_assertions(Vtb_hdm_secure_record_translator___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_secure_record_translator__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_secure_record_translator___024root___eval_debug_assertions\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
}
#endif  // VL_DEBUG
