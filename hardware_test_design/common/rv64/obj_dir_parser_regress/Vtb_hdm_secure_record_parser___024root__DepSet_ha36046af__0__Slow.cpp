// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_hdm_secure_record_parser.h for the primary calling header

#include "Vtb_hdm_secure_record_parser__pch.h"
#include "Vtb_hdm_secure_record_parser___024root.h"

VL_ATTR_COLD void Vtb_hdm_secure_record_parser___024root___eval_static__TOP(Vtb_hdm_secure_record_parser___024root* vlSelf);

VL_ATTR_COLD void Vtb_hdm_secure_record_parser___024root___eval_static(Vtb_hdm_secure_record_parser___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_secure_record_parser__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_secure_record_parser___024root___eval_static\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    Vtb_hdm_secure_record_parser___024root___eval_static__TOP(vlSelf);
}

VL_ATTR_COLD void Vtb_hdm_secure_record_parser___024root___eval_static__TOP(Vtb_hdm_secure_record_parser___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_secure_record_parser__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_secure_record_parser___024root___eval_static__TOP\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.tb_hdm_secure_record_parser__DOT__clk = 0U;
    vlSelfRef.tb_hdm_secure_record_parser__DOT__rst_n = 0U;
    vlSelfRef.tb_hdm_secure_record_parser__DOT__errors = 0U;
    vlSelfRef.tb_hdm_secure_record_parser__DOT__cipher_beats = 0U;
}

VL_ATTR_COLD void Vtb_hdm_secure_record_parser___024root___eval_final(Vtb_hdm_secure_record_parser___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_secure_record_parser__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_secure_record_parser___024root___eval_final\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_hdm_secure_record_parser___024root___dump_triggers__stl(Vtb_hdm_secure_record_parser___024root* vlSelf);
#endif  // VL_DEBUG
VL_ATTR_COLD bool Vtb_hdm_secure_record_parser___024root___eval_phase__stl(Vtb_hdm_secure_record_parser___024root* vlSelf);

VL_ATTR_COLD void Vtb_hdm_secure_record_parser___024root___eval_settle(Vtb_hdm_secure_record_parser___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_secure_record_parser__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_secure_record_parser___024root___eval_settle\n"); );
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
            Vtb_hdm_secure_record_parser___024root___dump_triggers__stl(vlSelf);
#endif
            VL_FATAL_MT("tb/tb_hdm_secure_record_parser.sv", 3, "", "Settle region did not converge.");
        }
        __VstlIterCount = ((IData)(1U) + __VstlIterCount);
        __VstlContinue = 0U;
        if (Vtb_hdm_secure_record_parser___024root___eval_phase__stl(vlSelf)) {
            __VstlContinue = 1U;
        }
        vlSelfRef.__VstlFirstIteration = 0U;
    }
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_hdm_secure_record_parser___024root___dump_triggers__stl(Vtb_hdm_secure_record_parser___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_secure_record_parser__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_secure_record_parser___024root___dump_triggers__stl\n"); );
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

VL_ATTR_COLD void Vtb_hdm_secure_record_parser___024root___stl_sequent__TOP__0(Vtb_hdm_secure_record_parser___024root* vlSelf);

VL_ATTR_COLD void Vtb_hdm_secure_record_parser___024root___eval_stl(Vtb_hdm_secure_record_parser___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_secure_record_parser__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_secure_record_parser___024root___eval_stl\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1ULL & vlSelfRef.__VstlTriggered.word(0U))) {
        Vtb_hdm_secure_record_parser___024root___stl_sequent__TOP__0(vlSelf);
    }
}

