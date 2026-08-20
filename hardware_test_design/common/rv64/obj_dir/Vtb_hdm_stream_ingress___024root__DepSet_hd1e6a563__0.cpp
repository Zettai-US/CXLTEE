// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_hdm_stream_ingress.h for the primary calling header

#include "Vtb_hdm_stream_ingress__pch.h"
#include "Vtb_hdm_stream_ingress___024root.h"

VlCoroutine Vtb_hdm_stream_ingress___024root___eval_initial__TOP__Vtiming__0(Vtb_hdm_stream_ingress___024root* vlSelf);
VlCoroutine Vtb_hdm_stream_ingress___024root___eval_initial__TOP__Vtiming__1(Vtb_hdm_stream_ingress___024root* vlSelf);
VlCoroutine Vtb_hdm_stream_ingress___024root___eval_initial__TOP__Vtiming__2(Vtb_hdm_stream_ingress___024root* vlSelf);

void Vtb_hdm_stream_ingress___024root___eval_initial(Vtb_hdm_stream_ingress___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_stream_ingress__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_stream_ingress___024root___eval_initial\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    Vtb_hdm_stream_ingress___024root___eval_initial__TOP__Vtiming__0(vlSelf);
    Vtb_hdm_stream_ingress___024root___eval_initial__TOP__Vtiming__1(vlSelf);
    Vtb_hdm_stream_ingress___024root___eval_initial__TOP__Vtiming__2(vlSelf);
    vlSelfRef.__Vtrigprevexpr___TOP__tb_hdm_stream_ingress__DOT__clk__0 
        = vlSelfRef.tb_hdm_stream_ingress__DOT__clk;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_hdm_stream_ingress__DOT__rst_n__0 
        = vlSelfRef.tb_hdm_stream_ingress__DOT__rst_n;
}

extern const VlWide<16>/*511:0*/ Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0;
extern const VlWide<16>/*511:0*/ Vtb_hdm_stream_ingress__ConstPool__CONST_h78686fc2_0;
extern const VlWide<16>/*511:0*/ Vtb_hdm_stream_ingress__ConstPool__CONST_hac15c04b_0;

