// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_cxl_gpu_pull_window.h for the primary calling header

#include "Vtb_cxl_gpu_pull_window__pch.h"
#include "Vtb_cxl_gpu_pull_window___024root.h"

VL_ATTR_COLD void Vtb_cxl_gpu_pull_window___024root___eval_static__TOP(Vtb_cxl_gpu_pull_window___024root* vlSelf);

VL_ATTR_COLD void Vtb_cxl_gpu_pull_window___024root___eval_static(Vtb_cxl_gpu_pull_window___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxl_gpu_pull_window__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxl_gpu_pull_window___024root___eval_static\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    Vtb_cxl_gpu_pull_window___024root___eval_static__TOP(vlSelf);
}

VL_ATTR_COLD void Vtb_cxl_gpu_pull_window___024root___eval_static__TOP(Vtb_cxl_gpu_pull_window___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxl_gpu_pull_window__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxl_gpu_pull_window___024root___eval_static__TOP\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__clk = 0U;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__rst_n = 0U;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__errors = 0U;
}

VL_ATTR_COLD void Vtb_cxl_gpu_pull_window___024root___eval_final(Vtb_cxl_gpu_pull_window___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxl_gpu_pull_window__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxl_gpu_pull_window___024root___eval_final\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_cxl_gpu_pull_window___024root___dump_triggers__stl(Vtb_cxl_gpu_pull_window___024root* vlSelf);
#endif  // VL_DEBUG
VL_ATTR_COLD bool Vtb_cxl_gpu_pull_window___024root___eval_phase__stl(Vtb_cxl_gpu_pull_window___024root* vlSelf);

VL_ATTR_COLD void Vtb_cxl_gpu_pull_window___024root___eval_settle(Vtb_cxl_gpu_pull_window___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxl_gpu_pull_window__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxl_gpu_pull_window___024root___eval_settle\n"); );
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
            Vtb_cxl_gpu_pull_window___024root___dump_triggers__stl(vlSelf);
#endif
            VL_FATAL_MT("tb/tb_cxl_gpu_pull_window.sv", 6, "", "Settle region did not converge.");
        }
        __VstlIterCount = ((IData)(1U) + __VstlIterCount);
        __VstlContinue = 0U;
        if (Vtb_cxl_gpu_pull_window___024root___eval_phase__stl(vlSelf)) {
            __VstlContinue = 1U;
        }
        vlSelfRef.__VstlFirstIteration = 0U;
    }
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_cxl_gpu_pull_window___024root___dump_triggers__stl(Vtb_cxl_gpu_pull_window___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxl_gpu_pull_window__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxl_gpu_pull_window___024root___dump_triggers__stl\n"); );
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

VL_ATTR_COLD void Vtb_cxl_gpu_pull_window___024root___stl_sequent__TOP__0(Vtb_cxl_gpu_pull_window___024root* vlSelf);

VL_ATTR_COLD void Vtb_cxl_gpu_pull_window___024root___eval_stl(Vtb_cxl_gpu_pull_window___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxl_gpu_pull_window__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxl_gpu_pull_window___024root___eval_stl\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1ULL & vlSelfRef.__VstlTriggered.word(0U))) {
        Vtb_cxl_gpu_pull_window___024root___stl_sequent__TOP__0(vlSelf);
    }
}

VL_ATTR_COLD void Vtb_cxl_gpu_pull_window___024root___stl_sequent__TOP__0(Vtb_cxl_gpu_pull_window___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxl_gpu_pull_window__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxl_gpu_pull_window___024root___stl_sequent__TOP__0\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__fifo_fill 
        = vlSelfRef.tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_count;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__fifo_credits 
        = ((IData)(4U) - (IData)(vlSelfRef.tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_count));
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_empty 
        = (0U == (IData)(vlSelfRef.tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_count));
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__dut__DOT__stream_push 
        = ((4U != (IData)(vlSelfRef.tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_count)) 
           & (IData)(vlSelfRef.tb_cxl_gpu_pull_window__DOT__stream_valid));
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__dut__DOT__soft_reset 
        = ((IData)(vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_write) 
           & ((0x20U == vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_address) 
              & ((IData)(vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_byteenable) 
                 & (IData)(vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_writedata))));
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_pull 
        = ((IData)(vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_read) 
           & ((~ ((IData)(vlSelfRef.tb_cxl_gpu_pull_window__DOT__dut__DOT__pattern_mode) 
                  | (0U == (IData)(vlSelfRef.tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_count)))) 
              & (0x100U <= vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_address)));
}

VL_ATTR_COLD void Vtb_cxl_gpu_pull_window___024root___eval_triggers__stl(Vtb_cxl_gpu_pull_window___024root* vlSelf);

