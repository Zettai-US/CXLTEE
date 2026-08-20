// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_key_install_mailbox.h for the primary calling header

#include "Vtb_key_install_mailbox__pch.h"
#include "Vtb_key_install_mailbox___024root.h"

VL_ATTR_COLD void Vtb_key_install_mailbox___024root___eval_static__TOP(Vtb_key_install_mailbox___024root* vlSelf);

VL_ATTR_COLD void Vtb_key_install_mailbox___024root___eval_static(Vtb_key_install_mailbox___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_key_install_mailbox__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_key_install_mailbox___024root___eval_static\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    Vtb_key_install_mailbox___024root___eval_static__TOP(vlSelf);
}

VL_ATTR_COLD void Vtb_key_install_mailbox___024root___eval_static__TOP(Vtb_key_install_mailbox___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_key_install_mailbox__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_key_install_mailbox___024root___eval_static__TOP\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Init
    IData/*31:0*/ tb_key_install_mailbox__DOT__test_num;
    tb_key_install_mailbox__DOT__test_num = 0;
    // Body
    vlSelfRef.tb_key_install_mailbox__DOT__clk = 0U;
    vlSelfRef.tb_key_install_mailbox__DOT__rst_n = 0U;
    vlSelfRef.tb_key_install_mailbox__DOT__avmm_address = 0U;
    vlSelfRef.tb_key_install_mailbox__DOT__avmm_write = 0U;
    vlSelfRef.tb_key_install_mailbox__DOT__avmm_read = 0U;
    vlSelfRef.tb_key_install_mailbox__DOT__avmm_writedata = 0ULL;
    vlSelfRef.tb_key_install_mailbox__DOT__msg_consume = 0U;
    vlSelfRef.tb_key_install_mailbox__DOT__errors = 0U;
    tb_key_install_mailbox__DOT__test_num = 0U;
}

VL_ATTR_COLD void Vtb_key_install_mailbox___024root___eval_final(Vtb_key_install_mailbox___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_key_install_mailbox__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_key_install_mailbox___024root___eval_final\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_key_install_mailbox___024root___dump_triggers__stl(Vtb_key_install_mailbox___024root* vlSelf);
#endif  // VL_DEBUG
VL_ATTR_COLD bool Vtb_key_install_mailbox___024root___eval_phase__stl(Vtb_key_install_mailbox___024root* vlSelf);

VL_ATTR_COLD void Vtb_key_install_mailbox___024root___eval_settle(Vtb_key_install_mailbox___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_key_install_mailbox__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_key_install_mailbox___024root___eval_settle\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Init
    IData/*31:0*/ __VstlIterCount;
    CData/*0:0*/ __VstlContinue;
    // Body
    __VstlIterCount = 0U;
    vlSelfRef.__VstlFirstIteration = 1U;
    __VstlContinue = 1U;
    while (__VstlContinue) {
        if (VL_UNLIKELY((0x64U < __VstlIterCount))) {
#ifdef VL_DEBUG
            Vtb_key_install_mailbox___024root___dump_triggers__stl(vlSelf);
#endif
            VL_FATAL_MT("tb/tb_key_install_mailbox.sv", 12, "", "Settle region did not converge.");
        }
        __VstlIterCount = ((IData)(1U) + __VstlIterCount);
        __VstlContinue = 0U;
        if (Vtb_key_install_mailbox___024root___eval_phase__stl(vlSelf)) {
            __VstlContinue = 1U;
        }
        vlSelfRef.__VstlFirstIteration = 0U;
    }
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_key_install_mailbox___024root___dump_triggers__stl(Vtb_key_install_mailbox___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_key_install_mailbox__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_key_install_mailbox___024root___dump_triggers__stl\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1U & (~ vlSelfRef.__VstlTriggered.any()))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelfRef.__VstlTriggered.word(0U))) {
        VL_DBG_MSGF("         'stl' region trigger index 0 is active: Internal 'stl' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD void Vtb_key_install_mailbox___024root___stl_sequent__TOP__0(Vtb_key_install_mailbox___024root* vlSelf);

VL_ATTR_COLD void Vtb_key_install_mailbox___024root___eval_stl(Vtb_key_install_mailbox___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_key_install_mailbox__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_key_install_mailbox___024root___eval_stl\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1ULL & vlSelfRef.__VstlTriggered.word(0U))) {
        Vtb_key_install_mailbox___024root___stl_sequent__TOP__0(vlSelf);
    }
}