VL_INLINE_OPT VlCoroutine Vtb_hdm_stream_ingress___024root___eval_initial__TOP__Vtiming__0(Vtb_hdm_stream_ingress___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_stream_ingress__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_stream_ingress___024root___eval_initial__TOP__Vtiming__0\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Init
    VlWide<16>/*511:0*/ tb_hdm_stream_ingress__DOT__unnamedblk1__DOT__prekey;
    VL_ZERO_W(512, tb_hdm_stream_ingress__DOT__unnamedblk1__DOT__prekey);
    VlWide<16>/*511:0*/ tb_hdm_stream_ingress__DOT__unnamedblk2__DOT__beat;
    VL_ZERO_W(512, tb_hdm_stream_ingress__DOT__unnamedblk2__DOT__beat);
    VlWide<16>/*511:0*/ tb_hdm_stream_ingress__DOT__unnamedblk5__DOT__split_beat;
    VL_ZERO_W(512, tb_hdm_stream_ingress__DOT__unnamedblk5__DOT__split_beat);
    VlWide<16>/*511:0*/ tb_hdm_stream_ingress__DOT__unnamedblk8__DOT__held;
    VL_ZERO_W(512, tb_hdm_stream_ingress__DOT__unnamedblk8__DOT__held);
    CData/*7:0*/ __Vtask_tb_hdm_stream_ingress__DOT__issue_read__0__id;
    __Vtask_tb_hdm_stream_ingress__DOT__issue_read__0__id = 0;
    std::string __Vtask_tb_hdm_stream_ingress__DOT__check__1__name;
    CData/*0:0*/ __Vtask_tb_hdm_stream_ingress__DOT__check__1__cond;
    __Vtask_tb_hdm_stream_ingress__DOT__check__1__cond = 0;
    std::string __Vtask_tb_hdm_stream_ingress__DOT__check__2__name;
    CData/*0:0*/ __Vtask_tb_hdm_stream_ingress__DOT__check__2__cond;
    __Vtask_tb_hdm_stream_ingress__DOT__check__2__cond = 0;
    std::string __Vtask_tb_hdm_stream_ingress__DOT__check__3__name;
    CData/*0:0*/ __Vtask_tb_hdm_stream_ingress__DOT__check__3__cond;
    __Vtask_tb_hdm_stream_ingress__DOT__check__3__cond = 0;
    std::string __Vtask_tb_hdm_stream_ingress__DOT__check__4__name;
    CData/*0:0*/ __Vtask_tb_hdm_stream_ingress__DOT__check__4__cond;
    __Vtask_tb_hdm_stream_ingress__DOT__check__4__cond = 0;
    CData/*7:0*/ __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__5__id;
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__5__id = 0;
    VlWide<16>/*511:0*/ __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__5__data;
    VL_ZERO_W(512, __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__5__data);
    CData/*1:0*/ __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__5__expected_resp;
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__5__expected_resp = 0;
    IData/*31:0*/ __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__5__cycles;
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__5__cycles = 0;
    CData/*0:0*/ __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__5__aw_done;
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__5__aw_done = 0;
    CData/*0:0*/ __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__5__w_done;
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__5__w_done = 0;
    CData/*7:0*/ __Vtask_tb_hdm_stream_ingress__DOT__wait_b_response__6__id;
    __Vtask_tb_hdm_stream_ingress__DOT__wait_b_response__6__id = 0;
    CData/*1:0*/ __Vtask_tb_hdm_stream_ingress__DOT__wait_b_response__6__expected_resp;
    __Vtask_tb_hdm_stream_ingress__DOT__wait_b_response__6__expected_resp = 0;
    IData/*31:0*/ __Vtask_tb_hdm_stream_ingress__DOT__wait_b_response__6__cycles;
    __Vtask_tb_hdm_stream_ingress__DOT__wait_b_response__6__cycles = 0;
    std::string __Vtask_tb_hdm_stream_ingress__DOT__check__7__name;
    CData/*0:0*/ __Vtask_tb_hdm_stream_ingress__DOT__check__7__cond;
    __Vtask_tb_hdm_stream_ingress__DOT__check__7__cond = 0;
    std::string __Vtask_tb_hdm_stream_ingress__DOT__check__8__name;
    CData/*0:0*/ __Vtask_tb_hdm_stream_ingress__DOT__check__8__cond;
    __Vtask_tb_hdm_stream_ingress__DOT__check__8__cond = 0;
    std::string __Vtask_tb_hdm_stream_ingress__DOT__check__9__name;
    CData/*0:0*/ __Vtask_tb_hdm_stream_ingress__DOT__check__9__cond;
    __Vtask_tb_hdm_stream_ingress__DOT__check__9__cond = 0;
    std::string __Vtask_tb_hdm_stream_ingress__DOT__check__10__name;
    CData/*0:0*/ __Vtask_tb_hdm_stream_ingress__DOT__check__10__cond;
    __Vtask_tb_hdm_stream_ingress__DOT__check__10__cond = 0;
    CData/*7:0*/ __Vtask_tb_hdm_stream_ingress__DOT__issue_write__11__id;
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write__11__id = 0;
    VlWide<16>/*511:0*/ __Vtask_tb_hdm_stream_ingress__DOT__issue_write__11__data;
    VL_ZERO_W(512, __Vtask_tb_hdm_stream_ingress__DOT__issue_write__11__data);
    CData/*7:0*/ __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__12__id;
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__12__id = 0;
    VlWide<16>/*511:0*/ __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__12__data;
    VL_ZERO_W(512, __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__12__data);
    CData/*1:0*/ __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__12__expected_resp;
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__12__expected_resp = 0;
    IData/*31:0*/ __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__12__cycles;
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__12__cycles = 0;
    CData/*0:0*/ __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__12__aw_done;
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__12__aw_done = 0;
    CData/*0:0*/ __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__12__w_done;
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__12__w_done = 0;
    CData/*7:0*/ __Vtask_tb_hdm_stream_ingress__DOT__wait_b_response__13__id;
    __Vtask_tb_hdm_stream_ingress__DOT__wait_b_response__13__id = 0;
    CData/*1:0*/ __Vtask_tb_hdm_stream_ingress__DOT__wait_b_response__13__expected_resp;
    __Vtask_tb_hdm_stream_ingress__DOT__wait_b_response__13__expected_resp = 0;
    IData/*31:0*/ __Vtask_tb_hdm_stream_ingress__DOT__wait_b_response__13__cycles;
    __Vtask_tb_hdm_stream_ingress__DOT__wait_b_response__13__cycles = 0;
    std::string __Vtask_tb_hdm_stream_ingress__DOT__check__14__name;
    CData/*0:0*/ __Vtask_tb_hdm_stream_ingress__DOT__check__14__cond;
    __Vtask_tb_hdm_stream_ingress__DOT__check__14__cond = 0;
    std::string __Vtask_tb_hdm_stream_ingress__DOT__check__15__name;
    CData/*0:0*/ __Vtask_tb_hdm_stream_ingress__DOT__check__15__cond;
    __Vtask_tb_hdm_stream_ingress__DOT__check__15__cond = 0;
    QData/*63:0*/ __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__16__expected;
    __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__16__expected = 0;
    IData/*31:0*/ __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__16__cycles;
    __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__16__cycles = 0;
    std::string __Vtask_tb_hdm_stream_ingress__DOT__check__17__name;
    CData/*0:0*/ __Vtask_tb_hdm_stream_ingress__DOT__check__17__cond;
    __Vtask_tb_hdm_stream_ingress__DOT__check__17__cond = 0;
    CData/*7:0*/ __Vtask_tb_hdm_stream_ingress__DOT__issue_split_aw_then_w__18__id;
    __Vtask_tb_hdm_stream_ingress__DOT__issue_split_aw_then_w__18__id = 0;
    VlWide<16>/*511:0*/ __Vtask_tb_hdm_stream_ingress__DOT__issue_split_aw_then_w__18__data;
    VL_ZERO_W(512, __Vtask_tb_hdm_stream_ingress__DOT__issue_split_aw_then_w__18__data);
    IData/*31:0*/ __Vtask_tb_hdm_stream_ingress__DOT__issue_split_aw_then_w__18__cycles;
    __Vtask_tb_hdm_stream_ingress__DOT__issue_split_aw_then_w__18__cycles = 0;
    std::string __Vtask_tb_hdm_stream_ingress__DOT__check__19__name;
    CData/*0:0*/ __Vtask_tb_hdm_stream_ingress__DOT__check__19__cond;
    __Vtask_tb_hdm_stream_ingress__DOT__check__19__cond = 0;
    CData/*7:0*/ __Vtask_tb_hdm_stream_ingress__DOT__wait_b_response__20__id;
    __Vtask_tb_hdm_stream_ingress__DOT__wait_b_response__20__id = 0;
    CData/*1:0*/ __Vtask_tb_hdm_stream_ingress__DOT__wait_b_response__20__expected_resp;
    __Vtask_tb_hdm_stream_ingress__DOT__wait_b_response__20__expected_resp = 0;
    IData/*31:0*/ __Vtask_tb_hdm_stream_ingress__DOT__wait_b_response__20__cycles;
    __Vtask_tb_hdm_stream_ingress__DOT__wait_b_response__20__cycles = 0;
    std::string __Vtask_tb_hdm_stream_ingress__DOT__check__21__name;
    CData/*0:0*/ __Vtask_tb_hdm_stream_ingress__DOT__check__21__cond;
    __Vtask_tb_hdm_stream_ingress__DOT__check__21__cond = 0;
    std::string __Vtask_tb_hdm_stream_ingress__DOT__check__22__name;
    CData/*0:0*/ __Vtask_tb_hdm_stream_ingress__DOT__check__22__cond;
    __Vtask_tb_hdm_stream_ingress__DOT__check__22__cond = 0;
    QData/*63:0*/ __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__23__expected;
    __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__23__expected = 0;
    IData/*31:0*/ __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__23__cycles;
    __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__23__cycles = 0;
    std::string __Vtask_tb_hdm_stream_ingress__DOT__check__24__name;
    CData/*0:0*/ __Vtask_tb_hdm_stream_ingress__DOT__check__24__cond;
    __Vtask_tb_hdm_stream_ingress__DOT__check__24__cond = 0;
    CData/*7:0*/ __Vtask_tb_hdm_stream_ingress__DOT__issue_write__25__id;
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write__25__id = 0;
    VlWide<16>/*511:0*/ __Vtask_tb_hdm_stream_ingress__DOT__issue_write__25__data;
    VL_ZERO_W(512, __Vtask_tb_hdm_stream_ingress__DOT__issue_write__25__data);
    CData/*7:0*/ __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__26__id;
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__26__id = 0;
    VlWide<16>/*511:0*/ __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__26__data;
    VL_ZERO_W(512, __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__26__data);
    CData/*1:0*/ __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__26__expected_resp;
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__26__expected_resp = 0;
    IData/*31:0*/ __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__26__cycles;
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__26__cycles = 0;
    CData/*0:0*/ __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__26__aw_done;
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__26__aw_done = 0;
    CData/*0:0*/ __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__26__w_done;
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__26__w_done = 0;
    CData/*7:0*/ __Vtask_tb_hdm_stream_ingress__DOT__wait_b_response__27__id;
    __Vtask_tb_hdm_stream_ingress__DOT__wait_b_response__27__id = 0;
    CData/*1:0*/ __Vtask_tb_hdm_stream_ingress__DOT__wait_b_response__27__expected_resp;
    __Vtask_tb_hdm_stream_ingress__DOT__wait_b_response__27__expected_resp = 0;
    IData/*31:0*/ __Vtask_tb_hdm_stream_ingress__DOT__wait_b_response__27__cycles;
    __Vtask_tb_hdm_stream_ingress__DOT__wait_b_response__27__cycles = 0;
    std::string __Vtask_tb_hdm_stream_ingress__DOT__check__28__name;
    CData/*0:0*/ __Vtask_tb_hdm_stream_ingress__DOT__check__28__cond;
    __Vtask_tb_hdm_stream_ingress__DOT__check__28__cond = 0;
    std::string __Vtask_tb_hdm_stream_ingress__DOT__check__29__name;
    CData/*0:0*/ __Vtask_tb_hdm_stream_ingress__DOT__check__29__cond;
    __Vtask_tb_hdm_stream_ingress__DOT__check__29__cond = 0;
    std::string __Vtask_tb_hdm_stream_ingress__DOT__check__30__name;
    CData/*0:0*/ __Vtask_tb_hdm_stream_ingress__DOT__check__30__cond;
    __Vtask_tb_hdm_stream_ingress__DOT__check__30__cond = 0;
    std::string __Vtask_tb_hdm_stream_ingress__DOT__check__31__name;
    CData/*0:0*/ __Vtask_tb_hdm_stream_ingress__DOT__check__31__cond;
    __Vtask_tb_hdm_stream_ingress__DOT__check__31__cond = 0;
    std::string __Vtask_tb_hdm_stream_ingress__DOT__check__32__name;
    CData/*0:0*/ __Vtask_tb_hdm_stream_ingress__DOT__check__32__cond;
    __Vtask_tb_hdm_stream_ingress__DOT__check__32__cond = 0;
    std::string __Vtask_tb_hdm_stream_ingress__DOT__check__33__name;
    CData/*0:0*/ __Vtask_tb_hdm_stream_ingress__DOT__check__33__cond;
    __Vtask_tb_hdm_stream_ingress__DOT__check__33__cond = 0;
    QData/*63:0*/ __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__34__expected;
    __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__34__expected = 0;
    IData/*31:0*/ __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__34__cycles;
    __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__34__cycles = 0;
    std::string __Vtask_tb_hdm_stream_ingress__DOT__check__35__name;
    CData/*0:0*/ __Vtask_tb_hdm_stream_ingress__DOT__check__35__cond;
    __Vtask_tb_hdm_stream_ingress__DOT__check__35__cond = 0;
    // Body
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_awvalid = 0U;
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_awid = 0U;
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_awlen = 0U;
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_awsize = 6U;
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_awburst = 1U;
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wvalid = 0U;
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[0U] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[0U];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[1U] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[1U];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[2U] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[2U];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[3U] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[3U];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[4U] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[4U];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[5U] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[5U];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[6U] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[6U];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[7U] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[7U];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[8U] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[8U];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[9U] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[9U];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[0xaU] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[0xaU];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[0xbU] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[0xbU];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[0xcU] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[0xcU];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[0xdU] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[0xdU];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[0xeU] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[0xeU];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[0xfU] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[0xfU];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wlast = 1U;
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_bready = 0U;
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_arvalid = 0U;
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_arid = 0U;
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_rready = 0U;
    vlSelfRef.tb_hdm_stream_ingress__DOT__stream_ready = 0U;
    co_await vlSelfRef.__VtrigSched_hc1c3a724__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         300);
    co_await vlSelfRef.__VtrigSched_hc1c3a724__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         300);
    co_await vlSelfRef.__VtrigSched_hc1c3a724__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         300);
    co_await vlSelfRef.__VtrigSched_hc1c3a724__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         300);
    co_await vlSelfRef.__VtrigSched_hc1c3a724__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         300);
    co_await vlSelfRef.__VtrigSched_hc1c3a724__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         300);
    co_await vlSelfRef.__VtrigSched_hc1c3a724__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         300);
    co_await vlSelfRef.__VtrigSched_hc1c3a724__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         300);
    vlSelfRef.tb_hdm_stream_ingress__DOT__rst_n = 1U;
    co_await vlSelfRef.__VtrigSched_hc1c3a724__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         302);
    co_await vlSelfRef.__VtrigSched_hc1c3a724__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         302);
    __Vtask_tb_hdm_stream_ingress__DOT__issue_read__0__id = 0x5aU;
    co_await vlSelfRef.__VtrigSched_hc1c3a6e3__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         115);
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_arid = __Vtask_tb_hdm_stream_ingress__DOT__issue_read__0__id;
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_arvalid = 1U;
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_rready = 1U;
    co_await vlSelfRef.__VtrigSched_hc1c3a724__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         121);
    while (vlSelfRef.tb_hdm_stream_ingress__DOT__s_rvalid) {
        co_await vlSelfRef.__VtrigSched_hc1c3a724__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_hdm_stream_ingress.clk)", 
                                                             "tb/tb_hdm_stream_ingress.sv", 
                                                             122);
    }
    co_await vlSelfRef.__VtrigSched_hc1c3a6e3__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         123);
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_arvalid = 0U;
    co_await vlSelfRef.__VtrigSched_hc1c3a724__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         125);
    while ((1U & (~ (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__s_rvalid)))) {
        co_await vlSelfRef.__VtrigSched_hc1c3a724__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_hdm_stream_ingress.clk)", 
                                                             "tb/tb_hdm_stream_ingress.sv", 
                                                             126);
    }
    __Vtask_tb_hdm_stream_ingress__DOT__check__1__cond 
        = ((IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__s_rid) 
           == (IData)(__Vtask_tb_hdm_stream_ingress__DOT__issue_read__0__id));
    __Vtask_tb_hdm_stream_ingress__DOT__check__1__name = 
        std::string{"read returns matching id"};
    if (__Vtask_tb_hdm_stream_ingress__DOT__check__1__cond) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__1__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__1__name));
        vlSelfRef.tb_hdm_stream_ingress__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_stream_ingress__DOT__errors);
    }
    __Vtask_tb_hdm_stream_ingress__DOT__check__2__cond = 1U;
    __Vtask_tb_hdm_stream_ingress__DOT__check__2__name = 
        std::string{"read returns DECERR"};
    if (__Vtask_tb_hdm_stream_ingress__DOT__check__2__cond) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__2__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__2__name));
        vlSelfRef.tb_hdm_stream_ingress__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_stream_ingress__DOT__errors);
    }
    __Vtask_tb_hdm_stream_ingress__DOT__check__3__cond = 1U;
    __Vtask_tb_hdm_stream_ingress__DOT__check__3__name = 
        std::string{"read returns last"};
    if (__Vtask_tb_hdm_stream_ingress__DOT__check__3__cond) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__3__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__3__name));
        vlSelfRef.tb_hdm_stream_ingress__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_stream_ingress__DOT__errors);
    }
    co_await vlSelfRef.__VtrigSched_hc1c3a6e3__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         130);
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_rready = 0U;
    __Vtask_tb_hdm_stream_ingress__DOT__check__4__cond 
        = (1U & ((IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__error_status) 
                 >> 1U));
    __Vtask_tb_hdm_stream_ingress__DOT__check__4__name = 
        std::string{"read sets error bit"};
    if (__Vtask_tb_hdm_stream_ingress__DOT__check__4__cond) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__4__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__4__name));
        vlSelfRef.tb_hdm_stream_ingress__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_stream_ingress__DOT__errors);
    }
    tb_hdm_stream_ingress__DOT__unnamedblk1__DOT__prekey[0U] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[0U];
    tb_hdm_stream_ingress__DOT__unnamedblk1__DOT__prekey[1U] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[1U];
    tb_hdm_stream_ingress__DOT__unnamedblk1__DOT__prekey[2U] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[2U];
    tb_hdm_stream_ingress__DOT__unnamedblk1__DOT__prekey[3U] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[3U];
    tb_hdm_stream_ingress__DOT__unnamedblk1__DOT__prekey[4U] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[4U];
    tb_hdm_stream_ingress__DOT__unnamedblk1__DOT__prekey[5U] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[5U];
    tb_hdm_stream_ingress__DOT__unnamedblk1__DOT__prekey[6U] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[6U];
    tb_hdm_stream_ingress__DOT__unnamedblk1__DOT__prekey[7U] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[7U];
    tb_hdm_stream_ingress__DOT__unnamedblk1__DOT__prekey[8U] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[8U];
    tb_hdm_stream_ingress__DOT__unnamedblk1__DOT__prekey[9U] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[9U];
    tb_hdm_stream_ingress__DOT__unnamedblk1__DOT__prekey[0xaU] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[0xaU];
    tb_hdm_stream_ingress__DOT__unnamedblk1__DOT__prekey[0xbU] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[0xbU];
    tb_hdm_stream_ingress__DOT__unnamedblk1__DOT__prekey[0xcU] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[0xcU];
    tb_hdm_stream_ingress__DOT__unnamedblk1__DOT__prekey[0xdU] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[0xdU];
    tb_hdm_stream_ingress__DOT__unnamedblk1__DOT__prekey[0xeU] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[0xeU];
    tb_hdm_stream_ingress__DOT__unnamedblk1__DOT__prekey[0xfU] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[0xfU];
    tb_hdm_stream_ingress__DOT__unnamedblk1__DOT__prekey[0U] = 0xbad0bad0U;
    tb_hdm_stream_ingress__DOT__unnamedblk1__DOT__prekey[1U] = 0xbad0bad0U;
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__5__expected_resp = 2U;
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__5__data[0U] 
        = tb_hdm_stream_ingress__DOT__unnamedblk1__DOT__prekey[0U];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__5__data[1U] 
        = tb_hdm_stream_ingress__DOT__unnamedblk1__DOT__prekey[1U];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__5__data[2U] 
        = tb_hdm_stream_ingress__DOT__unnamedblk1__DOT__prekey[2U];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__5__data[3U] 
        = tb_hdm_stream_ingress__DOT__unnamedblk1__DOT__prekey[3U];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__5__data[4U] 
        = tb_hdm_stream_ingress__DOT__unnamedblk1__DOT__prekey[4U];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__5__data[5U] 
        = tb_hdm_stream_ingress__DOT__unnamedblk1__DOT__prekey[5U];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__5__data[6U] 
        = tb_hdm_stream_ingress__DOT__unnamedblk1__DOT__prekey[6U];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__5__data[7U] 
        = tb_hdm_stream_ingress__DOT__unnamedblk1__DOT__prekey[7U];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__5__data[8U] 
        = tb_hdm_stream_ingress__DOT__unnamedblk1__DOT__prekey[8U];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__5__data[9U] 
        = tb_hdm_stream_ingress__DOT__unnamedblk1__DOT__prekey[9U];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__5__data[0xaU] 
        = tb_hdm_stream_ingress__DOT__unnamedblk1__DOT__prekey[0xaU];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__5__data[0xbU] 
        = tb_hdm_stream_ingress__DOT__unnamedblk1__DOT__prekey[0xbU];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__5__data[0xcU] 
        = tb_hdm_stream_ingress__DOT__unnamedblk1__DOT__prekey[0xcU];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__5__data[0xdU] 
        = tb_hdm_stream_ingress__DOT__unnamedblk1__DOT__prekey[0xdU];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__5__data[0xeU] 
        = tb_hdm_stream_ingress__DOT__unnamedblk1__DOT__prekey[0xeU];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__5__data[0xfU] 
        = tb_hdm_stream_ingress__DOT__unnamedblk1__DOT__prekey[0xfU];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__5__id = 0x21U;
    co_await vlSelfRef.__VtrigSched_hc1c3a6e3__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         165);
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_awid = __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__5__id;
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_awlen = 0U;
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_awsize = 6U;
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_awburst = 1U;
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_awvalid = 1U;
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[0U] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__5__data[0U];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[1U] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__5__data[1U];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[2U] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__5__data[2U];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[3U] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__5__data[3U];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[4U] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__5__data[4U];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[5U] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__5__data[5U];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[6U] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__5__data[6U];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[7U] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__5__data[7U];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[8U] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__5__data[8U];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[9U] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__5__data[9U];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[0xaU] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__5__data[0xaU];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[0xbU] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__5__data[0xbU];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[0xcU] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__5__data[0xcU];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[0xdU] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__5__data[0xdU];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[0xeU] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__5__data[0xeU];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[0xfU] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__5__data[0xfU];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wlast = 1U;
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wvalid = 1U;
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_bready = 1U;
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__5__cycles = 0U;
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__5__aw_done = 0U;
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__5__w_done = 0U;
    {
        while ((1U & (~ ((IData)(__Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__5__aw_done) 
                         & (IData)(__Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__5__w_done))))) {
            co_await vlSelfRef.__VtrigSched_hc1c3a724__0.trigger(0U, 
                                                                 nullptr, 
                                                                 "@(posedge tb_hdm_stream_ingress.clk)", 
                                                                 "tb/tb_hdm_stream_ingress.sv", 
                                                                 181);
            if (((IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__s_awvalid) 
                 & ((~ (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__aw_pending)) 
                    & (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT____VdfgRegularize_hef596efa_0_1)))) {
                __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__5__aw_done = 1U;
            }
            if (((IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__s_wvalid) 
                 & ((IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_idle) 
                    & ((~ (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__w_pending)) 
                       | (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__drop_active))))) {
                __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__5__w_done = 1U;
            }
            co_await vlSelfRef.__VtrigSched_hc1c3a6e3__0.trigger(0U, 
                                                                 nullptr, 
                                                                 "@(negedge tb_hdm_stream_ingress.clk)", 
                                                                 "tb/tb_hdm_stream_ingress.sv", 
                                                                 184);
            if (__Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__5__aw_done) {
                vlSelfRef.tb_hdm_stream_ingress__DOT__s_awvalid = 0U;
            }
            if (__Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__5__w_done) {
                vlSelfRef.tb_hdm_stream_ingress__DOT__s_wvalid = 0U;
            }
            __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__5__cycles 
                = ((IData)(1U) + __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__5__cycles);
            if (VL_UNLIKELY(VL_LTS_III(32, 0x28U, __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__5__cycles))) {
                VL_WRITEF_NX("FAIL: write accept timeout\n",0);
                vlSelfRef.tb_hdm_stream_ingress__DOT__errors 
                    = ((IData)(1U) + vlSelfRef.tb_hdm_stream_ingress__DOT__errors);
                goto __Vlabel1;
            }
        }
        __Vlabel1: ;
    }
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_awvalid = 0U;
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wvalid = 0U;
    __Vtask_tb_hdm_stream_ingress__DOT__wait_b_response__6__expected_resp 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__5__expected_resp;
    __Vtask_tb_hdm_stream_ingress__DOT__wait_b_response__6__id 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__5__id;
    __Vtask_tb_hdm_stream_ingress__DOT__wait_b_response__6__cycles = 0U;
    co_await vlSelfRef.__VtrigSched_hc1c3a724__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         140);
    {
        while ((1U & (~ (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__s_bvalid)))) {
            co_await vlSelfRef.__VtrigSched_hc1c3a724__0.trigger(0U, 
                                                                 nullptr, 
                                                                 "@(posedge tb_hdm_stream_ingress.clk)", 
                                                                 "tb/tb_hdm_stream_ingress.sv", 
                                                                 142);
            __Vtask_tb_hdm_stream_ingress__DOT__wait_b_response__6__cycles 
                = ((IData)(1U) + __Vtask_tb_hdm_stream_ingress__DOT__wait_b_response__6__cycles);
            if (VL_UNLIKELY(VL_LTS_III(32, 0x28U, __Vtask_tb_hdm_stream_ingress__DOT__wait_b_response__6__cycles))) {
                VL_WRITEF_NX("FAIL: write response timeout\n",0);
                vlSelfRef.tb_hdm_stream_ingress__DOT__errors 
                    = ((IData)(1U) + vlSelfRef.tb_hdm_stream_ingress__DOT__errors);
                goto __Vlabel2;
            }
        }
        __Vlabel2: ;
    }
    __Vtask_tb_hdm_stream_ingress__DOT__check__7__cond 
        = ((IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__s_bid) 
           == (IData)(__Vtask_tb_hdm_stream_ingress__DOT__wait_b_response__6__id));
    __Vtask_tb_hdm_stream_ingress__DOT__check__7__name = 
        std::string{"write returns matching id"};
    if (__Vtask_tb_hdm_stream_ingress__DOT__check__7__cond) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__7__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__7__name));
        vlSelfRef.tb_hdm_stream_ingress__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_stream_ingress__DOT__errors);
    }
    __Vtask_tb_hdm_stream_ingress__DOT__check__8__cond 
        = ((IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__s_bresp) 
           == (IData)(__Vtask_tb_hdm_stream_ingress__DOT__wait_b_response__6__expected_resp));
    __Vtask_tb_hdm_stream_ingress__DOT__check__8__name = 
        std::string{"write returns expected response"};
    if (__Vtask_tb_hdm_stream_ingress__DOT__check__8__cond) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__8__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__8__name));
        vlSelfRef.tb_hdm_stream_ingress__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_stream_ingress__DOT__errors);
    }
    co_await vlSelfRef.__VtrigSched_hc1c3a6e3__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         152);
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_bready = 0U;
    __Vtask_tb_hdm_stream_ingress__DOT__check__9__cond 
        = (1U & (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__error_status));
    __Vtask_tb_hdm_stream_ingress__DOT__check__9__name = 
        std::string{"pre-key write sets error bit"};
    if (__Vtask_tb_hdm_stream_ingress__DOT__check__9__cond) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__9__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__9__name));
        vlSelfRef.tb_hdm_stream_ingress__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_stream_ingress__DOT__errors);
    }
    __Vtask_tb_hdm_stream_ingress__DOT__check__10__cond 
        = (1U & (~ (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__holding)));
    __Vtask_tb_hdm_stream_ingress__DOT__check__10__name = 
        std::string{"pre-key write does not enter stream"};
    if (__Vtask_tb_hdm_stream_ingress__DOT__check__10__cond) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__10__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__10__name));
        vlSelfRef.tb_hdm_stream_ingress__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_stream_ingress__DOT__errors);
    }
    vlSelfRef.tb_hdm_stream_ingress__DOT__keys_valid = 1U;
    co_await vlSelfRef.__VtrigSched_hc1c3a724__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         317);
    co_await vlSelfRef.__VtrigSched_hc1c3a724__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         317);
    tb_hdm_stream_ingress__DOT__unnamedblk2__DOT__beat[0U] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[0U];
    tb_hdm_stream_ingress__DOT__unnamedblk2__DOT__beat[1U] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[1U];
    tb_hdm_stream_ingress__DOT__unnamedblk2__DOT__beat[2U] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[2U];
    tb_hdm_stream_ingress__DOT__unnamedblk2__DOT__beat[3U] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[3U];
    tb_hdm_stream_ingress__DOT__unnamedblk2__DOT__beat[4U] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[4U];
    tb_hdm_stream_ingress__DOT__unnamedblk2__DOT__beat[5U] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[5U];
    tb_hdm_stream_ingress__DOT__unnamedblk2__DOT__beat[6U] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[6U];
    tb_hdm_stream_ingress__DOT__unnamedblk2__DOT__beat[7U] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[7U];
    tb_hdm_stream_ingress__DOT__unnamedblk2__DOT__beat[8U] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[8U];
    tb_hdm_stream_ingress__DOT__unnamedblk2__DOT__beat[9U] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[9U];
    tb_hdm_stream_ingress__DOT__unnamedblk2__DOT__beat[0xaU] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[0xaU];
    tb_hdm_stream_ingress__DOT__unnamedblk2__DOT__beat[0xbU] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[0xbU];
    tb_hdm_stream_ingress__DOT__unnamedblk2__DOT__beat[0xcU] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[0xcU];
    tb_hdm_stream_ingress__DOT__unnamedblk2__DOT__beat[0xdU] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[0xdU];
    tb_hdm_stream_ingress__DOT__unnamedblk2__DOT__beat[0xeU] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[0xeU];
    tb_hdm_stream_ingress__DOT__unnamedblk2__DOT__beat[0xfU] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[0xfU];
    tb_hdm_stream_ingress__DOT__unnamedblk2__DOT__beat[0U] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h78686fc2_0[0U];
    tb_hdm_stream_ingress__DOT__unnamedblk2__DOT__beat[1U] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h78686fc2_0[1U];
    tb_hdm_stream_ingress__DOT__unnamedblk2__DOT__beat[2U] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h78686fc2_0[2U];
    tb_hdm_stream_ingress__DOT__unnamedblk2__DOT__beat[3U] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h78686fc2_0[3U];
    tb_hdm_stream_ingress__DOT__unnamedblk2__DOT__beat[4U] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h78686fc2_0[4U];
    tb_hdm_stream_ingress__DOT__unnamedblk2__DOT__beat[5U] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h78686fc2_0[5U];
    tb_hdm_stream_ingress__DOT__unnamedblk2__DOT__beat[6U] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h78686fc2_0[6U];
    tb_hdm_stream_ingress__DOT__unnamedblk2__DOT__beat[7U] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h78686fc2_0[7U];
    tb_hdm_stream_ingress__DOT__unnamedblk2__DOT__beat[8U] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h78686fc2_0[8U];
    tb_hdm_stream_ingress__DOT__unnamedblk2__DOT__beat[9U] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h78686fc2_0[9U];
    tb_hdm_stream_ingress__DOT__unnamedblk2__DOT__beat[0xaU] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h78686fc2_0[0xaU];
    tb_hdm_stream_ingress__DOT__unnamedblk2__DOT__beat[0xbU] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h78686fc2_0[0xbU];
    tb_hdm_stream_ingress__DOT__unnamedblk2__DOT__beat[0xcU] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h78686fc2_0[0xcU];
    tb_hdm_stream_ingress__DOT__unnamedblk2__DOT__beat[0xdU] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h78686fc2_0[0xdU];
    tb_hdm_stream_ingress__DOT__unnamedblk2__DOT__beat[0xeU] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h78686fc2_0[0xeU];
    tb_hdm_stream_ingress__DOT__unnamedblk2__DOT__beat[0xfU] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h78686fc2_0[0xfU];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write__11__data[0U] 
        = tb_hdm_stream_ingress__DOT__unnamedblk2__DOT__beat[0U];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write__11__data[1U] 
        = tb_hdm_stream_ingress__DOT__unnamedblk2__DOT__beat[1U];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write__11__data[2U] 
        = tb_hdm_stream_ingress__DOT__unnamedblk2__DOT__beat[2U];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write__11__data[3U] 
        = tb_hdm_stream_ingress__DOT__unnamedblk2__DOT__beat[3U];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write__11__data[4U] 
        = tb_hdm_stream_ingress__DOT__unnamedblk2__DOT__beat[4U];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write__11__data[5U] 
        = tb_hdm_stream_ingress__DOT__unnamedblk2__DOT__beat[5U];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write__11__data[6U] 
        = tb_hdm_stream_ingress__DOT__unnamedblk2__DOT__beat[6U];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write__11__data[7U] 
        = tb_hdm_stream_ingress__DOT__unnamedblk2__DOT__beat[7U];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write__11__data[8U] 
        = tb_hdm_stream_ingress__DOT__unnamedblk2__DOT__beat[8U];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write__11__data[9U] 
        = tb_hdm_stream_ingress__DOT__unnamedblk2__DOT__beat[9U];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write__11__data[0xaU] 
        = tb_hdm_stream_ingress__DOT__unnamedblk2__DOT__beat[0xaU];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write__11__data[0xbU] 
        = tb_hdm_stream_ingress__DOT__unnamedblk2__DOT__beat[0xbU];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write__11__data[0xcU] 
        = tb_hdm_stream_ingress__DOT__unnamedblk2__DOT__beat[0xcU];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write__11__data[0xdU] 
        = tb_hdm_stream_ingress__DOT__unnamedblk2__DOT__beat[0xdU];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write__11__data[0xeU] 
        = tb_hdm_stream_ingress__DOT__unnamedblk2__DOT__beat[0xeU];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write__11__data[0xfU] 
        = tb_hdm_stream_ingress__DOT__unnamedblk2__DOT__beat[0xfU];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write__11__id = 0x33U;
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__12__expected_resp = 0U;
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__12__data[0U] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write__11__data[0U];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__12__data[1U] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write__11__data[1U];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__12__data[2U] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write__11__data[2U];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__12__data[3U] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write__11__data[3U];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__12__data[4U] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write__11__data[4U];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__12__data[5U] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write__11__data[5U];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__12__data[6U] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write__11__data[6U];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__12__data[7U] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write__11__data[7U];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__12__data[8U] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write__11__data[8U];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__12__data[9U] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write__11__data[9U];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__12__data[0xaU] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write__11__data[0xaU];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__12__data[0xbU] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write__11__data[0xbU];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__12__data[0xcU] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write__11__data[0xcU];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__12__data[0xdU] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write__11__data[0xdU];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__12__data[0xeU] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write__11__data[0xeU];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__12__data[0xfU] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write__11__data[0xfU];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__12__id 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write__11__id;
    co_await vlSelfRef.__VtrigSched_hc1c3a6e3__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         165);
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_awid = __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__12__id;
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_awlen = 0U;
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_awsize = 6U;
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_awburst = 1U;
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_awvalid = 1U;
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[0U] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__12__data[0U];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[1U] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__12__data[1U];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[2U] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__12__data[2U];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[3U] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__12__data[3U];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[4U] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__12__data[4U];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[5U] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__12__data[5U];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[6U] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__12__data[6U];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[7U] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__12__data[7U];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[8U] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__12__data[8U];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[9U] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__12__data[9U];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[0xaU] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__12__data[0xaU];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[0xbU] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__12__data[0xbU];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[0xcU] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__12__data[0xcU];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[0xdU] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__12__data[0xdU];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[0xeU] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__12__data[0xeU];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[0xfU] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__12__data[0xfU];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wlast = 1U;
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wvalid = 1U;
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_bready = 1U;
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__12__cycles = 0U;
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__12__aw_done = 0U;
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__12__w_done = 0U;
    {
        while ((1U & (~ ((IData)(__Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__12__aw_done) 
                         & (IData)(__Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__12__w_done))))) {
            co_await vlSelfRef.__VtrigSched_hc1c3a724__0.trigger(0U, 
                                                                 nullptr, 
                                                                 "@(posedge tb_hdm_stream_ingress.clk)", 
                                                                 "tb/tb_hdm_stream_ingress.sv", 
                                                                 181);
            if (((IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__s_awvalid) 
                 & ((~ (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__aw_pending)) 
                    & (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT____VdfgRegularize_hef596efa_0_1)))) {
                __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__12__aw_done = 1U;
            }
            if (((IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__s_wvalid) 
                 & ((IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_idle) 
                    & ((~ (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__w_pending)) 
                       | (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__drop_active))))) {
                __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__12__w_done = 1U;
            }
            co_await vlSelfRef.__VtrigSched_hc1c3a6e3__0.trigger(0U, 
                                                                 nullptr, 
                                                                 "@(negedge tb_hdm_stream_ingress.clk)", 
                                                                 "tb/tb_hdm_stream_ingress.sv", 
                                                                 184);
            if (__Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__12__aw_done) {
                vlSelfRef.tb_hdm_stream_ingress__DOT__s_awvalid = 0U;
            }
            if (__Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__12__w_done) {
                vlSelfRef.tb_hdm_stream_ingress__DOT__s_wvalid = 0U;
            }
            __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__12__cycles 
                = ((IData)(1U) + __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__12__cycles);
            if (VL_UNLIKELY(VL_LTS_III(32, 0x28U, __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__12__cycles))) {
                VL_WRITEF_NX("FAIL: write accept timeout\n",0);
                vlSelfRef.tb_hdm_stream_ingress__DOT__errors 
                    = ((IData)(1U) + vlSelfRef.tb_hdm_stream_ingress__DOT__errors);
                goto __Vlabel3;
            }
        }
        __Vlabel3: ;
    }
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_awvalid = 0U;
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wvalid = 0U;
    __Vtask_tb_hdm_stream_ingress__DOT__wait_b_response__13__expected_resp 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__12__expected_resp;
    __Vtask_tb_hdm_stream_ingress__DOT__wait_b_response__13__id 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__12__id;
    __Vtask_tb_hdm_stream_ingress__DOT__wait_b_response__13__cycles = 0U;
    co_await vlSelfRef.__VtrigSched_hc1c3a724__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         140);
    {
        while ((1U & (~ (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__s_bvalid)))) {
            co_await vlSelfRef.__VtrigSched_hc1c3a724__0.trigger(0U, 
                                                                 nullptr, 
                                                                 "@(posedge tb_hdm_stream_ingress.clk)", 
                                                                 "tb/tb_hdm_stream_ingress.sv", 
                                                                 142);
            __Vtask_tb_hdm_stream_ingress__DOT__wait_b_response__13__cycles 
                = ((IData)(1U) + __Vtask_tb_hdm_stream_ingress__DOT__wait_b_response__13__cycles);
            if (VL_UNLIKELY(VL_LTS_III(32, 0x28U, __Vtask_tb_hdm_stream_ingress__DOT__wait_b_response__13__cycles))) {
                VL_WRITEF_NX("FAIL: write response timeout\n",0);
                vlSelfRef.tb_hdm_stream_ingress__DOT__errors 
                    = ((IData)(1U) + vlSelfRef.tb_hdm_stream_ingress__DOT__errors);
                goto __Vlabel4;
            }
        }
        __Vlabel4: ;
    }
    __Vtask_tb_hdm_stream_ingress__DOT__check__14__cond 
        = ((IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__s_bid) 
           == (IData)(__Vtask_tb_hdm_stream_ingress__DOT__wait_b_response__13__id));
    __Vtask_tb_hdm_stream_ingress__DOT__check__14__name = 
        std::string{"write returns matching id"};
    if (__Vtask_tb_hdm_stream_ingress__DOT__check__14__cond) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__14__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__14__name));
        vlSelfRef.tb_hdm_stream_ingress__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_stream_ingress__DOT__errors);
    }
    __Vtask_tb_hdm_stream_ingress__DOT__check__15__cond 
        = ((IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__s_bresp) 
           == (IData)(__Vtask_tb_hdm_stream_ingress__DOT__wait_b_response__13__expected_resp));
    __Vtask_tb_hdm_stream_ingress__DOT__check__15__name = 
        std::string{"write returns expected response"};
    if (__Vtask_tb_hdm_stream_ingress__DOT__check__15__cond) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__15__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__15__name));
        vlSelfRef.tb_hdm_stream_ingress__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_stream_ingress__DOT__errors);
    }
    co_await vlSelfRef.__VtrigSched_hc1c3a6e3__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         152);
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_bready = 0U;
    __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__16__expected = 0xdada000000000000ULL;
    vlSelfRef.tb_hdm_stream_ingress__DOT__stream_ready = 1U;
    __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__16__cycles = 0U;
    co_await vlSelfRef.__VtrigSched_hc1c3a724__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         263);
    {
        while ((1U & (~ (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__holding)))) {
            co_await vlSelfRef.__VtrigSched_hc1c3a724__0.trigger(0U, 
                                                                 nullptr, 
                                                                 "@(posedge tb_hdm_stream_ingress.clk)", 
                                                                 "tb/tb_hdm_stream_ingress.sv", 
                                                                 265);
            __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__16__cycles 
                = ((IData)(1U) + __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__16__cycles);
            if (VL_UNLIKELY(VL_LTS_III(32, 0x28U, __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__16__cycles))) {
                VL_WRITEF_NX("FAIL: stream_valid timeout\n",0);
                vlSelfRef.tb_hdm_stream_ingress__DOT__errors 
                    = ((IData)(1U) + vlSelfRef.tb_hdm_stream_ingress__DOT__errors);
                goto __Vlabel5;
            }
        }
        __Vlabel5: ;
    }
    if (VL_UNLIKELY((vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_word 
                     != __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__16__expected))) {
        VL_WRITEF_NX("stream mismatch: got 0x%016x expected 0x%016x\n",0,
                     64,vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_word,
                     64,__Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__16__expected);
    }
    __Vtask_tb_hdm_stream_ingress__DOT__check__17__cond 
        = (vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_word 
           == __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__16__expected);
    __Vtask_tb_hdm_stream_ingress__DOT__check__17__name = 
        std::string{"stream data match"};
    if (__Vtask_tb_hdm_stream_ingress__DOT__check__17__cond) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__17__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__17__name));
        vlSelfRef.tb_hdm_stream_ingress__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_stream_ingress__DOT__errors);
    }
    co_await vlSelfRef.__VtrigSched_hc1c3a6e3__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         277);
    vlSelfRef.tb_hdm_stream_ingress__DOT__stream_ready = 0U;
    __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__16__expected = 0xdada000000000001ULL;
    vlSelfRef.tb_hdm_stream_ingress__DOT__stream_ready = 1U;
    __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__16__cycles = 0U;
    co_await vlSelfRef.__VtrigSched_hc1c3a724__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         263);
    {
        while ((1U & (~ (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__holding)))) {
            co_await vlSelfRef.__VtrigSched_hc1c3a724__0.trigger(0U, 
                                                                 nullptr, 
                                                                 "@(posedge tb_hdm_stream_ingress.clk)", 
                                                                 "tb/tb_hdm_stream_ingress.sv", 
                                                                 265);
            __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__16__cycles 
                = ((IData)(1U) + __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__16__cycles);
            if (VL_UNLIKELY(VL_LTS_III(32, 0x28U, __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__16__cycles))) {
                VL_WRITEF_NX("FAIL: stream_valid timeout\n",0);
                vlSelfRef.tb_hdm_stream_ingress__DOT__errors 
                    = ((IData)(1U) + vlSelfRef.tb_hdm_stream_ingress__DOT__errors);
                goto __Vlabel6;
            }
        }
        __Vlabel6: ;
    }
    if (VL_UNLIKELY((vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_word 
                     != __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__16__expected))) {
        VL_WRITEF_NX("stream mismatch: got 0x%016x expected 0x%016x\n",0,
                     64,vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_word,
                     64,__Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__16__expected);
    }
    __Vtask_tb_hdm_stream_ingress__DOT__check__17__cond 
        = (vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_word 
           == __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__16__expected);
    __Vtask_tb_hdm_stream_ingress__DOT__check__17__name = 
        std::string{"stream data match"};
    if (__Vtask_tb_hdm_stream_ingress__DOT__check__17__cond) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__17__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__17__name));
        vlSelfRef.tb_hdm_stream_ingress__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_stream_ingress__DOT__errors);
    }
    co_await vlSelfRef.__VtrigSched_hc1c3a6e3__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         277);
    vlSelfRef.tb_hdm_stream_ingress__DOT__stream_ready = 0U;
    __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__16__expected = 0xdada000000000002ULL;
    vlSelfRef.tb_hdm_stream_ingress__DOT__stream_ready = 1U;
    __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__16__cycles = 0U;
    co_await vlSelfRef.__VtrigSched_hc1c3a724__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         263);
    {
        while ((1U & (~ (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__holding)))) {
            co_await vlSelfRef.__VtrigSched_hc1c3a724__0.trigger(0U, 
                                                                 nullptr, 
                                                                 "@(posedge tb_hdm_stream_ingress.clk)", 
                                                                 "tb/tb_hdm_stream_ingress.sv", 
                                                                 265);
            __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__16__cycles 
                = ((IData)(1U) + __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__16__cycles);
            if (VL_UNLIKELY(VL_LTS_III(32, 0x28U, __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__16__cycles))) {
                VL_WRITEF_NX("FAIL: stream_valid timeout\n",0);
                vlSelfRef.tb_hdm_stream_ingress__DOT__errors 
                    = ((IData)(1U) + vlSelfRef.tb_hdm_stream_ingress__DOT__errors);
                goto __Vlabel7;
            }
        }
        __Vlabel7: ;
    }
    if (VL_UNLIKELY((vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_word 
                     != __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__16__expected))) {
        VL_WRITEF_NX("stream mismatch: got 0x%016x expected 0x%016x\n",0,
                     64,vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_word,
                     64,__Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__16__expected);
    }
    __Vtask_tb_hdm_stream_ingress__DOT__check__17__cond 
        = (vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_word 
           == __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__16__expected);
    __Vtask_tb_hdm_stream_ingress__DOT__check__17__name = 
        std::string{"stream data match"};
    if (__Vtask_tb_hdm_stream_ingress__DOT__check__17__cond) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__17__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__17__name));
        vlSelfRef.tb_hdm_stream_ingress__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_stream_ingress__DOT__errors);
    }
    co_await vlSelfRef.__VtrigSched_hc1c3a6e3__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         277);
    vlSelfRef.tb_hdm_stream_ingress__DOT__stream_ready = 0U;
    __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__16__expected = 0xdada000000000003ULL;
    vlSelfRef.tb_hdm_stream_ingress__DOT__stream_ready = 1U;
    __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__16__cycles = 0U;
    co_await vlSelfRef.__VtrigSched_hc1c3a724__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         263);
    {
        while ((1U & (~ (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__holding)))) {
            co_await vlSelfRef.__VtrigSched_hc1c3a724__0.trigger(0U, 
                                                                 nullptr, 
                                                                 "@(posedge tb_hdm_stream_ingress.clk)", 
                                                                 "tb/tb_hdm_stream_ingress.sv", 
                                                                 265);
            __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__16__cycles 
                = ((IData)(1U) + __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__16__cycles);
            if (VL_UNLIKELY(VL_LTS_III(32, 0x28U, __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__16__cycles))) {
                VL_WRITEF_NX("FAIL: stream_valid timeout\n",0);
                vlSelfRef.tb_hdm_stream_ingress__DOT__errors 
                    = ((IData)(1U) + vlSelfRef.tb_hdm_stream_ingress__DOT__errors);
                goto __Vlabel8;
            }
        }
        __Vlabel8: ;
    }
    if (VL_UNLIKELY((vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_word 
                     != __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__16__expected))) {
        VL_WRITEF_NX("stream mismatch: got 0x%016x expected 0x%016x\n",0,
                     64,vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_word,
                     64,__Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__16__expected);
    }
    __Vtask_tb_hdm_stream_ingress__DOT__check__17__cond 
        = (vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_word 
           == __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__16__expected);
    __Vtask_tb_hdm_stream_ingress__DOT__check__17__name = 
        std::string{"stream data match"};
    if (__Vtask_tb_hdm_stream_ingress__DOT__check__17__cond) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__17__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__17__name));
        vlSelfRef.tb_hdm_stream_ingress__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_stream_ingress__DOT__errors);
    }
    co_await vlSelfRef.__VtrigSched_hc1c3a6e3__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         277);
    vlSelfRef.tb_hdm_stream_ingress__DOT__stream_ready = 0U;
    __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__16__expected = 0xdada000000000004ULL;
    vlSelfRef.tb_hdm_stream_ingress__DOT__stream_ready = 1U;
    __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__16__cycles = 0U;
    co_await vlSelfRef.__VtrigSched_hc1c3a724__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         263);
    {
        while ((1U & (~ (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__holding)))) {
            co_await vlSelfRef.__VtrigSched_hc1c3a724__0.trigger(0U, 
                                                                 nullptr, 
                                                                 "@(posedge tb_hdm_stream_ingress.clk)", 
                                                                 "tb/tb_hdm_stream_ingress.sv", 
                                                                 265);
            __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__16__cycles 
                = ((IData)(1U) + __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__16__cycles);
            if (VL_UNLIKELY(VL_LTS_III(32, 0x28U, __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__16__cycles))) {
                VL_WRITEF_NX("FAIL: stream_valid timeout\n",0);
                vlSelfRef.tb_hdm_stream_ingress__DOT__errors 
                    = ((IData)(1U) + vlSelfRef.tb_hdm_stream_ingress__DOT__errors);
                goto __Vlabel9;
            }
        }
        __Vlabel9: ;
    }
    if (VL_UNLIKELY((vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_word 
                     != __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__16__expected))) {
        VL_WRITEF_NX("stream mismatch: got 0x%016x expected 0x%016x\n",0,
                     64,vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_word,
                     64,__Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__16__expected);
    }
    __Vtask_tb_hdm_stream_ingress__DOT__check__17__cond 
        = (vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_word 
           == __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__16__expected);
    __Vtask_tb_hdm_stream_ingress__DOT__check__17__name = 
        std::string{"stream data match"};
    if (__Vtask_tb_hdm_stream_ingress__DOT__check__17__cond) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__17__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__17__name));
        vlSelfRef.tb_hdm_stream_ingress__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_stream_ingress__DOT__errors);
    }
    co_await vlSelfRef.__VtrigSched_hc1c3a6e3__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         277);
    vlSelfRef.tb_hdm_stream_ingress__DOT__stream_ready = 0U;
    __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__16__expected = 0xdada000000000005ULL;
    vlSelfRef.tb_hdm_stream_ingress__DOT__stream_ready = 1U;
    __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__16__cycles = 0U;
    co_await vlSelfRef.__VtrigSched_hc1c3a724__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         263);
    {
        while ((1U & (~ (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__holding)))) {
            co_await vlSelfRef.__VtrigSched_hc1c3a724__0.trigger(0U, 
                                                                 nullptr, 
                                                                 "@(posedge tb_hdm_stream_ingress.clk)", 
                                                                 "tb/tb_hdm_stream_ingress.sv", 
                                                                 265);
            __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__16__cycles 
                = ((IData)(1U) + __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__16__cycles);
            if (VL_UNLIKELY(VL_LTS_III(32, 0x28U, __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__16__cycles))) {
                VL_WRITEF_NX("FAIL: stream_valid timeout\n",0);
                vlSelfRef.tb_hdm_stream_ingress__DOT__errors 
                    = ((IData)(1U) + vlSelfRef.tb_hdm_stream_ingress__DOT__errors);
                goto __Vlabel10;
            }
        }
        __Vlabel10: ;
    }
    if (VL_UNLIKELY((vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_word 
                     != __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__16__expected))) {
        VL_WRITEF_NX("stream mismatch: got 0x%016x expected 0x%016x\n",0,
                     64,vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_word,
                     64,__Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__16__expected);
    }
    __Vtask_tb_hdm_stream_ingress__DOT__check__17__cond 
        = (vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_word 
           == __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__16__expected);
    __Vtask_tb_hdm_stream_ingress__DOT__check__17__name = 
        std::string{"stream data match"};
    if (__Vtask_tb_hdm_stream_ingress__DOT__check__17__cond) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__17__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__17__name));
        vlSelfRef.tb_hdm_stream_ingress__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_stream_ingress__DOT__errors);
    }
    co_await vlSelfRef.__VtrigSched_hc1c3a6e3__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         277);
    vlSelfRef.tb_hdm_stream_ingress__DOT__stream_ready = 0U;
    __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__16__expected = 0xdada000000000006ULL;
    vlSelfRef.tb_hdm_stream_ingress__DOT__stream_ready = 1U;
    __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__16__cycles = 0U;
    co_await vlSelfRef.__VtrigSched_hc1c3a724__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         263);
    {
        while ((1U & (~ (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__holding)))) {
            co_await vlSelfRef.__VtrigSched_hc1c3a724__0.trigger(0U, 
                                                                 nullptr, 
                                                                 "@(posedge tb_hdm_stream_ingress.clk)", 
                                                                 "tb/tb_hdm_stream_ingress.sv", 
                                                                 265);
            __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__16__cycles 
                = ((IData)(1U) + __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__16__cycles);
            if (VL_UNLIKELY(VL_LTS_III(32, 0x28U, __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__16__cycles))) {
                VL_WRITEF_NX("FAIL: stream_valid timeout\n",0);
                vlSelfRef.tb_hdm_stream_ingress__DOT__errors 
                    = ((IData)(1U) + vlSelfRef.tb_hdm_stream_ingress__DOT__errors);
                goto __Vlabel11;
            }
        }
        __Vlabel11: ;
    }
    if (VL_UNLIKELY((vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_word 
                     != __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__16__expected))) {
        VL_WRITEF_NX("stream mismatch: got 0x%016x expected 0x%016x\n",0,
                     64,vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_word,
                     64,__Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__16__expected);
    }
    __Vtask_tb_hdm_stream_ingress__DOT__check__17__cond 
        = (vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_word 
           == __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__16__expected);
    __Vtask_tb_hdm_stream_ingress__DOT__check__17__name = 
        std::string{"stream data match"};
    if (__Vtask_tb_hdm_stream_ingress__DOT__check__17__cond) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__17__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__17__name));
        vlSelfRef.tb_hdm_stream_ingress__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_stream_ingress__DOT__errors);
    }
    co_await vlSelfRef.__VtrigSched_hc1c3a6e3__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         277);
    vlSelfRef.tb_hdm_stream_ingress__DOT__stream_ready = 0U;
    __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__16__expected = 0xdada000000000007ULL;
    vlSelfRef.tb_hdm_stream_ingress__DOT__stream_ready = 1U;
    __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__16__cycles = 0U;
    co_await vlSelfRef.__VtrigSched_hc1c3a724__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         263);
    {
        while ((1U & (~ (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__holding)))) {
            co_await vlSelfRef.__VtrigSched_hc1c3a724__0.trigger(0U, 
                                                                 nullptr, 
                                                                 "@(posedge tb_hdm_stream_ingress.clk)", 
                                                                 "tb/tb_hdm_stream_ingress.sv", 
                                                                 265);
            __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__16__cycles 
                = ((IData)(1U) + __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__16__cycles);
            if (VL_UNLIKELY(VL_LTS_III(32, 0x28U, __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__16__cycles))) {
                VL_WRITEF_NX("FAIL: stream_valid timeout\n",0);
                vlSelfRef.tb_hdm_stream_ingress__DOT__errors 
                    = ((IData)(1U) + vlSelfRef.tb_hdm_stream_ingress__DOT__errors);
                goto __Vlabel12;
            }
        }
        __Vlabel12: ;
    }
    if (VL_UNLIKELY((vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_word 
                     != __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__16__expected))) {
        VL_WRITEF_NX("stream mismatch: got 0x%016x expected 0x%016x\n",0,
                     64,vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_word,
                     64,__Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__16__expected);
    }
    __Vtask_tb_hdm_stream_ingress__DOT__check__17__cond 
        = (vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_word 
           == __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__16__expected);
    __Vtask_tb_hdm_stream_ingress__DOT__check__17__name = 
        std::string{"stream data match"};
    if (__Vtask_tb_hdm_stream_ingress__DOT__check__17__cond) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__17__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__17__name));
        vlSelfRef.tb_hdm_stream_ingress__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_stream_ingress__DOT__errors);
    }
    co_await vlSelfRef.__VtrigSched_hc1c3a6e3__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         277);
    vlSelfRef.tb_hdm_stream_ingress__DOT__stream_ready = 0U;
    tb_hdm_stream_ingress__DOT__unnamedblk5__DOT__split_beat[0U] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[0U];
    tb_hdm_stream_ingress__DOT__unnamedblk5__DOT__split_beat[1U] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[1U];
    tb_hdm_stream_ingress__DOT__unnamedblk5__DOT__split_beat[2U] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[2U];
    tb_hdm_stream_ingress__DOT__unnamedblk5__DOT__split_beat[3U] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[3U];
    tb_hdm_stream_ingress__DOT__unnamedblk5__DOT__split_beat[4U] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[4U];
    tb_hdm_stream_ingress__DOT__unnamedblk5__DOT__split_beat[5U] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[5U];
    tb_hdm_stream_ingress__DOT__unnamedblk5__DOT__split_beat[6U] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[6U];
    tb_hdm_stream_ingress__DOT__unnamedblk5__DOT__split_beat[7U] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[7U];
    tb_hdm_stream_ingress__DOT__unnamedblk5__DOT__split_beat[8U] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[8U];
    tb_hdm_stream_ingress__DOT__unnamedblk5__DOT__split_beat[9U] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[9U];
    tb_hdm_stream_ingress__DOT__unnamedblk5__DOT__split_beat[0xaU] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[0xaU];
    tb_hdm_stream_ingress__DOT__unnamedblk5__DOT__split_beat[0xbU] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[0xbU];
    tb_hdm_stream_ingress__DOT__unnamedblk5__DOT__split_beat[0xcU] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[0xcU];
    tb_hdm_stream_ingress__DOT__unnamedblk5__DOT__split_beat[0xdU] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[0xdU];
    tb_hdm_stream_ingress__DOT__unnamedblk5__DOT__split_beat[0xeU] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[0xeU];
    tb_hdm_stream_ingress__DOT__unnamedblk5__DOT__split_beat[0xfU] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[0xfU];
    tb_hdm_stream_ingress__DOT__unnamedblk5__DOT__split_beat[0U] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_hac15c04b_0[0U];
    tb_hdm_stream_ingress__DOT__unnamedblk5__DOT__split_beat[1U] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_hac15c04b_0[1U];
    tb_hdm_stream_ingress__DOT__unnamedblk5__DOT__split_beat[2U] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_hac15c04b_0[2U];
    tb_hdm_stream_ingress__DOT__unnamedblk5__DOT__split_beat[3U] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_hac15c04b_0[3U];
    tb_hdm_stream_ingress__DOT__unnamedblk5__DOT__split_beat[4U] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_hac15c04b_0[4U];
    tb_hdm_stream_ingress__DOT__unnamedblk5__DOT__split_beat[5U] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_hac15c04b_0[5U];
    tb_hdm_stream_ingress__DOT__unnamedblk5__DOT__split_beat[6U] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_hac15c04b_0[6U];
    tb_hdm_stream_ingress__DOT__unnamedblk5__DOT__split_beat[7U] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_hac15c04b_0[7U];
    tb_hdm_stream_ingress__DOT__unnamedblk5__DOT__split_beat[8U] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_hac15c04b_0[8U];
    tb_hdm_stream_ingress__DOT__unnamedblk5__DOT__split_beat[9U] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_hac15c04b_0[9U];
    tb_hdm_stream_ingress__DOT__unnamedblk5__DOT__split_beat[0xaU] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_hac15c04b_0[0xaU];
    tb_hdm_stream_ingress__DOT__unnamedblk5__DOT__split_beat[0xbU] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_hac15c04b_0[0xbU];
    tb_hdm_stream_ingress__DOT__unnamedblk5__DOT__split_beat[0xcU] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_hac15c04b_0[0xcU];
    tb_hdm_stream_ingress__DOT__unnamedblk5__DOT__split_beat[0xdU] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_hac15c04b_0[0xdU];
    tb_hdm_stream_ingress__DOT__unnamedblk5__DOT__split_beat[0xeU] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_hac15c04b_0[0xeU];
    tb_hdm_stream_ingress__DOT__unnamedblk5__DOT__split_beat[0xfU] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_hac15c04b_0[0xfU];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_split_aw_then_w__18__data[0U] 
        = tb_hdm_stream_ingress__DOT__unnamedblk5__DOT__split_beat[0U];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_split_aw_then_w__18__data[1U] 
        = tb_hdm_stream_ingress__DOT__unnamedblk5__DOT__split_beat[1U];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_split_aw_then_w__18__data[2U] 
        = tb_hdm_stream_ingress__DOT__unnamedblk5__DOT__split_beat[2U];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_split_aw_then_w__18__data[3U] 
        = tb_hdm_stream_ingress__DOT__unnamedblk5__DOT__split_beat[3U];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_split_aw_then_w__18__data[4U] 
        = tb_hdm_stream_ingress__DOT__unnamedblk5__DOT__split_beat[4U];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_split_aw_then_w__18__data[5U] 
        = tb_hdm_stream_ingress__DOT__unnamedblk5__DOT__split_beat[5U];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_split_aw_then_w__18__data[6U] 
        = tb_hdm_stream_ingress__DOT__unnamedblk5__DOT__split_beat[6U];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_split_aw_then_w__18__data[7U] 
        = tb_hdm_stream_ingress__DOT__unnamedblk5__DOT__split_beat[7U];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_split_aw_then_w__18__data[8U] 
        = tb_hdm_stream_ingress__DOT__unnamedblk5__DOT__split_beat[8U];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_split_aw_then_w__18__data[9U] 
        = tb_hdm_stream_ingress__DOT__unnamedblk5__DOT__split_beat[9U];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_split_aw_then_w__18__data[0xaU] 
        = tb_hdm_stream_ingress__DOT__unnamedblk5__DOT__split_beat[0xaU];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_split_aw_then_w__18__data[0xbU] 
        = tb_hdm_stream_ingress__DOT__unnamedblk5__DOT__split_beat[0xbU];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_split_aw_then_w__18__data[0xcU] 
        = tb_hdm_stream_ingress__DOT__unnamedblk5__DOT__split_beat[0xcU];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_split_aw_then_w__18__data[0xdU] 
        = tb_hdm_stream_ingress__DOT__unnamedblk5__DOT__split_beat[0xdU];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_split_aw_then_w__18__data[0xeU] 
        = tb_hdm_stream_ingress__DOT__unnamedblk5__DOT__split_beat[0xeU];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_split_aw_then_w__18__data[0xfU] 
        = tb_hdm_stream_ingress__DOT__unnamedblk5__DOT__split_beat[0xfU];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_split_aw_then_w__18__id = 0x34U;
    co_await vlSelfRef.__VtrigSched_hc1c3a6e3__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         206);
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_awid = __Vtask_tb_hdm_stream_ingress__DOT__issue_split_aw_then_w__18__id;
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_awlen = 0U;
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_awsize = 6U;
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_awburst = 1U;
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_awvalid = 1U;
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_bready = 1U;
    __Vtask_tb_hdm_stream_ingress__DOT__issue_split_aw_then_w__18__cycles = 0U;
    while (vlSelfRef.tb_hdm_stream_ingress__DOT__s_awvalid) {
        co_await vlSelfRef.__VtrigSched_hc1c3a724__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_hdm_stream_ingress.clk)", 
                                                             "tb/tb_hdm_stream_ingress.sv", 
                                                             216);
        if (((~ (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__aw_pending)) 
             & (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT____VdfgRegularize_hef596efa_0_1))) {
            co_await vlSelfRef.__VtrigSched_hc1c3a6e3__0.trigger(0U, 
                                                                 nullptr, 
                                                                 "@(negedge tb_hdm_stream_ingress.clk)", 
                                                                 "tb/tb_hdm_stream_ingress.sv", 
                                                                 218);
            vlSelfRef.tb_hdm_stream_ingress__DOT__s_awvalid = 0U;
        } else {
            __Vtask_tb_hdm_stream_ingress__DOT__issue_split_aw_then_w__18__cycles 
                = ((IData)(1U) + __Vtask_tb_hdm_stream_ingress__DOT__issue_split_aw_then_w__18__cycles);
            if (VL_UNLIKELY(VL_LTS_III(32, 0x28U, __Vtask_tb_hdm_stream_ingress__DOT__issue_split_aw_then_w__18__cycles))) {
                VL_WRITEF_NX("FAIL: split write AW accept timeout\n",0);
                vlSelfRef.tb_hdm_stream_ingress__DOT__errors 
                    = ((IData)(1U) + vlSelfRef.tb_hdm_stream_ingress__DOT__errors);
                co_await vlSelfRef.__VtrigSched_hc1c3a6e3__0.trigger(0U, 
                                                                     nullptr, 
                                                                     "@(negedge tb_hdm_stream_ingress.clk)", 
                                                                     "tb/tb_hdm_stream_ingress.sv", 
                                                                     225);
                vlSelfRef.tb_hdm_stream_ingress__DOT__s_awvalid = 0U;
            }
        }
    }
    co_await vlSelfRef.__VtrigSched_hc1c3a724__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         231);
    co_await vlSelfRef.__VtrigSched_hc1c3a724__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         231);
    co_await vlSelfRef.__VtrigSched_hc1c3a724__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         231);
    __Vtask_tb_hdm_stream_ingress__DOT__check__19__cond 
        = (1U & (~ (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__s_bvalid)));
    __Vtask_tb_hdm_stream_ingress__DOT__check__19__name = 
        std::string{"split AW alone does not produce B"};
    if (__Vtask_tb_hdm_stream_ingress__DOT__check__19__cond) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__19__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__19__name));
        vlSelfRef.tb_hdm_stream_ingress__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_stream_ingress__DOT__errors);
    }
    co_await vlSelfRef.__VtrigSched_hc1c3a6e3__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         234);
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[0U] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_split_aw_then_w__18__data[0U];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[1U] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_split_aw_then_w__18__data[1U];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[2U] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_split_aw_then_w__18__data[2U];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[3U] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_split_aw_then_w__18__data[3U];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[4U] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_split_aw_then_w__18__data[4U];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[5U] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_split_aw_then_w__18__data[5U];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[6U] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_split_aw_then_w__18__data[6U];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[7U] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_split_aw_then_w__18__data[7U];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[8U] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_split_aw_then_w__18__data[8U];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[9U] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_split_aw_then_w__18__data[9U];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[0xaU] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_split_aw_then_w__18__data[0xaU];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[0xbU] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_split_aw_then_w__18__data[0xbU];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[0xcU] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_split_aw_then_w__18__data[0xcU];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[0xdU] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_split_aw_then_w__18__data[0xdU];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[0xeU] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_split_aw_then_w__18__data[0xeU];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[0xfU] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_split_aw_then_w__18__data[0xfU];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wlast = 1U;
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wvalid = 1U;
    __Vtask_tb_hdm_stream_ingress__DOT__issue_split_aw_then_w__18__cycles = 0U;
    while (vlSelfRef.tb_hdm_stream_ingress__DOT__s_wvalid) {
        co_await vlSelfRef.__VtrigSched_hc1c3a724__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_hdm_stream_ingress.clk)", 
                                                             "tb/tb_hdm_stream_ingress.sv", 
                                                             241);
        if (((IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_idle) 
             & ((~ (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__w_pending)) 
                | (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__drop_active)))) {
            co_await vlSelfRef.__VtrigSched_hc1c3a6e3__0.trigger(0U, 
                                                                 nullptr, 
                                                                 "@(negedge tb_hdm_stream_ingress.clk)", 
                                                                 "tb/tb_hdm_stream_ingress.sv", 
                                                                 243);
            vlSelfRef.tb_hdm_stream_ingress__DOT__s_wvalid = 0U;
        } else {
            __Vtask_tb_hdm_stream_ingress__DOT__issue_split_aw_then_w__18__cycles 
                = ((IData)(1U) + __Vtask_tb_hdm_stream_ingress__DOT__issue_split_aw_then_w__18__cycles);
            if (VL_UNLIKELY(VL_LTS_III(32, 0x28U, __Vtask_tb_hdm_stream_ingress__DOT__issue_split_aw_then_w__18__cycles))) {
                VL_WRITEF_NX("FAIL: split write W accept timeout\n",0);
                vlSelfRef.tb_hdm_stream_ingress__DOT__errors 
                    = ((IData)(1U) + vlSelfRef.tb_hdm_stream_ingress__DOT__errors);
                co_await vlSelfRef.__VtrigSched_hc1c3a6e3__0.trigger(0U, 
                                                                     nullptr, 
                                                                     "@(negedge tb_hdm_stream_ingress.clk)", 
                                                                     "tb/tb_hdm_stream_ingress.sv", 
                                                                     250);
                vlSelfRef.tb_hdm_stream_ingress__DOT__s_wvalid = 0U;
            }
        }
    }
    __Vtask_tb_hdm_stream_ingress__DOT__wait_b_response__20__expected_resp = 0U;
    __Vtask_tb_hdm_stream_ingress__DOT__wait_b_response__20__id 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_split_aw_then_w__18__id;
    __Vtask_tb_hdm_stream_ingress__DOT__wait_b_response__20__cycles = 0U;
    co_await vlSelfRef.__VtrigSched_hc1c3a724__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         140);
    {
        while ((1U & (~ (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__s_bvalid)))) {
            co_await vlSelfRef.__VtrigSched_hc1c3a724__0.trigger(0U, 
                                                                 nullptr, 
                                                                 "@(posedge tb_hdm_stream_ingress.clk)", 
                                                                 "tb/tb_hdm_stream_ingress.sv", 
                                                                 142);
            __Vtask_tb_hdm_stream_ingress__DOT__wait_b_response__20__cycles 
                = ((IData)(1U) + __Vtask_tb_hdm_stream_ingress__DOT__wait_b_response__20__cycles);
            if (VL_UNLIKELY(VL_LTS_III(32, 0x28U, __Vtask_tb_hdm_stream_ingress__DOT__wait_b_response__20__cycles))) {
                VL_WRITEF_NX("FAIL: write response timeout\n",0);
                vlSelfRef.tb_hdm_stream_ingress__DOT__errors 
                    = ((IData)(1U) + vlSelfRef.tb_hdm_stream_ingress__DOT__errors);
                goto __Vlabel13;
            }
        }
        __Vlabel13: ;
    }
    __Vtask_tb_hdm_stream_ingress__DOT__check__21__cond 
        = ((IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__s_bid) 
           == (IData)(__Vtask_tb_hdm_stream_ingress__DOT__wait_b_response__20__id));
    __Vtask_tb_hdm_stream_ingress__DOT__check__21__name = 
        std::string{"write returns matching id"};
    if (__Vtask_tb_hdm_stream_ingress__DOT__check__21__cond) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__21__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__21__name));
        vlSelfRef.tb_hdm_stream_ingress__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_stream_ingress__DOT__errors);
    }
    __Vtask_tb_hdm_stream_ingress__DOT__check__22__cond 
        = ((IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__s_bresp) 
           == (IData)(__Vtask_tb_hdm_stream_ingress__DOT__wait_b_response__20__expected_resp));
    __Vtask_tb_hdm_stream_ingress__DOT__check__22__name = 
        std::string{"write returns expected response"};
    if (__Vtask_tb_hdm_stream_ingress__DOT__check__22__cond) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__22__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__22__name));
        vlSelfRef.tb_hdm_stream_ingress__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_stream_ingress__DOT__errors);
    }
    co_await vlSelfRef.__VtrigSched_hc1c3a6e3__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         152);
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_bready = 0U;
    __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__23__expected = 0x5a5a000000000000ULL;
    vlSelfRef.tb_hdm_stream_ingress__DOT__stream_ready = 1U;
    __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__23__cycles = 0U;
    co_await vlSelfRef.__VtrigSched_hc1c3a724__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         263);
    {
        while ((1U & (~ (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__holding)))) {
            co_await vlSelfRef.__VtrigSched_hc1c3a724__0.trigger(0U, 
                                                                 nullptr, 
                                                                 "@(posedge tb_hdm_stream_ingress.clk)", 
                                                                 "tb/tb_hdm_stream_ingress.sv", 
                                                                 265);
            __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__23__cycles 
                = ((IData)(1U) + __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__23__cycles);
            if (VL_UNLIKELY(VL_LTS_III(32, 0x28U, __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__23__cycles))) {
                VL_WRITEF_NX("FAIL: stream_valid timeout\n",0);
                vlSelfRef.tb_hdm_stream_ingress__DOT__errors 
                    = ((IData)(1U) + vlSelfRef.tb_hdm_stream_ingress__DOT__errors);
                goto __Vlabel14;
            }
        }
        __Vlabel14: ;
    }
    if (VL_UNLIKELY((vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_word 
                     != __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__23__expected))) {
        VL_WRITEF_NX("stream mismatch: got 0x%016x expected 0x%016x\n",0,
                     64,vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_word,
                     64,__Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__23__expected);
    }
    __Vtask_tb_hdm_stream_ingress__DOT__check__24__cond 
        = (vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_word 
           == __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__23__expected);
    __Vtask_tb_hdm_stream_ingress__DOT__check__24__name = 
        std::string{"stream data match"};
    if (__Vtask_tb_hdm_stream_ingress__DOT__check__24__cond) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__24__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__24__name));
        vlSelfRef.tb_hdm_stream_ingress__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_stream_ingress__DOT__errors);
    }
    co_await vlSelfRef.__VtrigSched_hc1c3a6e3__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         277);
    vlSelfRef.tb_hdm_stream_ingress__DOT__stream_ready = 0U;
    __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__23__expected = 0x5a5a000000000001ULL;
    vlSelfRef.tb_hdm_stream_ingress__DOT__stream_ready = 1U;
    __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__23__cycles = 0U;
    co_await vlSelfRef.__VtrigSched_hc1c3a724__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         263);
    {
        while ((1U & (~ (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__holding)))) {
            co_await vlSelfRef.__VtrigSched_hc1c3a724__0.trigger(0U, 
                                                                 nullptr, 
                                                                 "@(posedge tb_hdm_stream_ingress.clk)", 
                                                                 "tb/tb_hdm_stream_ingress.sv", 
                                                                 265);
            __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__23__cycles 
                = ((IData)(1U) + __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__23__cycles);
            if (VL_UNLIKELY(VL_LTS_III(32, 0x28U, __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__23__cycles))) {
                VL_WRITEF_NX("FAIL: stream_valid timeout\n",0);
                vlSelfRef.tb_hdm_stream_ingress__DOT__errors 
                    = ((IData)(1U) + vlSelfRef.tb_hdm_stream_ingress__DOT__errors);
                goto __Vlabel15;
            }
        }
        __Vlabel15: ;
    }
    if (VL_UNLIKELY((vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_word 
                     != __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__23__expected))) {
        VL_WRITEF_NX("stream mismatch: got 0x%016x expected 0x%016x\n",0,
                     64,vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_word,
                     64,__Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__23__expected);
    }
    __Vtask_tb_hdm_stream_ingress__DOT__check__24__cond 
        = (vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_word 
           == __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__23__expected);
    __Vtask_tb_hdm_stream_ingress__DOT__check__24__name = 
        std::string{"stream data match"};
    if (__Vtask_tb_hdm_stream_ingress__DOT__check__24__cond) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__24__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__24__name));
        vlSelfRef.tb_hdm_stream_ingress__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_stream_ingress__DOT__errors);
    }
    co_await vlSelfRef.__VtrigSched_hc1c3a6e3__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         277);
    vlSelfRef.tb_hdm_stream_ingress__DOT__stream_ready = 0U;
    __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__23__expected = 0x5a5a000000000002ULL;
    vlSelfRef.tb_hdm_stream_ingress__DOT__stream_ready = 1U;
    __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__23__cycles = 0U;
    co_await vlSelfRef.__VtrigSched_hc1c3a724__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         263);
    {
        while ((1U & (~ (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__holding)))) {
            co_await vlSelfRef.__VtrigSched_hc1c3a724__0.trigger(0U, 
                                                                 nullptr, 
                                                                 "@(posedge tb_hdm_stream_ingress.clk)", 
                                                                 "tb/tb_hdm_stream_ingress.sv", 
                                                                 265);
            __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__23__cycles 
                = ((IData)(1U) + __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__23__cycles);
            if (VL_UNLIKELY(VL_LTS_III(32, 0x28U, __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__23__cycles))) {
                VL_WRITEF_NX("FAIL: stream_valid timeout\n",0);
                vlSelfRef.tb_hdm_stream_ingress__DOT__errors 
                    = ((IData)(1U) + vlSelfRef.tb_hdm_stream_ingress__DOT__errors);
                goto __Vlabel16;
            }
        }
        __Vlabel16: ;
    }
    if (VL_UNLIKELY((vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_word 
                     != __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__23__expected))) {
        VL_WRITEF_NX("stream mismatch: got 0x%016x expected 0x%016x\n",0,
                     64,vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_word,
                     64,__Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__23__expected);
    }
    __Vtask_tb_hdm_stream_ingress__DOT__check__24__cond 
        = (vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_word 
           == __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__23__expected);
    __Vtask_tb_hdm_stream_ingress__DOT__check__24__name = 
        std::string{"stream data match"};
    if (__Vtask_tb_hdm_stream_ingress__DOT__check__24__cond) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__24__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__24__name));
        vlSelfRef.tb_hdm_stream_ingress__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_stream_ingress__DOT__errors);
    }
    co_await vlSelfRef.__VtrigSched_hc1c3a6e3__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         277);
    vlSelfRef.tb_hdm_stream_ingress__DOT__stream_ready = 0U;
    __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__23__expected = 0x5a5a000000000003ULL;
    vlSelfRef.tb_hdm_stream_ingress__DOT__stream_ready = 1U;
    __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__23__cycles = 0U;
    co_await vlSelfRef.__VtrigSched_hc1c3a724__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         263);
    {
        while ((1U & (~ (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__holding)))) {
            co_await vlSelfRef.__VtrigSched_hc1c3a724__0.trigger(0U, 
                                                                 nullptr, 
                                                                 "@(posedge tb_hdm_stream_ingress.clk)", 
                                                                 "tb/tb_hdm_stream_ingress.sv", 
                                                                 265);
            __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__23__cycles 
                = ((IData)(1U) + __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__23__cycles);
            if (VL_UNLIKELY(VL_LTS_III(32, 0x28U, __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__23__cycles))) {
                VL_WRITEF_NX("FAIL: stream_valid timeout\n",0);
                vlSelfRef.tb_hdm_stream_ingress__DOT__errors 
                    = ((IData)(1U) + vlSelfRef.tb_hdm_stream_ingress__DOT__errors);
                goto __Vlabel17;
            }
        }
        __Vlabel17: ;
    }
    if (VL_UNLIKELY((vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_word 
                     != __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__23__expected))) {
        VL_WRITEF_NX("stream mismatch: got 0x%016x expected 0x%016x\n",0,
                     64,vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_word,
                     64,__Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__23__expected);
    }
    __Vtask_tb_hdm_stream_ingress__DOT__check__24__cond 
        = (vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_word 
           == __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__23__expected);
    __Vtask_tb_hdm_stream_ingress__DOT__check__24__name = 
        std::string{"stream data match"};
    if (__Vtask_tb_hdm_stream_ingress__DOT__check__24__cond) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__24__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__24__name));
        vlSelfRef.tb_hdm_stream_ingress__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_stream_ingress__DOT__errors);
    }
    co_await vlSelfRef.__VtrigSched_hc1c3a6e3__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         277);
    vlSelfRef.tb_hdm_stream_ingress__DOT__stream_ready = 0U;
    __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__23__expected = 0x5a5a000000000004ULL;
    vlSelfRef.tb_hdm_stream_ingress__DOT__stream_ready = 1U;
    __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__23__cycles = 0U;
    co_await vlSelfRef.__VtrigSched_hc1c3a724__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         263);
    {
        while ((1U & (~ (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__holding)))) {
            co_await vlSelfRef.__VtrigSched_hc1c3a724__0.trigger(0U, 
                                                                 nullptr, 
                                                                 "@(posedge tb_hdm_stream_ingress.clk)", 
                                                                 "tb/tb_hdm_stream_ingress.sv", 
                                                                 265);
            __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__23__cycles 
                = ((IData)(1U) + __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__23__cycles);
            if (VL_UNLIKELY(VL_LTS_III(32, 0x28U, __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__23__cycles))) {
                VL_WRITEF_NX("FAIL: stream_valid timeout\n",0);
                vlSelfRef.tb_hdm_stream_ingress__DOT__errors 
                    = ((IData)(1U) + vlSelfRef.tb_hdm_stream_ingress__DOT__errors);
                goto __Vlabel18;
            }
        }
        __Vlabel18: ;
    }
    if (VL_UNLIKELY((vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_word 
                     != __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__23__expected))) {
        VL_WRITEF_NX("stream mismatch: got 0x%016x expected 0x%016x\n",0,
                     64,vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_word,
                     64,__Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__23__expected);
    }
    __Vtask_tb_hdm_stream_ingress__DOT__check__24__cond 
        = (vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_word 
           == __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__23__expected);
    __Vtask_tb_hdm_stream_ingress__DOT__check__24__name = 
        std::string{"stream data match"};
    if (__Vtask_tb_hdm_stream_ingress__DOT__check__24__cond) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__24__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__24__name));
        vlSelfRef.tb_hdm_stream_ingress__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_stream_ingress__DOT__errors);
    }
    co_await vlSelfRef.__VtrigSched_hc1c3a6e3__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         277);
    vlSelfRef.tb_hdm_stream_ingress__DOT__stream_ready = 0U;
    __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__23__expected = 0x5a5a000000000005ULL;
    vlSelfRef.tb_hdm_stream_ingress__DOT__stream_ready = 1U;
    __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__23__cycles = 0U;
    co_await vlSelfRef.__VtrigSched_hc1c3a724__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         263);
    {
        while ((1U & (~ (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__holding)))) {
            co_await vlSelfRef.__VtrigSched_hc1c3a724__0.trigger(0U, 
                                                                 nullptr, 
                                                                 "@(posedge tb_hdm_stream_ingress.clk)", 
                                                                 "tb/tb_hdm_stream_ingress.sv", 
                                                                 265);
            __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__23__cycles 
                = ((IData)(1U) + __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__23__cycles);
            if (VL_UNLIKELY(VL_LTS_III(32, 0x28U, __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__23__cycles))) {
                VL_WRITEF_NX("FAIL: stream_valid timeout\n",0);
                vlSelfRef.tb_hdm_stream_ingress__DOT__errors 
                    = ((IData)(1U) + vlSelfRef.tb_hdm_stream_ingress__DOT__errors);
                goto __Vlabel19;
            }
        }
        __Vlabel19: ;
    }
    if (VL_UNLIKELY((vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_word 
                     != __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__23__expected))) {
        VL_WRITEF_NX("stream mismatch: got 0x%016x expected 0x%016x\n",0,
                     64,vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_word,
                     64,__Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__23__expected);
    }
    __Vtask_tb_hdm_stream_ingress__DOT__check__24__cond 
        = (vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_word 
           == __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__23__expected);
    __Vtask_tb_hdm_stream_ingress__DOT__check__24__name = 
        std::string{"stream data match"};
    if (__Vtask_tb_hdm_stream_ingress__DOT__check__24__cond) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__24__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__24__name));
        vlSelfRef.tb_hdm_stream_ingress__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_stream_ingress__DOT__errors);
    }
    co_await vlSelfRef.__VtrigSched_hc1c3a6e3__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         277);
    vlSelfRef.tb_hdm_stream_ingress__DOT__stream_ready = 0U;
    __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__23__expected = 0x5a5a000000000006ULL;
    vlSelfRef.tb_hdm_stream_ingress__DOT__stream_ready = 1U;
    __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__23__cycles = 0U;
    co_await vlSelfRef.__VtrigSched_hc1c3a724__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         263);
    {
        while ((1U & (~ (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__holding)))) {
            co_await vlSelfRef.__VtrigSched_hc1c3a724__0.trigger(0U, 
                                                                 nullptr, 
                                                                 "@(posedge tb_hdm_stream_ingress.clk)", 
                                                                 "tb/tb_hdm_stream_ingress.sv", 
                                                                 265);
            __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__23__cycles 
                = ((IData)(1U) + __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__23__cycles);
            if (VL_UNLIKELY(VL_LTS_III(32, 0x28U, __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__23__cycles))) {
                VL_WRITEF_NX("FAIL: stream_valid timeout\n",0);
                vlSelfRef.tb_hdm_stream_ingress__DOT__errors 
                    = ((IData)(1U) + vlSelfRef.tb_hdm_stream_ingress__DOT__errors);
                goto __Vlabel20;
            }
        }
        __Vlabel20: ;
    }
    if (VL_UNLIKELY((vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_word 
                     != __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__23__expected))) {
        VL_WRITEF_NX("stream mismatch: got 0x%016x expected 0x%016x\n",0,
                     64,vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_word,
                     64,__Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__23__expected);
    }
    __Vtask_tb_hdm_stream_ingress__DOT__check__24__cond 
        = (vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_word 
           == __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__23__expected);
    __Vtask_tb_hdm_stream_ingress__DOT__check__24__name = 
        std::string{"stream data match"};
    if (__Vtask_tb_hdm_stream_ingress__DOT__check__24__cond) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__24__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__24__name));
        vlSelfRef.tb_hdm_stream_ingress__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_stream_ingress__DOT__errors);
    }
    co_await vlSelfRef.__VtrigSched_hc1c3a6e3__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         277);
    vlSelfRef.tb_hdm_stream_ingress__DOT__stream_ready = 0U;
    __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__23__expected = 0x5a5a000000000007ULL;
    vlSelfRef.tb_hdm_stream_ingress__DOT__stream_ready = 1U;
    __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__23__cycles = 0U;
    co_await vlSelfRef.__VtrigSched_hc1c3a724__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         263);
    {
        while ((1U & (~ (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__holding)))) {
            co_await vlSelfRef.__VtrigSched_hc1c3a724__0.trigger(0U, 
                                                                 nullptr, 
                                                                 "@(posedge tb_hdm_stream_ingress.clk)", 
                                                                 "tb/tb_hdm_stream_ingress.sv", 
                                                                 265);
            __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__23__cycles 
                = ((IData)(1U) + __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__23__cycles);
            if (VL_UNLIKELY(VL_LTS_III(32, 0x28U, __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__23__cycles))) {
                VL_WRITEF_NX("FAIL: stream_valid timeout\n",0);
                vlSelfRef.tb_hdm_stream_ingress__DOT__errors 
                    = ((IData)(1U) + vlSelfRef.tb_hdm_stream_ingress__DOT__errors);
                goto __Vlabel21;
            }
        }
        __Vlabel21: ;
    }
    if (VL_UNLIKELY((vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_word 
                     != __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__23__expected))) {
        VL_WRITEF_NX("stream mismatch: got 0x%016x expected 0x%016x\n",0,
                     64,vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_word,
                     64,__Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__23__expected);
    }
    __Vtask_tb_hdm_stream_ingress__DOT__check__24__cond 
        = (vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_word 
           == __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__23__expected);
    __Vtask_tb_hdm_stream_ingress__DOT__check__24__name = 
        std::string{"stream data match"};
    if (__Vtask_tb_hdm_stream_ingress__DOT__check__24__cond) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__24__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__24__name));
        vlSelfRef.tb_hdm_stream_ingress__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_stream_ingress__DOT__errors);
    }
    co_await vlSelfRef.__VtrigSched_hc1c3a6e3__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         277);
    vlSelfRef.tb_hdm_stream_ingress__DOT__stream_ready = 0U;
    tb_hdm_stream_ingress__DOT__unnamedblk8__DOT__held[0U] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[0U];
    tb_hdm_stream_ingress__DOT__unnamedblk8__DOT__held[1U] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[1U];
    tb_hdm_stream_ingress__DOT__unnamedblk8__DOT__held[2U] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[2U];
    tb_hdm_stream_ingress__DOT__unnamedblk8__DOT__held[3U] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[3U];
    tb_hdm_stream_ingress__DOT__unnamedblk8__DOT__held[4U] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[4U];
    tb_hdm_stream_ingress__DOT__unnamedblk8__DOT__held[5U] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[5U];
    tb_hdm_stream_ingress__DOT__unnamedblk8__DOT__held[6U] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[6U];
    tb_hdm_stream_ingress__DOT__unnamedblk8__DOT__held[7U] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[7U];
    tb_hdm_stream_ingress__DOT__unnamedblk8__DOT__held[8U] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[8U];
    tb_hdm_stream_ingress__DOT__unnamedblk8__DOT__held[9U] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[9U];
    tb_hdm_stream_ingress__DOT__unnamedblk8__DOT__held[0xaU] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[0xaU];
    tb_hdm_stream_ingress__DOT__unnamedblk8__DOT__held[0xbU] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[0xbU];
    tb_hdm_stream_ingress__DOT__unnamedblk8__DOT__held[0xcU] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[0xcU];
    tb_hdm_stream_ingress__DOT__unnamedblk8__DOT__held[0xdU] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[0xdU];
    tb_hdm_stream_ingress__DOT__unnamedblk8__DOT__held[0xeU] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[0xeU];
    tb_hdm_stream_ingress__DOT__unnamedblk8__DOT__held[0xfU] 
        = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[0xfU];
    tb_hdm_stream_ingress__DOT__unnamedblk8__DOT__held[0U] = 0xabcdU;
    tb_hdm_stream_ingress__DOT__unnamedblk8__DOT__held[1U] = 0U;
    vlSelfRef.tb_hdm_stream_ingress__DOT__stream_ready = 0U;
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write__25__data[0U] 
        = tb_hdm_stream_ingress__DOT__unnamedblk8__DOT__held[0U];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write__25__data[1U] 
        = tb_hdm_stream_ingress__DOT__unnamedblk8__DOT__held[1U];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write__25__data[2U] 
        = tb_hdm_stream_ingress__DOT__unnamedblk8__DOT__held[2U];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write__25__data[3U] 
        = tb_hdm_stream_ingress__DOT__unnamedblk8__DOT__held[3U];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write__25__data[4U] 
        = tb_hdm_stream_ingress__DOT__unnamedblk8__DOT__held[4U];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write__25__data[5U] 
        = tb_hdm_stream_ingress__DOT__unnamedblk8__DOT__held[5U];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write__25__data[6U] 
        = tb_hdm_stream_ingress__DOT__unnamedblk8__DOT__held[6U];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write__25__data[7U] 
        = tb_hdm_stream_ingress__DOT__unnamedblk8__DOT__held[7U];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write__25__data[8U] 
        = tb_hdm_stream_ingress__DOT__unnamedblk8__DOT__held[8U];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write__25__data[9U] 
        = tb_hdm_stream_ingress__DOT__unnamedblk8__DOT__held[9U];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write__25__data[0xaU] 
        = tb_hdm_stream_ingress__DOT__unnamedblk8__DOT__held[0xaU];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write__25__data[0xbU] 
        = tb_hdm_stream_ingress__DOT__unnamedblk8__DOT__held[0xbU];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write__25__data[0xcU] 
        = tb_hdm_stream_ingress__DOT__unnamedblk8__DOT__held[0xcU];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write__25__data[0xdU] 
        = tb_hdm_stream_ingress__DOT__unnamedblk8__DOT__held[0xdU];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write__25__data[0xeU] 
        = tb_hdm_stream_ingress__DOT__unnamedblk8__DOT__held[0xeU];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write__25__data[0xfU] 
        = tb_hdm_stream_ingress__DOT__unnamedblk8__DOT__held[0xfU];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write__25__id = 0x44U;
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__26__expected_resp = 0U;
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__26__data[0U] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write__25__data[0U];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__26__data[1U] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write__25__data[1U];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__26__data[2U] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write__25__data[2U];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__26__data[3U] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write__25__data[3U];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__26__data[4U] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write__25__data[4U];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__26__data[5U] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write__25__data[5U];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__26__data[6U] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write__25__data[6U];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__26__data[7U] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write__25__data[7U];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__26__data[8U] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write__25__data[8U];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__26__data[9U] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write__25__data[9U];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__26__data[0xaU] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write__25__data[0xaU];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__26__data[0xbU] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write__25__data[0xbU];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__26__data[0xcU] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write__25__data[0xcU];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__26__data[0xdU] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write__25__data[0xdU];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__26__data[0xeU] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write__25__data[0xeU];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__26__data[0xfU] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write__25__data[0xfU];
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__26__id 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write__25__id;
    co_await vlSelfRef.__VtrigSched_hc1c3a6e3__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         165);
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_awid = __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__26__id;
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_awlen = 0U;
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_awsize = 6U;
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_awburst = 1U;
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_awvalid = 1U;
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[0U] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__26__data[0U];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[1U] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__26__data[1U];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[2U] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__26__data[2U];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[3U] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__26__data[3U];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[4U] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__26__data[4U];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[5U] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__26__data[5U];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[6U] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__26__data[6U];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[7U] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__26__data[7U];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[8U] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__26__data[8U];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[9U] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__26__data[9U];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[0xaU] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__26__data[0xaU];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[0xbU] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__26__data[0xbU];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[0xcU] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__26__data[0xcU];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[0xdU] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__26__data[0xdU];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[0xeU] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__26__data[0xeU];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[0xfU] 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__26__data[0xfU];
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wlast = 1U;
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wvalid = 1U;
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_bready = 1U;
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__26__cycles = 0U;
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__26__aw_done = 0U;
    __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__26__w_done = 0U;
    {
        while ((1U & (~ ((IData)(__Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__26__aw_done) 
                         & (IData)(__Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__26__w_done))))) {
            co_await vlSelfRef.__VtrigSched_hc1c3a724__0.trigger(0U, 
                                                                 nullptr, 
                                                                 "@(posedge tb_hdm_stream_ingress.clk)", 
                                                                 "tb/tb_hdm_stream_ingress.sv", 
                                                                 181);
            if (((IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__s_awvalid) 
                 & ((~ (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__aw_pending)) 
                    & (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT____VdfgRegularize_hef596efa_0_1)))) {
                __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__26__aw_done = 1U;
            }
            if (((IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__s_wvalid) 
                 & ((IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_idle) 
                    & ((~ (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__w_pending)) 
                       | (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__drop_active))))) {
                __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__26__w_done = 1U;
            }
            co_await vlSelfRef.__VtrigSched_hc1c3a6e3__0.trigger(0U, 
                                                                 nullptr, 
                                                                 "@(negedge tb_hdm_stream_ingress.clk)", 
                                                                 "tb/tb_hdm_stream_ingress.sv", 
                                                                 184);
            if (__Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__26__aw_done) {
                vlSelfRef.tb_hdm_stream_ingress__DOT__s_awvalid = 0U;
            }
            if (__Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__26__w_done) {
                vlSelfRef.tb_hdm_stream_ingress__DOT__s_wvalid = 0U;
            }
            __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__26__cycles 
                = ((IData)(1U) + __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__26__cycles);
            if (VL_UNLIKELY(VL_LTS_III(32, 0x28U, __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__26__cycles))) {
                VL_WRITEF_NX("FAIL: write accept timeout\n",0);
                vlSelfRef.tb_hdm_stream_ingress__DOT__errors 
                    = ((IData)(1U) + vlSelfRef.tb_hdm_stream_ingress__DOT__errors);
                goto __Vlabel22;
            }
        }
        __Vlabel22: ;
    }
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_awvalid = 0U;
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wvalid = 0U;
    __Vtask_tb_hdm_stream_ingress__DOT__wait_b_response__27__expected_resp 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__26__expected_resp;
    __Vtask_tb_hdm_stream_ingress__DOT__wait_b_response__27__id 
        = __Vtask_tb_hdm_stream_ingress__DOT__issue_write_expect_resp__26__id;
    __Vtask_tb_hdm_stream_ingress__DOT__wait_b_response__27__cycles = 0U;
    co_await vlSelfRef.__VtrigSched_hc1c3a724__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         140);
    {
        while ((1U & (~ (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__s_bvalid)))) {
            co_await vlSelfRef.__VtrigSched_hc1c3a724__0.trigger(0U, 
                                                                 nullptr, 
                                                                 "@(posedge tb_hdm_stream_ingress.clk)", 
                                                                 "tb/tb_hdm_stream_ingress.sv", 
                                                                 142);
            __Vtask_tb_hdm_stream_ingress__DOT__wait_b_response__27__cycles 
                = ((IData)(1U) + __Vtask_tb_hdm_stream_ingress__DOT__wait_b_response__27__cycles);
            if (VL_UNLIKELY(VL_LTS_III(32, 0x28U, __Vtask_tb_hdm_stream_ingress__DOT__wait_b_response__27__cycles))) {
                VL_WRITEF_NX("FAIL: write response timeout\n",0);
                vlSelfRef.tb_hdm_stream_ingress__DOT__errors 
                    = ((IData)(1U) + vlSelfRef.tb_hdm_stream_ingress__DOT__errors);
                goto __Vlabel23;
            }
        }
        __Vlabel23: ;
    }
    __Vtask_tb_hdm_stream_ingress__DOT__check__28__cond 
        = ((IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__s_bid) 
           == (IData)(__Vtask_tb_hdm_stream_ingress__DOT__wait_b_response__27__id));
    __Vtask_tb_hdm_stream_ingress__DOT__check__28__name = 
        std::string{"write returns matching id"};
    if (__Vtask_tb_hdm_stream_ingress__DOT__check__28__cond) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__28__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__28__name));
        vlSelfRef.tb_hdm_stream_ingress__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_stream_ingress__DOT__errors);
    }
    __Vtask_tb_hdm_stream_ingress__DOT__check__29__cond 
        = ((IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__s_bresp) 
           == (IData)(__Vtask_tb_hdm_stream_ingress__DOT__wait_b_response__27__expected_resp));
    __Vtask_tb_hdm_stream_ingress__DOT__check__29__name = 
        std::string{"write returns expected response"};
    if (__Vtask_tb_hdm_stream_ingress__DOT__check__29__cond) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__29__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__29__name));
        vlSelfRef.tb_hdm_stream_ingress__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_stream_ingress__DOT__errors);
    }
    co_await vlSelfRef.__VtrigSched_hc1c3a6e3__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         152);
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_bready = 0U;
    co_await vlSelfRef.__VtrigSched_hc1c3a724__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         349);
    __Vtask_tb_hdm_stream_ingress__DOT__check__30__cond 
        = vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__holding;
    __Vtask_tb_hdm_stream_ingress__DOT__check__30__name = 
        std::string{"held beat asserts stream_valid"};
    if (__Vtask_tb_hdm_stream_ingress__DOT__check__30__cond) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__30__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__30__name));
        vlSelfRef.tb_hdm_stream_ingress__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_stream_ingress__DOT__errors);
    }
    __Vtask_tb_hdm_stream_ingress__DOT__check__31__cond 
        = (0xabcdULL == (((QData)((IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__held_data[1U])) 
                          << 0x20U) | (QData)((IData)(
                                                      vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__held_data[0U]))));
    __Vtask_tb_hdm_stream_ingress__DOT__check__31__name = 
        std::string{"held beat captures first lane"};
    if (__Vtask_tb_hdm_stream_ingress__DOT__check__31__cond) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__31__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__31__name));
        vlSelfRef.tb_hdm_stream_ingress__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_stream_ingress__DOT__errors);
    }
    co_await vlSelfRef.__VtrigSched_hc1c3a6e3__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         352);
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_awvalid = 1U;
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wvalid = 1U;
    co_await vlSelfRef.__VtrigSched_hc1c3a724__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         355);
    __Vtask_tb_hdm_stream_ingress__DOT__check__32__cond 
        = (1U & (~ ((~ (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__aw_pending)) 
                    & (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT____VdfgRegularize_hef596efa_0_1))));
    __Vtask_tb_hdm_stream_ingress__DOT__check__32__name = 
        std::string{"serializer backpressures next AW"};
    if (__Vtask_tb_hdm_stream_ingress__DOT__check__32__cond) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__32__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__32__name));
        vlSelfRef.tb_hdm_stream_ingress__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_stream_ingress__DOT__errors);
    }
    __Vtask_tb_hdm_stream_ingress__DOT__check__33__cond 
        = (1U & (~ ((IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_idle) 
                    & ((~ (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__w_pending)) 
                       | (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__drop_active)))));
    __Vtask_tb_hdm_stream_ingress__DOT__check__33__name = 
        std::string{"serializer backpressures next W"};
    if (__Vtask_tb_hdm_stream_ingress__DOT__check__33__cond) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__33__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__33__name));
        vlSelfRef.tb_hdm_stream_ingress__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_stream_ingress__DOT__errors);
    }
    co_await vlSelfRef.__VtrigSched_hc1c3a6e3__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         358);
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_awvalid = 0U;
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_wvalid = 0U;
    __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__34__expected = 0xabcdULL;
    vlSelfRef.tb_hdm_stream_ingress__DOT__stream_ready = 1U;
    __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__34__cycles = 0U;
    co_await vlSelfRef.__VtrigSched_hc1c3a724__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         263);
    {
        while ((1U & (~ (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__holding)))) {
            co_await vlSelfRef.__VtrigSched_hc1c3a724__0.trigger(0U, 
                                                                 nullptr, 
                                                                 "@(posedge tb_hdm_stream_ingress.clk)", 
                                                                 "tb/tb_hdm_stream_ingress.sv", 
                                                                 265);
            __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__34__cycles 
                = ((IData)(1U) + __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__34__cycles);
            if (VL_UNLIKELY(VL_LTS_III(32, 0x28U, __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__34__cycles))) {
                VL_WRITEF_NX("FAIL: stream_valid timeout\n",0);
                vlSelfRef.tb_hdm_stream_ingress__DOT__errors 
                    = ((IData)(1U) + vlSelfRef.tb_hdm_stream_ingress__DOT__errors);
                goto __Vlabel24;
            }
        }
        __Vlabel24: ;
    }
    if (VL_UNLIKELY((vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_word 
                     != __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__34__expected))) {
        VL_WRITEF_NX("stream mismatch: got 0x%016x expected 0x%016x\n",0,
                     64,vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_word,
                     64,__Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__34__expected);
    }
    __Vtask_tb_hdm_stream_ingress__DOT__check__35__cond 
        = (vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_word 
           == __Vtask_tb_hdm_stream_ingress__DOT__expect_stream_word__34__expected);
    __Vtask_tb_hdm_stream_ingress__DOT__check__35__name = 
        std::string{"stream data match"};
    if (__Vtask_tb_hdm_stream_ingress__DOT__check__35__cond) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__35__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_stream_ingress__DOT__check__35__name));
        vlSelfRef.tb_hdm_stream_ingress__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_stream_ingress__DOT__errors);
    }
    co_await vlSelfRef.__VtrigSched_hc1c3a6e3__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_stream_ingress.clk)", 
                                                         "tb/tb_hdm_stream_ingress.sv", 
                                                         277);
    vlSelfRef.tb_hdm_stream_ingress__DOT__stream_ready = 0U;
    if ((0U == vlSelfRef.tb_hdm_stream_ingress__DOT__errors)) {
        VL_WRITEF_NX("ALL hdm_stream_ingress TESTS PASSED\n",0);
    } else {
        VL_WRITEF_NX("%0d hdm_stream_ingress TESTS FAILED\n",0,
                     32,vlSelfRef.tb_hdm_stream_ingress__DOT__errors);
    }
    VL_FINISH_MT("tb/tb_hdm_stream_ingress.sv", 369, "");
}

