// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_aes_gcm_256_nist.h for the primary calling header

#include "Vtb_aes_gcm_256_nist__pch.h"
#include "Vtb_aes_gcm_256_nist___024root.h"

VL_INLINE_OPT void Vtb_aes_gcm_256_nist___024root___nba_sequent__TOP__2(Vtb_aes_gcm_256_nist___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_aes_gcm_256_nist__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_aes_gcm_256_nist___024root___nba_sequent__TOP__2\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__key_round 
        = vlSelfRef.__Vdly__tb_aes_gcm_256_nist__DOT__dut__DOT__key_round;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__state 
        = vlSelfRef.__Vdly__tb_aes_gcm_256_nist__DOT__dut__DOT__state;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_cnt 
        = vlSelfRef.__Vdly__tb_aes_gcm_256_nist__DOT__dut__DOT__round_cnt;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__ghash_state[0U] 
        = vlSelfRef.__Vdly__tb_aes_gcm_256_nist__DOT__dut__DOT__ghash_state[0U];
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__ghash_state[1U] 
        = vlSelfRef.__Vdly__tb_aes_gcm_256_nist__DOT__dut__DOT__ghash_state[1U];
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__ghash_state[2U] 
        = vlSelfRef.__Vdly__tb_aes_gcm_256_nist__DOT__dut__DOT__ghash_state[2U];
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__ghash_state[3U] 
        = vlSelfRef.__Vdly__tb_aes_gcm_256_nist__DOT__dut__DOT__ghash_state[3U];
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__cipher_len 
        = vlSelfRef.__Vdly__tb_aes_gcm_256_nist__DOT__dut__DOT__cipher_len;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__counter[0U] 
        = vlSelfRef.__Vdly__tb_aes_gcm_256_nist__DOT__dut__DOT__counter[0U];
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__counter[1U] 
        = vlSelfRef.__Vdly__tb_aes_gcm_256_nist__DOT__dut__DOT__counter[1U];
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__counter[2U] 
        = vlSelfRef.__Vdly__tb_aes_gcm_256_nist__DOT__dut__DOT__counter[2U];
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__counter[3U] 
        = vlSelfRef.__Vdly__tb_aes_gcm_256_nist__DOT__dut__DOT__counter[3U];
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__key_expanded 
        = vlSelfRef.__Vdly__tb_aes_gcm_256_nist__DOT__dut__DOT__key_expanded;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__data_out_valid 
        = vlSelfRef.__Vdly__tb_aes_gcm_256_nist__DOT__data_out_valid;
    if (vlSelfRef.__VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys__v0) {
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[0U][0U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys__v0[0U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[0U][1U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys__v0[1U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[0U][2U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys__v0[2U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[0U][3U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys__v0[3U];
    }
    if (vlSelfRef.__VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys__v1) {
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[1U][0U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys__v1[0U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[1U][1U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys__v1[1U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[1U][2U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys__v1[2U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[1U][3U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys__v1[3U];
    }
    if (vlSelfRef.__VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys__v2) {
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[vlSelfRef.__VdlyDim0__tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys__v2][0U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys__v2[0U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[vlSelfRef.__VdlyDim0__tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys__v2][1U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys__v2[1U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[vlSelfRef.__VdlyDim0__tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys__v2][2U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys__v2[2U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[vlSelfRef.__VdlyDim0__tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys__v2][3U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys__v2[3U];
    }
    if (vlSelfRef.__VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys__v3) {
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[vlSelfRef.__VdlyDim0__tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys__v3][0U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys__v3[0U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[vlSelfRef.__VdlyDim0__tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys__v3][1U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys__v3[1U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[vlSelfRef.__VdlyDim0__tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys__v3][2U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys__v3[2U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[vlSelfRef.__VdlyDim0__tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys__v3][3U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys__v3[3U];
    }
    if (vlSelfRef.__VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys__v4) {
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[0U][0U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[0U][1U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[0U][2U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[0U][3U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[1U][0U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[1U][1U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[1U][2U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[1U][3U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[2U][0U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[2U][1U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[2U][2U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[2U][3U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[3U][0U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[3U][1U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[3U][2U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[3U][3U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[4U][0U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[4U][1U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[4U][2U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[4U][3U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[5U][0U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[5U][1U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[5U][2U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[5U][3U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[6U][0U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[6U][1U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[6U][2U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[6U][3U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[7U][0U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[7U][1U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[7U][2U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[7U][3U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[8U][0U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[8U][1U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[8U][2U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[8U][3U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[9U][0U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[9U][1U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[9U][2U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[9U][3U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[0xaU][0U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[0xaU][1U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[0xaU][2U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[0xaU][3U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[0xbU][0U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[0xbU][1U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[0xbU][2U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[0xbU][3U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[0xcU][0U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[0xcU][1U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[0xcU][2U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[0xcU][3U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[0xdU][0U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[0xdU][1U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[0xdU][2U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[0xdU][3U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[0xeU][0U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[0xeU][1U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[0xeU][2U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[0xeU][3U] = 0U;
    }
    if (vlSelfRef.__VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v0) {
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out[0U][0U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v0[0U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out[0U][1U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v0[1U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out[0U][2U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v0[2U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out[0U][3U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v0[3U];
    }
    if (vlSelfRef.__VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v1) {
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out[0U][0U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v1[0U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out[0U][1U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v1[1U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out[0U][2U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v1[2U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out[0U][3U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v1[3U];
    }
    if (vlSelfRef.__VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v2) {
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out[1U][0U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v2[0U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out[1U][1U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v2[1U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out[1U][2U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v2[2U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out[1U][3U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v2[3U];
    }
    if (vlSelfRef.__VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v3) {
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out[2U][0U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v3[0U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out[2U][1U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v3[1U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out[2U][2U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v3[2U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out[2U][3U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v3[3U];
    }
    if (vlSelfRef.__VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v4) {
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out[3U][0U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v4[0U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out[3U][1U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v4[1U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out[3U][2U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v4[2U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out[3U][3U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v4[3U];
    }
    if (vlSelfRef.__VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v5) {
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out[0U][0U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v5[0U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out[0U][1U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v5[1U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out[0U][2U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v5[2U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out[0U][3U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v5[3U];
    }
    if (vlSelfRef.__VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v6) {
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out[1U][0U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v6[0U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out[1U][1U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v6[1U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out[1U][2U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v6[2U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out[1U][3U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v6[3U];
    }
    if (vlSelfRef.__VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v7) {
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out[2U][0U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v7[0U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out[2U][1U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v7[1U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out[2U][2U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v7[2U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out[2U][3U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v7[3U];
    }
    if (vlSelfRef.__VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v8) {
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out[3U][0U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v8[0U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out[3U][1U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v8[1U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out[3U][2U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v8[2U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out[3U][3U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v8[3U];
    }
    if (vlSelfRef.__VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v0) {
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[0U][0U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v0[0U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[0U][1U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v0[1U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[0U][2U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v0[2U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[0U][3U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v0[3U];
    }
    if (vlSelfRef.__VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v1) {
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[0U][0U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v1[0U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[0U][1U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v1[1U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[0U][2U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v1[2U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[0U][3U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v1[3U];
    }
    if (vlSelfRef.__VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v2) {
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[0U][0U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v2[0U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[0U][1U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v2[1U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[0U][2U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v2[2U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[0U][3U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v2[3U];
    }
    if (vlSelfRef.__VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v3) {
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[1U][0U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v3[0U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[1U][1U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v3[1U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[1U][2U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v3[2U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[1U][3U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v3[3U];
    }
    if (vlSelfRef.__VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v4) {
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[2U][0U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v4[0U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[2U][1U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v4[1U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[2U][2U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v4[2U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[2U][3U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v4[3U];
    }
    if (vlSelfRef.__VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v5) {
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[3U][0U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v5[0U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[3U][1U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v5[1U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[3U][2U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v5[2U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[3U][3U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v5[3U];
    }
    if (vlSelfRef.__VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v6) {
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[0U][0U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v6[0U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[0U][1U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v6[1U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[0U][2U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v6[2U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[0U][3U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v6[3U];
    }
    if (vlSelfRef.__VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v7) {
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[1U][0U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v7[0U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[1U][1U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v7[1U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[1U][2U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v7[2U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[1U][3U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v7[3U];
    }
    if (vlSelfRef.__VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v8) {
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[2U][0U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v8[0U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[2U][1U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v8[1U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[2U][2U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v8[2U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[2U][3U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v8[3U];
    }
    if (vlSelfRef.__VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v9) {
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[3U][0U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v9[0U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[3U][1U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v9[1U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[3U][2U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v9[2U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[3U][3U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v9[3U];
    }
    if (vlSelfRef.__VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v10) {
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[0U][0U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v10[0U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[0U][1U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v10[1U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[0U][2U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v10[2U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[0U][3U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v10[3U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[1U][0U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v11[0U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[1U][1U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v11[1U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[1U][2U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v11[2U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[1U][3U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v11[3U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[2U][0U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v12[0U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[2U][1U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v12[1U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[2U][2U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v12[2U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[2U][3U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v12[3U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[3U][0U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v13[0U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[3U][1U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v13[1U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[3U][2U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v13[2U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[3U][3U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v13[3U];
    }
    if (vlSelfRef.__VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v14) {
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[0U][0U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v14[0U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[0U][1U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v14[1U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[0U][2U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v14[2U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[0U][3U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v14[3U];
    }
    if (vlSelfRef.__VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v15) {
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[0U][0U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v15[0U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[0U][1U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v15[1U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[0U][2U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v15[2U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[0U][3U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v15[3U];
    }
    if (vlSelfRef.__VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v16) {
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[0U][0U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v16[0U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[0U][1U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v16[1U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[0U][2U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v16[2U];
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[0U][3U] 
            = vlSelfRef.__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v16[3U];
    }
    if (vlSelfRef.__VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v17) {
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out[0U][0U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out[0U][1U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out[0U][2U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out[0U][3U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out[1U][0U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out[1U][1U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out[1U][2U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out[1U][3U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out[2U][0U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out[2U][1U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out[2U][2U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out[2U][3U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out[3U][0U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out[3U][1U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out[3U][2U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out[3U][3U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[0U][0U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[0U][1U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[0U][2U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[0U][3U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[1U][0U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[1U][1U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[1U][2U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[1U][3U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[2U][0U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[2U][1U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[2U][2U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[2U][3U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[3U][0U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[3U][1U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[3U][2U] = 0U;
        vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[3U][3U] = 0U;
    }
}

void Vtb_aes_gcm_256_nist___024root___timing_resume(Vtb_aes_gcm_256_nist___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_aes_gcm_256_nist__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_aes_gcm_256_nist___024root___timing_resume\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1ULL & vlSelfRef.__VactTriggered.word(0U))) {
        vlSelfRef.__VtrigSched_hf267854e__0.resume(
                                                   "@(posedge tb_aes_gcm_256_nist.clk)");
    }
    if ((4ULL & vlSelfRef.__VactTriggered.word(0U))) {
        vlSelfRef.__VtrigSched_hf267860d__0.resume(
                                                   "@(negedge tb_aes_gcm_256_nist.clk)");
    }
    if ((8ULL & vlSelfRef.__VactTriggered.word(0U))) {
        vlSelfRef.__VdlySched.resume();
    }
}

void Vtb_aes_gcm_256_nist___024root___timing_commit(Vtb_aes_gcm_256_nist___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_aes_gcm_256_nist__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_aes_gcm_256_nist___024root___timing_commit\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((! (1ULL & vlSelfRef.__VactTriggered.word(0U)))) {
        vlSelfRef.__VtrigSched_hf267854e__0.commit(
                                                   "@(posedge tb_aes_gcm_256_nist.clk)");
    }
    if ((! (4ULL & vlSelfRef.__VactTriggered.word(0U)))) {
        vlSelfRef.__VtrigSched_hf267860d__0.commit(
                                                   "@(negedge tb_aes_gcm_256_nist.clk)");
    }
}

void Vtb_aes_gcm_256_nist___024root___eval_triggers__act(Vtb_aes_gcm_256_nist___024root* vlSelf);
void Vtb_aes_gcm_256_nist___024root___eval_act(Vtb_aes_gcm_256_nist___024root* vlSelf);

bool Vtb_aes_gcm_256_nist___024root___eval_phase__act(Vtb_aes_gcm_256_nist___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_aes_gcm_256_nist__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_aes_gcm_256_nist___024root___eval_phase__act\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Init
    VlTriggerVec<4> __VpreTriggered;
    CData/*0:0*/ __VactExecute;
    // Body
    Vtb_aes_gcm_256_nist___024root___eval_triggers__act(vlSelf);
    Vtb_aes_gcm_256_nist___024root___timing_commit(vlSelf);
    __VactExecute = vlSelfRef.__VactTriggered.any();
    if (__VactExecute) {
        __VpreTriggered.andNot(vlSelfRef.__VactTriggered, vlSelfRef.__VnbaTriggered);
        vlSelfRef.__VnbaTriggered.thisOr(vlSelfRef.__VactTriggered);
        Vtb_aes_gcm_256_nist___024root___timing_resume(vlSelf);
        Vtb_aes_gcm_256_nist___024root___eval_act(vlSelf);
    }
    return (__VactExecute);
}

void Vtb_aes_gcm_256_nist___024root___eval_nba(Vtb_aes_gcm_256_nist___024root* vlSelf);

bool Vtb_aes_gcm_256_nist___024root___eval_phase__nba(Vtb_aes_gcm_256_nist___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_aes_gcm_256_nist__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_aes_gcm_256_nist___024root___eval_phase__nba\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Init
    CData/*0:0*/ __VnbaExecute;
    // Body
    __VnbaExecute = vlSelfRef.__VnbaTriggered.any();
    if (__VnbaExecute) {
        Vtb_aes_gcm_256_nist___024root___eval_nba(vlSelf);
        vlSelfRef.__VnbaTriggered.clear();
    }
    return (__VnbaExecute);
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_aes_gcm_256_nist___024root___dump_triggers__nba(Vtb_aes_gcm_256_nist___024root* vlSelf);
#endif  // VL_DEBUG
#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_aes_gcm_256_nist___024root___dump_triggers__act(Vtb_aes_gcm_256_nist___024root* vlSelf);
#endif  // VL_DEBUG

void Vtb_aes_gcm_256_nist___024root___eval(Vtb_aes_gcm_256_nist___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_aes_gcm_256_nist__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_aes_gcm_256_nist___024root___eval\n"); );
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
            Vtb_aes_gcm_256_nist___024root___dump_triggers__nba(vlSelf);
#endif
            VL_FATAL_MT("tb/tb_aes_gcm_256_nist.sv", 7, "", "NBA region did not converge.");
        }
        __VnbaIterCount = ((IData)(1U) + __VnbaIterCount);
        __VnbaContinue = 0U;
        vlSelfRef.__VactIterCount = 0U;
        vlSelfRef.__VactContinue = 1U;
        while (vlSelfRef.__VactContinue) {
            if (VL_UNLIKELY((0x64U < vlSelfRef.__VactIterCount))) {
#ifdef VL_DEBUG
                Vtb_aes_gcm_256_nist___024root___dump_triggers__act(vlSelf);
#endif
                VL_FATAL_MT("tb/tb_aes_gcm_256_nist.sv", 7, "", "Active region did not converge.");
            }
            vlSelfRef.__VactIterCount = ((IData)(1U) 
                                         + vlSelfRef.__VactIterCount);
            vlSelfRef.__VactContinue = 0U;
            if (Vtb_aes_gcm_256_nist___024root___eval_phase__act(vlSelf)) {
                vlSelfRef.__VactContinue = 1U;
            }
        }
        if (Vtb_aes_gcm_256_nist___024root___eval_phase__nba(vlSelf)) {
            __VnbaContinue = 1U;
        }
    }
}

#ifdef VL_DEBUG
void Vtb_aes_gcm_256_nist___024root___eval_debug_assertions(Vtb_aes_gcm_256_nist___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_aes_gcm_256_nist__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_aes_gcm_256_nist___024root___eval_debug_assertions\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
}
#endif  // VL_DEBUG