VL_ATTR_COLD void Vtb_key_install_mailbox___024root___stl_sequent__TOP__0(Vtb_key_install_mailbox___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_key_install_mailbox__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_key_install_mailbox___024root___stl_sequent__TOP__0\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Init
    QData/*63:0*/ tb_key_install_mailbox__DOT__dut__DOT____Vlvbound_hec876a8e__0;
    tb_key_install_mailbox__DOT__dut__DOT____Vlvbound_hec876a8e__0 = 0;
    // Body
    vlSelfRef.tb_key_install_mailbox__DOT__dut__DOT__in_payload 
        = (IData)(((0U == (0xf00U & vlSelfRef.tb_key_install_mailbox__DOT__avmm_address)) 
                   & VL_GTS_III(32, 0x13U, (0x1fU & 
                                            (vlSelfRef.tb_key_install_mailbox__DOT__avmm_address 
                                             >> 3U)))));
    vlSelfRef.tb_key_install_mailbox__DOT__avmm_waitrequest 
        = ((IData)(vlSelfRef.tb_key_install_mailbox__DOT__avmm_write) 
           & (IData)(vlSelfRef.tb_key_install_mailbox__DOT__msg_ready));
    tb_key_install_mailbox__DOT__dut__DOT____Vlvbound_hec876a8e__0 
        = vlSelfRef.tb_key_install_mailbox__DOT__dut__DOT__payload
        [0U];
    vlSelfRef.tb_key_install_mailbox__DOT__msg_data[0U] 
        = (IData)(tb_key_install_mailbox__DOT__dut__DOT____Vlvbound_hec876a8e__0);
    vlSelfRef.tb_key_install_mailbox__DOT__msg_data[1U] 
        = (IData)((tb_key_install_mailbox__DOT__dut__DOT____Vlvbound_hec876a8e__0 
                   >> 0x20U));
    tb_key_install_mailbox__DOT__dut__DOT____Vlvbound_hec876a8e__0 
        = vlSelfRef.tb_key_install_mailbox__DOT__dut__DOT__payload
        [1U];
    vlSelfRef.tb_key_install_mailbox__DOT__msg_data[2U] 
        = (IData)(tb_key_install_mailbox__DOT__dut__DOT____Vlvbound_hec876a8e__0);
    vlSelfRef.tb_key_install_mailbox__DOT__msg_data[3U] 
        = (IData)((tb_key_install_mailbox__DOT__dut__DOT____Vlvbound_hec876a8e__0 
                   >> 0x20U));
    tb_key_install_mailbox__DOT__dut__DOT____Vlvbound_hec876a8e__0 
        = vlSelfRef.tb_key_install_mailbox__DOT__dut__DOT__payload
        [2U];
    vlSelfRef.tb_key_install_mailbox__DOT__msg_data[4U] 
        = (IData)(tb_key_install_mailbox__DOT__dut__DOT____Vlvbound_hec876a8e__0);
    vlSelfRef.tb_key_install_mailbox__DOT__msg_data[5U] 
        = (IData)((tb_key_install_mailbox__DOT__dut__DOT____Vlvbound_hec876a8e__0 
                   >> 0x20U));
    tb_key_install_mailbox__DOT__dut__DOT____Vlvbound_hec876a8e__0 
        = vlSelfRef.tb_key_install_mailbox__DOT__dut__DOT__payload
        [3U];
    vlSelfRef.tb_key_install_mailbox__DOT__msg_data[6U] 
        = (IData)(tb_key_install_mailbox__DOT__dut__DOT____Vlvbound_hec876a8e__0);
    vlSelfRef.tb_key_install_mailbox__DOT__msg_data[7U] 
        = (IData)((tb_key_install_mailbox__DOT__dut__DOT____Vlvbound_hec876a8e__0 
                   >> 0x20U));
    tb_key_install_mailbox__DOT__dut__DOT____Vlvbound_hec876a8e__0 
        = vlSelfRef.tb_key_install_mailbox__DOT__dut__DOT__payload
        [4U];
    vlSelfRef.tb_key_install_mailbox__DOT__msg_data[8U] 
        = (IData)(tb_key_install_mailbox__DOT__dut__DOT____Vlvbound_hec876a8e__0);
    vlSelfRef.tb_key_install_mailbox__DOT__msg_data[9U] 
        = (IData)((tb_key_install_mailbox__DOT__dut__DOT____Vlvbound_hec876a8e__0 
                   >> 0x20U));
    tb_key_install_mailbox__DOT__dut__DOT____Vlvbound_hec876a8e__0 
        = vlSelfRef.tb_key_install_mailbox__DOT__dut__DOT__payload
        [5U];
    vlSelfRef.tb_key_install_mailbox__DOT__msg_data[0xaU] 
        = (IData)(tb_key_install_mailbox__DOT__dut__DOT____Vlvbound_hec876a8e__0);
    vlSelfRef.tb_key_install_mailbox__DOT__msg_data[0xbU] 
        = (IData)((tb_key_install_mailbox__DOT__dut__DOT____Vlvbound_hec876a8e__0 
                   >> 0x20U));
    tb_key_install_mailbox__DOT__dut__DOT____Vlvbound_hec876a8e__0 
        = vlSelfRef.tb_key_install_mailbox__DOT__dut__DOT__payload
        [6U];
    vlSelfRef.tb_key_install_mailbox__DOT__msg_data[0xcU] 
        = (IData)(tb_key_install_mailbox__DOT__dut__DOT____Vlvbound_hec876a8e__0);
    vlSelfRef.tb_key_install_mailbox__DOT__msg_data[0xdU] 
        = (IData)((tb_key_install_mailbox__DOT__dut__DOT____Vlvbound_hec876a8e__0 
                   >> 0x20U));
    tb_key_install_mailbox__DOT__dut__DOT____Vlvbound_hec876a8e__0 
        = vlSelfRef.tb_key_install_mailbox__DOT__dut__DOT__payload
        [7U];
    vlSelfRef.tb_key_install_mailbox__DOT__msg_data[0xeU] 
        = (IData)(tb_key_install_mailbox__DOT__dut__DOT____Vlvbound_hec876a8e__0);
    vlSelfRef.tb_key_install_mailbox__DOT__msg_data[0xfU] 
        = (IData)((tb_key_install_mailbox__DOT__dut__DOT____Vlvbound_hec876a8e__0 
                   >> 0x20U));
    tb_key_install_mailbox__DOT__dut__DOT____Vlvbound_hec876a8e__0 
        = vlSelfRef.tb_key_install_mailbox__DOT__dut__DOT__payload
        [8U];
    vlSelfRef.tb_key_install_mailbox__DOT__msg_data[0x10U] 
        = (IData)(tb_key_install_mailbox__DOT__dut__DOT____Vlvbound_hec876a8e__0);
    vlSelfRef.tb_key_install_mailbox__DOT__msg_data[0x11U] 
        = (IData)((tb_key_install_mailbox__DOT__dut__DOT____Vlvbound_hec876a8e__0 
                   >> 0x20U));
    tb_key_install_mailbox__DOT__dut__DOT____Vlvbound_hec876a8e__0 
        = vlSelfRef.tb_key_install_mailbox__DOT__dut__DOT__payload
        [9U];
    vlSelfRef.tb_key_install_mailbox__DOT__msg_data[0x12U] 
        = (IData)(tb_key_install_mailbox__DOT__dut__DOT____Vlvbound_hec876a8e__0);
    vlSelfRef.tb_key_install_mailbox__DOT__msg_data[0x13U] 
        = (IData)((tb_key_install_mailbox__DOT__dut__DOT____Vlvbound_hec876a8e__0 
                   >> 0x20U));
    tb_key_install_mailbox__DOT__dut__DOT____Vlvbound_hec876a8e__0 
        = vlSelfRef.tb_key_install_mailbox__DOT__dut__DOT__payload
        [0xaU];
    vlSelfRef.tb_key_install_mailbox__DOT__msg_data[0x14U] 
        = (IData)(tb_key_install_mailbox__DOT__dut__DOT____Vlvbound_hec876a8e__0);
    vlSelfRef.tb_key_install_mailbox__DOT__msg_data[0x15U] 
        = (IData)((tb_key_install_mailbox__DOT__dut__DOT____Vlvbound_hec876a8e__0 
                   >> 0x20U));
    tb_key_install_mailbox__DOT__dut__DOT____Vlvbound_hec876a8e__0 
        = vlSelfRef.tb_key_install_mailbox__DOT__dut__DOT__payload
        [0xbU];
    vlSelfRef.tb_key_install_mailbox__DOT__msg_data[0x16U] 
        = (IData)(tb_key_install_mailbox__DOT__dut__DOT____Vlvbound_hec876a8e__0);
    vlSelfRef.tb_key_install_mailbox__DOT__msg_data[0x17U] 
        = (IData)((tb_key_install_mailbox__DOT__dut__DOT____Vlvbound_hec876a8e__0 
                   >> 0x20U));
    tb_key_install_mailbox__DOT__dut__DOT____Vlvbound_hec876a8e__0 
        = vlSelfRef.tb_key_install_mailbox__DOT__dut__DOT__payload
        [0xcU];
    vlSelfRef.tb_key_install_mailbox__DOT__msg_data[0x18U] 
        = (IData)(tb_key_install_mailbox__DOT__dut__DOT____Vlvbound_hec876a8e__0);
    vlSelfRef.tb_key_install_mailbox__DOT__msg_data[0x19U] 
        = (IData)((tb_key_install_mailbox__DOT__dut__DOT____Vlvbound_hec876a8e__0 
                   >> 0x20U));
    tb_key_install_mailbox__DOT__dut__DOT____Vlvbound_hec876a8e__0 
        = vlSelfRef.tb_key_install_mailbox__DOT__dut__DOT__payload
        [0xdU];
    vlSelfRef.tb_key_install_mailbox__DOT__msg_data[0x1aU] 
        = (IData)(tb_key_install_mailbox__DOT__dut__DOT____Vlvbound_hec876a8e__0);
    vlSelfRef.tb_key_install_mailbox__DOT__msg_data[0x1bU] 
        = (IData)((tb_key_install_mailbox__DOT__dut__DOT____Vlvbound_hec876a8e__0 
                   >> 0x20U));
    tb_key_install_mailbox__DOT__dut__DOT____Vlvbound_hec876a8e__0 
        = vlSelfRef.tb_key_install_mailbox__DOT__dut__DOT__payload
        [0xeU];
    vlSelfRef.tb_key_install_mailbox__DOT__msg_data[0x1cU] 
        = (IData)(tb_key_install_mailbox__DOT__dut__DOT____Vlvbound_hec876a8e__0);
    vlSelfRef.tb_key_install_mailbox__DOT__msg_data[0x1dU] 
        = (IData)((tb_key_install_mailbox__DOT__dut__DOT____Vlvbound_hec876a8e__0 
                   >> 0x20U));
    tb_key_install_mailbox__DOT__dut__DOT____Vlvbound_hec876a8e__0 
        = vlSelfRef.tb_key_install_mailbox__DOT__dut__DOT__payload
        [0xfU];
    vlSelfRef.tb_key_install_mailbox__DOT__msg_data[0x1eU] 
        = (IData)(tb_key_install_mailbox__DOT__dut__DOT____Vlvbound_hec876a8e__0);
    vlSelfRef.tb_key_install_mailbox__DOT__msg_data[0x1fU] 
        = (IData)((tb_key_install_mailbox__DOT__dut__DOT____Vlvbound_hec876a8e__0 
                   >> 0x20U));
    tb_key_install_mailbox__DOT__dut__DOT____Vlvbound_hec876a8e__0 
        = vlSelfRef.tb_key_install_mailbox__DOT__dut__DOT__payload
        [0x10U];
    vlSelfRef.tb_key_install_mailbox__DOT__msg_data[0x20U] 
        = (IData)(tb_key_install_mailbox__DOT__dut__DOT____Vlvbound_hec876a8e__0);
    vlSelfRef.tb_key_install_mailbox__DOT__msg_data[0x21U] 
        = (IData)((tb_key_install_mailbox__DOT__dut__DOT____Vlvbound_hec876a8e__0 
                   >> 0x20U));
    tb_key_install_mailbox__DOT__dut__DOT____Vlvbound_hec876a8e__0 
        = vlSelfRef.tb_key_install_mailbox__DOT__dut__DOT__payload
        [0x11U];
    vlSelfRef.tb_key_install_mailbox__DOT__msg_data[0x22U] 
        = (IData)(tb_key_install_mailbox__DOT__dut__DOT____Vlvbound_hec876a8e__0);
    vlSelfRef.tb_key_install_mailbox__DOT__msg_data[0x23U] 
        = (IData)((tb_key_install_mailbox__DOT__dut__DOT____Vlvbound_hec876a8e__0 
                   >> 0x20U));
    tb_key_install_mailbox__DOT__dut__DOT____Vlvbound_hec876a8e__0 
        = vlSelfRef.tb_key_install_mailbox__DOT__dut__DOT__payload
        [0x12U];
    vlSelfRef.tb_key_install_mailbox__DOT__msg_data[0x24U] 
        = (IData)(tb_key_install_mailbox__DOT__dut__DOT____Vlvbound_hec876a8e__0);
    vlSelfRef.tb_key_install_mailbox__DOT__msg_data[0x25U] 
        = (IData)((tb_key_install_mailbox__DOT__dut__DOT____Vlvbound_hec876a8e__0 
                   >> 0x20U));
}