VL_INLINE_OPT VlCoroutine Vtb_hdm_stream_ingress___024root___eval_initial__TOP__Vtiming__1(Vtb_hdm_stream_ingress___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_stream_ingress__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_stream_ingress___024root___eval_initial__TOP__Vtiming__1\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    co_await vlSelfRef.__VdlySched.delay(0xbebc200ULL, 
                                         nullptr, "tb/tb_hdm_stream_ingress.sv", 
                                         373);
    VL_WRITEF_NX("TIMEOUT\n",0);
    VL_FINISH_MT("tb/tb_hdm_stream_ingress.sv", 375, "");
}

VL_INLINE_OPT VlCoroutine Vtb_hdm_stream_ingress___024root___eval_initial__TOP__Vtiming__2(Vtb_hdm_stream_ingress___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_stream_ingress__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_stream_ingress___024root___eval_initial__TOP__Vtiming__2\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    while (1U) {
        co_await vlSelfRef.__VdlySched.delay(0x7d0ULL, 
                                             nullptr, 
                                             "tb/tb_hdm_stream_ingress.sv", 
                                             14);
        vlSelfRef.tb_hdm_stream_ingress__DOT__clk = 
            (1U & (~ (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__clk)));
    }
}

void Vtb_hdm_stream_ingress___024root___act_comb__TOP__0(Vtb_hdm_stream_ingress___024root* vlSelf);

