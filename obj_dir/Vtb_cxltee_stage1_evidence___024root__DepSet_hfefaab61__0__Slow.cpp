// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_cxltee_stage1_evidence.h for the primary calling header

#include "Vtb_cxltee_stage1_evidence__pch.h"
#include "Vtb_cxltee_stage1_evidence___024root.h"

VL_ATTR_COLD void Vtb_cxltee_stage1_evidence___024root___eval_static__TOP(Vtb_cxltee_stage1_evidence___024root* vlSelf);

VL_ATTR_COLD void Vtb_cxltee_stage1_evidence___024root___eval_static(Vtb_cxltee_stage1_evidence___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_stage1_evidence__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_stage1_evidence___024root___eval_static\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    Vtb_cxltee_stage1_evidence___024root___eval_static__TOP(vlSelf);
}

VL_ATTR_COLD void Vtb_cxltee_stage1_evidence___024root___eval_static__TOP(Vtb_cxltee_stage1_evidence___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_stage1_evidence__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_stage1_evidence___024root___eval_static__TOP\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__clk = 0U;
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__rst_n = 0U;
}

VL_ATTR_COLD void Vtb_cxltee_stage1_evidence___024root___eval_final(Vtb_cxltee_stage1_evidence___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_stage1_evidence__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_stage1_evidence___024root___eval_final\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
}

VL_ATTR_COLD void Vtb_cxltee_stage1_evidence___024root___eval_settle(Vtb_cxltee_stage1_evidence___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_stage1_evidence__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_stage1_evidence___024root___eval_settle\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_cxltee_stage1_evidence___024root___dump_triggers__act(Vtb_cxltee_stage1_evidence___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_stage1_evidence__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_stage1_evidence___024root___dump_triggers__act\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1U & (~ vlSelfRef.__VactTriggered.any()))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelfRef.__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 0 is active: @(posedge tb_cxltee_stage1_evidence.clk or negedge tb_cxltee_stage1_evidence.rst_n)\n");
    }
    if ((2ULL & vlSelfRef.__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 1 is active: @([true] __VdlySched.awaitingCurrentTime())\n");
    }
    if ((4ULL & vlSelfRef.__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 2 is active: @(negedge tb_cxltee_stage1_evidence.clk)\n");
    }
}
#endif  // VL_DEBUG

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_cxltee_stage1_evidence___024root___dump_triggers__nba(Vtb_cxltee_stage1_evidence___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_stage1_evidence__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_stage1_evidence___024root___dump_triggers__nba\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1U & (~ vlSelfRef.__VnbaTriggered.any()))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 0 is active: @(posedge tb_cxltee_stage1_evidence.clk or negedge tb_cxltee_stage1_evidence.rst_n)\n");
    }
    if ((2ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 1 is active: @([true] __VdlySched.awaitingCurrentTime())\n");
    }
    if ((4ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 2 is active: @(negedge tb_cxltee_stage1_evidence.clk)\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD void Vtb_cxltee_stage1_evidence___024root___ctor_var_reset(Vtb_cxltee_stage1_evidence___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_stage1_evidence__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_stage1_evidence___024root___ctor_var_reset\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelf->tb_cxltee_stage1_evidence__DOT__clk = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_stage1_evidence__DOT__rst_n = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_stage1_evidence__DOT__policy_state = VL_RAND_RESET_I(3);
    vlSelf->tb_cxltee_stage1_evidence__DOT__measurement_commit = VL_RAND_RESET_I(1);
    VL_RAND_RESET_W(384, vlSelf->tb_cxltee_stage1_evidence__DOT__measurement_digest_in);
    vlSelf->tb_cxltee_stage1_evidence__DOT__security_version_in = VL_RAND_RESET_I(32);
    vlSelf->tb_cxltee_stage1_evidence__DOT__debug_commit = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_stage1_evidence__DOT__debug_allow = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_stage1_evidence__DOT__attestation_commit = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_stage1_evidence__DOT__attestation_allow = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_stage1_evidence__DOT__attested_session_id = VL_RAND_RESET_Q(64);
    vlSelf->tb_cxltee_stage1_evidence__DOT__current_session_id = VL_RAND_RESET_Q(64);
    vlSelf->tb_cxltee_stage1_evidence__DOT__session_revoke = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_stage1_evidence__DOT__security_zeroize = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_stage1_evidence__DOT__runtime_measurement_valid = VL_RAND_RESET_I(1);
    VL_RAND_RESET_W(384, vlSelf->tb_cxltee_stage1_evidence__DOT__runtime_measurement_digest);
    vlSelf->tb_cxltee_stage1_evidence__DOT__runtime_security_version = VL_RAND_RESET_I(32);
    vlSelf->tb_cxltee_stage1_evidence__DOT__debug_policy_ok = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_stage1_evidence__DOT__attestation_authorized = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_stage1_evidence__DOT__authorized_session_id = VL_RAND_RESET_Q(64);
    vlSelf->tb_cxltee_stage1_evidence__DOT__evidence_error = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_stage1_evidence__DOT__dut__DOT__measurement_locked = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_stage1_evidence__DOT__dut__DOT__debug_locked = VL_RAND_RESET_I(1);
    vlSelf->__VdlyVal__tb_cxltee_stage1_evidence__DOT__clk__v0 = VL_RAND_RESET_I(1);
    vlSelf->__VdlySet__tb_cxltee_stage1_evidence__DOT__clk__v0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__tb_cxltee_stage1_evidence__DOT__clk__0 = VL_RAND_RESET_I(1);
    vlSelf->__Vtrigprevexpr___TOP__tb_cxltee_stage1_evidence__DOT__rst_n__0 = VL_RAND_RESET_I(1);
}