VL_ATTR_COLD void Vtb_hdm_secure_record_parser___024root___stl_sequent__TOP__0(Vtb_hdm_secure_record_parser___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_secure_record_parser__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_secure_record_parser___024root___stl_sequent__TOP__0\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__header_fields_valid 
        = ((0x43584c54U == (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__header_word
                                   [0U])) & ((1U == 
                                              (0xffU 
                                               & (IData)(
                                                         (vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__header_word
                                                          [0U] 
                                                          >> 0x20U)))) 
                                             & ((8U 
                                                 == 
                                                 (0xffU 
                                                  & (IData)(
                                                            (vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__header_word
                                                             [0U] 
                                                             >> 0x28U)))) 
                                                & ((0U 
                                                    == 
                                                    (0xffffU 
                                                     & (IData)(
                                                               (vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__header_word
                                                                [0U] 
                                                                >> 0x30U)))) 
                                                   & ((0U 
                                                       == 
                                                       (0x7fffU 
                                                        & (IData)(
                                                                  (vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__header_word
                                                                   [2U] 
                                                                   >> 0x31U)))) 
                                                      & ((0U 
                                                          == (IData)(
                                                                     (vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__header_word
                                                                      [4U] 
                                                                      >> 0x20U))) 
                                                         & (0U 
                                                            == (IData)(
                                                                       (vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__header_word
                                                                        [6U] 
                                                                        >> 0x20U)))))))));
    vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__length_valid 
        = ((0U != (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__header_word
                          [4U])) & ((0x40U >= (IData)(
                                                      vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__header_word
                                                      [4U])) 
                                    & (0U == (0x3fU 
                                              & (IData)(
                                                        vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__header_word
                                                        [4U])))));
    vlSelfRef.tb_hdm_secure_record_parser__DOT__cipher_valid 
        = ((2U == (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__state)) 
           & (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid));
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_ready 
        = ((0U == (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__state)) 
           | (((2U == (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__state)) 
               & (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__cipher_ready)) 
              | ((3U == (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__state)) 
                 | (4U == (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__state)))));
    vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__record_fire 
        = ((1U == (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__state)) 
           & (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__record_ready));
    vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__tag_fire 
        = ((5U == (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__state)) 
           & (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__tag_ready));
    vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__in_fire 
        = ((IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid) 
           & ((0U == (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__state)) 
              | (((2U == (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__state)) 
                  & (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__cipher_ready)) 
                 | ((3U == (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__state)) 
                    | (4U == (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__state))))));
}

VL_ATTR_COLD void Vtb_hdm_secure_record_parser___024root___eval_triggers__stl(Vtb_hdm_secure_record_parser___024root* vlSelf);