void Vtb_hdm_stream_ingress___024root___eval_act(Vtb_hdm_stream_ingress___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_stream_ingress__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_stream_ingress___024root___eval_act\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((6ULL & vlSelfRef.__VactTriggered.word(0U))) {
        Vtb_hdm_stream_ingress___024root___act_comb__TOP__0(vlSelf);
    }
}

VL_INLINE_OPT void Vtb_hdm_stream_ingress___024root___act_comb__TOP__0(Vtb_hdm_stream_ingress___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_stream_ingress__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_stream_ingress___024root___act_comb__TOP__0\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_fire 
        = ((IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__holding) 
           & (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__stream_ready));
    vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__read_accept 
        = ((~ (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__s_rvalid)) 
           & (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__s_arvalid));
    vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__aw_fire 
        = ((IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__s_awvalid) 
           & ((~ (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__aw_pending)) 
              & (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT____VdfgRegularize_hef596efa_0_1)));
    vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__w_fire 
        = ((IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__s_wvalid) 
           & ((IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_idle) 
              & ((~ (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__w_pending)) 
                 | (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__drop_active))));
    vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_id 
        = ((IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__aw_fire)
            ? (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__s_awid)
            : (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__aw_id_q));
    if (vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__w_fire) {
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[0U] 
            = vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[0U];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[1U] 
            = vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[1U];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[2U] 
            = vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[2U];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[3U] 
            = vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[3U];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[4U] 
            = vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[4U];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[5U] 
            = vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[5U];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[6U] 
            = vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[6U];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[7U] 
            = vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[7U];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[8U] 
            = vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[8U];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[9U] 
            = vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[9U];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[0xaU] 
            = vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[0xaU];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[0xbU] 
            = vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[0xbU];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[0xcU] 
            = vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[0xcU];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[0xdU] 
            = vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[0xdU];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[0xeU] 
            = vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[0xeU];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[0xfU] 
            = vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[0xfU];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_last 
            = vlSelfRef.tb_hdm_stream_ingress__DOT__s_wlast;
    } else {
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[0U] 
            = vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__pending_wdata[0U];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[1U] 
            = vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__pending_wdata[1U];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[2U] 
            = vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__pending_wdata[2U];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[3U] 
            = vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__pending_wdata[3U];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[4U] 
            = vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__pending_wdata[4U];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[5U] 
            = vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__pending_wdata[5U];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[6U] 
            = vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__pending_wdata[6U];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[7U] 
            = vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__pending_wdata[7U];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[8U] 
            = vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__pending_wdata[8U];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[9U] 
            = vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__pending_wdata[9U];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[0xaU] 
            = vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__pending_wdata[0xaU];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[0xbU] 
            = vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__pending_wdata[0xbU];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[0xcU] 
            = vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__pending_wdata[0xcU];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[0xdU] 
            = vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__pending_wdata[0xdU];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[0xeU] 
            = vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__pending_wdata[0xeU];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[0xfU] 
            = vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__pending_wdata[0xfU];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_last 
            = vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__w_last_q;
    }
    vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_complete 
        = ((IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT____VdfgRegularize_hef596efa_0_1) 
           & (((IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__aw_pending) 
               | (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__aw_fire)) 
              & ((IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__w_pending) 
                 | ((~ (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__drop_active)) 
                    & (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__w_fire)))));
    vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__protocol_ok 
        = ((0U == ((IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__aw_fire)
                    ? (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__s_awlen)
                    : (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__aw_len_q))) 
           & ((6U == ((IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__aw_fire)
                       ? (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__s_awsize)
                       : (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__aw_size_q))) 
              & ((1U == ((IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__aw_fire)
                          ? (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__s_awburst)
                          : (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__aw_burst_q))) 
                 & (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_last))));
    vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_allowed 
        = ((IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__keys_valid) 
           & (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__protocol_ok));
}

