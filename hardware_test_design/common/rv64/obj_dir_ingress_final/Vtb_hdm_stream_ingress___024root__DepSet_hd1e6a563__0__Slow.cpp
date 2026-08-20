// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_hdm_stream_ingress.h for the primary calling header

#include "Vtb_hdm_stream_ingress__pch.h"
#include "Vtb_hdm_stream_ingress___024root.h"

VL_ATTR_COLD void Vtb_hdm_stream_ingress___024root___eval_static__TOP(Vtb_hdm_stream_ingress___024root* vlSelf);

VL_ATTR_COLD void Vtb_hdm_stream_ingress___024root___eval_static(Vtb_hdm_stream_ingress___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_stream_ingress__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_stream_ingress___024root___eval_static\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    Vtb_hdm_stream_ingress___024root___eval_static__TOP(vlSelf);
}

VL_ATTR_COLD void Vtb_hdm_stream_ingress___024root___eval_static__TOP(Vtb_hdm_stream_ingress___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_stream_ingress__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_stream_ingress___024root___eval_static__TOP\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.tb_hdm_stream_ingress__DOT__clk = 0U;
    vlSelfRef.tb_hdm_stream_ingress__DOT__rst_n = 0U;
    vlSelfRef.tb_hdm_stream_ingress__DOT__keys_valid = 0U;
    vlSelfRef.tb_hdm_stream_ingress__DOT__errors = 0U;
}

VL_ATTR_COLD void Vtb_hdm_stream_ingress___024root___eval_final(Vtb_hdm_stream_ingress___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_stream_ingress__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_stream_ingress___024root___eval_final\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_hdm_stream_ingress___024root___dump_triggers__stl(Vtb_hdm_stream_ingress___024root* vlSelf);
#endif  // VL_DEBUG
VL_ATTR_COLD bool Vtb_hdm_stream_ingress___024root___eval_phase__stl(Vtb_hdm_stream_ingress___024root* vlSelf);

VL_ATTR_COLD void Vtb_hdm_stream_ingress___024root___eval_settle(Vtb_hdm_stream_ingress___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_stream_ingress__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_stream_ingress___024root___eval_settle\n"); );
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
            Vtb_hdm_stream_ingress___024root___dump_triggers__stl(vlSelf);
#endif
            VL_FATAL_MT("tb/tb_hdm_stream_ingress.sv", 6, "", "Settle region did not converge.");
        }
        __VstlIterCount = ((IData)(1U) + __VstlIterCount);
        __VstlContinue = 0U;
        if (Vtb_hdm_stream_ingress___024root___eval_phase__stl(vlSelf)) {
            __VstlContinue = 1U;
        }
        vlSelfRef.__VstlFirstIteration = 0U;
    }
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_hdm_stream_ingress___024root___dump_triggers__stl(Vtb_hdm_stream_ingress___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_stream_ingress__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_stream_ingress___024root___dump_triggers__stl\n"); );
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

VL_ATTR_COLD void Vtb_hdm_stream_ingress___024root___stl_sequent__TOP__0(Vtb_hdm_stream_ingress___024root* vlSelf);

VL_ATTR_COLD void Vtb_hdm_stream_ingress___024root___eval_stl(Vtb_hdm_stream_ingress___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_stream_ingress__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_stream_ingress___024root___eval_stl\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1ULL & vlSelfRef.__VstlTriggered.word(0U))) {
        Vtb_hdm_stream_ingress___024root___stl_sequent__TOP__0(vlSelf);
    }
}