VL_ATTR_COLD void Vtb_key_install_mailbox___024root___eval_triggers__stl(Vtb_key_install_mailbox___024root* vlSelf);

VL_ATTR_COLD bool Vtb_key_install_mailbox___024root___eval_phase__stl(Vtb_key_install_mailbox___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_key_install_mailbox__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_key_install_mailbox___024root___eval_phase__stl\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Init
    CData/*0:0*/ __VstlExecute;
    // Body
    Vtb_key_install_mailbox___024root___eval_triggers__stl(vlSelf);
    __VstlExecute = vlSelfRef.__VstlTriggered.any();
    if (__VstlExecute) {
        Vtb_key_install_mailbox___024root___eval_stl(vlSelf);
    }
    return (__VstlExecute);
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_key_install_mailbox___024root___dump_triggers__act(Vtb_key_install_mailbox___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_key_install_mailbox__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_key_install_mailbox___024root___dump_triggers__act\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1U & (~ vlSelfRef.__VactTriggered.any()))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelfRef.__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 0 is active: @(posedge tb_key_install_mailbox.clk or negedge tb_key_install_mailbox.rst_n)\n");
    }
    if ((2ULL & vlSelfRef.__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 1 is active: @(posedge tb_key_install_mailbox.clk)\n");
    }
    if ((4ULL & vlSelfRef.__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 2 is active: @(negedge tb_key_install_mailbox.clk)\n");
    }
    if ((8ULL & vlSelfRef.__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 3 is active: @([true] __VdlySched.awaitingCurrentTime())\n");
    }
}
#endif  // VL_DEBUG

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_key_install_mailbox___024root___dump_triggers__nba(Vtb_key_install_mailbox___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_key_install_mailbox__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_key_install_mailbox___024root___dump_triggers__nba\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1U & (~ vlSelfRef.__VnbaTriggered.any()))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 0 is active: @(posedge tb_key_install_mailbox.clk or negedge tb_key_install_mailbox.rst_n)\n");
    }
    if ((2ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 1 is active: @(posedge tb_key_install_mailbox.clk)\n");
    }
    if ((4ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 2 is active: @(negedge tb_key_install_mailbox.clk)\n");
    }
    if ((8ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 3 is active: @([true] __VdlySched.awaitingCurrentTime())\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD void Vtb_key_install_mailbox___024root___ctor_var_reset(Vtb_key_install_mailbox___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_key_install_mailbox__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_key_install_mailbox___024root___ctor_var_reset\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelf->tb_key_install_mailbox__DOT__clk = VL_RAND_RESET_I(1);
    vlSelf->tb_key_install_mailbox__DOT__rst_n = VL_RAND_RESET_I(1);
    vlSelf->tb_key_install_mailbox__DOT__avmm_address = VL_RAND_RESET_I(22);
    vlSelf->tb_key_install_mailbox__DOT__avmm_write = VL_RAND_RESET_I(1);
    vlSelf->tb_key_install_mailbox__DOT__avmm_read = VL_RAND_RESET_I(1);
    vlSelf->tb_key_install_mailbox__DOT__avmm_writedata = VL_RAND_RESET_Q(64);
    vlSelf->tb_key_install_mailbox__DOT__avmm_waitrequest = VL_RAND_RESET_I(1);
    vlSelf->tb_key_install_mailbox__DOT__avmm_readdata = VL_RAND_RESET_Q(64);
    vlSelf->tb_key_install_mailbox__DOT__avmm_readdatavalid = VL_RAND_RESET_I(1);
    vlSelf->tb_key_install_mailbox__DOT__msg_ready = VL_RAND_RESET_I(1);
    VL_RAND_RESET_W(1216, vlSelf->tb_key_install_mailbox__DOT__msg_data);
    vlSelf->tb_key_install_mailbox__DOT__msg_consume = VL_RAND_RESET_I(1);
    vlSelf->tb_key_install_mailbox__DOT__errors = 0;
    for (int __Vi0 = 0; __Vi0 < 19; ++__Vi0) {
        vlSelf->tb_key_install_mailbox__DOT__dut__DOT__payload[__Vi0] = VL_RAND_RESET_Q(64);
    }
    vlSelf->tb_key_install_mailbox__DOT__dut__DOT__word_written = VL_RAND_RESET_I(19);
    vlSelf->tb_key_install_mailbox__DOT__dut__DOT__idle_cnt = VL_RAND_RESET_I(4);
    vlSelf->tb_key_install_mailbox__DOT__dut__DOT__in_payload = VL_RAND_RESET_I(1);
    vlSelf->tb_key_install_mailbox__DOT__dut__DOT____Vlvbound_h27faa1a4__0 = VL_RAND_RESET_I(8);
    vlSelf->tb_key_install_mailbox__DOT__dut__DOT____Vlvbound_h4781e1f3__0 = VL_RAND_RESET_I(1);
    vlSelf->__Vtrigprevexpr___TOP__tb_key_install_mailbox__DOT__clk__0 = VL_RAND_RESET_I(1);
    vlSelf->__Vtrigprevexpr___TOP__tb_key_install_mailbox__DOT__rst_n__0 = VL_RAND_RESET_I(1);
}