void Vtb_hdm_stream_ingress___024root___nba_sequent__TOP__0(Vtb_hdm_stream_ingress___024root* vlSelf);
void Vtb_hdm_stream_ingress___024root___nba_comb__TOP__0(Vtb_hdm_stream_ingress___024root* vlSelf);

void Vtb_hdm_stream_ingress___024root___eval_nba(Vtb_hdm_stream_ingress___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_stream_ingress__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_stream_ingress___024root___eval_nba\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        Vtb_hdm_stream_ingress___024root___nba_sequent__TOP__0(vlSelf);
    }
    if ((7ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        Vtb_hdm_stream_ingress___024root___nba_comb__TOP__0(vlSelf);
    }
}

VL_INLINE_OPT void Vtb_hdm_stream_ingress___024root___nba_sequent__TOP__0(Vtb_hdm_stream_ingress___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_stream_ingress__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_stream_ingress___024root___nba_sequent__TOP__0\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Init
    CData/*2:0*/ __Vdly__tb_hdm_stream_ingress__DOT__dut__DOT__stream_idx;
    __Vdly__tb_hdm_stream_ingress__DOT__dut__DOT__stream_idx = 0;
    CData/*0:0*/ __Vdly__tb_hdm_stream_ingress__DOT__s_rvalid;
    __Vdly__tb_hdm_stream_ingress__DOT__s_rvalid = 0;
    // Body
    __Vdly__tb_hdm_stream_ingress__DOT__s_rvalid = vlSelfRef.tb_hdm_stream_ingress__DOT__s_rvalid;
    __Vdly__tb_hdm_stream_ingress__DOT__dut__DOT__stream_idx 
        = vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_idx;
    if (vlSelfRef.tb_hdm_stream_ingress__DOT__rst_n) {
        if (vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__read_accept) {
            __Vdly__tb_hdm_stream_ingress__DOT__s_rvalid = 1U;
            vlSelfRef.tb_hdm_stream_ingress__DOT__s_rid 
                = vlSelfRef.tb_hdm_stream_ingress__DOT__s_arid;
        } else if (((IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__s_rvalid) 
                    & (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__s_rready))) {
            __Vdly__tb_hdm_stream_ingress__DOT__s_rvalid = 0U;
        }
        if (vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_complete) {
            if ((1U & (~ (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_allowed)))) {
                if ((1U & (~ (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__keys_valid)))) {
                    vlSelfRef.tb_hdm_stream_ingress__DOT__error_status 
                        = (1U | (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__error_status));
                }
                if ((1U & (~ (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__protocol_ok)))) {
                    vlSelfRef.tb_hdm_stream_ingress__DOT__error_status 
                        = (4U | (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__error_status));
                }
            }
        }
        if (vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__read_accept) {
            vlSelfRef.tb_hdm_stream_ingress__DOT__error_status 
                = (2U | (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__error_status));
        }
        if (vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_complete) {
            if (vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_allowed) {
                vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_word 
                    = (((QData)((IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[1U])) 
                        << 0x20U) | (QData)((IData)(
                                                    vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[0U])));
                __Vdly__tb_hdm_stream_ingress__DOT__dut__DOT__stream_idx = 0U;
                vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__holding = 1U;
            }
        }
        if (vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_fire) {
            if ((7U == (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_idx))) {
                __Vdly__tb_hdm_stream_ingress__DOT__dut__DOT__stream_idx = 0U;
                vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_word = 0ULL;
                vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__holding = 0U;
            } else {
                __Vdly__tb_hdm_stream_ingress__DOT__dut__DOT__stream_idx 
                    = (7U & ((IData)(1U) + (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_idx)));
                vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_word 
                    = ((4U & (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_idx))
                        ? ((2U & (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_idx))
                            ? (((QData)((IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__held_data[0xfU])) 
                                << 0x20U) | (QData)((IData)(
                                                            vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__held_data[0xeU])))
                            : ((1U & (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_idx))
                                ? (((QData)((IData)(
                                                    vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__held_data[0xdU])) 
                                    << 0x20U) | (QData)((IData)(
                                                                vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__held_data[0xcU])))
                                : (((QData)((IData)(
                                                    vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__held_data[0xbU])) 
                                    << 0x20U) | (QData)((IData)(
                                                                vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__held_data[0xaU])))))
                        : ((2U & (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_idx))
                            ? ((1U & (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_idx))
                                ? (((QData)((IData)(
                                                    vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__held_data[9U])) 
                                    << 0x20U) | (QData)((IData)(
                                                                vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__held_data[8U])))
                                : (((QData)((IData)(
                                                    vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__held_data[7U])) 
                                    << 0x20U) | (QData)((IData)(
                                                                vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__held_data[6U]))))
                            : ((1U & (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_idx))
                                ? (((QData)((IData)(
                                                    vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__held_data[5U])) 
                                    << 0x20U) | (QData)((IData)(
                                                                vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__held_data[4U])))
                                : (((QData)((IData)(
                                                    vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__held_data[3U])) 
                                    << 0x20U) | (QData)((IData)(
                                                                vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__held_data[2U]))))));
            }
        }
        if (((IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__s_bvalid) 
             & (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__s_bready))) {
            vlSelfRef.tb_hdm_stream_ingress__DOT__s_bvalid = 0U;
        }
        if ((1U & (~ (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__drop_active)))) {
            if (vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__aw_fire) {
                vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__aw_pending = 1U;
                vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__aw_id_q 
                    = vlSelfRef.tb_hdm_stream_ingress__DOT__s_awid;
                vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__aw_len_q 
                    = vlSelfRef.tb_hdm_stream_ingress__DOT__s_awlen;
                vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__aw_size_q 
                    = vlSelfRef.tb_hdm_stream_ingress__DOT__s_awsize;
                vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__aw_burst_q 
                    = vlSelfRef.tb_hdm_stream_ingress__DOT__s_awburst;
            }
            if (vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__w_fire) {
                vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__w_pending = 1U;
                vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__pending_wdata[0U] 
                    = vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[0U];
                vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__pending_wdata[1U] 
                    = vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[1U];
                vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__pending_wdata[2U] 
                    = vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[2U];
                vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__pending_wdata[3U] 
                    = vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[3U];
                vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__pending_wdata[4U] 
                    = vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[4U];
                vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__pending_wdata[5U] 
                    = vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[5U];
                vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__pending_wdata[6U] 
                    = vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[6U];
                vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__pending_wdata[7U] 
                    = vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[7U];
                vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__pending_wdata[8U] 
                    = vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[8U];
                vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__pending_wdata[9U] 
                    = vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[9U];
                vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__pending_wdata[0xaU] 
                    = vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[0xaU];
                vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__pending_wdata[0xbU] 
                    = vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[0xbU];
                vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__pending_wdata[0xcU] 
                    = vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[0xcU];
                vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__pending_wdata[0xdU] 
                    = vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[0xdU];
                vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__pending_wdata[0xeU] 
                    = vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[0xeU];
                vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__pending_wdata[0xfU] 
                    = vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[0xfU];
                vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__w_last_q 
                    = vlSelfRef.tb_hdm_stream_ingress__DOT__s_wlast;
            }
        }
        if ((((IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__drop_active) 
              & (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__w_fire)) 
             & (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__s_wlast))) {
            vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__drop_active = 0U;
            vlSelfRef.tb_hdm_stream_ingress__DOT__s_bid 
                = vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__drop_bid;
            vlSelfRef.tb_hdm_stream_ingress__DOT__s_bresp = 2U;
            vlSelfRef.tb_hdm_stream_ingress__DOT__s_bvalid = 1U;
        }
        if (vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_complete) {
            vlSelfRef.tb_hdm_stream_ingress__DOT__s_bid 
                = vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_id;
            vlSelfRef.tb_hdm_stream_ingress__DOT__s_bvalid = 1U;
            vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__aw_pending = 0U;
            vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__w_pending = 0U;
            if (vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_allowed) {
                vlSelfRef.tb_hdm_stream_ingress__DOT__s_bresp = 0U;
                vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__held_data[0U] 
                    = vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[0U];
                vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__held_data[1U] 
                    = vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[1U];
                vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__held_data[2U] 
                    = vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[2U];
                vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__held_data[3U] 
                    = vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[3U];
                vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__held_data[4U] 
                    = vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[4U];
                vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__held_data[5U] 
                    = vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[5U];
                vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__held_data[6U] 
                    = vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[6U];
                vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__held_data[7U] 
                    = vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[7U];
                vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__held_data[8U] 
                    = vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[8U];
                vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__held_data[9U] 
                    = vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[9U];
                vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__held_data[0xaU] 
                    = vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[0xaU];
                vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__held_data[0xbU] 
                    = vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[0xbU];
                vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__held_data[0xcU] 
                    = vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[0xcU];
                vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__held_data[0xdU] 
                    = vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[0xdU];
                vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__held_data[0xeU] 
                    = vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[0xeU];
                vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__held_data[0xfU] 
                    = vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[0xfU];
            } else if (vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_last) {
                vlSelfRef.tb_hdm_stream_ingress__DOT__s_bresp = 2U;
            } else {
                vlSelfRef.tb_hdm_stream_ingress__DOT__s_bvalid = 0U;
                vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__drop_active = 1U;
            }
            if ((1U & (~ (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_allowed)))) {
                if ((1U & (~ (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_last)))) {
                    vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__drop_bid 
                        = vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_id;
                }
            }
        }
    } else {
        __Vdly__tb_hdm_stream_ingress__DOT__s_rvalid = 0U;
        vlSelfRef.tb_hdm_stream_ingress__DOT__s_rid = 0U;
        vlSelfRef.tb_hdm_stream_ingress__DOT__error_status = 0U;
        __Vdly__tb_hdm_stream_ingress__DOT__dut__DOT__stream_idx = 0U;
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_word = 0ULL;
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__holding = 0U;
        vlSelfRef.tb_hdm_stream_ingress__DOT__s_bvalid = 0U;
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__pending_wdata[0U] 
            = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[0U];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__pending_wdata[1U] 
            = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[1U];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__pending_wdata[2U] 
            = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[2U];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__pending_wdata[3U] 
            = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[3U];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__pending_wdata[4U] 
            = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[4U];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__pending_wdata[5U] 
            = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[5U];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__pending_wdata[6U] 
            = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[6U];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__pending_wdata[7U] 
            = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[7U];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__pending_wdata[8U] 
            = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[8U];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__pending_wdata[9U] 
            = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[9U];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__pending_wdata[0xaU] 
            = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__pending_wdata[0xbU] 
            = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__pending_wdata[0xcU] 
            = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__pending_wdata[0xdU] 
            = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__pending_wdata[0xeU] 
            = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__pending_wdata[0xfU] 
            = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[0xfU];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__aw_pending = 0U;
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__aw_id_q = 0U;
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__aw_len_q = 0U;
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__aw_size_q = 0U;
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__aw_burst_q = 0U;
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__w_pending = 0U;
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__w_last_q = 0U;
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__drop_active = 0U;
        vlSelfRef.tb_hdm_stream_ingress__DOT__s_bid = 0U;
        vlSelfRef.tb_hdm_stream_ingress__DOT__s_bresp = 0U;
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__held_data[0U] 
            = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[0U];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__held_data[1U] 
            = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[1U];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__held_data[2U] 
            = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[2U];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__held_data[3U] 
            = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[3U];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__held_data[4U] 
            = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[4U];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__held_data[5U] 
            = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[5U];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__held_data[6U] 
            = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[6U];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__held_data[7U] 
            = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[7U];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__held_data[8U] 
            = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[8U];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__held_data[9U] 
            = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[9U];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__held_data[0xaU] 
            = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__held_data[0xbU] 
            = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__held_data[0xcU] 
            = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__held_data[0xdU] 
            = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__held_data[0xeU] 
            = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__held_data[0xfU] 
            = Vtb_hdm_stream_ingress__ConstPool__CONST_h93e1b771_0[0xfU];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__drop_bid = 0U;
    }
    vlSelfRef.tb_hdm_stream_ingress__DOT__s_rvalid 
        = __Vdly__tb_hdm_stream_ingress__DOT__s_rvalid;
    vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_idx 
        = __Vdly__tb_hdm_stream_ingress__DOT__dut__DOT__stream_idx;
    vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_idle 
        = (1U & ((~ (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__holding)) 
                 & (~ (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__s_bvalid))));
    vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT____VdfgRegularize_hef596efa_0_1 
        = ((~ (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__drop_active)) 
           & (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_idle));
}

