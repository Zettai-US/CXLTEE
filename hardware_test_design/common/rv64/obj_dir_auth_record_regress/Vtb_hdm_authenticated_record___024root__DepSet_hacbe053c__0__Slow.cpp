// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_hdm_authenticated_record.h for the primary calling header

#include "Vtb_hdm_authenticated_record__pch.h"
#include "Vtb_hdm_authenticated_record___024root.h"

VL_ATTR_COLD void Vtb_hdm_authenticated_record___024root___eval_static__TOP(Vtb_hdm_authenticated_record___024root* vlSelf);

VL_ATTR_COLD void Vtb_hdm_authenticated_record___024root___eval_static(Vtb_hdm_authenticated_record___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_authenticated_record__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_authenticated_record___024root___eval_static\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    Vtb_hdm_authenticated_record___024root___eval_static__TOP(vlSelf);
}

VL_ATTR_COLD void Vtb_hdm_authenticated_record___024root___eval_static__TOP(Vtb_hdm_authenticated_record___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_authenticated_record__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_authenticated_record___024root___eval_static__TOP\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.tb_hdm_authenticated_record__DOT__clk = 0U;
    vlSelfRef.tb_hdm_authenticated_record__DOT__rst_n = 0U;
    vlSelfRef.tb_hdm_authenticated_record__DOT__errors = 0U;
    vlSelfRef.tb_hdm_authenticated_record__DOT__output_beats = 0U;
}

VL_ATTR_COLD void Vtb_hdm_authenticated_record___024root___eval_final(Vtb_hdm_authenticated_record___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_authenticated_record__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_authenticated_record___024root___eval_final\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_hdm_authenticated_record___024root___dump_triggers__stl(Vtb_hdm_authenticated_record___024root* vlSelf);
#endif  // VL_DEBUG
VL_ATTR_COLD bool Vtb_hdm_authenticated_record___024root___eval_phase__stl(Vtb_hdm_authenticated_record___024root* vlSelf);

VL_ATTR_COLD void Vtb_hdm_authenticated_record___024root___eval_settle(Vtb_hdm_authenticated_record___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_authenticated_record__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_authenticated_record___024root___eval_settle\n"); );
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
            Vtb_hdm_authenticated_record___024root___dump_triggers__stl(vlSelf);
#endif
            VL_FATAL_MT("tb/tb_hdm_authenticated_record.sv", 3, "", "Settle region did not converge.");
        }
        __VstlIterCount = ((IData)(1U) + __VstlIterCount);
        __VstlContinue = 0U;
        if (Vtb_hdm_authenticated_record___024root___eval_phase__stl(vlSelf)) {
            __VstlContinue = 1U;
        }
        vlSelfRef.__VstlFirstIteration = 0U;
    }
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_hdm_authenticated_record___024root___dump_triggers__stl(Vtb_hdm_authenticated_record___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_authenticated_record__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_authenticated_record___024root___dump_triggers__stl\n"); );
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

void Vtb_hdm_authenticated_record___024root___act_comb__TOP__0(Vtb_hdm_authenticated_record___024root* vlSelf);

VL_ATTR_COLD void Vtb_hdm_authenticated_record___024root___eval_stl(Vtb_hdm_authenticated_record___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_authenticated_record__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_authenticated_record___024root___eval_stl\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1ULL & vlSelfRef.__VstlTriggered.word(0U))) {
        Vtb_hdm_authenticated_record___024root___act_comb__TOP__0(vlSelf);
    }
}

VL_ATTR_COLD void Vtb_hdm_authenticated_record___024root___eval_triggers__stl(Vtb_hdm_authenticated_record___024root* vlSelf);

