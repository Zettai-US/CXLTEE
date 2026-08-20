// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_cxltee_cc_fabric_kdf.h for the primary calling header

#include "Vtb_cxltee_cc_fabric_kdf__pch.h"
#include "Vtb_cxltee_cc_fabric_kdf___024root.h"

VL_ATTR_COLD void Vtb_cxltee_cc_fabric_kdf___024root___eval_static__TOP(Vtb_cxltee_cc_fabric_kdf___024root* vlSelf);

VL_ATTR_COLD void Vtb_cxltee_cc_fabric_kdf___024root___eval_static(Vtb_cxltee_cc_fabric_kdf___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_cc_fabric_kdf__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_cc_fabric_kdf___024root___eval_static\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    Vtb_cxltee_cc_fabric_kdf___024root___eval_static__TOP(vlSelf);
}

VL_ATTR_COLD void Vtb_cxltee_cc_fabric_kdf___024root___eval_static__TOP(Vtb_cxltee_cc_fabric_kdf___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_cc_fabric_kdf__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_cc_fabric_kdf___024root___eval_static__TOP\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__clk = 0U;
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__rst_n = 0U;
}

VL_ATTR_COLD void Vtb_cxltee_cc_fabric_kdf___024root___eval_final(Vtb_cxltee_cc_fabric_kdf___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_cc_fabric_kdf__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_cc_fabric_kdf___024root___eval_final\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_cxltee_cc_fabric_kdf___024root___dump_triggers__stl(Vtb_cxltee_cc_fabric_kdf___024root* vlSelf);
#endif  // VL_DEBUG
VL_ATTR_COLD bool Vtb_cxltee_cc_fabric_kdf___024root___eval_phase__stl(Vtb_cxltee_cc_fabric_kdf___024root* vlSelf);

VL_ATTR_COLD void Vtb_cxltee_cc_fabric_kdf___024root___eval_settle(Vtb_cxltee_cc_fabric_kdf___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_cc_fabric_kdf__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_cc_fabric_kdf___024root___eval_settle\n"); );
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
            Vtb_cxltee_cc_fabric_kdf___024root___dump_triggers__stl(vlSelf);
#endif
            VL_FATAL_MT("hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 3, "", "Settle region did not converge.");
        }
        __VstlIterCount = ((IData)(1U) + __VstlIterCount);
        __VstlContinue = 0U;
        if (Vtb_cxltee_cc_fabric_kdf___024root___eval_phase__stl(vlSelf)) {
            __VstlContinue = 1U;
        }
        vlSelfRef.__VstlFirstIteration = 0U;
    }
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_cxltee_cc_fabric_kdf___024root___dump_triggers__stl(Vtb_cxltee_cc_fabric_kdf___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_cc_fabric_kdf__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_cc_fabric_kdf___024root___dump_triggers__stl\n"); );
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

void Vtb_cxltee_cc_fabric_kdf___024root___act_comb__TOP__0(Vtb_cxltee_cc_fabric_kdf___024root* vlSelf);

VL_ATTR_COLD void Vtb_cxltee_cc_fabric_kdf___024root___eval_stl(Vtb_cxltee_cc_fabric_kdf___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_cc_fabric_kdf__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_cc_fabric_kdf___024root___eval_stl\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1ULL & vlSelfRef.__VstlTriggered.word(0U))) {
        Vtb_cxltee_cc_fabric_kdf___024root___act_comb__TOP__0(vlSelf);
    }
}

VL_ATTR_COLD void Vtb_cxltee_cc_fabric_kdf___024root___eval_triggers__stl(Vtb_cxltee_cc_fabric_kdf___024root* vlSelf);

