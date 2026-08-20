// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_cxltee_cc_fabric_kdf.h for the primary calling header

#include "Vtb_cxltee_cc_fabric_kdf__pch.h"
#include "Vtb_cxltee_cc_fabric_kdf___024root.h"

VlCoroutine Vtb_cxltee_cc_fabric_kdf___024root___eval_initial__TOP__Vtiming__0(Vtb_cxltee_cc_fabric_kdf___024root* vlSelf);
VlCoroutine Vtb_cxltee_cc_fabric_kdf___024root___eval_initial__TOP__Vtiming__1(Vtb_cxltee_cc_fabric_kdf___024root* vlSelf);

void Vtb_cxltee_cc_fabric_kdf___024root___eval_initial(Vtb_cxltee_cc_fabric_kdf___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_cc_fabric_kdf__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_cc_fabric_kdf___024root___eval_initial\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    Vtb_cxltee_cc_fabric_kdf___024root___eval_initial__TOP__Vtiming__0(vlSelf);
    Vtb_cxltee_cc_fabric_kdf___024root___eval_initial__TOP__Vtiming__1(vlSelf);
    vlSelfRef.__Vtrigprevexpr___TOP__tb_cxltee_cc_fabric_kdf__DOT__clk__0 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__clk;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_cxltee_cc_fabric_kdf__DOT__rst_n__0 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__rst_n;
}

VL_INLINE_OPT VlCoroutine Vtb_cxltee_cc_fabric_kdf___024root___eval_initial__TOP__Vtiming__1(Vtb_cxltee_cc_fabric_kdf___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_cc_fabric_kdf__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_cc_fabric_kdf___024root___eval_initial__TOP__Vtiming__1\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    while (1U) {
        co_await vlSelfRef.__VdlySched.delay(0x1388ULL, 
                                             nullptr, 
                                             "hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 
                                             6);
        vlSelfRef.__VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__clk__v0 
            = (1U & (~ (IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__clk)));
        vlSelfRef.__VdlySet__tb_cxltee_cc_fabric_kdf__DOT__clk__v0 = 1U;
    }
}

void Vtb_cxltee_cc_fabric_kdf___024root___act_comb__TOP__0(Vtb_cxltee_cc_fabric_kdf___024root* vlSelf);

void Vtb_cxltee_cc_fabric_kdf___024root___eval_act(Vtb_cxltee_cc_fabric_kdf___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_cc_fabric_kdf__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_cc_fabric_kdf___024root___eval_act\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((0xcULL & vlSelfRef.__VactTriggered.word(0U))) {
        Vtb_cxltee_cc_fabric_kdf___024root___act_comb__TOP__0(vlSelf);
    }
}

VL_INLINE_OPT void Vtb_cxltee_cc_fabric_kdf___024root___act_comb__TOP__0(Vtb_cxltee_cc_fabric_kdf___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_cc_fabric_kdf__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_cc_fabric_kdf___024root___act_comb__TOP__0\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__internal_zeroize 
        = ((IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__security_zeroize) 
           | ((~ (IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__operation_authorized)) 
              & (IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__busy)));
}

void Vtb_cxltee_cc_fabric_kdf___024root___nba_sequent__TOP__0(Vtb_cxltee_cc_fabric_kdf___024root* vlSelf);
void Vtb_cxltee_cc_fabric_kdf___024root___nba_sequent__TOP__1(Vtb_cxltee_cc_fabric_kdf___024root* vlSelf);
void Vtb_cxltee_cc_fabric_kdf___024root___nba_sequent__TOP__2(Vtb_cxltee_cc_fabric_kdf___024root* vlSelf);

