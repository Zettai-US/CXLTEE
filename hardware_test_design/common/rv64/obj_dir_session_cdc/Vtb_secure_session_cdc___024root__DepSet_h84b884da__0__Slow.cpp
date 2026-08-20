// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_secure_session_cdc.h for the primary calling header

#include "Vtb_secure_session_cdc__pch.h"
#include "Vtb_secure_session_cdc___024root.h"

VL_ATTR_COLD void Vtb_secure_session_cdc___024root___eval_static__TOP(Vtb_secure_session_cdc___024root* vlSelf);

VL_ATTR_COLD void Vtb_secure_session_cdc___024root___eval_static(Vtb_secure_session_cdc___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_secure_session_cdc__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_secure_session_cdc___024root___eval_static\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    Vtb_secure_session_cdc___024root___eval_static__TOP(vlSelf);
}

VL_ATTR_COLD void Vtb_secure_session_cdc___024root___eval_static__TOP(Vtb_secure_session_cdc___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_secure_session_cdc__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_secure_session_cdc___024root___eval_static__TOP\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.tb_secure_session_cdc__DOT__src_clk = 0U;
    vlSelfRef.tb_secure_session_cdc__DOT__dst_clk = 0U;
    vlSelfRef.tb_secure_session_cdc__DOT__errors = 0U;
    vlSelfRef.tb_secure_session_cdc__DOT__update_count = 0U;
    vlSelfRef.tb_secure_session_cdc__DOT__revoke_count = 0U;
}

VL_ATTR_COLD void Vtb_secure_session_cdc___024root___eval_final(Vtb_secure_session_cdc___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_secure_session_cdc__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_secure_session_cdc___024root___eval_final\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_secure_session_cdc___024root___dump_triggers__stl(Vtb_secure_session_cdc___024root* vlSelf);
#endif  // VL_DEBUG
VL_ATTR_COLD bool Vtb_secure_session_cdc___024root___eval_phase__stl(Vtb_secure_session_cdc___024root* vlSelf);

VL_ATTR_COLD void Vtb_secure_session_cdc___024root___eval_settle(Vtb_secure_session_cdc___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_secure_session_cdc__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_secure_session_cdc___024root___eval_settle\n"); );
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
            Vtb_secure_session_cdc___024root___dump_triggers__stl(vlSelf);
#endif
            VL_FATAL_MT("tb/tb_secure_session_cdc.sv", 3, "", "Settle region did not converge.");
        }
        __VstlIterCount = ((IData)(1U) + __VstlIterCount);
        __VstlContinue = 0U;
        if (Vtb_secure_session_cdc___024root___eval_phase__stl(vlSelf)) {
            __VstlContinue = 1U;
        }
        vlSelfRef.__VstlFirstIteration = 0U;
    }
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_secure_session_cdc___024root___dump_triggers__stl(Vtb_secure_session_cdc___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_secure_session_cdc__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_secure_session_cdc___024root___dump_triggers__stl\n"); );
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

VL_ATTR_COLD void Vtb_secure_session_cdc___024root___stl_sequent__TOP__0(Vtb_secure_session_cdc___024root* vlSelf);

VL_ATTR_COLD void Vtb_secure_session_cdc___024root___eval_stl(Vtb_secure_session_cdc___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_secure_session_cdc__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_secure_session_cdc___024root___eval_stl\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1ULL & vlSelfRef.__VstlTriggered.word(0U))) {
        Vtb_secure_session_cdc___024root___stl_sequent__TOP__0(vlSelf);
    }
}

VL_ATTR_COLD void Vtb_secure_session_cdc___024root___stl_sequent__TOP__0(Vtb_secure_session_cdc___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_secure_session_cdc__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_secure_session_cdc___024root___stl_sequent__TOP__0\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.tb_secure_session_cdc__DOT__src_ready 
        = ((IData)(vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__ack_sync_src) 
           == (IData)(vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__req_toggle_src));
}

VL_ATTR_COLD void Vtb_secure_session_cdc___024root___eval_triggers__stl(Vtb_secure_session_cdc___024root* vlSelf);