VL_ATTR_COLD bool Vtb_cxltee_cc_fabric_kdf___024root___eval_phase__stl(Vtb_cxltee_cc_fabric_kdf___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_cc_fabric_kdf__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_cc_fabric_kdf___024root___eval_phase__stl\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Init
    CData/*0:0*/ __VstlExecute;
    // Body
    Vtb_cxltee_cc_fabric_kdf___024root___eval_triggers__stl(vlSelf);
    __VstlExecute = vlSelfRef.__VstlTriggered.any();
    if (__VstlExecute) {
        Vtb_cxltee_cc_fabric_kdf___024root___eval_stl(vlSelf);
    }
    return (__VstlExecute);
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_cxltee_cc_fabric_kdf___024root___dump_triggers__act(Vtb_cxltee_cc_fabric_kdf___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_cc_fabric_kdf__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_cc_fabric_kdf___024root___dump_triggers__act\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1U & (~ vlSelfRef.__VactTriggered.any()))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelfRef.__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 0 is active: @(posedge tb_cxltee_cc_fabric_kdf.clk or negedge tb_cxltee_cc_fabric_kdf.rst_n)\n");
    }
    if ((2ULL & vlSelfRef.__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 1 is active: @(posedge tb_cxltee_cc_fabric_kdf.clk)\n");
    }
    if ((4ULL & vlSelfRef.__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 2 is active: @([true] __VdlySched.awaitingCurrentTime())\n");
    }
    if ((8ULL & vlSelfRef.__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 3 is active: @(negedge tb_cxltee_cc_fabric_kdf.clk)\n");
    }
}
#endif  // VL_DEBUG

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_cxltee_cc_fabric_kdf___024root___dump_triggers__nba(Vtb_cxltee_cc_fabric_kdf___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_cc_fabric_kdf__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_cc_fabric_kdf___024root___dump_triggers__nba\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1U & (~ vlSelfRef.__VnbaTriggered.any()))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 0 is active: @(posedge tb_cxltee_cc_fabric_kdf.clk or negedge tb_cxltee_cc_fabric_kdf.rst_n)\n");
    }
    if ((2ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 1 is active: @(posedge tb_cxltee_cc_fabric_kdf.clk)\n");
    }
    if ((4ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 2 is active: @([true] __VdlySched.awaitingCurrentTime())\n");
    }
    if ((8ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 3 is active: @(negedge tb_cxltee_cc_fabric_kdf.clk)\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD void Vtb_cxltee_cc_fabric_kdf___024root___ctor_var_reset(Vtb_cxltee_cc_fabric_kdf___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_cc_fabric_kdf__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_cc_fabric_kdf___024root___ctor_var_reset\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelf->tb_cxltee_cc_fabric_kdf__DOT__clk = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_cc_fabric_kdf__DOT__rst_n = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_cc_fabric_kdf__DOT__seed_valid = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_cc_fabric_kdf__DOT__derive_valid = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_cc_fabric_kdf__DOT__operation_authorized = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_cc_fabric_kdf__DOT__clear_error = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_cc_fabric_kdf__DOT__security_zeroize = VL_RAND_RESET_I(1);
    VL_RAND_RESET_W(256, vlSelf->tb_cxltee_cc_fabric_kdf__DOT__export_master_key);
    vlSelf->tb_cxltee_cc_fabric_kdf__DOT__seed_accepted = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_cc_fabric_kdf__DOT__derive_accepted = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_cc_fabric_kdf__DOT__seeded = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_cc_fabric_kdf__DOT__busy = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_cc_fabric_kdf__DOT__done = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_cc_fabric_kdf__DOT__operation_error = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_cc_fabric_kdf__DOT__generation = VL_RAND_RESET_I(32);
    vlSelf->tb_cxltee_cc_fabric_kdf__DOT__key_install_valid = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_cc_fabric_kdf__DOT__key_install_direction = VL_RAND_RESET_I(1);
    VL_RAND_RESET_W(256, vlSelf->tb_cxltee_cc_fabric_kdf__DOT__key_install_data);
    vlSelf->tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__state = VL_RAND_RESET_I(5);
    VL_RAND_RESET_W(256, vlSelf->tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched);
    VL_RAND_RESET_W(256, vlSelf->tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed);
    VL_RAND_RESET_W(256, vlSelf->tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key);
    VL_RAND_RESET_W(256, vlSelf->tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key);
    vlSelf->tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__command_was_seed = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_start = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_ready = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_done = VL_RAND_RESET_I(1);
    VL_RAND_RESET_W(256, vlSelf->tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key);
    VL_RAND_RESET_W(256, vlSelf->tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest);
    vlSelf->tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_label = VL_RAND_RESET_I(2);
    vlSelf->tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__internal_zeroize = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_cc_fabric_kdf__DOT__dut__DOT___Vpast_0_0 = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__state = VL_RAND_RESET_I(4);
    VL_RAND_RESET_W(256, vlSelf->tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched);
    vlSelf->tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_latched = VL_RAND_RESET_I(2);
    VL_RAND_RESET_W(256, vlSelf->tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest);
    vlSelf->tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_start = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_ready = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_done = VL_RAND_RESET_I(1);
    VL_RAND_RESET_W(256, vlSelf->tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state);
    VL_RAND_RESET_W(256, vlSelf->tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out);
    VL_RAND_RESET_W(512, vlSelf->tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block);
    vlSelf->tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT___Vpast_0_0 = VL_RAND_RESET_I(1);
    for (int __Vi0 = 0; __Vi0 < 8; ++__Vi0) {
        vlSelf->tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base[__Vi0] = VL_RAND_RESET_I(32);
    }
    for (int __Vi0 = 0; __Vi0 < 64; ++__Vi0) {
        vlSelf->tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w[__Vi0] = VL_RAND_RESET_I(32);
    }
    vlSelf->tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__a = VL_RAND_RESET_I(32);
    vlSelf->tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__b = VL_RAND_RESET_I(32);
    vlSelf->tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__c = VL_RAND_RESET_I(32);
    vlSelf->tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__d = VL_RAND_RESET_I(32);
    vlSelf->tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__e = VL_RAND_RESET_I(32);
    vlSelf->tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__f = VL_RAND_RESET_I(32);
    vlSelf->tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__g = VL_RAND_RESET_I(32);
    vlSelf->tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__h = VL_RAND_RESET_I(32);
    vlSelf->tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__round = VL_RAND_RESET_I(7);
    vlSelf->tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__busy = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT___Vpast_0_0 = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__compress__DOT__wt = VL_RAND_RESET_I(32);
    vlSelf->tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__compress__DOT__t1 = VL_RAND_RESET_I(32);
    vlSelf->tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__compress__DOT__t2 = VL_RAND_RESET_I(32);
    vlSelf->tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__compress__DOT__na = VL_RAND_RESET_I(32);
    vlSelf->tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__compress__DOT__nb = VL_RAND_RESET_I(32);
    vlSelf->tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__compress__DOT__nc = VL_RAND_RESET_I(32);
    vlSelf->tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__compress__DOT__nd = VL_RAND_RESET_I(32);
    vlSelf->tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__compress__DOT__ne = VL_RAND_RESET_I(32);
    vlSelf->tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__compress__DOT__nf = VL_RAND_RESET_I(32);
    vlSelf->tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__compress__DOT__ng = VL_RAND_RESET_I(32);
    vlSelf->tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__compress__DOT__nh = VL_RAND_RESET_I(32);
    vlSelf->__VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__clk__v0 = VL_RAND_RESET_I(1);
    vlSelf->__VdlySet__tb_cxltee_cc_fabric_kdf__DOT__clk__v0 = 0;
    vlSelf->__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__key_install_valid = VL_RAND_RESET_I(1);
    vlSelf->__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__operation_authorized = VL_RAND_RESET_I(1);
    vlSelf->__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__seeded = VL_RAND_RESET_I(1);
    vlSelf->__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__busy = VL_RAND_RESET_I(1);
    vlSelf->__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT___Vpast_0_0 = VL_RAND_RESET_I(1);
    vlSelf->__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__generation = VL_RAND_RESET_I(32);
    VL_RAND_RESET_W(256, vlSelf->__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__key_install_data);
    vlSelf->__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__derive_accepted = VL_RAND_RESET_I(1);
    vlSelf->__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__security_zeroize = VL_RAND_RESET_I(1);
    vlSelf->__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_start = VL_RAND_RESET_I(1);
    vlSelf->__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_ready = VL_RAND_RESET_I(1);
    vlSelf->__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT___Vpast_0_0 = VL_RAND_RESET_I(1);
    VL_RAND_RESET_W(256, vlSelf->__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest);
    vlSelf->__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__internal_zeroize = VL_RAND_RESET_I(1);
    vlSelf->__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_start = VL_RAND_RESET_I(1);
    vlSelf->__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_ready = VL_RAND_RESET_I(1);
    vlSelf->__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT___Vpast_0_0 = VL_RAND_RESET_I(1);
    VL_RAND_RESET_W(256, vlSelf->__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out);
    vlSelf->__Vtrigprevexpr___TOP__tb_cxltee_cc_fabric_kdf__DOT__clk__0 = VL_RAND_RESET_I(1);
    vlSelf->__Vtrigprevexpr___TOP__tb_cxltee_cc_fabric_kdf__DOT__rst_n__0 = VL_RAND_RESET_I(1);
}