VL_INLINE_OPT void Vtb_hdm_stream_ingress___024root___nba_comb__TOP__0(Vtb_hdm_stream_ingress___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_stream_ingress__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_stream_ingress___024root___nba_comb__TOP__0\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__read_accept 
        = ((~ (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__s_rvalid)) 
           & (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__s_arvalid));
    vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_fire 
        = ((IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__holding) 
           & (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__stream_ready));
    vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__w_fire 
        = ((IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__s_wvalid) 
           & ((IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_idle) 
              & ((~ (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__w_pending)) 
                 | (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__drop_active))));
    vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__aw_fire 
        = ((IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__s_awvalid) 
           & ((~ (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__aw_pending)) 
              & (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT____VdfgRegularize_hef596efa_0_1)));
    if (vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__w_fire) {
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[0U] 
            = vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[0U];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[1U] 
            = vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[1U];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[2U] 
            = vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[2U];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[3U] 
            = vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[3U];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[4U] 
            = vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[4U];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[5U] 
            = vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[5U];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[6U] 
            = vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[6U];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[7U] 
            = vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[7U];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[8U] 
            = vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[8U];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[9U] 
            = vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[9U];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[0xaU] 
            = vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[0xaU];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[0xbU] 
            = vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[0xbU];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[0xcU] 
            = vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[0xcU];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[0xdU] 
            = vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[0xdU];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[0xeU] 
            = vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[0xeU];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[0xfU] 
            = vlSelfRef.tb_hdm_stream_ingress__DOT__s_wdata[0xfU];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_last 
            = vlSelfRef.tb_hdm_stream_ingress__DOT__s_wlast;
    } else {
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[0U] 
            = vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__pending_wdata[0U];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[1U] 
            = vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__pending_wdata[1U];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[2U] 
            = vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__pending_wdata[2U];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[3U] 
            = vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__pending_wdata[3U];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[4U] 
            = vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__pending_wdata[4U];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[5U] 
            = vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__pending_wdata[5U];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[6U] 
            = vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__pending_wdata[6U];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[7U] 
            = vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__pending_wdata[7U];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[8U] 
            = vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__pending_wdata[8U];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[9U] 
            = vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__pending_wdata[9U];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[0xaU] 
            = vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__pending_wdata[0xaU];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[0xbU] 
            = vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__pending_wdata[0xbU];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[0xcU] 
            = vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__pending_wdata[0xcU];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[0xdU] 
            = vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__pending_wdata[0xdU];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[0xeU] 
            = vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__pending_wdata[0xeU];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_data[0xfU] 
            = vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__pending_wdata[0xfU];
        vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_last 
            = vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__w_last_q;
    }
    vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_id 
        = ((IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__aw_fire)
            ? (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__s_awid)
            : (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__aw_id_q));
    vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_complete 
        = ((IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT____VdfgRegularize_hef596efa_0_1) 
           & (((IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__aw_pending) 
               | (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__aw_fire)) 
              & ((IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__w_pending) 
                 | ((~ (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__drop_active)) 
                    & (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__w_fire)))));
    vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__protocol_ok 
        = ((0U == ((IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__aw_fire)
                    ? (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__s_awlen)
                    : (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__aw_len_q))) 
           & ((6U == ((IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__aw_fire)
                       ? (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__s_awsize)
                       : (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__aw_size_q))) 
              & ((1U == ((IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__aw_fire)
                          ? (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__s_awburst)
                          : (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__aw_burst_q))) 
                 & (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_last))));
    vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_allowed 
        = ((IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__keys_valid) 
           & (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__protocol_ok));
}