VL_ATTR_COLD bool Vtb_secure_session_cdc___024root___eval_phase__stl(Vtb_secure_session_cdc___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_secure_session_cdc__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_secure_session_cdc___024root___eval_phase__stl\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Init
    CData/*0:0*/ __VstlExecute;
    // Body
    Vtb_secure_session_cdc___024root___eval_triggers__stl(vlSelf);
    __VstlExecute = vlSelfRef.__VstlTriggered.any();
    if (__VstlExecute) {
        Vtb_secure_session_cdc___024root___eval_stl(vlSelf);
    }
    return (__VstlExecute);
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_secure_session_cdc___024root___dump_triggers__act(Vtb_secure_session_cdc___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_secure_session_cdc__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_secure_session_cdc___024root___dump_triggers__act\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1U & (~ vlSelfRef.__VactTriggered.any()))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelfRef.__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 0 is active: @(posedge tb_secure_session_cdc.dst_clk)\n");
    }
    if ((2ULL & vlSelfRef.__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 1 is active: @(posedge tb_secure_session_cdc.src_clk or negedge tb_secure_session_cdc.src_rst_n)\n");
    }
    if ((4ULL & vlSelfRef.__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 2 is active: @(posedge tb_secure_session_cdc.dst_clk or negedge tb_secure_session_cdc.dst_rst_n)\n");
    }
    if ((8ULL & vlSelfRef.__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 3 is active: @(posedge tb_secure_session_cdc.src_clk)\n");
    }
    if ((0x10ULL & vlSelfRef.__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 4 is active: @(negedge tb_secure_session_cdc.src_clk)\n");
    }
    if ((0x20ULL & vlSelfRef.__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 5 is active: @([changed] tb_secure_session_cdc.session_update_dst)\n");
    }
    if ((0x40ULL & vlSelfRef.__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 6 is active: @(negedge tb_secure_session_cdc.dst_clk)\n");
    }
    if ((0x80ULL & vlSelfRef.__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 7 is active: @([changed] (32'sh2 == tb_secure_session_cdc.update_count))\n");
    }
    if ((0x100ULL & vlSelfRef.__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 8 is active: @([changed] tb_secure_session_cdc.session_revoke_dst)\n");
    }
    if ((0x200ULL & vlSelfRef.__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 9 is active: @([true] __VdlySched.awaitingCurrentTime())\n");
    }
}
#endif  // VL_DEBUG

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_secure_session_cdc___024root___dump_triggers__nba(Vtb_secure_session_cdc___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_secure_session_cdc__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_secure_session_cdc___024root___dump_triggers__nba\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1U & (~ vlSelfRef.__VnbaTriggered.any()))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 0 is active: @(posedge tb_secure_session_cdc.dst_clk)\n");
    }
    if ((2ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 1 is active: @(posedge tb_secure_session_cdc.src_clk or negedge tb_secure_session_cdc.src_rst_n)\n");
    }
    if ((4ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 2 is active: @(posedge tb_secure_session_cdc.dst_clk or negedge tb_secure_session_cdc.dst_rst_n)\n");
    }
    if ((8ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 3 is active: @(posedge tb_secure_session_cdc.src_clk)\n");
    }
    if ((0x10ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 4 is active: @(negedge tb_secure_session_cdc.src_clk)\n");
    }
    if ((0x20ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 5 is active: @([changed] tb_secure_session_cdc.session_update_dst)\n");
    }
    if ((0x40ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 6 is active: @(negedge tb_secure_session_cdc.dst_clk)\n");
    }
    if ((0x80ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 7 is active: @([changed] (32'sh2 == tb_secure_session_cdc.update_count))\n");
    }
    if ((0x100ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 8 is active: @([changed] tb_secure_session_cdc.session_revoke_dst)\n");
    }
    if ((0x200ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 9 is active: @([true] __VdlySched.awaitingCurrentTime())\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD void Vtb_secure_session_cdc___024root___ctor_var_reset(Vtb_secure_session_cdc___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_secure_session_cdc__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_secure_session_cdc___024root___ctor_var_reset\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelf->tb_secure_session_cdc__DOT__src_clk = VL_RAND_RESET_I(1);
    vlSelf->tb_secure_session_cdc__DOT__dst_clk = VL_RAND_RESET_I(1);
    vlSelf->tb_secure_session_cdc__DOT__src_rst_n = VL_RAND_RESET_I(1);
    vlSelf->tb_secure_session_cdc__DOT__dst_rst_n = VL_RAND_RESET_I(1);
    vlSelf->tb_secure_session_cdc__DOT__src_commit = VL_RAND_RESET_I(1);
    vlSelf->tb_secure_session_cdc__DOT__src_revoke = VL_RAND_RESET_I(1);
    vlSelf->tb_secure_session_cdc__DOT__src_ready = VL_RAND_RESET_I(1);
    vlSelf->tb_secure_session_cdc__DOT__session_id_src = VL_RAND_RESET_Q(64);
    vlSelf->tb_secure_session_cdc__DOT__initial_sequence_src = VL_RAND_RESET_Q(64);
    vlSelf->tb_secure_session_cdc__DOT__epoch_src = VL_RAND_RESET_I(32);
    vlSelf->tb_secure_session_cdc__DOT__direction_src = VL_RAND_RESET_I(1);
    vlSelf->tb_secure_session_cdc__DOT__stream_id_src = VL_RAND_RESET_I(16);
    VL_RAND_RESET_W(256, vlSelf->tb_secure_session_cdc__DOT__k1_key_src);
    VL_RAND_RESET_W(256, vlSelf->tb_secure_session_cdc__DOT__k2_key_src);
    vlSelf->tb_secure_session_cdc__DOT__session_valid_dst = VL_RAND_RESET_I(1);
    vlSelf->tb_secure_session_cdc__DOT__session_update_dst = VL_RAND_RESET_I(1);
    vlSelf->tb_secure_session_cdc__DOT__session_revoke_dst = VL_RAND_RESET_I(1);
    vlSelf->tb_secure_session_cdc__DOT__session_id_dst = VL_RAND_RESET_Q(64);
    vlSelf->tb_secure_session_cdc__DOT__initial_sequence_dst = VL_RAND_RESET_Q(64);
    vlSelf->tb_secure_session_cdc__DOT__epoch_dst = VL_RAND_RESET_I(32);
    vlSelf->tb_secure_session_cdc__DOT__direction_dst = VL_RAND_RESET_I(1);
    vlSelf->tb_secure_session_cdc__DOT__stream_id_dst = VL_RAND_RESET_I(16);
    VL_RAND_RESET_W(256, vlSelf->tb_secure_session_cdc__DOT__k1_key_dst);
    VL_RAND_RESET_W(256, vlSelf->tb_secure_session_cdc__DOT__k2_key_dst);
    vlSelf->tb_secure_session_cdc__DOT__errors = 0;
    vlSelf->tb_secure_session_cdc__DOT__update_count = 0;
    vlSelf->tb_secure_session_cdc__DOT__revoke_count = 0;
    vlSelf->tb_secure_session_cdc__DOT__dut__DOT__req_toggle_src = VL_RAND_RESET_I(1);
    vlSelf->tb_secure_session_cdc__DOT__dut__DOT__revoke_hold = VL_RAND_RESET_I(1);
    vlSelf->tb_secure_session_cdc__DOT__dut__DOT__session_id_hold = VL_RAND_RESET_Q(64);
    vlSelf->tb_secure_session_cdc__DOT__dut__DOT__epoch_hold = VL_RAND_RESET_I(32);
    vlSelf->tb_secure_session_cdc__DOT__dut__DOT__direction_hold = VL_RAND_RESET_I(1);
    vlSelf->tb_secure_session_cdc__DOT__dut__DOT__stream_id_hold = VL_RAND_RESET_I(16);
    vlSelf->tb_secure_session_cdc__DOT__dut__DOT__initial_sequence_hold = VL_RAND_RESET_Q(64);
    VL_RAND_RESET_W(256, vlSelf->tb_secure_session_cdc__DOT__dut__DOT__k1_key_hold);
    VL_RAND_RESET_W(256, vlSelf->tb_secure_session_cdc__DOT__dut__DOT__k2_key_hold);
    vlSelf->tb_secure_session_cdc__DOT__dut__DOT__ack_toggle_dst = VL_RAND_RESET_I(1);
    vlSelf->tb_secure_session_cdc__DOT__dut__DOT__ack_meta_src = VL_RAND_RESET_I(1);
    vlSelf->tb_secure_session_cdc__DOT__dut__DOT__ack_sync_src = VL_RAND_RESET_I(1);
    vlSelf->tb_secure_session_cdc__DOT__dut__DOT__req_meta_dst = VL_RAND_RESET_I(1);
    vlSelf->tb_secure_session_cdc__DOT__dut__DOT__req_sync_dst = VL_RAND_RESET_I(1);
    vlSelf->tb_secure_session_cdc__DOT__dut__DOT__req_seen_dst = VL_RAND_RESET_I(1);
    vlSelf->__Vdly__tb_secure_session_cdc__DOT__dut__DOT__req_toggle_src = VL_RAND_RESET_I(1);
    vlSelf->__Vtrigprevexpr___TOP__tb_secure_session_cdc__DOT__dst_clk__0 = VL_RAND_RESET_I(1);
    vlSelf->__Vtrigprevexpr___TOP__tb_secure_session_cdc__DOT__src_clk__0 = VL_RAND_RESET_I(1);
    vlSelf->__Vtrigprevexpr___TOP__tb_secure_session_cdc__DOT__src_rst_n__0 = VL_RAND_RESET_I(1);
    vlSelf->__Vtrigprevexpr___TOP__tb_secure_session_cdc__DOT__dst_rst_n__0 = VL_RAND_RESET_I(1);
    vlSelf->__Vtrigprevexpr___TOP__tb_secure_session_cdc__DOT__session_update_dst__0 = VL_RAND_RESET_I(1);
    vlSelf->__Vtrigprevexpr_h16d0f798__0 = VL_RAND_RESET_I(1);
    vlSelf->__Vtrigprevexpr___TOP__tb_secure_session_cdc__DOT__session_revoke_dst__0 = VL_RAND_RESET_I(1);
    vlSelf->__VactDidInit = 0;
}