VL_ATTR_COLD bool Vtb_hdm_secure_record_parser___024root___eval_phase__stl(Vtb_hdm_secure_record_parser___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_secure_record_parser__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_secure_record_parser___024root___eval_phase__stl\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Init
    CData/*0:0*/ __VstlExecute;
    // Body
    Vtb_hdm_secure_record_parser___024root___eval_triggers__stl(vlSelf);
    __VstlExecute = vlSelfRef.__VstlTriggered.any();
    if (__VstlExecute) {
        Vtb_hdm_secure_record_parser___024root___eval_stl(vlSelf);
    }
    return (__VstlExecute);
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_hdm_secure_record_parser___024root___dump_triggers__act(Vtb_hdm_secure_record_parser___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_secure_record_parser__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_secure_record_parser___024root___dump_triggers__act\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1U & (~ vlSelfRef.__VactTriggered.any()))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelfRef.__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 0 is active: @(posedge tb_hdm_secure_record_parser.clk)\n");
    }
    if ((2ULL & vlSelfRef.__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 1 is active: @(posedge tb_hdm_secure_record_parser.clk or negedge tb_hdm_secure_record_parser.rst_n)\n");
    }
    if ((4ULL & vlSelfRef.__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 2 is active: @(negedge tb_hdm_secure_record_parser.clk)\n");
    }
    if ((8ULL & vlSelfRef.__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 3 is active: @([true] __VdlySched.awaitingCurrentTime())\n");
    }
}
#endif  // VL_DEBUG

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_hdm_secure_record_parser___024root___dump_triggers__nba(Vtb_hdm_secure_record_parser___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_secure_record_parser__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_secure_record_parser___024root___dump_triggers__nba\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1U & (~ vlSelfRef.__VnbaTriggered.any()))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 0 is active: @(posedge tb_hdm_secure_record_parser.clk)\n");
    }
    if ((2ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 1 is active: @(posedge tb_hdm_secure_record_parser.clk or negedge tb_hdm_secure_record_parser.rst_n)\n");
    }
    if ((4ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 2 is active: @(negedge tb_hdm_secure_record_parser.clk)\n");
    }
    if ((8ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 3 is active: @([true] __VdlySched.awaitingCurrentTime())\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD void Vtb_hdm_secure_record_parser___024root___ctor_var_reset(Vtb_hdm_secure_record_parser___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_secure_record_parser__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_secure_record_parser___024root___ctor_var_reset\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelf->tb_hdm_secure_record_parser__DOT__clk = VL_RAND_RESET_I(1);
    vlSelf->tb_hdm_secure_record_parser__DOT__rst_n = VL_RAND_RESET_I(1);
    vlSelf->tb_hdm_secure_record_parser__DOT__clear_error = VL_RAND_RESET_I(1);
    vlSelf->tb_hdm_secure_record_parser__DOT__in_valid = VL_RAND_RESET_I(1);
    vlSelf->tb_hdm_secure_record_parser__DOT__in_ready = VL_RAND_RESET_I(1);
    vlSelf->tb_hdm_secure_record_parser__DOT__in_data = VL_RAND_RESET_Q(64);
    vlSelf->tb_hdm_secure_record_parser__DOT__record_ready = VL_RAND_RESET_I(1);
    vlSelf->tb_hdm_secure_record_parser__DOT__cipher_valid = VL_RAND_RESET_I(1);
    vlSelf->tb_hdm_secure_record_parser__DOT__cipher_ready = VL_RAND_RESET_I(1);
    vlSelf->tb_hdm_secure_record_parser__DOT__tag_ready = VL_RAND_RESET_I(1);
    vlSelf->tb_hdm_secure_record_parser__DOT__error_status = VL_RAND_RESET_I(8);
    vlSelf->tb_hdm_secure_record_parser__DOT__errors = 0;
    vlSelf->tb_hdm_secure_record_parser__DOT__cipher_beats = 0;
    for (int __Vi0 = 0; __Vi0 < 8; ++__Vi0) {
        vlSelf->tb_hdm_secure_record_parser__DOT__captured_cipher[__Vi0] = VL_RAND_RESET_Q(64);
    }
    for (int __Vi0 = 0; __Vi0 < 8; ++__Vi0) {
        vlSelf->tb_hdm_secure_record_parser__DOT__captured_last[__Vi0] = VL_RAND_RESET_I(1);
    }
    vlSelf->tb_hdm_secure_record_parser__DOT__dut__DOT__state = VL_RAND_RESET_I(3);
    vlSelf->tb_hdm_secure_record_parser__DOT__dut__DOT__header_index = VL_RAND_RESET_I(3);
    for (int __Vi0 = 0; __Vi0 < 8; ++__Vi0) {
        vlSelf->tb_hdm_secure_record_parser__DOT__dut__DOT__header_word[__Vi0] = VL_RAND_RESET_Q(64);
    }
    vlSelf->tb_hdm_secure_record_parser__DOT__dut__DOT__cipher_words_remaining = VL_RAND_RESET_I(16);
    VL_RAND_RESET_W(128, vlSelf->tb_hdm_secure_record_parser__DOT__dut__DOT__captured_tag);
    vlSelf->tb_hdm_secure_record_parser__DOT__dut__DOT__in_fire = VL_RAND_RESET_I(1);
    vlSelf->tb_hdm_secure_record_parser__DOT__dut__DOT__record_fire = VL_RAND_RESET_I(1);
    vlSelf->tb_hdm_secure_record_parser__DOT__dut__DOT__tag_fire = VL_RAND_RESET_I(1);
    vlSelf->tb_hdm_secure_record_parser__DOT__dut__DOT__header_fields_valid = VL_RAND_RESET_I(1);
    vlSelf->tb_hdm_secure_record_parser__DOT__dut__DOT__length_valid = VL_RAND_RESET_I(1);
    vlSelf->__Vtrigprevexpr___TOP__tb_hdm_secure_record_parser__DOT__clk__0 = VL_RAND_RESET_I(1);
    vlSelf->__Vtrigprevexpr___TOP__tb_hdm_secure_record_parser__DOT__rst_n__0 = VL_RAND_RESET_I(1);
}