void Vtb_hdm_stream_ingress___024root___timing_resume(Vtb_hdm_stream_ingress___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_stream_ingress__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_stream_ingress___024root___timing_resume\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((2ULL & vlSelfRef.__VactTriggered.word(0U))) {
        vlSelfRef.__VtrigSched_hc1c3a724__0.resume(
                                                   "@(posedge tb_hdm_stream_ingress.clk)");
    }
    if ((4ULL & vlSelfRef.__VactTriggered.word(0U))) {
        vlSelfRef.__VtrigSched_hc1c3a6e3__0.resume(
                                                   "@(negedge tb_hdm_stream_ingress.clk)");
    }
    if ((8ULL & vlSelfRef.__VactTriggered.word(0U))) {
        vlSelfRef.__VdlySched.resume();
    }
}

void Vtb_hdm_stream_ingress___024root___timing_commit(Vtb_hdm_stream_ingress___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_stream_ingress__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_stream_ingress___024root___timing_commit\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((! (2ULL & vlSelfRef.__VactTriggered.word(0U)))) {
        vlSelfRef.__VtrigSched_hc1c3a724__0.commit(
                                                   "@(posedge tb_hdm_stream_ingress.clk)");
    }
    if ((! (4ULL & vlSelfRef.__VactTriggered.word(0U)))) {
        vlSelfRef.__VtrigSched_hc1c3a6e3__0.commit(
                                                   "@(negedge tb_hdm_stream_ingress.clk)");
    }
}