VL_ATTR_COLD void Vtb_hdm_stream_ingress___024root___stl_sequent__TOP__0(Vtb_hdm_stream_ingress___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_stream_ingress__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_stream_ingress___024root___stl_sequent__TOP__0\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__stream_fire 
        = ((IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__holding) 
           & (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__stream_ready));
    vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__read_accept 
        = ((~ (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__s_rvalid)) 
           & (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__s_arvalid));
    vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_idle 
        = (1U & ((~ (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__holding)) 
                 & (~ (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__s_bvalid))));
    vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__w_fire 
        = ((IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__s_wvalid) 
           & ((IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_idle) 
              & ((~ (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__w_pending)) 
                 | (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__drop_active))));
    vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT____VdfgRegularize_hef596efa_0_1 
        = ((~ (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__drop_active)) 
           & (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__write_idle));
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
    vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__aw_fire 
        = ((IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__s_awvalid) 
           & ((~ (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT__aw_pending)) 
              & (IData)(vlSelfRef.tb_hdm_stream_ingress__DOT__dut__DOT____VdfgRegularize_hef596efa_0_1)));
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

VL_ATTR_COLD void Vtb_hdm_stream_ingress___024root___eval_triggers__stl(Vtb_hdm_stream_ingress___024root* vlSelf);

VL_ATTR_COLD bool Vtb_hdm_stream_ingress___024root___eval_phase__stl(Vtb_hdm_stream_ingress___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_stream_ingress__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_stream_ingress___024root___eval_phase__stl\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Init
    CData/*0:0*/ __VstlExecute;
    // Body
    Vtb_hdm_stream_ingress___024root___eval_triggers__stl(vlSelf);
    __VstlExecute = vlSelfRef.__VstlTriggered.any();
    if (__VstlExecute) {
        Vtb_hdm_stream_ingress___024root___eval_stl(vlSelf);
    }
    return (__VstlExecute);
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_hdm_stream_ingress___024root___dump_triggers__act(Vtb_hdm_stream_ingress___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_stream_ingress__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_stream_ingress___024root___dump_triggers__act\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1U & (~ vlSelfRef.__VactTriggered.any()))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelfRef.__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 0 is active: @(posedge tb_hdm_stream_ingress.clk or negedge tb_hdm_stream_ingress.rst_n)\n");
    }
    if ((2ULL & vlSelfRef.__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 1 is active: @(posedge tb_hdm_stream_ingress.clk)\n");
    }
    if ((4ULL & vlSelfRef.__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 2 is active: @(negedge tb_hdm_stream_ingress.clk)\n");
    }
    if ((8ULL & vlSelfRef.__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 3 is active: @([true] __VdlySched.awaitingCurrentTime())\n");
    }
}
#endif  // VL_DEBUG

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_hdm_stream_ingress___024root___dump_triggers__nba(Vtb_hdm_stream_ingress___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_stream_ingress__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_stream_ingress___024root___dump_triggers__nba\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1U & (~ vlSelfRef.__VnbaTriggered.any()))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 0 is active: @(posedge tb_hdm_stream_ingress.clk or negedge tb_hdm_stream_ingress.rst_n)\n");
    }
    if ((2ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 1 is active: @(posedge tb_hdm_stream_ingress.clk)\n");
    }
    if ((4ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 2 is active: @(negedge tb_hdm_stream_ingress.clk)\n");
    }
    if ((8ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 3 is active: @([true] __VdlySched.awaitingCurrentTime())\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD void Vtb_hdm_stream_ingress___024root___ctor_var_reset(Vtb_hdm_stream_ingress___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_stream_ingress__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_stream_ingress___024root___ctor_var_reset\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelf->tb_hdm_stream_ingress__DOT__clk = VL_RAND_RESET_I(1);
    vlSelf->tb_hdm_stream_ingress__DOT__rst_n = VL_RAND_RESET_I(1);
    vlSelf->tb_hdm_stream_ingress__DOT__keys_valid = VL_RAND_RESET_I(1);
    vlSelf->tb_hdm_stream_ingress__DOT__s_awvalid = VL_RAND_RESET_I(1);
    vlSelf->tb_hdm_stream_ingress__DOT__s_awid = VL_RAND_RESET_I(8);
    vlSelf->tb_hdm_stream_ingress__DOT__s_awlen = VL_RAND_RESET_I(10);
    vlSelf->tb_hdm_stream_ingress__DOT__s_awsize = VL_RAND_RESET_I(3);
    vlSelf->tb_hdm_stream_ingress__DOT__s_awburst = VL_RAND_RESET_I(2);
    vlSelf->tb_hdm_stream_ingress__DOT__s_wvalid = VL_RAND_RESET_I(1);
    VL_RAND_RESET_W(512, vlSelf->tb_hdm_stream_ingress__DOT__s_wdata);
    vlSelf->tb_hdm_stream_ingress__DOT__s_wlast = VL_RAND_RESET_I(1);
    vlSelf->tb_hdm_stream_ingress__DOT__s_bvalid = VL_RAND_RESET_I(1);
    vlSelf->tb_hdm_stream_ingress__DOT__s_bready = VL_RAND_RESET_I(1);
    vlSelf->tb_hdm_stream_ingress__DOT__s_bid = VL_RAND_RESET_I(8);
    vlSelf->tb_hdm_stream_ingress__DOT__s_bresp = VL_RAND_RESET_I(2);
    vlSelf->tb_hdm_stream_ingress__DOT__s_arvalid = VL_RAND_RESET_I(1);
    vlSelf->tb_hdm_stream_ingress__DOT__s_arid = VL_RAND_RESET_I(8);
    vlSelf->tb_hdm_stream_ingress__DOT__s_rvalid = VL_RAND_RESET_I(1);
    vlSelf->tb_hdm_stream_ingress__DOT__s_rready = VL_RAND_RESET_I(1);
    vlSelf->tb_hdm_stream_ingress__DOT__s_rid = VL_RAND_RESET_I(8);
    vlSelf->tb_hdm_stream_ingress__DOT__stream_ready = VL_RAND_RESET_I(1);
    vlSelf->tb_hdm_stream_ingress__DOT__error_status = VL_RAND_RESET_I(8);
    vlSelf->tb_hdm_stream_ingress__DOT__errors = 0;
    VL_RAND_RESET_W(512, vlSelf->tb_hdm_stream_ingress__DOT__dut__DOT__held_data);
    VL_RAND_RESET_W(512, vlSelf->tb_hdm_stream_ingress__DOT__dut__DOT__pending_wdata);
    vlSelf->tb_hdm_stream_ingress__DOT__dut__DOT__stream_word = VL_RAND_RESET_Q(64);
    vlSelf->tb_hdm_stream_ingress__DOT__dut__DOT__stream_idx = VL_RAND_RESET_I(3);
    vlSelf->tb_hdm_stream_ingress__DOT__dut__DOT__holding = VL_RAND_RESET_I(1);
    vlSelf->tb_hdm_stream_ingress__DOT__dut__DOT__aw_pending = VL_RAND_RESET_I(1);
    vlSelf->tb_hdm_stream_ingress__DOT__dut__DOT__aw_id_q = VL_RAND_RESET_I(8);
    vlSelf->tb_hdm_stream_ingress__DOT__dut__DOT__aw_len_q = VL_RAND_RESET_I(10);
    vlSelf->tb_hdm_stream_ingress__DOT__dut__DOT__aw_size_q = VL_RAND_RESET_I(3);
    vlSelf->tb_hdm_stream_ingress__DOT__dut__DOT__aw_burst_q = VL_RAND_RESET_I(2);
    vlSelf->tb_hdm_stream_ingress__DOT__dut__DOT__w_pending = VL_RAND_RESET_I(1);
    vlSelf->tb_hdm_stream_ingress__DOT__dut__DOT__w_last_q = VL_RAND_RESET_I(1);
    vlSelf->tb_hdm_stream_ingress__DOT__dut__DOT__drop_active = VL_RAND_RESET_I(1);
    vlSelf->tb_hdm_stream_ingress__DOT__dut__DOT__drop_bid = VL_RAND_RESET_I(8);
    vlSelf->tb_hdm_stream_ingress__DOT__dut__DOT__write_idle = VL_RAND_RESET_I(1);
    vlSelf->tb_hdm_stream_ingress__DOT__dut__DOT__aw_fire = VL_RAND_RESET_I(1);
    vlSelf->tb_hdm_stream_ingress__DOT__dut__DOT__w_fire = VL_RAND_RESET_I(1);
    vlSelf->tb_hdm_stream_ingress__DOT__dut__DOT__write_id = VL_RAND_RESET_I(8);
    VL_RAND_RESET_W(512, vlSelf->tb_hdm_stream_ingress__DOT__dut__DOT__write_data);
    vlSelf->tb_hdm_stream_ingress__DOT__dut__DOT__write_last = VL_RAND_RESET_I(1);
    vlSelf->tb_hdm_stream_ingress__DOT__dut__DOT__protocol_ok = VL_RAND_RESET_I(1);
    vlSelf->tb_hdm_stream_ingress__DOT__dut__DOT__write_complete = VL_RAND_RESET_I(1);
    vlSelf->tb_hdm_stream_ingress__DOT__dut__DOT__stream_allowed = VL_RAND_RESET_I(1);
    vlSelf->tb_hdm_stream_ingress__DOT__dut__DOT__read_accept = VL_RAND_RESET_I(1);
    vlSelf->tb_hdm_stream_ingress__DOT__dut__DOT__stream_fire = VL_RAND_RESET_I(1);
    vlSelf->tb_hdm_stream_ingress__DOT__dut__DOT____VdfgRegularize_hef596efa_0_1 = VL_RAND_RESET_I(1);
    vlSelf->__Vtrigprevexpr___TOP__tb_hdm_stream_ingress__DOT__clk__0 = VL_RAND_RESET_I(1);
    vlSelf->__Vtrigprevexpr___TOP__tb_hdm_stream_ingress__DOT__rst_n__0 = VL_RAND_RESET_I(1);
}