VL_ATTR_COLD bool Vtb_hdm_authenticated_record___024root___eval_phase__stl(Vtb_hdm_authenticated_record___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_authenticated_record__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_authenticated_record___024root___eval_phase__stl\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Init
    CData/*0:0*/ __VstlExecute;
    // Body
    Vtb_hdm_authenticated_record___024root___eval_triggers__stl(vlSelf);
    __VstlExecute = vlSelfRef.__VstlTriggered.any();
    if (__VstlExecute) {
        Vtb_hdm_authenticated_record___024root___eval_stl(vlSelf);
    }
    return (__VstlExecute);
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_hdm_authenticated_record___024root___dump_triggers__act(Vtb_hdm_authenticated_record___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_authenticated_record__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_authenticated_record___024root___dump_triggers__act\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1U & (~ vlSelfRef.__VactTriggered.any()))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelfRef.__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 0 is active: @(posedge tb_hdm_authenticated_record.clk)\n");
    }
    if ((2ULL & vlSelfRef.__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 1 is active: @(posedge tb_hdm_authenticated_record.clk or negedge tb_hdm_authenticated_record.rst_n)\n");
    }
    if ((4ULL & vlSelfRef.__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 2 is active: @(negedge tb_hdm_authenticated_record.clk)\n");
    }
    if ((8ULL & vlSelfRef.__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 3 is active: @([true] __VdlySched.awaitingCurrentTime())\n");
    }
}
#endif  // VL_DEBUG

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_hdm_authenticated_record___024root___dump_triggers__nba(Vtb_hdm_authenticated_record___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_authenticated_record__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_authenticated_record___024root___dump_triggers__nba\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1U & (~ vlSelfRef.__VnbaTriggered.any()))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 0 is active: @(posedge tb_hdm_authenticated_record.clk)\n");
    }
    if ((2ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 1 is active: @(posedge tb_hdm_authenticated_record.clk or negedge tb_hdm_authenticated_record.rst_n)\n");
    }
    if ((4ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 2 is active: @(negedge tb_hdm_authenticated_record.clk)\n");
    }
    if ((8ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 3 is active: @([true] __VdlySched.awaitingCurrentTime())\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD void Vtb_hdm_authenticated_record___024root___ctor_var_reset(Vtb_hdm_authenticated_record___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_authenticated_record__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_authenticated_record___024root___ctor_var_reset\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelf->tb_hdm_authenticated_record__DOT__clk = VL_RAND_RESET_I(1);
    vlSelf->tb_hdm_authenticated_record__DOT__rst_n = VL_RAND_RESET_I(1);
    vlSelf->tb_hdm_authenticated_record__DOT__session_valid = VL_RAND_RESET_I(1);
    vlSelf->tb_hdm_authenticated_record__DOT__session_id_in = VL_RAND_RESET_Q(64);
    vlSelf->tb_hdm_authenticated_record__DOT__epoch_in = VL_RAND_RESET_I(32);
    vlSelf->tb_hdm_authenticated_record__DOT__direction_in = VL_RAND_RESET_I(1);
    vlSelf->tb_hdm_authenticated_record__DOT__stream_id_in = VL_RAND_RESET_I(16);
    vlSelf->tb_hdm_authenticated_record__DOT__initial_sequence_in = VL_RAND_RESET_Q(64);
    vlSelf->tb_hdm_authenticated_record__DOT__record_valid = VL_RAND_RESET_I(1);
    vlSelf->tb_hdm_authenticated_record__DOT__record_ready = VL_RAND_RESET_I(1);
    vlSelf->tb_hdm_authenticated_record__DOT__record_session_id = VL_RAND_RESET_Q(64);
    vlSelf->tb_hdm_authenticated_record__DOT__record_epoch = VL_RAND_RESET_I(32);
    vlSelf->tb_hdm_authenticated_record__DOT__record_direction = VL_RAND_RESET_I(1);
    vlSelf->tb_hdm_authenticated_record__DOT__record_stream_id = VL_RAND_RESET_I(16);
    vlSelf->tb_hdm_authenticated_record__DOT__record_sequence = VL_RAND_RESET_Q(64);
    vlSelf->tb_hdm_authenticated_record__DOT__record_length = VL_RAND_RESET_I(16);
    VL_RAND_RESET_W(96, vlSelf->tb_hdm_authenticated_record__DOT__record_nonce);
    vlSelf->tb_hdm_authenticated_record__DOT__data_valid = VL_RAND_RESET_I(1);
    vlSelf->tb_hdm_authenticated_record__DOT__data = VL_RAND_RESET_Q(64);
    vlSelf->tb_hdm_authenticated_record__DOT__data_keep = VL_RAND_RESET_I(8);
    vlSelf->tb_hdm_authenticated_record__DOT__data_last = VL_RAND_RESET_I(1);
    vlSelf->tb_hdm_authenticated_record__DOT__auth_valid = VL_RAND_RESET_I(1);
    vlSelf->tb_hdm_authenticated_record__DOT__auth_pass = VL_RAND_RESET_I(1);
    vlSelf->tb_hdm_authenticated_record__DOT__out_ready = VL_RAND_RESET_I(1);
    vlSelf->tb_hdm_authenticated_record__DOT__clear_errors = VL_RAND_RESET_I(1);
    vlSelf->tb_hdm_authenticated_record__DOT__record_accepted = VL_RAND_RESET_I(1);
    vlSelf->tb_hdm_authenticated_record__DOT__error_status = VL_RAND_RESET_I(8);
    vlSelf->tb_hdm_authenticated_record__DOT__expected_sequence = VL_RAND_RESET_Q(64);
    vlSelf->tb_hdm_authenticated_record__DOT__errors = 0;
    vlSelf->tb_hdm_authenticated_record__DOT__output_beats = 0;
    for (int __Vi0 = 0; __Vi0 < 8; ++__Vi0) {
        vlSelf->tb_hdm_authenticated_record__DOT__captured_data[__Vi0] = VL_RAND_RESET_Q(64);
    }
    for (int __Vi0 = 0; __Vi0 < 8; ++__Vi0) {
        vlSelf->tb_hdm_authenticated_record__DOT__captured_keep[__Vi0] = VL_RAND_RESET_I(8);
    }
    for (int __Vi0 = 0; __Vi0 < 8; ++__Vi0) {
        vlSelf->tb_hdm_authenticated_record__DOT__captured_last[__Vi0] = VL_RAND_RESET_I(1);
    }
    vlSelf->tb_hdm_authenticated_record__DOT__dut__DOT__state = VL_RAND_RESET_I(3);
    vlSelf->tb_hdm_authenticated_record__DOT__dut__DOT__session_active = VL_RAND_RESET_I(1);
    vlSelf->tb_hdm_authenticated_record__DOT__dut__DOT__active_session_id = VL_RAND_RESET_Q(64);
    vlSelf->tb_hdm_authenticated_record__DOT__dut__DOT__active_epoch = VL_RAND_RESET_I(32);
    vlSelf->tb_hdm_authenticated_record__DOT__dut__DOT__active_direction = VL_RAND_RESET_I(1);
    vlSelf->tb_hdm_authenticated_record__DOT__dut__DOT__active_stream_id = VL_RAND_RESET_I(16);
    for (int __Vi0 = 0; __Vi0 < 8; ++__Vi0) {
        vlSelf->tb_hdm_authenticated_record__DOT__dut__DOT__record_data[__Vi0] = VL_RAND_RESET_Q(64);
    }
    for (int __Vi0 = 0; __Vi0 < 8; ++__Vi0) {
        vlSelf->tb_hdm_authenticated_record__DOT__dut__DOT__record_keep[__Vi0] = VL_RAND_RESET_I(8);
    }
    vlSelf->tb_hdm_authenticated_record__DOT__dut__DOT__expected_beats = VL_RAND_RESET_I(16);
    vlSelf->tb_hdm_authenticated_record__DOT__dut__DOT__captured_beats = VL_RAND_RESET_I(16);
    vlSelf->tb_hdm_authenticated_record__DOT__dut__DOT__release_index = VL_RAND_RESET_I(16);
    vlSelf->tb_hdm_authenticated_record__DOT__dut__DOT__scrub_index = VL_RAND_RESET_I(16);
    vlSelf->tb_hdm_authenticated_record__DOT__dut__DOT__scrub_count = VL_RAND_RESET_I(16);
    vlSelf->tb_hdm_authenticated_record__DOT__dut__DOT__expected_final_keep = VL_RAND_RESET_I(8);
    vlSelf->tb_hdm_authenticated_record__DOT__dut__DOT__session_fire = VL_RAND_RESET_I(1);
    vlSelf->tb_hdm_authenticated_record__DOT__dut__DOT__record_fire = VL_RAND_RESET_I(1);
    vlSelf->tb_hdm_authenticated_record__DOT__dut__DOT__data_fire = VL_RAND_RESET_I(1);
    vlSelf->tb_hdm_authenticated_record__DOT__dut__DOT__auth_fire = VL_RAND_RESET_I(1);
    vlSelf->tb_hdm_authenticated_record__DOT__dut__DOT__out_fire = VL_RAND_RESET_I(1);
    vlSelf->tb_hdm_authenticated_record__DOT__dut__DOT__metadata_session_ok = VL_RAND_RESET_I(1);
    vlSelf->tb_hdm_authenticated_record__DOT__dut__DOT__metadata_sequence_ok = VL_RAND_RESET_I(1);
    vlSelf->tb_hdm_authenticated_record__DOT__dut__DOT__metadata_length_ok = VL_RAND_RESET_I(1);
    vlSelf->tb_hdm_authenticated_record__DOT__dut__DOT__metadata_nonce_ok = VL_RAND_RESET_I(1);
    vlSelf->__Vtrigprevexpr___TOP__tb_hdm_authenticated_record__DOT__clk__0 = VL_RAND_RESET_I(1);
    vlSelf->__Vtrigprevexpr___TOP__tb_hdm_authenticated_record__DOT__rst_n__0 = VL_RAND_RESET_I(1);
}