void Vtb_cxltee_cc_fabric_kdf___024root___eval_nba(Vtb_cxltee_cc_fabric_kdf___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_cc_fabric_kdf__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_cc_fabric_kdf___024root___eval_nba\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((2ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        Vtb_cxltee_cc_fabric_kdf___024root___nba_sequent__TOP__0(vlSelf);
    }
    if ((1ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        Vtb_cxltee_cc_fabric_kdf___024root___nba_sequent__TOP__1(vlSelf);
    }
    if ((4ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        Vtb_cxltee_cc_fabric_kdf___024root___nba_sequent__TOP__2(vlSelf);
    }
    if ((0xdULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        Vtb_cxltee_cc_fabric_kdf___024root___act_comb__TOP__0(vlSelf);
    }
}

extern const VlWide<8>/*255:0*/ Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0;
extern const VlWide<16>/*511:0*/ Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0;
extern const VlWide<8>/*255:0*/ Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_ha51a22ca_0;

VL_INLINE_OPT void Vtb_cxltee_cc_fabric_kdf___024root___nba_sequent__TOP__1(Vtb_cxltee_cc_fabric_kdf___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_cc_fabric_kdf__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_cc_fabric_kdf___024root___nba_sequent__TOP__1\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Init
    VlWide<16>/*511:0*/ __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__Vfuncout;
    VL_ZERO_W(512, __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__Vfuncout);
    VlWide<8>/*255:0*/ __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__inner_hash;
    VL_ZERO_W(256, __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__inner_hash);
    VlWide<16>/*511:0*/ __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__value;
    VL_ZERO_W(512, __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__value);
    VlWide<16>/*511:0*/ __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__Vfuncout;
    VL_ZERO_W(512, __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__Vfuncout);
    VlWide<8>/*255:0*/ __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key;
    VL_ZERO_W(256, __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key);
    VlWide<16>/*511:0*/ __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value;
    VL_ZERO_W(512, __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value);
    CData/*7:0*/ __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key_byte;
    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key_byte = 0;
    VlWide<16>/*511:0*/ __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__Vfuncout;
    VL_ZERO_W(512, __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__Vfuncout);
    CData/*1:0*/ __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__select;
    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__select = 0;
    VlWide<16>/*511:0*/ __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__value;
    VL_ZERO_W(512, __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__value);
    IData/*31:0*/ __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__length;
    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__length = 0;
    IData/*31:0*/ __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_length__32__Vfuncout;
    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_length__32__Vfuncout = 0;
    CData/*1:0*/ __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_length__32__select;
    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_length__32__select = 0;
    CData/*7:0*/ __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__Vfuncout;
    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__Vfuncout = 0;
    CData/*1:0*/ __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__select;
    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__select = 0;
    VlWide<16>/*511:0*/ __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__Vfuncout;
    VL_ZERO_W(512, __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__Vfuncout);
    VlWide<8>/*255:0*/ __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key;
    VL_ZERO_W(256, __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key);
    VlWide<16>/*511:0*/ __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value;
    VL_ZERO_W(512, __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value);
    CData/*7:0*/ __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key_byte;
    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key_byte = 0;
    IData/*31:0*/ __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__small_sigma1__35__Vfuncout;
    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__small_sigma1__35__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__small_sigma1__35__x;
    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__small_sigma1__35__x = 0;
    IData/*31:0*/ __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__36__Vfuncout;
    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__36__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__36__x;
    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__36__x = 0;
    IData/*31:0*/ __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__37__Vfuncout;
    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__37__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__37__x;
    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__37__x = 0;
    IData/*31:0*/ __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__small_sigma0__38__Vfuncout;
    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__small_sigma0__38__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__small_sigma0__38__x;
    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__small_sigma0__38__x = 0;
    IData/*31:0*/ __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__39__Vfuncout;
    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__39__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__39__x;
    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__39__x = 0;
    IData/*31:0*/ __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__40__Vfuncout;
    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__40__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__40__x;
    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__40__x = 0;
    IData/*31:0*/ __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__big_sigma1__41__Vfuncout;
    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__big_sigma1__41__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__big_sigma1__41__x;
    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__big_sigma1__41__x = 0;
    IData/*31:0*/ __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__42__Vfuncout;
    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__42__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__42__x;
    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__42__x = 0;
    IData/*31:0*/ __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__43__Vfuncout;
    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__43__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__43__x;
    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__43__x = 0;
    IData/*31:0*/ __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__44__Vfuncout;
    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__44__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__44__x;
    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__44__x = 0;
    IData/*31:0*/ __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__choose__45__Vfuncout;
    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__choose__45__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__choose__45__x;
    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__choose__45__x = 0;
    IData/*31:0*/ __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__choose__45__y;
    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__choose__45__y = 0;
    IData/*31:0*/ __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__choose__45__z;
    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__choose__45__z = 0;
    IData/*31:0*/ __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__Vfuncout;
    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index;
    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index = 0;
    IData/*31:0*/ __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__big_sigma0__47__Vfuncout;
    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__big_sigma0__47__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__big_sigma0__47__x;
    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__big_sigma0__47__x = 0;
    IData/*31:0*/ __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__48__Vfuncout;
    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__48__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__48__x;
    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__48__x = 0;
    IData/*31:0*/ __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__49__Vfuncout;
    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__49__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__49__x;
    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__49__x = 0;
    IData/*31:0*/ __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__50__Vfuncout;
    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__50__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__50__x;
    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__50__x = 0;
    IData/*31:0*/ __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__majority__51__Vfuncout;
    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__majority__51__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__majority__51__x;
    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__majority__51__x = 0;
    IData/*31:0*/ __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__majority__51__y;
    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__majority__51__y = 0;
    IData/*31:0*/ __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__majority__51__z;
    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__majority__51__z = 0;
    CData/*4:0*/ __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__state;
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__state = 0;
    VlWide<8>/*255:0*/ __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched;
    VL_ZERO_W(256, __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched);
    VlWide<8>/*255:0*/ __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed;
    VL_ZERO_W(256, __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed);
    VlWide<8>/*255:0*/ __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key;
    VL_ZERO_W(256, __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key);
    VlWide<8>/*255:0*/ __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key;
    VL_ZERO_W(256, __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key);
    CData/*0:0*/ __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__command_was_seed;
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__command_was_seed = 0;
    CData/*0:0*/ __Vdly__tb_cxltee_cc_fabric_kdf__DOT__seeded;
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__seeded = 0;
    IData/*31:0*/ __Vdly__tb_cxltee_cc_fabric_kdf__DOT__generation;
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__generation = 0;
    CData/*0:0*/ __Vdly__tb_cxltee_cc_fabric_kdf__DOT__key_install_valid;
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__key_install_valid = 0;
    CData/*3:0*/ __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__state;
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__state = 0;
    CData/*0:0*/ __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_ready;
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_ready = 0;
    CData/*0:0*/ __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_done;
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_done = 0;
    VlWide<8>/*255:0*/ __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest;
    VL_ZERO_W(256, __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest);
    VlWide<8>/*255:0*/ __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched;
    VL_ZERO_W(256, __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched);
    CData/*1:0*/ __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_latched;
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_latched = 0;
    VlWide<8>/*255:0*/ __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest;
    VL_ZERO_W(256, __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest);
    CData/*0:0*/ __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_start;
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_start = 0;
    VlWide<8>/*255:0*/ __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state;
    VL_ZERO_W(256, __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state);
    VlWide<16>/*511:0*/ __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block;
    VL_ZERO_W(512, __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block);
    CData/*6:0*/ __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__round;
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__round = 0;
    CData/*0:0*/ __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__busy;
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__busy = 0;
    IData/*31:0*/ __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__a;
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__a = 0;
    IData/*31:0*/ __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__b;
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__b = 0;
    IData/*31:0*/ __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__c;
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__c = 0;
    IData/*31:0*/ __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__d;
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__d = 0;
    IData/*31:0*/ __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__e;
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__e = 0;
    IData/*31:0*/ __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__f;
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__f = 0;
    IData/*31:0*/ __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__g;
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__g = 0;
    IData/*31:0*/ __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__h;
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__h = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base__v8;
    __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base__v8 = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v64;
    __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v64 = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base__v9;
    __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base__v9 = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v65;
    __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v65 = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base__v10;
    __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base__v10 = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v66;
    __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v66 = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base__v11;
    __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base__v11 = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v67;
    __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v67 = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base__v12;
    __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base__v12 = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v68;
    __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v68 = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base__v13;
    __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base__v13 = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v69;
    __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v69 = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base__v14;
    __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base__v14 = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v70;
    __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v70 = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base__v15;
    __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base__v15 = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v71;
    __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v71 = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v72;
    __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v72 = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v73;
    __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v73 = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v74;
    __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v74 = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v75;
    __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v75 = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v76;
    __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v76 = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v77;
    __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v77 = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v78;
    __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v78 = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v79;
    __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v79 = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v128;
    __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v128 = 0;
    CData/*5:0*/ __VdlyDim0__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v128;
    __VdlyDim0__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v128 = 0;
    CData/*0:0*/ __VdlySet__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base__v0;
    __VdlySet__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base__v0 = 0;
    CData/*0:0*/ __VdlySet__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base__v8;
    __VdlySet__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base__v8 = 0;
    CData/*0:0*/ __VdlySet__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base__v9;
    __VdlySet__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base__v9 = 0;
    CData/*0:0*/ __VdlySet__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v128;
    __VdlySet__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v128 = 0;
    CData/*0:0*/ __VdlySet__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v129;
    __VdlySet__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v129 = 0;
    CData/*0:0*/ __VdlySet__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v193;
    __VdlySet__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v193 = 0;
    CData/*0:0*/ __VdlySet__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base__v24;
    __VdlySet__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base__v24 = 0;
    // Body
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__key_install_valid 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_valid;
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__generation 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__generation;
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__seeded = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__seeded;
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__command_was_seed 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__command_was_seed;
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[0U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[0U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[1U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[1U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[2U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[2U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[3U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[3U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[4U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[4U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[5U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[5U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[6U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[6U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[7U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[7U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[0U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[0U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[1U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[1U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[2U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[2U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[3U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[3U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[4U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[4U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[5U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[5U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[6U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[6U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[7U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[7U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[0U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[0U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[1U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[1U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[2U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[2U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[3U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[3U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[4U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[4U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[5U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[5U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[6U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[6U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[7U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[7U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[0U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[0U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[1U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[1U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[2U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[2U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[3U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[3U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[4U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[4U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[5U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[5U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[6U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[6U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[7U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[7U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__state 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__state;
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__h 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__h;
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__g 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__g;
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__f 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__f;
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__e 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__e;
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__d 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__d;
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__c 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__c;
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__b 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__b;
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__a 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__a;
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__busy 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__busy;
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__round 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__round;
    __VdlySet__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v128 = 0U;
    __VdlySet__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v193 = 0U;
    __VdlySet__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v129 = 0U;
    __VdlySet__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base__v0 = 0U;
    __VdlySet__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base__v8 = 0U;
    __VdlySet__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base__v9 = 0U;
    __VdlySet__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base__v24 = 0U;
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[1U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[1U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[2U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[2U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[3U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[3U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[4U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[4U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[5U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[5U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[6U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[6U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[7U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[7U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[8U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[8U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[9U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[9U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xaU] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xaU];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xbU] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xbU];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xcU] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xcU];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xdU] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xdU];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xeU] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xeU];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xfU] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xfU];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[0U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[0U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[1U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[1U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[2U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[2U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[3U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[3U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[4U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[4U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[5U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[5U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[6U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[6U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[7U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[7U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_start 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_start;
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[0U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[0U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[1U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[1U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[2U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[2U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[3U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[3U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[4U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[4U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[5U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[5U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[6U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[6U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[7U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[7U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_latched 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_latched;
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[0U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[0U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[1U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[1U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[2U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[2U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[3U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[3U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[4U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[4U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[5U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[5U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[6U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[6U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[7U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[7U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[0U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[0U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[1U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[1U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[2U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[2U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[3U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[3U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[4U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[4U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[5U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[5U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[6U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[6U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[7U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[7U];
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_done 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_done;
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_ready 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_ready;
    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__state 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__state;
    if (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__rst_n) {
        if (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__internal_zeroize) {
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__state = 0U;
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_ready = 1U;
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_done = 0U;
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[0U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[0U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[1U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[1U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[2U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[2U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[3U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[3U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[4U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[4U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[5U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[5U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[6U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[6U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[7U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[7U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[0U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[0U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[1U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[1U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[2U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[2U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[3U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[3U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[4U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[4U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[5U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[5U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[6U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[6U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[7U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[7U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_latched = 0U;
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[0U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[0U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[1U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[1U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[2U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[2U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[3U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[3U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[4U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[4U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[5U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[5U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[6U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[6U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[7U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[7U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_start = 0U;
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[0U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[0U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[1U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[1U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[2U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[2U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[3U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[3U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[4U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[4U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[5U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[5U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[6U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[6U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[7U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[7U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[0U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[1U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[1U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[2U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[2U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[3U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[3U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[4U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[4U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[5U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[5U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[6U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[6U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[7U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[7U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[8U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[8U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[9U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[9U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xaU] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[0xaU];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xbU] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[0xbU];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xcU] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[0xcU];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xdU] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[0xdU];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xeU] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[0xeU];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xfU] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[0xfU];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__state = 0U;
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[0U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[0U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[1U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[1U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[2U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[2U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[3U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[3U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[4U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[4U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[5U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[5U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[6U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[6U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[7U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[7U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[0U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[0U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[1U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[1U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[2U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[2U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[3U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[3U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[4U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[4U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[5U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[5U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[6U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[6U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[7U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[7U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[0U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[0U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[1U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[1U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[2U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[2U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[3U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[3U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[4U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[4U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[5U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[5U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[6U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[6U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[7U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[7U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[0U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[0U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[1U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[1U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[2U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[2U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[3U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[3U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[4U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[4U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[5U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[5U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[6U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[6U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[7U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[7U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__command_was_seed = 0U;
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__seeded = 0U;
            vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__done = 0U;
            vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__operation_error 
                = ((IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__busy) 
                   & (~ (IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__operation_authorized)));
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__generation = 0U;
            vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__seed_accepted = 0U;
            vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__derive_accepted = 0U;
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__key_install_valid = 0U;
            vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_direction = 0U;
            vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[0U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[0U];
            vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[1U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[1U];
            vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[2U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[2U];
            vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[3U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[3U];
            vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[4U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[4U];
            vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[5U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[5U];
            vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[6U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[6U];
            vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[7U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[7U];
            vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_start = 0U;
            vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[0U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[0U];
            vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[1U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[1U];
            vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[2U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[2U];
            vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[3U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[3U];
            vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[4U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[4U];
            vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[5U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[5U];
            vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[6U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[6U];
            vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[7U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[7U];
            vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_label = 0U;
            vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__busy = 0U;
        } else {
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_done = 0U;
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_start = 0U;
            if ((8U & (IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__state))) {
                if ((4U & (IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__state))) {
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__state = 0U;
                } else if ((2U & (IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__state))) {
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__state = 0U;
                } else if ((1U & (IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__state))) {
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_done = 1U;
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_ready = 1U;
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__state = 0U;
                } else if (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_done) {
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[0U] 
                        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[0U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[1U] 
                        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[1U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[2U] 
                        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[2U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[3U] 
                        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[3U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[4U] 
                        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[4U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[5U] 
                        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[5U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[6U] 
                        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[6U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[7U] 
                        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[7U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[0U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[0U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[1U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[1U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[2U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[2U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[3U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[3U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[4U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[4U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[5U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[5U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[6U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[6U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[7U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[7U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_latched = 0U;
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[0U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[0U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[1U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[1U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[2U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[2U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[3U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[3U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[4U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[4U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[5U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[5U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[6U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[6U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[7U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[7U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[0U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[0U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[1U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[1U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[2U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[2U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[3U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[3U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[4U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[4U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[5U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[5U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[6U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[6U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[7U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[7U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[0U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[1U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[1U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[2U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[2U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[3U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[3U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[4U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[4U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[5U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[5U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[6U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[6U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[7U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[7U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[8U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[8U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[9U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[9U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xaU] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[0xaU];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xbU] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[0xbU];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xcU] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[0xcU];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xdU] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[0xdU];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xeU] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[0xeU];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xfU] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[0xfU];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__state = 9U;
                }
            } else if ((4U & (IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__state))) {
                if ((2U & (IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__state))) {
                    if ((1U & (IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__state))) {
                        if (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_ready) {
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__inner_hash[0U] 
                                = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[0U];
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__inner_hash[1U] 
                                = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[1U];
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__inner_hash[2U] 
                                = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[2U];
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__inner_hash[3U] 
                                = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[3U];
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__inner_hash[4U] 
                                = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[4U];
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__inner_hash[5U] 
                                = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[5U];
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__inner_hash[6U] 
                                = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[6U];
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__inner_hash[7U] 
                                = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[7U];
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__value[0U] 
                                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[0U];
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__value[1U] 
                                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[1U];
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__value[2U] 
                                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[2U];
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__value[3U] 
                                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[3U];
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__value[4U] 
                                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[4U];
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__value[5U] 
                                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[5U];
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__value[6U] 
                                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[6U];
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__value[7U] 
                                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[7U];
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__value[8U] 
                                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[8U];
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__value[9U] 
                                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[9U];
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__value[0xaU] 
                                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[0xaU];
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__value[0xbU] 
                                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[0xbU];
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__value[0xcU] 
                                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[0xcU];
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__value[0xdU] 
                                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[0xdU];
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__value[0xeU] 
                                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[0xeU];
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__value[0xfU] 
                                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[0xfU];
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__value[7U] 
                                = (0x80000000U | (0xffffffU 
                                                  & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__value[7U]));
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__value[8U] 
                                = ((0xffffffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__inner_hash[0U]) 
                                   | (0xff000000U & 
                                      __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__inner_hash[0U]));
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__value[9U] 
                                = ((0xffffffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__inner_hash[1U]) 
                                   | (0xff000000U & 
                                      __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__inner_hash[1U]));
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__value[0xaU] 
                                = ((0xffffffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__inner_hash[2U]) 
                                   | (0xff000000U & 
                                      __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__inner_hash[2U]));
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__value[0xbU] 
                                = ((0xffffffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__inner_hash[3U]) 
                                   | (0xff000000U & 
                                      __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__inner_hash[3U]));
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__value[0xcU] 
                                = ((0xffffffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__inner_hash[4U]) 
                                   | (0xff000000U & 
                                      __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__inner_hash[4U]));
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__value[0xdU] 
                                = ((0xffffffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__inner_hash[5U]) 
                                   | (0xff000000U & 
                                      __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__inner_hash[5U]));
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__value[0xeU] 
                                = ((0xffffffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__inner_hash[6U]) 
                                   | (0xff000000U & 
                                      __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__inner_hash[6U]));
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__value[0xfU] 
                                = ((0xffffffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__inner_hash[7U]) 
                                   | (0xff000000U & 
                                      __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__inner_hash[7U]));
                            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_start = 1U;
                            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__state = 8U;
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__value[0U] = 0x300U;
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__value[1U] = 0U;
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__Vfuncout[0U] 
                                = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__value[0U];
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__Vfuncout[1U] 
                                = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__value[1U];
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__Vfuncout[2U] 
                                = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__value[2U];
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__Vfuncout[3U] 
                                = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__value[3U];
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__Vfuncout[4U] 
                                = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__value[4U];
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__Vfuncout[5U] 
                                = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__value[5U];
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__Vfuncout[6U] 
                                = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__value[6U];
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__Vfuncout[7U] 
                                = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__value[7U];
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__Vfuncout[8U] 
                                = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__value[8U];
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__Vfuncout[9U] 
                                = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__value[9U];
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__Vfuncout[0xaU] 
                                = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__value[0xaU];
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__Vfuncout[0xbU] 
                                = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__value[0xbU];
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__Vfuncout[0xcU] 
                                = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__value[0xcU];
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__Vfuncout[0xdU] 
                                = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__value[0xdU];
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__Vfuncout[0xeU] 
                                = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__value[0xeU];
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__Vfuncout[0xfU] 
                                = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__value[0xfU];
                            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0U] 
                                = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__Vfuncout[0U];
                            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[1U] 
                                = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__Vfuncout[1U];
                            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[2U] 
                                = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__Vfuncout[2U];
                            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[3U] 
                                = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__Vfuncout[3U];
                            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[4U] 
                                = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__Vfuncout[4U];
                            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[5U] 
                                = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__Vfuncout[5U];
                            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[6U] 
                                = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__Vfuncout[6U];
                            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[7U] 
                                = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__Vfuncout[7U];
                            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[8U] 
                                = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__Vfuncout[8U];
                            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[9U] 
                                = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__Vfuncout[9U];
                            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xaU] 
                                = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__Vfuncout[0xaU];
                            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xbU] 
                                = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__Vfuncout[0xbU];
                            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xcU] 
                                = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__Vfuncout[0xcU];
                            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xdU] 
                                = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__Vfuncout[0xdU];
                            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xeU] 
                                = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__Vfuncout[0xeU];
                            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xfU] 
                                = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__outer_tail_block__29__Vfuncout[0xfU];
                        }
                    } else if (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_done) {
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[0U] 
                            = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[0U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[1U] 
                            = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[1U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[2U] 
                            = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[2U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[3U] 
                            = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[3U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[4U] 
                            = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[4U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[5U] 
                            = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[5U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[6U] 
                            = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[6U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[7U] 
                            = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[7U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__state = 7U;
                    }
                } else if ((1U & (IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__state))) {
                    if (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_ready) {
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key[0U] 
                            = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[0U];
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key[1U] 
                            = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[1U];
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key[2U] 
                            = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[2U];
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key[3U] 
                            = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[3U];
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key[4U] 
                            = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[4U];
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key[5U] 
                            = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[5U];
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key[6U] 
                            = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[6U];
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key[7U] 
                            = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[7U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[0U] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_ha51a22ca_0[0U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[1U] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_ha51a22ca_0[1U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[2U] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_ha51a22ca_0[2U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[3U] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_ha51a22ca_0[3U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[4U] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_ha51a22ca_0[4U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[5U] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_ha51a22ca_0[5U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[6U] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_ha51a22ca_0[6U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[7U] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_ha51a22ca_0[7U];
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[0U] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[0U];
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[1U] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[1U];
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[2U] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[2U];
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[3U] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[3U];
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[4U] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[4U];
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[5U] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[5U];
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[6U] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[6U];
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[7U] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[7U];
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[8U] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[8U];
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[9U] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[9U];
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[0xaU] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[0xaU];
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[0xbU] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[0xbU];
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[0xcU] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[0xcU];
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[0xdU] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[0xdU];
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[0xeU] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[0xeU];
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[0xfU] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[0xfU];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_start = 1U;
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__state = 6U;
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key_byte 
                            = (__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key[7U] 
                               >> 0x18U);
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[0xfU] 
                            = ((0xffffffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[0xfU]) 
                               | (0xff000000U & (0x5c000000U 
                                                 ^ 
                                                 ((IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key_byte) 
                                                  << 0x18U))));
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key_byte 
                            = (0xffU & (__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key[7U] 
                                        >> 0x10U));
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[0xfU] 
                            = ((0xff00ffffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[0xfU]) 
                               | (0xffff0000U & (0x5c0000U 
                                                 ^ 
                                                 ((IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key_byte) 
                                                  << 0x10U))));
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key_byte 
                            = (0xffU & (__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key[7U] 
                                        >> 8U));
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[0xfU] 
                            = ((0xffff00ffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[0xfU]) 
                               | (0xffffff00U & (0x5c00U 
                                                 ^ 
                                                 ((IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key_byte) 
                                                  << 8U))));
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key_byte 
                            = (0xffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key[7U]);
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[0xfU] 
                            = ((0xffffff00U & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[0xfU]) 
                               | (0x5cU ^ (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key_byte)));
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key_byte 
                            = (__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key[6U] 
                               >> 0x18U);
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[0xeU] 
                            = ((0xffffffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[0xeU]) 
                               | (0xff000000U & (0x5c000000U 
                                                 ^ 
                                                 ((IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key_byte) 
                                                  << 0x18U))));
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key_byte 
                            = (0xffU & (__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key[6U] 
                                        >> 0x10U));
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[0xeU] 
                            = ((0xff00ffffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[0xeU]) 
                               | (0xffff0000U & (0x5c0000U 
                                                 ^ 
                                                 ((IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key_byte) 
                                                  << 0x10U))));
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key_byte 
                            = (0xffU & (__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key[6U] 
                                        >> 8U));
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[0xeU] 
                            = ((0xffff00ffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[0xeU]) 
                               | (0xffffff00U & (0x5c00U 
                                                 ^ 
                                                 ((IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key_byte) 
                                                  << 8U))));
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key_byte 
                            = (0xffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key[6U]);
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[0xeU] 
                            = ((0xffffff00U & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[0xeU]) 
                               | (0x5cU ^ (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key_byte)));
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key_byte 
                            = (__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key[5U] 
                               >> 0x18U);
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[0xdU] 
                            = ((0xffffffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[0xdU]) 
                               | (0xff000000U & (0x5c000000U 
                                                 ^ 
                                                 ((IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key_byte) 
                                                  << 0x18U))));
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key_byte 
                            = (0xffU & (__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key[5U] 
                                        >> 0x10U));
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[0xdU] 
                            = ((0xff00ffffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[0xdU]) 
                               | (0xffff0000U & (0x5c0000U 
                                                 ^ 
                                                 ((IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key_byte) 
                                                  << 0x10U))));
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key_byte 
                            = (0xffU & (__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key[5U] 
                                        >> 8U));
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[0xdU] 
                            = ((0xffff00ffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[0xdU]) 
                               | (0xffffff00U & (0x5c00U 
                                                 ^ 
                                                 ((IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key_byte) 
                                                  << 8U))));
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key_byte 
                            = (0xffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key[5U]);
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[0xdU] 
                            = ((0xffffff00U & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[0xdU]) 
                               | (0x5cU ^ (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key_byte)));
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key_byte 
                            = (__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key[4U] 
                               >> 0x18U);
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[0xcU] 
                            = ((0xffffffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[0xcU]) 
                               | (0xff000000U & (0x5c000000U 
                                                 ^ 
                                                 ((IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key_byte) 
                                                  << 0x18U))));
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key_byte 
                            = (0xffU & (__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key[4U] 
                                        >> 0x10U));
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[0xcU] 
                            = ((0xff00ffffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[0xcU]) 
                               | (0xffff0000U & (0x5c0000U 
                                                 ^ 
                                                 ((IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key_byte) 
                                                  << 0x10U))));
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key_byte 
                            = (0xffU & (__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key[4U] 
                                        >> 8U));
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[0xcU] 
                            = ((0xffff00ffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[0xcU]) 
                               | (0xffffff00U & (0x5c00U 
                                                 ^ 
                                                 ((IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key_byte) 
                                                  << 8U))));
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key_byte 
                            = (0xffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key[4U]);
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[0xcU] 
                            = ((0xffffff00U & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[0xcU]) 
                               | (0x5cU ^ (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key_byte)));
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key_byte 
                            = (__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key[3U] 
                               >> 0x18U);
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[0xbU] 
                            = ((0xffffffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[0xbU]) 
                               | (0xff000000U & (0x5c000000U 
                                                 ^ 
                                                 ((IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key_byte) 
                                                  << 0x18U))));
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key_byte 
                            = (0xffU & (__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key[3U] 
                                        >> 0x10U));
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[0xbU] 
                            = ((0xff00ffffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[0xbU]) 
                               | (0xffff0000U & (0x5c0000U 
                                                 ^ 
                                                 ((IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key_byte) 
                                                  << 0x10U))));
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key_byte 
                            = (0xffU & (__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key[3U] 
                                        >> 8U));
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[0xbU] 
                            = ((0xffff00ffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[0xbU]) 
                               | (0xffffff00U & (0x5c00U 
                                                 ^ 
                                                 ((IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key_byte) 
                                                  << 8U))));
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key_byte 
                            = (0xffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key[3U]);
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[0xbU] 
                            = ((0xffffff00U & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[0xbU]) 
                               | (0x5cU ^ (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key_byte)));
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key_byte 
                            = (__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key[2U] 
                               >> 0x18U);
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[0xaU] 
                            = ((0xffffffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[0xaU]) 
                               | (0xff000000U & (0x5c000000U 
                                                 ^ 
                                                 ((IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key_byte) 
                                                  << 0x18U))));
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key_byte 
                            = (0xffU & (__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key[2U] 
                                        >> 0x10U));
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[0xaU] 
                            = ((0xff00ffffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[0xaU]) 
                               | (0xffff0000U & (0x5c0000U 
                                                 ^ 
                                                 ((IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key_byte) 
                                                  << 0x10U))));
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key_byte 
                            = (0xffU & (__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key[2U] 
                                        >> 8U));
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[0xaU] 
                            = ((0xffff00ffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[0xaU]) 
                               | (0xffffff00U & (0x5c00U 
                                                 ^ 
                                                 ((IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key_byte) 
                                                  << 8U))));
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key_byte 
                            = (0xffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key[2U]);
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[0xaU] 
                            = ((0xffffff00U & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[0xaU]) 
                               | (0x5cU ^ (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key_byte)));
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key_byte 
                            = (__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key[1U] 
                               >> 0x18U);
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[9U] 
                            = ((0xffffffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[9U]) 
                               | (0xff000000U & (0x5c000000U 
                                                 ^ 
                                                 ((IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key_byte) 
                                                  << 0x18U))));
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key_byte 
                            = (0xffU & (__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key[1U] 
                                        >> 0x10U));
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[9U] 
                            = ((0xff00ffffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[9U]) 
                               | (0xffff0000U & (0x5c0000U 
                                                 ^ 
                                                 ((IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key_byte) 
                                                  << 0x10U))));
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key_byte 
                            = (0xffU & (__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key[1U] 
                                        >> 8U));
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[9U] 
                            = ((0xffff00ffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[9U]) 
                               | (0xffffff00U & (0x5c00U 
                                                 ^ 
                                                 ((IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key_byte) 
                                                  << 8U))));
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key_byte 
                            = (0xffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key[1U]);
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[9U] 
                            = ((0xffffff00U & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[9U]) 
                               | (0x5cU ^ (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key_byte)));
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key_byte 
                            = (__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key[0U] 
                               >> 0x18U);
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[8U] 
                            = ((0xffffffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[8U]) 
                               | (0xff000000U & (0x5c000000U 
                                                 ^ 
                                                 ((IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key_byte) 
                                                  << 0x18U))));
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key_byte 
                            = (0xffU & (__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key[0U] 
                                        >> 0x10U));
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[8U] 
                            = ((0xff00ffffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[8U]) 
                               | (0xffff0000U & (0x5c0000U 
                                                 ^ 
                                                 ((IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key_byte) 
                                                  << 0x10U))));
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key_byte 
                            = (0xffU & (__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key[0U] 
                                        >> 8U));
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[8U] 
                            = ((0xffff00ffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[8U]) 
                               | (0xffffff00U & (0x5c00U 
                                                 ^ 
                                                 ((IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key_byte) 
                                                  << 8U))));
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key_byte 
                            = (0xffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key[0U]);
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[7U] 
                            = (IData)((0x5cULL | ((QData)((IData)(
                                                                  (0x5c5c5cU 
                                                                   | (0x5c000000U 
                                                                      ^ 
                                                                      ((IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key_byte) 
                                                                       << 0x18U))))) 
                                                  << 8U)));
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[8U] 
                            = ((0xffffff00U & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[8U]) 
                               | (IData)(((0x5cULL 
                                           | ((QData)((IData)(
                                                              (0x5c5c5cU 
                                                               | (0x5c000000U 
                                                                  ^ 
                                                                  ((IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key_byte) 
                                                                   << 0x18U))))) 
                                              << 8U)) 
                                          >> 0x20U)));
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[0U] 
                            = (0x5c5c5c00U | (0xffU 
                                              & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[0U]));
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[1U] = 0x5c5c5c5cU;
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[2U] = 0x5c5c5c5cU;
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[3U] = 0x5c5c5c5cU;
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[4U] = 0x5c5c5c5cU;
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[5U] = 0x5c5c5c5cU;
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[6U] = 0x5c5c5c5cU;
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__key_byte = 0U;
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[0U] 
                            = (0x5cU | (0xffffff00U 
                                        & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[0U]));
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__Vfuncout[0U] 
                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[0U];
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__Vfuncout[1U] 
                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[1U];
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__Vfuncout[2U] 
                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[2U];
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__Vfuncout[3U] 
                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[3U];
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__Vfuncout[4U] 
                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[4U];
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__Vfuncout[5U] 
                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[5U];
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__Vfuncout[6U] 
                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[6U];
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__Vfuncout[7U] 
                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[7U];
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__Vfuncout[8U] 
                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[8U];
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__Vfuncout[9U] 
                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[9U];
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__Vfuncout[0xaU] 
                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[0xaU];
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__Vfuncout[0xbU] 
                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[0xbU];
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__Vfuncout[0xcU] 
                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[0xcU];
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__Vfuncout[0xdU] 
                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[0xdU];
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__Vfuncout[0xeU] 
                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[0xeU];
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__Vfuncout[0xfU] 
                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__value[0xfU];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0U] 
                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__Vfuncout[0U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[1U] 
                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__Vfuncout[1U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[2U] 
                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__Vfuncout[2U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[3U] 
                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__Vfuncout[3U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[4U] 
                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__Vfuncout[4U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[5U] 
                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__Vfuncout[5U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[6U] 
                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__Vfuncout[6U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[7U] 
                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__Vfuncout[7U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[8U] 
                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__Vfuncout[8U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[9U] 
                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__Vfuncout[9U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xaU] 
                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__Vfuncout[0xaU];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xbU] 
                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__Vfuncout[0xbU];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xcU] 
                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__Vfuncout[0xcU];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xdU] 
                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__Vfuncout[0xdU];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xeU] 
                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__Vfuncout[0xeU];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xfU] 
                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__30__Vfuncout[0xfU];
                    }
                } else if (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_done) {
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[0U] 
                        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[0U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[1U] 
                        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[1U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[2U] 
                        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[2U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[3U] 
                        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[3U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[4U] 
                        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[4U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[5U] 
                        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[5U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[6U] 
                        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[6U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[7U] 
                        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[7U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__state = 5U;
                }
            } else if ((2U & (IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__state))) {
                if ((1U & (IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__state))) {
                    if (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_ready) {
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__select 
                            = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_latched;
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__value[0U] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[0U];
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__value[1U] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[1U];
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__value[2U] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[2U];
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__value[3U] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[3U];
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__value[4U] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[4U];
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__value[5U] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[5U];
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__value[6U] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[6U];
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__value[7U] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[7U];
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__value[8U] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[8U];
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__value[9U] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[9U];
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__value[0xaU] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[0xaU];
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__value[0xbU] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[0xbU];
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__value[0xcU] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[0xcU];
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__value[0xdU] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[0xdU];
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__value[0xeU] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[0xeU];
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__value[0xfU] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[0xfU];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_start = 1U;
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__state = 4U;
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_length__32__select 
                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__select;
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_length__32__Vfuncout 
                            = ((0U == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_length__32__select))
                                ? 0xaU : ((1U == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_length__32__select))
                                           ? 0xbU : 
                                          ((2U == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_length__32__select))
                                            ? 0xbU : 0xfU)));
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__length 
                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_length__32__Vfuncout;
                        if (VL_LTS_III(32, 0U, __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__length)) {
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__select 
                                = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__select;
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__Vfuncout 
                                = ((0U == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__select))
                                    ? 0x63U : 0x75U);
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__value[0xfU] 
                                = ((0xffffffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__value[0xfU]) 
                                   | ((IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__Vfuncout) 
                                      << 0x18U));
                        }
                        if (VL_LTS_III(32, 1U, __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__length)) {
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__select 
                                = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__select;
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__Vfuncout 
                                = ((0U == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__select))
                                    ? 0x65U : 0x70U);
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__value[0xfU] 
                                = ((0xff00ffffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__value[0xfU]) 
                                   | ((IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__Vfuncout) 
                                      << 0x10U));
                        }
                        if (VL_LTS_III(32, 2U, __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__length)) {
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__select 
                                = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__select;
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__Vfuncout 
                                = ((0U == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__select))
                                    ? 0x5fU : 0x64U);
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__value[0xfU] 
                                = ((0xffff00ffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__value[0xfU]) 
                                   | ((IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__Vfuncout) 
                                      << 8U));
                        }
                        if (VL_LTS_III(32, 3U, __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__length)) {
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__select 
                                = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__select;
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__Vfuncout 
                                = ((0U == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__select))
                                    ? 0x63U : 0x61U);
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__value[0xfU] 
                                = ((0xffffff00U & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__value[0xfU]) 
                                   | (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__Vfuncout));
                        }
                        if (VL_LTS_III(32, 4U, __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__length)) {
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__select 
                                = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__select;
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__Vfuncout 
                                = ((0U == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__select))
                                    ? 0x68U : 0x74U);
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__value[0xeU] 
                                = ((0xffffffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__value[0xeU]) 
                                   | ((IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__Vfuncout) 
                                      << 0x18U));
                        }
                        if (VL_LTS_III(32, 5U, __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__length)) {
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__select 
                                = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__select;
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__Vfuncout 
                                = ((0U == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__select))
                                    ? 0x61U : 0x65U);
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__value[0xeU] 
                                = ((0xff00ffffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__value[0xeU]) 
                                   | ((IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__Vfuncout) 
                                      << 0x10U));
                        }
                        if (VL_LTS_III(32, 6U, __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__length)) {
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__select 
                                = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__select;
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__Vfuncout 
                                = ((0U == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__select))
                                    ? 0x6eU : 0x5fU);
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__value[0xeU] 
                                = ((0xffff00ffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__value[0xeU]) 
                                   | ((IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__Vfuncout) 
                                      << 8U));
                        }
                        if (VL_LTS_III(32, 7U, __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__length)) {
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__select 
                                = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__select;
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__Vfuncout 
                                = ((0U == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__select))
                                    ? 0x6eU : 0x6bU);
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__value[0xeU] 
                                = ((0xffffff00U & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__value[0xeU]) 
                                   | (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__Vfuncout));
                        }
                        if (VL_LTS_III(32, 8U, __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__length)) {
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__select 
                                = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__select;
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__Vfuncout = 0x65U;
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__value[0xdU] 
                                = (0x65000000U | (0xffffffU 
                                                  & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__value[0xdU]));
                        }
                        if (VL_LTS_III(32, 9U, __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__length)) {
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__select 
                                = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__select;
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__Vfuncout 
                                = ((0U == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__select))
                                    ? 0x6cU : 0x79U);
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__value[0xdU] 
                                = ((0xff00ffffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__value[0xdU]) 
                                   | ((IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__Vfuncout) 
                                      << 0x10U));
                        }
                        if (VL_LTS_III(32, 0xaU, __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__length)) {
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__select 
                                = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__select;
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__Vfuncout 
                                = ((0U == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__select))
                                    ? 0U : ((1U == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__select))
                                             ? 0x31U
                                             : ((2U 
                                                 == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__select))
                                                 ? 0x32U
                                                 : 0x73U)));
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__value[0xdU] 
                                = ((0xffff00ffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__value[0xdU]) 
                                   | ((IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__Vfuncout) 
                                      << 8U));
                        }
                        if (VL_LTS_III(32, 0xbU, __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__length)) {
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__select 
                                = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__select;
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__Vfuncout 
                                = ((0U == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__select))
                                    ? 0U : ((1U == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__select))
                                             ? 0U : 
                                            ((2U == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__select))
                                              ? 0U : 0x65U)));
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__value[0xdU] 
                                = ((0xffffff00U & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__value[0xdU]) 
                                   | (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__Vfuncout));
                        }
                        if (VL_LTS_III(32, 0xcU, __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__length)) {
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__select 
                                = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__select;
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__Vfuncout 
                                = ((0U == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__select))
                                    ? 0U : ((1U == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__select))
                                             ? 0U : 
                                            ((2U == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__select))
                                              ? 0U : 0x65U)));
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__value[0xcU] 
                                = ((0xffffffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__value[0xcU]) 
                                   | ((IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__Vfuncout) 
                                      << 0x18U));
                        }
                        if (VL_LTS_III(32, 0xdU, __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__length)) {
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__select 
                                = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__select;
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__Vfuncout 
                                = ((0U == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__select))
                                    ? 0U : ((1U == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__select))
                                             ? 0U : 
                                            ((2U == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__select))
                                              ? 0U : 0x65U)));
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__value[0xcU] 
                                = ((0xff00ffffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__value[0xcU]) 
                                   | ((IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__Vfuncout) 
                                      << 0x10U));
                        }
                        if (VL_LTS_III(32, 0xeU, __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__length)) {
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__select 
                                = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__select;
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__Vfuncout 
                                = ((0U == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__select))
                                    ? 0U : ((1U == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__select))
                                             ? 0U : 
                                            ((2U == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__select))
                                              ? 0U : 0x64U)));
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__value[0xcU] 
                                = ((0xffff00ffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__value[0xcU]) 
                                   | ((IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_byte__33__Vfuncout) 
                                      << 8U));
                        }
                        VL_ASSIGNSEL_WI(512,8,(0x1ffU 
                                               & (((IData)(0x1ffU) 
                                                   - 
                                                   VL_SHIFTL_III(9,32,32, __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__length, 3U)) 
                                                  - (IData)(7U))), __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__value, 1U);
                        VL_ASSIGNSEL_WI(512,8,(0x1ffU 
                                               & (((IData)(0x1ffU) 
                                                   - 
                                                   VL_SHIFTL_III(9,32,32, 
                                                                 ((IData)(1U) 
                                                                  + __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__length), 3U)) 
                                                  - (IData)(7U))), __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__value, 0x80U);
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__value[0U] 
                            = (IData)(VL_MULS_QQQ(64, 8ULL, 
                                                  (0x41ULL 
                                                   + 
                                                   VL_EXTENDS_QI(64,32, __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__length))));
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__value[1U] 
                            = (IData)((VL_MULS_QQQ(64, 8ULL, 
                                                   (0x41ULL 
                                                    + 
                                                    VL_EXTENDS_QI(64,32, __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__length))) 
                                       >> 0x20U));
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__Vfuncout[0U] 
                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__value[0U];
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__Vfuncout[1U] 
                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__value[1U];
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__Vfuncout[2U] 
                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__value[2U];
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__Vfuncout[3U] 
                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__value[3U];
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__Vfuncout[4U] 
                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__value[4U];
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__Vfuncout[5U] 
                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__value[5U];
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__Vfuncout[6U] 
                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__value[6U];
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__Vfuncout[7U] 
                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__value[7U];
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__Vfuncout[8U] 
                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__value[8U];
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__Vfuncout[9U] 
                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__value[9U];
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__Vfuncout[0xaU] 
                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__value[0xaU];
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__Vfuncout[0xbU] 
                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__value[0xbU];
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__Vfuncout[0xcU] 
                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__value[0xcU];
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__Vfuncout[0xdU] 
                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__value[0xdU];
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__Vfuncout[0xeU] 
                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__value[0xeU];
                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__Vfuncout[0xfU] 
                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__value[0xfU];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0U] 
                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__Vfuncout[0U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[1U] 
                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__Vfuncout[1U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[2U] 
                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__Vfuncout[2U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[3U] 
                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__Vfuncout[3U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[4U] 
                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__Vfuncout[4U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[5U] 
                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__Vfuncout[5U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[6U] 
                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__Vfuncout[6U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[7U] 
                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__Vfuncout[7U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[8U] 
                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__Vfuncout[8U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[9U] 
                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__Vfuncout[9U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xaU] 
                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__Vfuncout[0xaU];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xbU] 
                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__Vfuncout[0xbU];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xcU] 
                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__Vfuncout[0xcU];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xdU] 
                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__Vfuncout[0xdU];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xeU] 
                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__Vfuncout[0xeU];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xfU] 
                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_tail_block__31__Vfuncout[0xfU];
                    }
                } else if (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_done) {
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[0U] 
                        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[0U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[1U] 
                        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[1U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[2U] 
                        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[2U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[3U] 
                        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[3U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[4U] 
                        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[4U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[5U] 
                        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[5U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[6U] 
                        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[6U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[7U] 
                        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[7U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__state = 3U;
                }
            } else if ((1U & (IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__state))) {
                if (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_ready) {
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key[0U] 
                        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[0U];
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key[1U] 
                        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[1U];
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key[2U] 
                        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[2U];
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key[3U] 
                        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[3U];
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key[4U] 
                        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[4U];
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key[5U] 
                        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[5U];
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key[6U] 
                        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[6U];
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key[7U] 
                        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[7U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[0U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_ha51a22ca_0[0U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[1U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_ha51a22ca_0[1U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[2U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_ha51a22ca_0[2U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[3U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_ha51a22ca_0[3U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[4U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_ha51a22ca_0[4U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[5U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_ha51a22ca_0[5U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[6U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_ha51a22ca_0[6U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[7U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_ha51a22ca_0[7U];
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[0U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[0U];
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[1U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[1U];
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[2U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[2U];
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[3U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[3U];
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[4U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[4U];
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[5U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[5U];
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[6U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[6U];
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[7U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[7U];
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[8U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[8U];
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[9U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[9U];
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[0xaU] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[0xaU];
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[0xbU] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[0xbU];
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[0xcU] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[0xcU];
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[0xdU] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[0xdU];
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[0xeU] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[0xeU];
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[0xfU] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[0xfU];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_start = 1U;
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__state = 2U;
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key_byte 
                        = (__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key[7U] 
                           >> 0x18U);
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[0xfU] 
                        = ((0xffffffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[0xfU]) 
                           | (0xff000000U & (0x36000000U 
                                             ^ ((IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key_byte) 
                                                << 0x18U))));
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key_byte 
                        = (0xffU & (__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key[7U] 
                                    >> 0x10U));
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[0xfU] 
                        = ((0xff00ffffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[0xfU]) 
                           | (0xffff0000U & (0x360000U 
                                             ^ ((IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key_byte) 
                                                << 0x10U))));
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key_byte 
                        = (0xffU & (__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key[7U] 
                                    >> 8U));
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[0xfU] 
                        = ((0xffff00ffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[0xfU]) 
                           | (0xffffff00U & (0x3600U 
                                             ^ ((IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key_byte) 
                                                << 8U))));
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key_byte 
                        = (0xffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key[7U]);
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[0xfU] 
                        = ((0xffffff00U & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[0xfU]) 
                           | (0x36U ^ (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key_byte)));
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key_byte 
                        = (__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key[6U] 
                           >> 0x18U);
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[0xeU] 
                        = ((0xffffffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[0xeU]) 
                           | (0xff000000U & (0x36000000U 
                                             ^ ((IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key_byte) 
                                                << 0x18U))));
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key_byte 
                        = (0xffU & (__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key[6U] 
                                    >> 0x10U));
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[0xeU] 
                        = ((0xff00ffffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[0xeU]) 
                           | (0xffff0000U & (0x360000U 
                                             ^ ((IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key_byte) 
                                                << 0x10U))));
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key_byte 
                        = (0xffU & (__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key[6U] 
                                    >> 8U));
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[0xeU] 
                        = ((0xffff00ffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[0xeU]) 
                           | (0xffffff00U & (0x3600U 
                                             ^ ((IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key_byte) 
                                                << 8U))));
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key_byte 
                        = (0xffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key[6U]);
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[0xeU] 
                        = ((0xffffff00U & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[0xeU]) 
                           | (0x36U ^ (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key_byte)));
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key_byte 
                        = (__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key[5U] 
                           >> 0x18U);
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[0xdU] 
                        = ((0xffffffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[0xdU]) 
                           | (0xff000000U & (0x36000000U 
                                             ^ ((IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key_byte) 
                                                << 0x18U))));
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key_byte 
                        = (0xffU & (__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key[5U] 
                                    >> 0x10U));
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[0xdU] 
                        = ((0xff00ffffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[0xdU]) 
                           | (0xffff0000U & (0x360000U 
                                             ^ ((IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key_byte) 
                                                << 0x10U))));
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key_byte 
                        = (0xffU & (__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key[5U] 
                                    >> 8U));
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[0xdU] 
                        = ((0xffff00ffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[0xdU]) 
                           | (0xffffff00U & (0x3600U 
                                             ^ ((IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key_byte) 
                                                << 8U))));
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key_byte 
                        = (0xffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key[5U]);
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[0xdU] 
                        = ((0xffffff00U & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[0xdU]) 
                           | (0x36U ^ (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key_byte)));
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key_byte 
                        = (__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key[4U] 
                           >> 0x18U);
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[0xcU] 
                        = ((0xffffffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[0xcU]) 
                           | (0xff000000U & (0x36000000U 
                                             ^ ((IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key_byte) 
                                                << 0x18U))));
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key_byte 
                        = (0xffU & (__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key[4U] 
                                    >> 0x10U));
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[0xcU] 
                        = ((0xff00ffffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[0xcU]) 
                           | (0xffff0000U & (0x360000U 
                                             ^ ((IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key_byte) 
                                                << 0x10U))));
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key_byte 
                        = (0xffU & (__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key[4U] 
                                    >> 8U));
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[0xcU] 
                        = ((0xffff00ffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[0xcU]) 
                           | (0xffffff00U & (0x3600U 
                                             ^ ((IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key_byte) 
                                                << 8U))));
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key_byte 
                        = (0xffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key[4U]);
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[0xcU] 
                        = ((0xffffff00U & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[0xcU]) 
                           | (0x36U ^ (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key_byte)));
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key_byte 
                        = (__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key[3U] 
                           >> 0x18U);
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[0xbU] 
                        = ((0xffffffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[0xbU]) 
                           | (0xff000000U & (0x36000000U 
                                             ^ ((IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key_byte) 
                                                << 0x18U))));
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key_byte 
                        = (0xffU & (__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key[3U] 
                                    >> 0x10U));
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[0xbU] 
                        = ((0xff00ffffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[0xbU]) 
                           | (0xffff0000U & (0x360000U 
                                             ^ ((IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key_byte) 
                                                << 0x10U))));
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key_byte 
                        = (0xffU & (__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key[3U] 
                                    >> 8U));
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[0xbU] 
                        = ((0xffff00ffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[0xbU]) 
                           | (0xffffff00U & (0x3600U 
                                             ^ ((IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key_byte) 
                                                << 8U))));
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key_byte 
                        = (0xffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key[3U]);
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[0xbU] 
                        = ((0xffffff00U & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[0xbU]) 
                           | (0x36U ^ (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key_byte)));
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key_byte 
                        = (__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key[2U] 
                           >> 0x18U);
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[0xaU] 
                        = ((0xffffffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[0xaU]) 
                           | (0xff000000U & (0x36000000U 
                                             ^ ((IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key_byte) 
                                                << 0x18U))));
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key_byte 
                        = (0xffU & (__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key[2U] 
                                    >> 0x10U));
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[0xaU] 
                        = ((0xff00ffffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[0xaU]) 
                           | (0xffff0000U & (0x360000U 
                                             ^ ((IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key_byte) 
                                                << 0x10U))));
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key_byte 
                        = (0xffU & (__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key[2U] 
                                    >> 8U));
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[0xaU] 
                        = ((0xffff00ffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[0xaU]) 
                           | (0xffffff00U & (0x3600U 
                                             ^ ((IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key_byte) 
                                                << 8U))));
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key_byte 
                        = (0xffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key[2U]);
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[0xaU] 
                        = ((0xffffff00U & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[0xaU]) 
                           | (0x36U ^ (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key_byte)));
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key_byte 
                        = (__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key[1U] 
                           >> 0x18U);
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[9U] 
                        = ((0xffffffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[9U]) 
                           | (0xff000000U & (0x36000000U 
                                             ^ ((IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key_byte) 
                                                << 0x18U))));
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key_byte 
                        = (0xffU & (__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key[1U] 
                                    >> 0x10U));
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[9U] 
                        = ((0xff00ffffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[9U]) 
                           | (0xffff0000U & (0x360000U 
                                             ^ ((IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key_byte) 
                                                << 0x10U))));
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key_byte 
                        = (0xffU & (__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key[1U] 
                                    >> 8U));
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[9U] 
                        = ((0xffff00ffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[9U]) 
                           | (0xffffff00U & (0x3600U 
                                             ^ ((IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key_byte) 
                                                << 8U))));
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key_byte 
                        = (0xffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key[1U]);
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[9U] 
                        = ((0xffffff00U & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[9U]) 
                           | (0x36U ^ (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key_byte)));
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key_byte 
                        = (__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key[0U] 
                           >> 0x18U);
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[8U] 
                        = ((0xffffffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[8U]) 
                           | (0xff000000U & (0x36000000U 
                                             ^ ((IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key_byte) 
                                                << 0x18U))));
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key_byte 
                        = (0xffU & (__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key[0U] 
                                    >> 0x10U));
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[8U] 
                        = ((0xff00ffffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[8U]) 
                           | (0xffff0000U & (0x360000U 
                                             ^ ((IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key_byte) 
                                                << 0x10U))));
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key_byte 
                        = (0xffU & (__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key[0U] 
                                    >> 8U));
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[8U] 
                        = ((0xffff00ffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[8U]) 
                           | (0xffffff00U & (0x3600U 
                                             ^ ((IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key_byte) 
                                                << 8U))));
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key_byte 
                        = (0xffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key[0U]);
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[7U] 
                        = (IData)((0x36ULL | ((QData)((IData)(
                                                              (0x363636U 
                                                               | (0x36000000U 
                                                                  ^ 
                                                                  ((IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key_byte) 
                                                                   << 0x18U))))) 
                                              << 8U)));
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[8U] 
                        = ((0xffffff00U & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[8U]) 
                           | (IData)(((0x36ULL | ((QData)((IData)(
                                                                  (0x363636U 
                                                                   | (0x36000000U 
                                                                      ^ 
                                                                      ((IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key_byte) 
                                                                       << 0x18U))))) 
                                                  << 8U)) 
                                      >> 0x20U)));
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[0U] 
                        = (0x36363600U | (0xffU & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[0U]));
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[1U] = 0x36363636U;
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[2U] = 0x36363636U;
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[3U] = 0x36363636U;
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[4U] = 0x36363636U;
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[5U] = 0x36363636U;
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[6U] = 0x36363636U;
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__key_byte = 0U;
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[0U] 
                        = (0x36U | (0xffffff00U & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[0U]));
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__Vfuncout[0U] 
                        = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[0U];
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__Vfuncout[1U] 
                        = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[1U];
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__Vfuncout[2U] 
                        = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[2U];
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__Vfuncout[3U] 
                        = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[3U];
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__Vfuncout[4U] 
                        = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[4U];
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__Vfuncout[5U] 
                        = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[5U];
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__Vfuncout[6U] 
                        = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[6U];
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__Vfuncout[7U] 
                        = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[7U];
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__Vfuncout[8U] 
                        = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[8U];
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__Vfuncout[9U] 
                        = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[9U];
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__Vfuncout[0xaU] 
                        = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[0xaU];
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__Vfuncout[0xbU] 
                        = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[0xbU];
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__Vfuncout[0xcU] 
                        = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[0xcU];
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__Vfuncout[0xdU] 
                        = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[0xdU];
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__Vfuncout[0xeU] 
                        = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[0xeU];
                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__Vfuncout[0xfU] 
                        = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__value[0xfU];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0U] 
                        = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__Vfuncout[0U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[1U] 
                        = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__Vfuncout[1U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[2U] 
                        = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__Vfuncout[2U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[3U] 
                        = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__Vfuncout[3U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[4U] 
                        = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__Vfuncout[4U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[5U] 
                        = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__Vfuncout[5U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[6U] 
                        = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__Vfuncout[6U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[7U] 
                        = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__Vfuncout[7U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[8U] 
                        = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__Vfuncout[8U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[9U] 
                        = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__Vfuncout[9U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xaU] 
                        = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__Vfuncout[0xaU];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xbU] 
                        = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__Vfuncout[0xbU];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xcU] 
                        = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__Vfuncout[0xcU];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xdU] 
                        = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__Vfuncout[0xdU];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xeU] 
                        = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__Vfuncout[0xeU];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xfU] 
                        = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_pad_block__34__Vfuncout[0xfU];
                }
            } else if (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_start) {
                __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[0U] 
                    = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[0U];
                __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[1U] 
                    = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[1U];
                __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[2U] 
                    = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[2U];
                __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[3U] 
                    = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[3U];
                __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[4U] 
                    = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[4U];
                __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[5U] 
                    = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[5U];
                __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[6U] 
                    = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[6U];
                __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[7U] 
                    = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[7U];
                __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_latched 
                    = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_label;
                __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[0U] 
                    = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[0U];
                __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[1U] 
                    = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[1U];
                __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[2U] 
                    = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[2U];
                __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[3U] 
                    = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[3U];
                __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[4U] 
                    = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[4U];
                __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[5U] 
                    = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[5U];
                __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[6U] 
                    = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[6U];
                __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[7U] 
                    = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[7U];
                __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_ready = 0U;
                __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__state = 1U;
            }
            vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__done = 0U;
            vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__seed_accepted = 0U;
            vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__derive_accepted = 0U;
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__key_install_valid = 0U;
            vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[0U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[0U];
            vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[1U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[1U];
            vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[2U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[2U];
            vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[3U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[3U];
            vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[4U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[4U];
            vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[5U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[5U];
            vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[6U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[6U];
            vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[7U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[7U];
            vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_start = 0U;
            if (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__clear_error) {
                vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__operation_error = 0U;
            }
            if ((0x10U & (IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__state))) {
                __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__state = 0U;
            } else if ((8U & (IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__state))) {
                if ((4U & (IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__state))) {
                    if ((2U & (IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__state))) {
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__state = 0U;
                    } else if ((1U & (IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__state))) {
                        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__busy = 0U;
                        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__done = 1U;
                        if (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__command_was_seed) {
                            vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__seed_accepted = 1U;
                        } else {
                            vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__derive_accepted = 1U;
                        }
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__state = 0U;
                    } else if (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_valid) {
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__generation 
                            = ((IData)(1U) + vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__generation);
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[0U] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[0U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[1U] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[1U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[2U] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[2U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[3U] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[3U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[4U] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[4U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[5U] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[5U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[6U] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[6U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[7U] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[7U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__state = 0xdU;
                    }
                } else if ((2U & (IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__state))) {
                    if ((1U & (IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__state))) {
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__key_install_valid = 1U;
                        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_direction = 1U;
                        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[0U] 
                            = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[0U];
                        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[1U] 
                            = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[1U];
                        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[2U] 
                            = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[2U];
                        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[3U] 
                            = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[3U];
                        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[4U] 
                            = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[4U];
                        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[5U] 
                            = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[5U];
                        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[6U] 
                            = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[6U];
                        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[7U] 
                            = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[7U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__state = 0xcU;
                    } else if (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_valid) {
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[0U] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[0U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[1U] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[1U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[2U] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[2U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[3U] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[3U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[4U] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[4U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[5U] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[5U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[6U] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[6U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[7U] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[7U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__state = 0xbU;
                    }
                } else if ((1U & (IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__state))) {
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__key_install_valid = 1U;
                    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_direction = 0U;
                    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[0U] 
                        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[0U];
                    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[1U] 
                        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[1U];
                    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[2U] 
                        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[2U];
                    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[3U] 
                        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[3U];
                    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[4U] 
                        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[4U];
                    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[5U] 
                        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[5U];
                    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[6U] 
                        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[6U];
                    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[7U] 
                        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[7U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__state = 0xaU;
                } else if (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_done) {
                    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[0U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[0U];
                    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[1U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[1U];
                    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[2U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[2U];
                    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[3U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[3U];
                    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[4U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[4U];
                    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[5U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[5U];
                    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[6U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[6U];
                    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[7U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[7U];
                    if ((0U == ((((((((Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[0U] 
                                       ^ vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[0U]) 
                                      | (Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[1U] 
                                         ^ vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[1U])) 
                                     | (Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[2U] 
                                        ^ vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[2U])) 
                                    | (Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[3U] 
                                       ^ vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[3U])) 
                                   | (Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[4U] 
                                      ^ vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[4U])) 
                                  | (Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[5U] 
                                     ^ vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[5U])) 
                                 | (Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[6U] 
                                    ^ vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[6U])) 
                                | (Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[7U] 
                                   ^ vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[7U])))) {
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[0U] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[0U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[1U] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[1U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[2U] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[2U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[3U] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[3U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[4U] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[4U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[5U] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[5U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[6U] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[6U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[7U] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[7U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[0U] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[0U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[1U] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[1U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[2U] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[2U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[3U] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[3U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[4U] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[4U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[5U] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[5U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[6U] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[6U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[7U] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[7U];
                        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__operation_error = 1U;
                        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__busy = 0U;
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__state = 0U;
                    } else {
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[0U] 
                            = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[0U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[1U] 
                            = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[1U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[2U] 
                            = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[2U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[3U] 
                            = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[3U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[4U] 
                            = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[4U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[5U] 
                            = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[5U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[6U] 
                            = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[6U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[7U] 
                            = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[7U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__state = 9U;
                    }
                }
            } else if ((4U & (IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__state))) {
                if ((2U & (IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__state))) {
                    if ((1U & (IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__state))) {
                        if (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_ready) {
                            vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[0U] 
                                = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[0U];
                            vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[1U] 
                                = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[1U];
                            vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[2U] 
                                = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[2U];
                            vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[3U] 
                                = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[3U];
                            vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[4U] 
                                = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[4U];
                            vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[5U] 
                                = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[5U];
                            vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[6U] 
                                = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[6U];
                            vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[7U] 
                                = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[7U];
                            vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_label = 3U;
                            vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_start = 1U;
                            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__state = 8U;
                        }
                    } else if (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_done) {
                        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[0U] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[0U];
                        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[1U] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[1U];
                        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[2U] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[2U];
                        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[3U] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[3U];
                        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[4U] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[4U];
                        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[5U] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[5U];
                        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[6U] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[6U];
                        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[7U] 
                            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[7U];
                        if ((0U == ((((((((Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[0U] 
                                           ^ vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[0U]) 
                                          | (Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[1U] 
                                             ^ vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[1U])) 
                                         | (Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[2U] 
                                            ^ vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[2U])) 
                                        | (Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[3U] 
                                           ^ vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[3U])) 
                                       | (Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[4U] 
                                          ^ vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[4U])) 
                                      | (Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[5U] 
                                         ^ vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[5U])) 
                                     | (Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[6U] 
                                        ^ vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[6U])) 
                                    | (Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[7U] 
                                       ^ vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[7U])))) {
                            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[0U] 
                                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[0U];
                            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[1U] 
                                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[1U];
                            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[2U] 
                                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[2U];
                            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[3U] 
                                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[3U];
                            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[4U] 
                                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[4U];
                            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[5U] 
                                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[5U];
                            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[6U] 
                                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[6U];
                            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[7U] 
                                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[7U];
                            vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__operation_error = 1U;
                            vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__busy = 0U;
                            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__state = 0U;
                        } else {
                            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[0U] 
                                = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[0U];
                            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[1U] 
                                = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[1U];
                            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[2U] 
                                = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[2U];
                            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[3U] 
                                = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[3U];
                            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[4U] 
                                = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[4U];
                            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[5U] 
                                = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[5U];
                            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[6U] 
                                = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[6U];
                            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[7U] 
                                = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[7U];
                            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__state = 7U;
                        }
                    }
                } else if ((1U & (IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__state))) {
                    if (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_ready) {
                        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[0U] 
                            = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[0U];
                        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[1U] 
                            = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[1U];
                        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[2U] 
                            = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[2U];
                        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[3U] 
                            = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[3U];
                        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[4U] 
                            = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[4U];
                        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[5U] 
                            = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[5U];
                        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[6U] 
                            = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[6U];
                        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[7U] 
                            = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[7U];
                        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_label = 2U;
                        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_start = 1U;
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__state = 6U;
                    }
                } else if (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_done) {
                    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[0U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[0U];
                    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[1U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[1U];
                    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[2U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[2U];
                    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[3U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[3U];
                    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[4U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[4U];
                    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[5U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[5U];
                    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[6U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[6U];
                    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[7U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[7U];
                    if ((0U == ((((((((Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[0U] 
                                       ^ vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[0U]) 
                                      | (Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[1U] 
                                         ^ vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[1U])) 
                                     | (Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[2U] 
                                        ^ vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[2U])) 
                                    | (Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[3U] 
                                       ^ vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[3U])) 
                                   | (Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[4U] 
                                      ^ vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[4U])) 
                                  | (Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[5U] 
                                     ^ vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[5U])) 
                                 | (Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[6U] 
                                    ^ vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[6U])) 
                                | (Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[7U] 
                                   ^ vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[7U])))) {
                        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__operation_error = 1U;
                        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__busy = 0U;
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__state = 0U;
                    } else {
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[0U] 
                            = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[0U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[1U] 
                            = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[1U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[2U] 
                            = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[2U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[3U] 
                            = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[3U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[4U] 
                            = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[4U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[5U] 
                            = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[5U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[6U] 
                            = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[6U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[7U] 
                            = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[7U];
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__state = 5U;
                    }
                }
            } else if ((2U & (IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__state))) {
                if ((1U & (IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__state))) {
                    if (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_ready) {
                        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[0U] 
                            = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[0U];
                        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[1U] 
                            = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[1U];
                        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[2U] 
                            = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[2U];
                        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[3U] 
                            = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[3U];
                        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[4U] 
                            = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[4U];
                        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[5U] 
                            = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[5U];
                        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[6U] 
                            = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[6U];
                        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[7U] 
                            = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[7U];
                        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_label = 1U;
                        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_start = 1U;
                        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__state = 4U;
                    }
                } else if (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_done) {
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[0U] 
                        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[0U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[1U] 
                        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[1U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[2U] 
                        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[2U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[3U] 
                        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[3U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[4U] 
                        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[4U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[5U] 
                        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[5U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[6U] 
                        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[6U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[7U] 
                        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[7U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[0U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[0U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[1U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[1U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[2U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[2U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[3U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[3U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[4U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[4U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[5U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[5U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[6U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[6U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[7U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[7U];
                    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[0U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[0U];
                    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[1U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[1U];
                    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[2U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[2U];
                    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[3U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[3U];
                    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[4U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[4U];
                    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[5U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[5U];
                    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[6U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[6U];
                    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[7U] 
                        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[7U];
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__seeded = 1U;
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__state = 0xdU;
                }
            } else if ((1U & (IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__state))) {
                if (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_ready) {
                    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[0U] 
                        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[0U];
                    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[1U] 
                        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[1U];
                    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[2U] 
                        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[2U];
                    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[3U] 
                        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[3U];
                    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[4U] 
                        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[4U];
                    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[5U] 
                        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[5U];
                    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[6U] 
                        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[6U];
                    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[7U] 
                        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[7U];
                    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_label = 0U;
                    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_start = 1U;
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__state = 2U;
                }
            } else {
                vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__busy = 0U;
                if (((IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__seed_valid) 
                     | (IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__derive_valid))) {
                    if (((IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__seed_valid) 
                         & (IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__derive_valid))) {
                        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__operation_error = 1U;
                    } else if (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__operation_authorized) {
                        if (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__seed_valid) {
                            if (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__seeded) {
                                vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__operation_error = 1U;
                            } else {
                                __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[0U] 
                                    = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__export_master_key[0U];
                                __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[1U] 
                                    = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__export_master_key[1U];
                                __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[2U] 
                                    = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__export_master_key[2U];
                                __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[3U] 
                                    = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__export_master_key[3U];
                                __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[4U] 
                                    = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__export_master_key[4U];
                                __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[5U] 
                                    = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__export_master_key[5U];
                                __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[6U] 
                                    = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__export_master_key[6U];
                                __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[7U] 
                                    = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__export_master_key[7U];
                                __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__command_was_seed = 1U;
                                vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__busy = 1U;
                                __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__state = 1U;
                            }
                        } else if ((1U & ((~ (IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__seeded)) 
                                          | (0xffffffffU 
                                             == vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__generation)))) {
                            vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__operation_error = 1U;
                        } else {
                            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__command_was_seed = 0U;
                            vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__busy = 1U;
                            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__state = 3U;
                        }
                    } else {
                        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__operation_error = 1U;
                    }
                }
            }
        }
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__state 
            = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__state;
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[0U] 
            = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[0U];
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[1U] 
            = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[1U];
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[2U] 
            = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[2U];
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[3U] 
            = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[3U];
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[4U] 
            = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[4U];
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[5U] 
            = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[5U];
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[6U] 
            = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[6U];
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[7U] 
            = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[7U];
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_latched 
            = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_latched;
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[0U] 
            = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[0U];
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[1U] 
            = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[1U];
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[2U] 
            = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[2U];
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[3U] 
            = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[3U];
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[4U] 
            = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[4U];
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[5U] 
            = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[5U];
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[6U] 
            = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[6U];
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[7U] 
            = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[7U];
    } else {
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__state = 0U;
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_ready = 1U;
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_done = 0U;
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[0U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[0U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[1U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[1U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[2U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[2U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[3U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[3U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[4U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[4U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[5U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[5U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[6U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[6U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[7U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[7U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[0U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[0U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[1U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[1U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[2U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[2U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[3U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[3U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[4U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[4U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[5U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[5U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[6U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[6U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[7U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[7U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_latched = 0U;
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[0U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[0U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[1U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[1U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[2U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[2U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[3U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[3U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[4U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[4U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[5U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[5U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[6U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[6U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[7U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[7U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_start = 0U;
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[0U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[0U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[1U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[1U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[2U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[2U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[3U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[3U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[4U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[4U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[5U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[5U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[6U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[6U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[7U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[7U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[0U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[1U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[1U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[2U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[2U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[3U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[3U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[4U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[4U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[5U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[5U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[6U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[6U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[7U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[7U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[8U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[8U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[9U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[9U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xaU] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[0xaU];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xbU] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[0xbU];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xcU] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[0xcU];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xdU] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[0xdU];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xeU] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[0xeU];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xfU] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h93e1b771_0[0xfU];
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__state 
            = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__state;
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[0U] 
            = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[0U];
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[1U] 
            = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[1U];
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[2U] 
            = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[2U];
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[3U] 
            = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[3U];
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[4U] 
            = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[4U];
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[5U] 
            = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[5U];
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[6U] 
            = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[6U];
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[7U] 
            = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched[7U];
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_latched 
            = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_latched;
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[0U] 
            = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[0U];
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[1U] 
            = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[1U];
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[2U] 
            = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[2U];
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[3U] 
            = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[3U];
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[4U] 
            = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[4U];
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[5U] 
            = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[5U];
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[6U] 
            = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[6U];
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[7U] 
            = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest[7U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__key_install_valid = 0U;
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__state = 0U;
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[0U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[0U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[1U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[1U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[2U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[2U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[3U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[3U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[4U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[4U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[5U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[5U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[6U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[6U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[7U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[7U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[0U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[0U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[1U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[1U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[2U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[2U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[3U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[3U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[4U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[4U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[5U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[5U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[6U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[6U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[7U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[7U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[0U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[0U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[1U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[1U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[2U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[2U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[3U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[3U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[4U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[4U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[5U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[5U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[6U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[6U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[7U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[7U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[0U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[0U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[1U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[1U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[2U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[2U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[3U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[3U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[4U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[4U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[5U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[5U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[6U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[6U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[7U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[7U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__command_was_seed = 0U;
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__seeded = 0U;
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__busy = 0U;
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__done = 0U;
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__operation_error = 0U;
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__generation = 0U;
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__seed_accepted = 0U;
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__derive_accepted = 0U;
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_direction = 0U;
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[0U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[0U];
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[1U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[1U];
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[2U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[2U];
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[3U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[3U];
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[4U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[4U];
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[5U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[5U];
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[6U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[6U];
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[7U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[7U];
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_start = 0U;
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[0U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[0U];
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[1U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[1U];
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[2U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[2U];
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[3U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[3U];
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[4U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[4U];
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[5U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[5U];
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[6U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[6U];
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key[7U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[7U];
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_label = 0U;
    }
    if (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__rst_n) {
        if (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__internal_zeroize) {
            vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_ready = 1U;
            vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_done = 0U;
            vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[0U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[0U];
            vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[1U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[1U];
            vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[2U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[2U];
            vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[3U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[3U];
            vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[4U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[4U];
            vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[5U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[5U];
            vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[6U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[6U];
            vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[7U] 
                = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[7U];
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__round = 0U;
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__busy = 0U;
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__a = 0U;
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__b = 0U;
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__c = 0U;
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__d = 0U;
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__e = 0U;
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__f = 0U;
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__g = 0U;
            __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__h = 0U;
            __VdlySet__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base__v0 = 1U;
        } else {
            vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_done = 0U;
            if (((IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_start) 
                 & (~ (IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__busy)))) {
                __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base__v8 
                    = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[7U];
                __VdlySet__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base__v8 = 1U;
                __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v64 
                    = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xfU];
                __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__a 
                    = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[7U];
                __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__b 
                    = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[6U];
                __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__c 
                    = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[5U];
                __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__d 
                    = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[4U];
                __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__e 
                    = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[3U];
                __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__f 
                    = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[2U];
                __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__g 
                    = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[1U];
                __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__h 
                    = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[0U];
                __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__round = 0U;
                __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__busy = 1U;
                vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_ready = 0U;
                vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[0U] 
                    = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[0U];
                vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[1U] 
                    = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[1U];
                vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[2U] 
                    = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[2U];
                vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[3U] 
                    = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[3U];
                vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[4U] 
                    = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[4U];
                vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[5U] 
                    = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[5U];
                vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[6U] 
                    = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[6U];
                vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[7U] 
                    = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[7U];
                __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base__v9 
                    = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[6U];
                __VdlySet__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base__v9 = 1U;
                __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v65 
                    = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xeU];
                __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base__v10 
                    = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[5U];
                __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v66 
                    = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xdU];
                __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base__v11 
                    = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[4U];
                __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v67 
                    = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xcU];
                __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base__v12 
                    = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[3U];
                __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v68 
                    = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xbU];
                __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base__v13 
                    = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[2U];
                __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v69 
                    = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xaU];
                __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base__v14 
                    = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[1U];
                __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v70 
                    = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[9U];
                __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base__v15 
                    = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[0U];
                __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v71 
                    = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[8U];
                __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v72 
                    = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[7U];
                __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v73 
                    = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[6U];
                __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v74 
                    = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[5U];
                __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v75 
                    = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[4U];
                __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v76 
                    = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[3U];
                __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v77 
                    = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[2U];
                __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v78 
                    = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[1U];
                __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v79 
                    = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0U];
            } else if (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__busy) {
                if ((0x10U > (IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__round))) {
                    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__compress__DOT__wt 
                        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w
                        [(0x3fU & (IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__round))];
                } else {
                    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__compress__DOT__wt 
                        = (((([&]() {
                                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__small_sigma1__35__x 
                                            = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w
                                            [(0x3fU 
                                              & ((IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__round) 
                                                 - (IData)(2U)))];
                                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__small_sigma1__35__Vfuncout 
                                            = ((([&]() {
                                                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__36__x 
                                                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__small_sigma1__35__x;
                                                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__36__Vfuncout 
                                                            = 
                                                            (VL_SHIFTR_III(32,32,32, __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__36__x, 0x11U) 
                                                             | VL_SHIFTL_III(32,32,32, __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__36__x, 0xfU));
                                                    }(), __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__36__Vfuncout) 
                                                ^ ([&]() {
                                                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__37__x 
                                                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__small_sigma1__35__x;
                                                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__37__Vfuncout 
                                                            = 
                                                            (VL_SHIFTR_III(32,32,32, __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__37__x, 0x13U) 
                                                             | VL_SHIFTL_III(32,32,32, __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__37__x, 0xdU));
                                                    }(), __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__37__Vfuncout)) 
                                               ^ VL_SHIFTR_III(32,32,32, __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__small_sigma1__35__x, 0xaU));
                                    }(), __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__small_sigma1__35__Vfuncout) 
                             + vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w
                             [(0x3fU & ((IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__round) 
                                        - (IData)(7U)))]) 
                            + ([&]() {
                                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__small_sigma0__38__x 
                                        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w
                                        [(0x3fU & ((IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__round) 
                                                   - (IData)(0xfU)))];
                                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__small_sigma0__38__Vfuncout 
                                        = ((([&]() {
                                                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__39__x 
                                                        = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__small_sigma0__38__x;
                                                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__39__Vfuncout 
                                                        = 
                                                        (VL_SHIFTR_III(32,32,32, __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__39__x, 7U) 
                                                         | VL_SHIFTL_III(32,32,32, __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__39__x, 0x19U));
                                                }(), __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__39__Vfuncout) 
                                            ^ ([&]() {
                                                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__40__x 
                                                        = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__small_sigma0__38__x;
                                                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__40__Vfuncout 
                                                        = 
                                                        (VL_SHIFTR_III(32,32,32, __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__40__x, 0x12U) 
                                                         | VL_SHIFTL_III(32,32,32, __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__40__x, 0xeU));
                                                }(), __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__40__Vfuncout)) 
                                           ^ VL_SHIFTR_III(32,32,32, __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__small_sigma0__38__x, 3U));
                                }(), __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__small_sigma0__38__Vfuncout)) 
                           + vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w
                           [(0x3fU & ((IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__round) 
                                      - (IData)(0x10U)))]);
                    __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v128 
                        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__compress__DOT__wt;
                    __VdlyDim0__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v128 
                        = (0x3fU & (IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__round));
                    __VdlySet__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v128 = 1U;
                }
                vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__compress__DOT__t1 
                    = ((((vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__h 
                          + ([&]() {
                                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__big_sigma1__41__x 
                                            = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__e;
                                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__big_sigma1__41__Vfuncout 
                                            = ((([&]() {
                                                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__42__x 
                                                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__big_sigma1__41__x;
                                                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__42__Vfuncout 
                                                            = 
                                                            (VL_SHIFTR_III(32,32,32, __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__42__x, 6U) 
                                                             | VL_SHIFTL_III(32,32,32, __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__42__x, 0x1aU));
                                                    }(), __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__42__Vfuncout) 
                                                ^ ([&]() {
                                                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__43__x 
                                                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__big_sigma1__41__x;
                                                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__43__Vfuncout 
                                                            = 
                                                            (VL_SHIFTR_III(32,32,32, __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__43__x, 0xbU) 
                                                             | VL_SHIFTL_III(32,32,32, __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__43__x, 0x15U));
                                                    }(), __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__43__Vfuncout)) 
                                               ^ ([&]() {
                                                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__44__x 
                                                        = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__big_sigma1__41__x;
                                                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__44__Vfuncout 
                                                        = 
                                                        (VL_SHIFTR_III(32,32,32, __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__44__x, 0x19U) 
                                                         | VL_SHIFTL_III(32,32,32, __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__44__x, 7U));
                                                }(), __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__44__Vfuncout));
                                    }(), __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__big_sigma1__41__Vfuncout)) 
                         + ([&]() {
                                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__choose__45__z 
                                        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__g;
                                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__choose__45__y 
                                        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__f;
                                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__choose__45__x 
                                        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__e;
                                    __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__choose__45__Vfuncout 
                                        = ((__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__choose__45__x 
                                            & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__choose__45__y) 
                                           ^ ((~ __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__choose__45__x) 
                                              & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__choose__45__z));
                                }(), __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__choose__45__Vfuncout)) 
                        + ([&]() {
                                __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index 
                                    = (0x3fU & (IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__round));
                                __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__Vfuncout 
                                    = (((((((((0U == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index)) 
                                              | (1U 
                                                 == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))) 
                                             | (2U 
                                                == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))) 
                                            | (3U == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))) 
                                           | (4U == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))) 
                                          | (5U == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))) 
                                         | (6U == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))) 
                                        | (7U == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index)))
                                        ? ((0U == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))
                                            ? 0x428a2f98U
                                            : ((1U 
                                                == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))
                                                ? 0x71374491U
                                                : (
                                                   (2U 
                                                    == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))
                                                    ? 0xb5c0fbcfU
                                                    : 
                                                   ((3U 
                                                     == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))
                                                     ? 0xe9b5dba5U
                                                     : 
                                                    ((4U 
                                                      == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))
                                                      ? 0x3956c25bU
                                                      : 
                                                     ((5U 
                                                       == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))
                                                       ? 0x59f111f1U
                                                       : 
                                                      ((6U 
                                                        == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))
                                                        ? 0x923f82a4U
                                                        : 0xab1c5ed5U)))))))
                                        : (((((((((8U 
                                                   == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index)) 
                                                  | (9U 
                                                     == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))) 
                                                 | (0xaU 
                                                    == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))) 
                                                | (0xbU 
                                                   == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))) 
                                               | (0xcU 
                                                  == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))) 
                                              | (0xdU 
                                                 == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))) 
                                             | (0xeU 
                                                == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))) 
                                            | (0xfU 
                                               == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index)))
                                            ? ((8U 
                                                == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))
                                                ? 0xd807aa98U
                                                : (
                                                   (9U 
                                                    == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))
                                                    ? 0x12835b01U
                                                    : 
                                                   ((0xaU 
                                                     == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))
                                                     ? 0x243185beU
                                                     : 
                                                    ((0xbU 
                                                      == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))
                                                      ? 0x550c7dc3U
                                                      : 
                                                     ((0xcU 
                                                       == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))
                                                       ? 0x72be5d74U
                                                       : 
                                                      ((0xdU 
                                                        == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))
                                                        ? 0x80deb1feU
                                                        : 
                                                       ((0xeU 
                                                         == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))
                                                         ? 0x9bdc06a7U
                                                         : 0xc19bf174U)))))))
                                            : (((((
                                                   ((((0x10U 
                                                       == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index)) 
                                                      | (0x11U 
                                                         == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))) 
                                                     | (0x12U 
                                                        == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))) 
                                                    | (0x13U 
                                                       == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))) 
                                                   | (0x14U 
                                                      == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))) 
                                                  | (0x15U 
                                                     == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))) 
                                                 | (0x16U 
                                                    == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))) 
                                                | (0x17U 
                                                   == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index)))
                                                ? (
                                                   (0x10U 
                                                    == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))
                                                    ? 0xe49b69c1U
                                                    : 
                                                   ((0x11U 
                                                     == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))
                                                     ? 0xefbe4786U
                                                     : 
                                                    ((0x12U 
                                                      == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))
                                                      ? 0xfc19dc6U
                                                      : 
                                                     ((0x13U 
                                                       == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))
                                                       ? 0x240ca1ccU
                                                       : 
                                                      ((0x14U 
                                                        == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))
                                                        ? 0x2de92c6fU
                                                        : 
                                                       ((0x15U 
                                                         == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))
                                                         ? 0x4a7484aaU
                                                         : 
                                                        ((0x16U 
                                                          == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))
                                                          ? 0x5cb0a9dcU
                                                          : 0x76f988daU)))))))
                                                : (
                                                   ((((((((0x18U 
                                                           == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index)) 
                                                          | (0x19U 
                                                             == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))) 
                                                         | (0x1aU 
                                                            == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))) 
                                                        | (0x1bU 
                                                           == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))) 
                                                       | (0x1cU 
                                                          == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))) 
                                                      | (0x1dU 
                                                         == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))) 
                                                     | (0x1eU 
                                                        == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))) 
                                                    | (0x1fU 
                                                       == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index)))
                                                    ? 
                                                   ((0x18U 
                                                     == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))
                                                     ? 0x983e5152U
                                                     : 
                                                    ((0x19U 
                                                      == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))
                                                      ? 0xa831c66dU
                                                      : 
                                                     ((0x1aU 
                                                       == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))
                                                       ? 0xb00327c8U
                                                       : 
                                                      ((0x1bU 
                                                        == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))
                                                        ? 0xbf597fc7U
                                                        : 
                                                       ((0x1cU 
                                                         == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))
                                                         ? 0xc6e00bf3U
                                                         : 
                                                        ((0x1dU 
                                                          == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))
                                                          ? 0xd5a79147U
                                                          : 
                                                         ((0x1eU 
                                                           == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))
                                                           ? 0x6ca6351U
                                                           : 0x14292967U)))))))
                                                    : 
                                                   (((((((((0x20U 
                                                            == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index)) 
                                                           | (0x21U 
                                                              == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))) 
                                                          | (0x22U 
                                                             == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))) 
                                                         | (0x23U 
                                                            == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))) 
                                                        | (0x24U 
                                                           == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))) 
                                                       | (0x25U 
                                                          == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))) 
                                                      | (0x26U 
                                                         == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))) 
                                                     | (0x27U 
                                                        == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index)))
                                                     ? 
                                                    ((0x20U 
                                                      == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))
                                                      ? 0x27b70a85U
                                                      : 
                                                     ((0x21U 
                                                       == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))
                                                       ? 0x2e1b2138U
                                                       : 
                                                      ((0x22U 
                                                        == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))
                                                        ? 0x4d2c6dfcU
                                                        : 
                                                       ((0x23U 
                                                         == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))
                                                         ? 0x53380d13U
                                                         : 
                                                        ((0x24U 
                                                          == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))
                                                          ? 0x650a7354U
                                                          : 
                                                         ((0x25U 
                                                           == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))
                                                           ? 0x766a0abbU
                                                           : 
                                                          ((0x26U 
                                                            == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))
                                                            ? 0x81c2c92eU
                                                            : 0x92722c85U)))))))
                                                     : 
                                                    (((((((((0x28U 
                                                             == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index)) 
                                                            | (0x29U 
                                                               == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))) 
                                                           | (0x2aU 
                                                              == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))) 
                                                          | (0x2bU 
                                                             == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))) 
                                                         | (0x2cU 
                                                            == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))) 
                                                        | (0x2dU 
                                                           == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))) 
                                                       | (0x2eU 
                                                          == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))) 
                                                      | (0x2fU 
                                                         == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index)))
                                                      ? 
                                                     ((0x28U 
                                                       == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))
                                                       ? 0xa2bfe8a1U
                                                       : 
                                                      ((0x29U 
                                                        == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))
                                                        ? 0xa81a664bU
                                                        : 
                                                       ((0x2aU 
                                                         == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))
                                                         ? 0xc24b8b70U
                                                         : 
                                                        ((0x2bU 
                                                          == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))
                                                          ? 0xc76c51a3U
                                                          : 
                                                         ((0x2cU 
                                                           == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))
                                                           ? 0xd192e819U
                                                           : 
                                                          ((0x2dU 
                                                            == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))
                                                            ? 0xd6990624U
                                                            : 
                                                           ((0x2eU 
                                                             == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))
                                                             ? 0xf40e3585U
                                                             : 0x106aa070U)))))))
                                                      : 
                                                     (((((((((0x30U 
                                                              == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index)) 
                                                             | (0x31U 
                                                                == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))) 
                                                            | (0x32U 
                                                               == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))) 
                                                           | (0x33U 
                                                              == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))) 
                                                          | (0x34U 
                                                             == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))) 
                                                         | (0x35U 
                                                            == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))) 
                                                        | (0x36U 
                                                           == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))) 
                                                       | (0x37U 
                                                          == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index)))
                                                       ? 
                                                      ((0x30U 
                                                        == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))
                                                        ? 0x19a4c116U
                                                        : 
                                                       ((0x31U 
                                                         == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))
                                                         ? 0x1e376c08U
                                                         : 
                                                        ((0x32U 
                                                          == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))
                                                          ? 0x2748774cU
                                                          : 
                                                         ((0x33U 
                                                           == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))
                                                           ? 0x34b0bcb5U
                                                           : 
                                                          ((0x34U 
                                                            == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))
                                                            ? 0x391c0cb3U
                                                            : 
                                                           ((0x35U 
                                                             == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))
                                                             ? 0x4ed8aa4aU
                                                             : 
                                                            ((0x36U 
                                                              == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))
                                                              ? 0x5b9cca4fU
                                                              : 0x682e6ff3U)))))))
                                                       : 
                                                      ((0x38U 
                                                        == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))
                                                        ? 0x748f82eeU
                                                        : 
                                                       ((0x39U 
                                                         == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))
                                                         ? 0x78a5636fU
                                                         : 
                                                        ((0x3aU 
                                                          == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))
                                                          ? 0x84c87814U
                                                          : 
                                                         ((0x3bU 
                                                           == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))
                                                           ? 0x8cc70208U
                                                           : 
                                                          ((0x3cU 
                                                            == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))
                                                            ? 0x90befffaU
                                                            : 
                                                           ((0x3dU 
                                                             == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))
                                                             ? 0xa4506cebU
                                                             : 
                                                            ((0x3eU 
                                                              == (IData)(__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__index))
                                                              ? 0xbef9a3f7U
                                                              : 0xc67178f2U))))))))))))));
                            }(), __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__k__46__Vfuncout)) 
                       + vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__compress__DOT__wt);
                vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__compress__DOT__t2 
                    = (([&]() {
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__big_sigma0__47__x 
                                = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__a;
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__big_sigma0__47__Vfuncout 
                                = ((([&]() {
                                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__48__x 
                                                = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__big_sigma0__47__x;
                                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__48__Vfuncout 
                                                = (
                                                   VL_SHIFTR_III(32,32,32, __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__48__x, 2U) 
                                                   | VL_SHIFTL_III(32,32,32, __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__48__x, 0x1eU));
                                        }(), __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__48__Vfuncout) 
                                    ^ ([&]() {
                                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__49__x 
                                                = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__big_sigma0__47__x;
                                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__49__Vfuncout 
                                                = (
                                                   VL_SHIFTR_III(32,32,32, __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__49__x, 0xdU) 
                                                   | VL_SHIFTL_III(32,32,32, __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__49__x, 0x13U));
                                        }(), __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__49__Vfuncout)) 
                                   ^ ([&]() {
                                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__50__x 
                                            = __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__big_sigma0__47__x;
                                        __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__50__Vfuncout 
                                            = (VL_SHIFTR_III(32,32,32, __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__50__x, 0x16U) 
                                               | VL_SHIFTL_III(32,32,32, __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__50__x, 0xaU));
                                    }(), __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__rotr__50__Vfuncout));
                        }(), __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__big_sigma0__47__Vfuncout) 
                       + ([&]() {
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__majority__51__z 
                                = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__c;
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__majority__51__y 
                                = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__b;
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__majority__51__x 
                                = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__a;
                            __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__majority__51__Vfuncout 
                                = (((__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__majority__51__x 
                                     & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__majority__51__y) 
                                    ^ (__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__majority__51__x 
                                       & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__majority__51__z)) 
                                   ^ (__Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__majority__51__y 
                                      & __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__majority__51__z));
                        }(), __Vfunc_tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__majority__51__Vfuncout));
                vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__compress__DOT__na 
                    = (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__compress__DOT__t1 
                       + vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__compress__DOT__t2);
                vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__compress__DOT__nb 
                    = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__a;
                vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__compress__DOT__nc 
                    = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__b;
                vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__compress__DOT__nd 
                    = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__c;
                vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__compress__DOT__ne 
                    = (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__d 
                       + vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__compress__DOT__t1);
                vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__compress__DOT__nf 
                    = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__e;
                vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__compress__DOT__ng 
                    = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__f;
                vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__compress__DOT__nh 
                    = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__g;
                if ((0x3fU == (IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__round))) {
                    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[0U] 
                        = (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base
                           [7U] + vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__compress__DOT__nh);
                    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[1U] 
                        = (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base
                           [6U] + vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__compress__DOT__ng);
                    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[2U] 
                        = (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base
                           [5U] + vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__compress__DOT__nf);
                    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[3U] 
                        = (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base
                           [4U] + vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__compress__DOT__ne);
                    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[4U] 
                        = (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base
                           [3U] + vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__compress__DOT__nd);
                    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[5U] 
                        = (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base
                           [2U] + vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__compress__DOT__nc);
                    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[6U] 
                        = (IData)((((QData)((IData)(
                                                    (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base
                                                     [0U] 
                                                     + vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__compress__DOT__na))) 
                                    << 0x20U) | (QData)((IData)(
                                                                (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base
                                                                 [1U] 
                                                                 + vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__compress__DOT__nb)))));
                    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[7U] 
                        = (IData)(((((QData)((IData)(
                                                     (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base
                                                      [0U] 
                                                      + vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__compress__DOT__na))) 
                                     << 0x20U) | (QData)((IData)(
                                                                 (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base
                                                                  [1U] 
                                                                  + vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__compress__DOT__nb)))) 
                                   >> 0x20U));
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__busy = 0U;
                    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_ready = 1U;
                    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_done = 1U;
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__round = 0U;
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__a = 0U;
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__b = 0U;
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__c = 0U;
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__d = 0U;
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__e = 0U;
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__f = 0U;
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__g = 0U;
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__h = 0U;
                    __VdlySet__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v129 = 1U;
                } else {
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__round 
                        = (0x7fU & ((IData)(1U) + (IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__round)));
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__a 
                        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__compress__DOT__na;
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__b 
                        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__compress__DOT__nb;
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__c 
                        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__compress__DOT__nc;
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__d 
                        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__compress__DOT__nd;
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__e 
                        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__compress__DOT__ne;
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__f 
                        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__compress__DOT__nf;
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__g 
                        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__compress__DOT__ng;
                    __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__h 
                        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__compress__DOT__nh;
                }
            }
        }
    } else {
        __VdlySet__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v193 = 1U;
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_ready = 1U;
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_done = 0U;
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[0U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[0U];
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[1U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[1U];
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[2U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[2U];
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[3U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[3U];
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[4U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[4U];
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[5U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[5U];
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[6U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[6U];
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[7U] 
            = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[7U];
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__round = 0U;
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__busy = 0U;
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__a = 0U;
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__b = 0U;
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__c = 0U;
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__d = 0U;
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__e = 0U;
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__f = 0U;
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__g = 0U;
        __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__h = 0U;
        __VdlySet__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base__v24 = 1U;
    }
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_done 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_done;
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[0U] 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[0U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[1U] 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[1U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[2U] 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[2U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[3U] 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[3U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[4U] 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[4U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[5U] 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[5U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[6U] 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[6U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[7U] 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[7U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_ready 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_ready;
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__state 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__state;
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[0U] 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[0U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[1U] 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[1U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[2U] 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[2U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[3U] 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[3U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[4U] 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[4U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[5U] 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[5U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[6U] 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[6U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[7U] 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched[7U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[0U] 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[0U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[1U] 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[1U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[2U] 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[2U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[3U] 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[3U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[4U] 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[4U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[5U] 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[5U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[6U] 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[6U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[7U] 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed[7U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[0U] 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[0U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[1U] 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[1U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[2U] 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[2U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[3U] 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[3U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[4U] 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[4U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[5U] 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[5U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[6U] 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[6U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[7U] 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key[7U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[0U] 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[0U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[1U] 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[1U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[2U] 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[2U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[3U] 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[3U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[4U] 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[4U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[5U] 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[5U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[6U] 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[6U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[7U] 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key[7U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__command_was_seed 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__command_was_seed;
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__seeded 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__seeded;
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__generation 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__generation;
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_valid 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__key_install_valid;
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_start 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_start;
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[0U] 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[0U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[1U] 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[1U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[2U] 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[2U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[3U] 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[3U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[4U] 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[4U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[5U] 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[5U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[6U] 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[6U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[7U] 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state[7U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0U] 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[1U] 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[1U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[2U] 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[2U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[3U] 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[3U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[4U] 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[4U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[5U] 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[5U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[6U] 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[6U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[7U] 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[7U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[8U] 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[8U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[9U] 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[9U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xaU] 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xaU];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xbU] 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xbU];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xcU] 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xcU];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xdU] 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xdU];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xeU] 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xeU];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xfU] 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block[0xfU];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__round 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__round;
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__busy 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__busy;
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__a 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__a;
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__b 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__b;
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__c 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__c;
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__d 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__d;
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__e 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__e;
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__f 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__f;
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__g 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__g;
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__h 
        = __Vdly__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__h;
    if (__VdlySet__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base__v0) {
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base[0U] = 0U;
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base[1U] = 0U;
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base[2U] = 0U;
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base[3U] = 0U;
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base[4U] = 0U;
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base[5U] = 0U;
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base[6U] = 0U;
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base[7U] = 0U;
        IData/*31:0*/ __Vilp1;
        __Vilp1 = 0U;
        while ((__Vilp1 <= 0x3fU)) {
            vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w[__Vilp1] = 0U;
            __Vilp1 = ((IData)(1U) + __Vilp1);
        }
    }
    if (__VdlySet__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base__v8) {
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base[0U] 
            = __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base__v8;
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w[0U] 
            = __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v64;
    }
    if (__VdlySet__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base__v9) {
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base[1U] 
            = __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base__v9;
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base[2U] 
            = __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base__v10;
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base[3U] 
            = __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base__v11;
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base[4U] 
            = __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base__v12;
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base[5U] 
            = __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base__v13;
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base[6U] 
            = __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base__v14;
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base[7U] 
            = __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base__v15;
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w[1U] 
            = __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v65;
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w[2U] 
            = __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v66;
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w[3U] 
            = __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v67;
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w[4U] 
            = __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v68;
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w[5U] 
            = __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v69;
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w[6U] 
            = __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v70;
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w[7U] 
            = __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v71;
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w[8U] 
            = __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v72;
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w[9U] 
            = __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v73;
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w[0xaU] 
            = __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v74;
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w[0xbU] 
            = __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v75;
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w[0xcU] 
            = __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v76;
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w[0xdU] 
            = __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v77;
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w[0xeU] 
            = __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v78;
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w[0xfU] 
            = __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v79;
        IData/*31:0*/ __Vilp2;
        __Vilp2 = 0x10U;
        while ((__Vilp2 <= 0x3fU)) {
            vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w[__Vilp2] = 0U;
            __Vilp2 = ((IData)(1U) + __Vilp2);
        }
    }
    if (__VdlySet__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v129) {
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base[0U] = 0U;
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base[1U] = 0U;
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base[2U] = 0U;
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base[3U] = 0U;
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base[4U] = 0U;
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base[5U] = 0U;
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base[6U] = 0U;
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base[7U] = 0U;
    }
    if (__VdlySet__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v128) {
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w[__VdlyDim0__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v128] 
            = __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v128;
    }
    if (__VdlySet__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v129) {
        IData/*31:0*/ __Vilp3;
        __Vilp3 = 0U;
        while ((__Vilp3 <= 0x3fU)) {
            vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w[__Vilp3] = 0U;
            __Vilp3 = ((IData)(1U) + __Vilp3);
        }
    }
    if (__VdlySet__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w__v193) {
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w[0U] = 0U;
    }
    if (__VdlySet__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base__v24) {
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base[0U] = 0U;
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base[1U] = 0U;
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base[2U] = 0U;
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base[3U] = 0U;
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base[4U] = 0U;
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base[5U] = 0U;
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base[6U] = 0U;
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base[7U] = 0U;
        IData/*31:0*/ __Vilp4;
        __Vilp4 = 1U;
        while ((__Vilp4 <= 0x3fU)) {
            vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w[__Vilp4] = 0U;
            __Vilp4 = ((IData)(1U) + __Vilp4);
        }
    }
}

VL_INLINE_OPT void Vtb_cxltee_cc_fabric_kdf___024root___nba_sequent__TOP__2(Vtb_cxltee_cc_fabric_kdf___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_cc_fabric_kdf__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_cc_fabric_kdf___024root___nba_sequent__TOP__2\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if (vlSelfRef.__VdlySet__tb_cxltee_cc_fabric_kdf__DOT__clk__v0) {
        vlSelfRef.__VdlySet__tb_cxltee_cc_fabric_kdf__DOT__clk__v0 = 0U;
        vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__clk 
            = vlSelfRef.__VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__clk__v0;
    }
}

void Vtb_cxltee_cc_fabric_kdf___024root___timing_resume(Vtb_cxltee_cc_fabric_kdf___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_cc_fabric_kdf__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_cc_fabric_kdf___024root___timing_resume\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((8ULL & vlSelfRef.__VactTriggered.word(0U))) {
        vlSelfRef.__VtrigSched_h48cc3282__0.resume(
                                                   "@(negedge tb_cxltee_cc_fabric_kdf.clk)");
    }
    if ((4ULL & vlSelfRef.__VactTriggered.word(0U))) {
        vlSelfRef.__VdlySched.resume();
    }
}

void Vtb_cxltee_cc_fabric_kdf___024root___timing_commit(Vtb_cxltee_cc_fabric_kdf___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_cc_fabric_kdf__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_cc_fabric_kdf___024root___timing_commit\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((! (8ULL & vlSelfRef.__VactTriggered.word(0U)))) {
        vlSelfRef.__VtrigSched_h48cc3282__0.commit(
                                                   "@(negedge tb_cxltee_cc_fabric_kdf.clk)");
    }
}

void Vtb_cxltee_cc_fabric_kdf___024root___eval_triggers__act(Vtb_cxltee_cc_fabric_kdf___024root* vlSelf);

bool Vtb_cxltee_cc_fabric_kdf___024root___eval_phase__act(Vtb_cxltee_cc_fabric_kdf___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_cc_fabric_kdf__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_cc_fabric_kdf___024root___eval_phase__act\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Init
    VlTriggerVec<4> __VpreTriggered;
    CData/*0:0*/ __VactExecute;
    // Body
    Vtb_cxltee_cc_fabric_kdf___024root___eval_triggers__act(vlSelf);
    Vtb_cxltee_cc_fabric_kdf___024root___timing_commit(vlSelf);
    __VactExecute = vlSelfRef.__VactTriggered.any();
    if (__VactExecute) {
        __VpreTriggered.andNot(vlSelfRef.__VactTriggered, vlSelfRef.__VnbaTriggered);
        vlSelfRef.__VnbaTriggered.thisOr(vlSelfRef.__VactTriggered);
        Vtb_cxltee_cc_fabric_kdf___024root___timing_resume(vlSelf);
        Vtb_cxltee_cc_fabric_kdf___024root___eval_act(vlSelf);
    }
    return (__VactExecute);
}

bool Vtb_cxltee_cc_fabric_kdf___024root___eval_phase__nba(Vtb_cxltee_cc_fabric_kdf___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_cc_fabric_kdf__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_cc_fabric_kdf___024root___eval_phase__nba\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Init
    CData/*0:0*/ __VnbaExecute;
    // Body
    __VnbaExecute = vlSelfRef.__VnbaTriggered.any();
    if (__VnbaExecute) {
        Vtb_cxltee_cc_fabric_kdf___024root___eval_nba(vlSelf);
        vlSelfRef.__VnbaTriggered.clear();
    }
    return (__VnbaExecute);
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_cxltee_cc_fabric_kdf___024root___dump_triggers__nba(Vtb_cxltee_cc_fabric_kdf___024root* vlSelf);
#endif  // VL_DEBUG
#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_cxltee_cc_fabric_kdf___024root___dump_triggers__act(Vtb_cxltee_cc_fabric_kdf___024root* vlSelf);
#endif  // VL_DEBUG

void Vtb_cxltee_cc_fabric_kdf___024root___eval(Vtb_cxltee_cc_fabric_kdf___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_cc_fabric_kdf__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_cc_fabric_kdf___024root___eval\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Init
    vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__key_install_valid 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_valid;
    vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__operation_authorized 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__operation_authorized;
    vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__seeded 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__seeded;
    vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__busy 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__busy;
    vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT___Vpast_0_0 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT___Vpast_0_0;
    vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__generation 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__generation;
    vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__key_install_data[0U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[0U];
    vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__key_install_data[1U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[1U];
    vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__key_install_data[2U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[2U];
    vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__key_install_data[3U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[3U];
    vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__key_install_data[4U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[4U];
    vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__key_install_data[5U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[5U];
    vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__key_install_data[6U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[6U];
    vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__key_install_data[7U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[7U];
    vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__derive_accepted 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__derive_accepted;
    vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__security_zeroize 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__security_zeroize;
    vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_start 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_start;
    vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_ready 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_ready;
    vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT___Vpast_0_0 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT___Vpast_0_0;
    vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[0U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[0U];
    vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[1U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[1U];
    vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[2U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[2U];
    vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[3U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[3U];
    vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[4U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[4U];
    vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[5U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[5U];
    vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[6U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[6U];
    vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[7U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[7U];
    vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__internal_zeroize 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__internal_zeroize;
    vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_start 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_start;
    vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_ready 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_ready;
    vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT___Vpast_0_0 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT___Vpast_0_0;
    vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[0U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[0U];
    vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[1U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[1U];
    vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[2U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[2U];
    vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[3U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[3U];
    vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[4U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[4U];
    vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[5U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[5U];
    vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[6U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[6U];
    vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[7U] 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[7U];
    IData/*31:0*/ __VnbaIterCount;
    CData/*0:0*/ __VnbaContinue;
    // Body
    __VnbaIterCount = 0U;
    __VnbaContinue = 1U;
    while (__VnbaContinue) {
        if (VL_UNLIKELY((0x64U < __VnbaIterCount))) {
#ifdef VL_DEBUG
            Vtb_cxltee_cc_fabric_kdf___024root___dump_triggers__nba(vlSelf);
#endif
            VL_FATAL_MT("hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 3, "", "NBA region did not converge.");
        }
        __VnbaIterCount = ((IData)(1U) + __VnbaIterCount);
        __VnbaContinue = 0U;
        vlSelfRef.__VactIterCount = 0U;
        vlSelfRef.__VactContinue = 1U;
        while (vlSelfRef.__VactContinue) {
            if (VL_UNLIKELY((0x64U < vlSelfRef.__VactIterCount))) {
#ifdef VL_DEBUG
                Vtb_cxltee_cc_fabric_kdf___024root___dump_triggers__act(vlSelf);
#endif
                VL_FATAL_MT("hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 3, "", "Active region did not converge.");
            }
            vlSelfRef.__VactIterCount = ((IData)(1U) 
                                         + vlSelfRef.__VactIterCount);
            vlSelfRef.__VactContinue = 0U;
            if (Vtb_cxltee_cc_fabric_kdf___024root___eval_phase__act(vlSelf)) {
                vlSelfRef.__VactContinue = 1U;
            }
        }
        if (Vtb_cxltee_cc_fabric_kdf___024root___eval_phase__nba(vlSelf)) {
            __VnbaContinue = 1U;
        }
    }
}

#ifdef VL_DEBUG
void Vtb_cxltee_cc_fabric_kdf___024root___eval_debug_assertions(Vtb_cxltee_cc_fabric_kdf___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_cc_fabric_kdf__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_cc_fabric_kdf___024root___eval_debug_assertions\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
}
#endif  // VL_DEBUG