VL_ATTR_COLD bool Vtb_cxl_gpu_pull_window___024root___eval_phase__stl(Vtb_cxl_gpu_pull_window___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxl_gpu_pull_window__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxl_gpu_pull_window___024root___eval_phase__stl\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Init
    CData/*0:0*/ __VstlExecute;
    // Body
    Vtb_cxl_gpu_pull_window___024root___eval_triggers__stl(vlSelf);
    __VstlExecute = vlSelfRef.__VstlTriggered.any();
    if (__VstlExecute) {
        Vtb_cxl_gpu_pull_window___024root___eval_stl(vlSelf);
    }
    return (__VstlExecute);
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_cxl_gpu_pull_window___024root___dump_triggers__act(Vtb_cxl_gpu_pull_window___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxl_gpu_pull_window__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxl_gpu_pull_window___024root___dump_triggers__act\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1U & (~ vlSelfRef.__VactTriggered.any()))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelfRef.__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 0 is active: @(posedge tb_cxl_gpu_pull_window.clk or negedge tb_cxl_gpu_pull_window.rst_n)\n");
    }
    if ((2ULL & vlSelfRef.__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 1 is active: @(posedge tb_cxl_gpu_pull_window.clk)\n");
    }
    if ((4ULL & vlSelfRef.__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 2 is active: @(negedge tb_cxl_gpu_pull_window.clk)\n");
    }
    if ((8ULL & vlSelfRef.__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 3 is active: @([true] __VdlySched.awaitingCurrentTime())\n");
    }
}
#endif  // VL_DEBUG

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_cxl_gpu_pull_window___024root___dump_triggers__nba(Vtb_cxl_gpu_pull_window___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxl_gpu_pull_window__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxl_gpu_pull_window___024root___dump_triggers__nba\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1U & (~ vlSelfRef.__VnbaTriggered.any()))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 0 is active: @(posedge tb_cxl_gpu_pull_window.clk or negedge tb_cxl_gpu_pull_window.rst_n)\n");
    }
    if ((2ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 1 is active: @(posedge tb_cxl_gpu_pull_window.clk)\n");
    }
    if ((4ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 2 is active: @(negedge tb_cxl_gpu_pull_window.clk)\n");
    }
    if ((8ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 3 is active: @([true] __VdlySched.awaitingCurrentTime())\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD void Vtb_cxl_gpu_pull_window___024root___ctor_var_reset(Vtb_cxl_gpu_pull_window___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxl_gpu_pull_window__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxl_gpu_pull_window___024root___ctor_var_reset\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelf->tb_cxl_gpu_pull_window__DOT__clk = VL_RAND_RESET_I(1);
    vlSelf->tb_cxl_gpu_pull_window__DOT__rst_n = VL_RAND_RESET_I(1);
    vlSelf->tb_cxl_gpu_pull_window__DOT__avmm_address = VL_RAND_RESET_I(22);
    vlSelf->tb_cxl_gpu_pull_window__DOT__avmm_write = VL_RAND_RESET_I(1);
    vlSelf->tb_cxl_gpu_pull_window__DOT__avmm_read = VL_RAND_RESET_I(1);
    vlSelf->tb_cxl_gpu_pull_window__DOT__avmm_writedata = VL_RAND_RESET_Q(64);
    vlSelf->tb_cxl_gpu_pull_window__DOT__avmm_byteenable = VL_RAND_RESET_I(8);
    vlSelf->tb_cxl_gpu_pull_window__DOT__avmm_readdata = VL_RAND_RESET_Q(64);
    vlSelf->tb_cxl_gpu_pull_window__DOT__avmm_readdatavalid = VL_RAND_RESET_I(1);
    vlSelf->tb_cxl_gpu_pull_window__DOT__stream_valid = VL_RAND_RESET_I(1);
    vlSelf->tb_cxl_gpu_pull_window__DOT__stream_data = VL_RAND_RESET_Q(64);
    vlSelf->tb_cxl_gpu_pull_window__DOT__fifo_credits = VL_RAND_RESET_I(32);
    vlSelf->tb_cxl_gpu_pull_window__DOT__fifo_fill = VL_RAND_RESET_I(32);
    vlSelf->tb_cxl_gpu_pull_window__DOT__error_status = VL_RAND_RESET_I(8);
    vlSelf->tb_cxl_gpu_pull_window__DOT__errors = 0;
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        vlSelf->tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_mem[__Vi0] = VL_RAND_RESET_Q(64);
    }
    vlSelf->tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_wptr = VL_RAND_RESET_I(2);
    vlSelf->tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_rptr = VL_RAND_RESET_I(2);
    vlSelf->tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_count = VL_RAND_RESET_I(3);
    vlSelf->tb_cxl_gpu_pull_window__DOT__dut__DOT__pattern_mode = VL_RAND_RESET_I(1);
    vlSelf->tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_empty = VL_RAND_RESET_I(1);
    vlSelf->tb_cxl_gpu_pull_window__DOT__dut__DOT__stream_push = VL_RAND_RESET_I(1);
    vlSelf->tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_pull = VL_RAND_RESET_I(1);
    vlSelf->tb_cxl_gpu_pull_window__DOT__dut__DOT__soft_reset = VL_RAND_RESET_I(1);
    vlSelf->__Vtrigprevexpr___TOP__tb_cxl_gpu_pull_window__DOT__clk__0 = VL_RAND_RESET_I(1);
    vlSelf->__Vtrigprevexpr___TOP__tb_cxl_gpu_pull_window__DOT__rst_n__0 = VL_RAND_RESET_I(1);
}