void Vtb_hdm_stream_ingress___024root___eval_triggers__act(Vtb_hdm_stream_ingress___024root* vlSelf);

bool Vtb_hdm_stream_ingress___024root___eval_phase__act(Vtb_hdm_stream_ingress___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_stream_ingress__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_stream_ingress___024root___eval_phase__act\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Init
    VlTriggerVec<4> __VpreTriggered;
    CData/*0:0*/ __VactExecute;
    // Body
    Vtb_hdm_stream_ingress___024root___eval_triggers__act(vlSelf);
    Vtb_hdm_stream_ingress___024root___timing_commit(vlSelf);
    __VactExecute = vlSelfRef.__VactTriggered.any();
    if (__VactExecute) {
        __VpreTriggered.andNot(vlSelfRef.__VactTriggered, vlSelfRef.__VnbaTriggered);
        vlSelfRef.__VnbaTriggered.thisOr(vlSelfRef.__VactTriggered);
        Vtb_hdm_stream_ingress___024root___timing_resume(vlSelf);
        Vtb_hdm_stream_ingress___024root___eval_act(vlSelf);
    }
    return (__VactExecute);
}

bool Vtb_hdm_stream_ingress___024root___eval_phase__nba(Vtb_hdm_stream_ingress___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_stream_ingress__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_stream_ingress___024root___eval_phase__nba\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Init
    CData/*0:0*/ __VnbaExecute;
    // Body
    __VnbaExecute = vlSelfRef.__VnbaTriggered.any();
    if (__VnbaExecute) {
        Vtb_hdm_stream_ingress___024root___eval_nba(vlSelf);
        vlSelfRef.__VnbaTriggered.clear();
    }
    return (__VnbaExecute);
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_hdm_stream_ingress___024root___dump_triggers__nba(Vtb_hdm_stream_ingress___024root* vlSelf);
#endif  // VL_DEBUG
#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_hdm_stream_ingress___024root___dump_triggers__act(Vtb_hdm_stream_ingress___024root* vlSelf);
#endif  // VL_DEBUG

void Vtb_hdm_stream_ingress___024root___eval(Vtb_hdm_stream_ingress___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_stream_ingress__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_stream_ingress___024root___eval\n"); );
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
            Vtb_hdm_stream_ingress___024root___dump_triggers__nba(vlSelf);
#endif
            VL_FATAL_MT("tb/tb_hdm_stream_ingress.sv", 6, "", "NBA region did not converge.");
        }
        __VnbaIterCount = ((IData)(1U) + __VnbaIterCount);
        __VnbaContinue = 0U;
        vlSelfRef.__VactIterCount = 0U;
        vlSelfRef.__VactContinue = 1U;
        while (vlSelfRef.__VactContinue) {
            if (VL_UNLIKELY((0x64U < vlSelfRef.__VactIterCount))) {
#ifdef VL_DEBUG
                Vtb_hdm_stream_ingress___024root___dump_triggers__act(vlSelf);
#endif
                VL_FATAL_MT("tb/tb_hdm_stream_ingress.sv", 6, "", "Active region did not converge.");
            }
            vlSelfRef.__VactIterCount = ((IData)(1U) 
                                         + vlSelfRef.__VactIterCount);
            vlSelfRef.__VactContinue = 0U;
            if (Vtb_hdm_stream_ingress___024root___eval_phase__act(vlSelf)) {
                vlSelfRef.__VactContinue = 1U;
            }
        }
        if (Vtb_hdm_stream_ingress___024root___eval_phase__nba(vlSelf)) {
            __VnbaContinue = 1U;
        }
    }
}

#ifdef VL_DEBUG
void Vtb_hdm_stream_ingress___024root___eval_debug_assertions(Vtb_hdm_stream_ingress___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_stream_ingress__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_stream_ingress___024root___eval_debug_assertions\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
}
#endif  // VL_DEBUG
