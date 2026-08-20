// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_cxltee_trust_control.h for the primary calling header

#include "Vtb_cxltee_trust_control__pch.h"
#include "Vtb_cxltee_trust_control___024root.h"

VL_ATTR_COLD void Vtb_cxltee_trust_control___024root___eval_static__TOP(Vtb_cxltee_trust_control___024root* vlSelf);

VL_ATTR_COLD void Vtb_cxltee_trust_control___024root___eval_static(Vtb_cxltee_trust_control___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_trust_control__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_trust_control___024root___eval_static\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    Vtb_cxltee_trust_control___024root___eval_static__TOP(vlSelf);
}

VL_ATTR_COLD void Vtb_cxltee_trust_control___024root___eval_static__TOP(Vtb_cxltee_trust_control___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_trust_control__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_trust_control___024root___eval_static__TOP\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.tb_cxltee_trust_control__DOT__clk = 0U;
    vlSelfRef.tb_cxltee_trust_control__DOT__rst_n = 0U;
}

VL_ATTR_COLD void Vtb_cxltee_trust_control___024root___eval_final(Vtb_cxltee_trust_control___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_trust_control__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_trust_control___024root___eval_final\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_cxltee_trust_control___024root___dump_triggers__stl(Vtb_cxltee_trust_control___024root* vlSelf);
#endif  // VL_DEBUG
VL_ATTR_COLD bool Vtb_cxltee_trust_control___024root___eval_phase__stl(Vtb_cxltee_trust_control___024root* vlSelf);

VL_ATTR_COLD void Vtb_cxltee_trust_control___024root___eval_settle(Vtb_cxltee_trust_control___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_trust_control__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_trust_control___024root___eval_settle\n"); );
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
            Vtb_cxltee_trust_control___024root___dump_triggers__stl(vlSelf);
#endif
            VL_FATAL_MT("hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 3, "", "Settle region did not converge.");
        }
        __VstlIterCount = ((IData)(1U) + __VstlIterCount);
        __VstlContinue = 0U;
        if (Vtb_cxltee_trust_control___024root___eval_phase__stl(vlSelf)) {
            __VstlContinue = 1U;
        }
        vlSelfRef.__VstlFirstIteration = 0U;
    }
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_cxltee_trust_control___024root___dump_triggers__stl(Vtb_cxltee_trust_control___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_trust_control__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_trust_control___024root___dump_triggers__stl\n"); );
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

VL_ATTR_COLD void Vtb_cxltee_trust_control___024root___stl_sequent__TOP__0(Vtb_cxltee_trust_control___024root* vlSelf);

VL_ATTR_COLD void Vtb_cxltee_trust_control___024root___eval_stl(Vtb_cxltee_trust_control___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_trust_control__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_trust_control___024root___eval_stl\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1ULL & vlSelfRef.__VstlTriggered.word(0U))) {
        Vtb_cxltee_trust_control___024root___stl_sequent__TOP__0(vlSelf);
    }
}

extern const VlWide<8>/*255:0*/ Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0;

VL_ATTR_COLD void Vtb_cxltee_trust_control___024root___stl_sequent__TOP__0(Vtb_cxltee_trust_control___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_trust_control__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_trust_control___024root___stl_sequent__TOP__0\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Init
    CData/*0:0*/ tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__range_match;
    tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__range_match = 0;
    VlWide<3>/*64:0*/ tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__request_end_extended;
    VL_ZERO_W(65, tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__request_end_extended);
    VlWide<3>/*95:0*/ __Vtemp_13;
    VlWide<3>/*95:0*/ __Vtemp_14;
    VlWide<3>/*95:0*/ __Vtemp_15;
    VlWide<3>/*95:0*/ __Vtemp_16;
    VlWide<3>/*95:0*/ __Vtemp_17;
    // Body
    vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__measurement_digest[0U] 
        = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__measurement_words
        [0U];
    vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__measurement_digest[1U] 
        = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__measurement_words
        [1U];
    vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__measurement_digest[2U] 
        = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__measurement_words
        [2U];
    vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__measurement_digest[3U] 
        = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__measurement_words
        [3U];
    vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__measurement_digest[4U] 
        = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__measurement_words
        [4U];
    vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__measurement_digest[5U] 
        = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__measurement_words
        [5U];
    vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__measurement_digest[6U] 
        = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__measurement_words
        [6U];
    vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__measurement_digest[7U] 
        = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__measurement_words
        [7U];
    vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__measurement_digest[8U] 
        = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__measurement_words
        [8U];
    vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__measurement_digest[9U] 
        = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__measurement_words
        [9U];
    vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__measurement_digest[0xaU] 
        = (IData)((((QData)((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__measurement_words
                                    [0xbU])) << 0x20U) 
                   | (QData)((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__measurement_words
                                     [0xaU]))));
    vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__measurement_digest[0xbU] 
        = (IData)(((((QData)((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__measurement_words
                                     [0xbU])) << 0x20U) 
                    | (QData)((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__measurement_words
                                      [0xaU]))) >> 0x20U));
    vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__attested_session_id 
        = (((QData)((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__attested_session_hi)) 
            << 0x20U) | (QData)((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__attested_session_lo)));
    if (vlSelfRef.tb_cxltee_trust_control__DOT__crypto_direction) {
        if (vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_active_valid) {
            vlSelfRef.tb_cxltee_trust_control__DOT__active_key_valid = 1U;
            vlSelfRef.tb_cxltee_trust_control__DOT__active_key_to_crypto[0U] 
                = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_active_key[0U];
            vlSelfRef.tb_cxltee_trust_control__DOT__active_key_to_crypto[1U] 
                = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_active_key[1U];
            vlSelfRef.tb_cxltee_trust_control__DOT__active_key_to_crypto[2U] 
                = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_active_key[2U];
            vlSelfRef.tb_cxltee_trust_control__DOT__active_key_to_crypto[3U] 
                = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_active_key[3U];
            vlSelfRef.tb_cxltee_trust_control__DOT__active_key_to_crypto[4U] 
                = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_active_key[4U];
            vlSelfRef.tb_cxltee_trust_control__DOT__active_key_to_crypto[5U] 
                = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_active_key[5U];
            vlSelfRef.tb_cxltee_trust_control__DOT__active_key_to_crypto[6U] 
                = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_active_key[6U];
            vlSelfRef.tb_cxltee_trust_control__DOT__active_key_to_crypto[7U] 
                = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_active_key[7U];
        } else {
            vlSelfRef.tb_cxltee_trust_control__DOT__active_key_valid = 0U;
            vlSelfRef.tb_cxltee_trust_control__DOT__active_key_to_crypto[0U] 
                = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[0U];
            vlSelfRef.tb_cxltee_trust_control__DOT__active_key_to_crypto[1U] 
                = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[1U];
            vlSelfRef.tb_cxltee_trust_control__DOT__active_key_to_crypto[2U] 
                = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[2U];
            vlSelfRef.tb_cxltee_trust_control__DOT__active_key_to_crypto[3U] 
                = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[3U];
            vlSelfRef.tb_cxltee_trust_control__DOT__active_key_to_crypto[4U] 
                = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[4U];
            vlSelfRef.tb_cxltee_trust_control__DOT__active_key_to_crypto[5U] 
                = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[5U];
            vlSelfRef.tb_cxltee_trust_control__DOT__active_key_to_crypto[6U] 
                = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[6U];
            vlSelfRef.tb_cxltee_trust_control__DOT__active_key_to_crypto[7U] 
                = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[7U];
        }
    } else if (vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_active_valid) {
        vlSelfRef.tb_cxltee_trust_control__DOT__active_key_valid = 1U;
        vlSelfRef.tb_cxltee_trust_control__DOT__active_key_to_crypto[0U] 
            = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_active_key[0U];
        vlSelfRef.tb_cxltee_trust_control__DOT__active_key_to_crypto[1U] 
            = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_active_key[1U];
        vlSelfRef.tb_cxltee_trust_control__DOT__active_key_to_crypto[2U] 
            = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_active_key[2U];
        vlSelfRef.tb_cxltee_trust_control__DOT__active_key_to_crypto[3U] 
            = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_active_key[3U];
        vlSelfRef.tb_cxltee_trust_control__DOT__active_key_to_crypto[4U] 
            = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_active_key[4U];
        vlSelfRef.tb_cxltee_trust_control__DOT__active_key_to_crypto[5U] 
            = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_active_key[5U];
        vlSelfRef.tb_cxltee_trust_control__DOT__active_key_to_crypto[6U] 
            = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_active_key[6U];
        vlSelfRef.tb_cxltee_trust_control__DOT__active_key_to_crypto[7U] 
            = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_active_key[7U];
    } else {
        vlSelfRef.tb_cxltee_trust_control__DOT__active_key_valid = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__active_key_to_crypto[0U] 
            = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[0U];
        vlSelfRef.tb_cxltee_trust_control__DOT__active_key_to_crypto[1U] 
            = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[1U];
        vlSelfRef.tb_cxltee_trust_control__DOT__active_key_to_crypto[2U] 
            = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[2U];
        vlSelfRef.tb_cxltee_trust_control__DOT__active_key_to_crypto[3U] 
            = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[3U];
        vlSelfRef.tb_cxltee_trust_control__DOT__active_key_to_crypto[4U] 
            = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[4U];
        vlSelfRef.tb_cxltee_trust_control__DOT__active_key_to_crypto[5U] 
            = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[5U];
        vlSelfRef.tb_cxltee_trust_control__DOT__active_key_to_crypto[6U] 
            = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[6U];
        vlSelfRef.tb_cxltee_trust_control__DOT__active_key_to_crypto[7U] 
            = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[7U];
    }
    vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__lock_validation_error = 0U;
    if (((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_enable) 
         & ((vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_base
             [0U] > vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_limit
             [0U]) | (0U == vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_source_mask
                      [0U])))) {
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__lock_validation_error = 1U;
    }
    if ((((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_enable) 
          >> 1U) & ((vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_base
                     [1U] > vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_limit
                     [1U]) | (0U == vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_source_mask
                              [1U])))) {
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__lock_validation_error = 1U;
    }
    if ((((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_enable) 
          >> 2U) & ((vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_base
                     [2U] > vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_limit
                     [2U]) | (0U == vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_source_mask
                              [2U])))) {
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__lock_validation_error = 1U;
    }
    if ((((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_enable) 
          >> 3U) & ((vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_base
                     [3U] > vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_limit
                     [3U]) | (0U == vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_source_mask
                              [3U])))) {
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__lock_validation_error = 1U;
    }
    vlSelfRef.tb_cxltee_trust_control__DOT__control_plane_enable 
        = ((3U == (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__policy_state)) 
           | (4U == (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__policy_state)));
    vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__fatal_security_error 
        = (((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__evidence_error) 
            | (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__external_fatal_error)) 
           | ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__iopmp_config_error) 
              | (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__key_rotation_error)));
    vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_boot_control__DOT__u_policy__DOT__persistent_preconditions 
        = ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__runtime_measurement_valid) 
           & ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__debug_policy_ok) 
              & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__iopmp_locked)));
    vlSelfRef.tb_cxltee_trust_control__DOT__keys_ready 
        = ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_active_valid) 
           & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_active_valid));
    vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT____Vcellinp__u_key_vault__install_authorized 
        = ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__attestation_authorized) 
           & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__control_plane_enable));
    vlSelfRef.tb_cxltee_trust_control__DOT__security_zeroize 
        = ((0U == (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__policy_state)) 
           | ((5U == (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__policy_state)) 
              | ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__fatal_security_error) 
                 | (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__session_revoke))));
    vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_boot_control__DOT__u_policy__DOT__run_preconditions 
        = ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_boot_control__DOT__u_policy__DOT__persistent_preconditions) 
           & ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__attestation_authorized) 
              & ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__keys_ready) 
                 & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__session_ready))));
    vlSelfRef.tb_cxltee_trust_control__DOT__bulk_data_enable 
        = ((4U == (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__policy_state)) 
           & ((~ ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__session_revoke) 
                  | (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__fatal_security_error))) 
              & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_boot_control__DOT__u_policy__DOT__run_preconditions)));
    tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__request_end_extended[0U] 
        = (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__req_address);
    tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__request_end_extended[1U] 
        = (IData)((vlSelfRef.tb_cxltee_trust_control__DOT__req_address 
                   >> 0x20U));
    tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__request_end_extended[2U] = 0U;
    if ((0U != vlSelfRef.tb_cxltee_trust_control__DOT__req_length_bytes)) {
        __Vtemp_13[0U] = (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__req_address);
        __Vtemp_13[1U] = (IData)((vlSelfRef.tb_cxltee_trust_control__DOT__req_address 
                                  >> 0x20U));
        __Vtemp_13[2U] = 0U;
        __Vtemp_14[0U] = vlSelfRef.tb_cxltee_trust_control__DOT__req_length_bytes;
        __Vtemp_14[1U] = 0U;
        __Vtemp_14[2U] = 0U;
        VL_ADD_W(3, __Vtemp_15, __Vtemp_13, __Vtemp_14);
        __Vtemp_16[0U] = 1U;
        __Vtemp_16[1U] = 0U;
        __Vtemp_16[2U] = 0U;
        VL_SUB_W(3, __Vtemp_17, __Vtemp_15, __Vtemp_16);
        tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__request_end_extended[0U] 
            = __Vtemp_17[0U];
        tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__request_end_extended[1U] 
            = __Vtemp_17[1U];
        tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__request_end_extended[2U] 
            = (1U & __Vtemp_17[2U]);
    }
    tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__range_match = 0U;
    if (((0U != vlSelfRef.tb_cxltee_trust_control__DOT__req_length_bytes) 
         & (~ tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__request_end_extended[2U]))) {
        if (((((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_enable) 
               & (vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_source_mask
                  [0U] >> (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__req_source))) 
              & (vlSelfRef.tb_cxltee_trust_control__DOT__req_address 
                 >= vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_base
                 [0U])) & ((((QData)((IData)(tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__request_end_extended[1U])) 
                             << 0x20U) | (QData)((IData)(
                                                         tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__request_end_extended[0U]))) 
                           <= vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_limit
                           [0U]))) {
            tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__range_match = 1U;
        }
        if ((((((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_enable) 
                >> 1U) & (vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_source_mask
                          [1U] >> (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__req_source))) 
              & (vlSelfRef.tb_cxltee_trust_control__DOT__req_address 
                 >= vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_base
                 [1U])) & ((((QData)((IData)(tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__request_end_extended[1U])) 
                             << 0x20U) | (QData)((IData)(
                                                         tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__request_end_extended[0U]))) 
                           <= vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_limit
                           [1U]))) {
            tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__range_match = 1U;
        }
        if ((((((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_enable) 
                >> 2U) & (vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_source_mask
                          [2U] >> (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__req_source))) 
              & (vlSelfRef.tb_cxltee_trust_control__DOT__req_address 
                 >= vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_base
                 [2U])) & ((((QData)((IData)(tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__request_end_extended[1U])) 
                             << 0x20U) | (QData)((IData)(
                                                         tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__request_end_extended[0U]))) 
                           <= vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_limit
                           [2U]))) {
            tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__range_match = 1U;
        }
        if ((((((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_enable) 
                >> 3U) & (vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_source_mask
                          [3U] >> (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__req_source))) 
              & (vlSelfRef.tb_cxltee_trust_control__DOT__req_address 
                 >= vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_base
                 [3U])) & ((((QData)((IData)(tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__request_end_extended[1U])) 
                             << 0x20U) | (QData)((IData)(
                                                         tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__request_end_extended[0U]))) 
                           <= vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_limit
                           [3U]))) {
            tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__range_match = 1U;
        }
    }
    vlSelfRef.tb_cxltee_trust_control__DOT__request_grant 
        = ((((((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__req_valid) 
               & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__iopmp_locked)) 
              & (~ (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__iopmp_config_error))) 
             & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__bulk_data_enable)) 
            & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__keys_ready)) 
           & (IData)(tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__range_match));
    vlSelfRef.tb_cxltee_trust_control__DOT__request_deny 
        = ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__req_valid) 
           & (~ (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__request_grant)));
}

VL_ATTR_COLD void Vtb_cxltee_trust_control___024root___eval_triggers__stl(Vtb_cxltee_trust_control___024root* vlSelf);

VL_ATTR_COLD bool Vtb_cxltee_trust_control___024root___eval_phase__stl(Vtb_cxltee_trust_control___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_trust_control__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_trust_control___024root___eval_phase__stl\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Init
    CData/*0:0*/ __VstlExecute;
    // Body
    Vtb_cxltee_trust_control___024root___eval_triggers__stl(vlSelf);
    __VstlExecute = vlSelfRef.__VstlTriggered.any();
    if (__VstlExecute) {
        Vtb_cxltee_trust_control___024root___eval_stl(vlSelf);
    }
    return (__VstlExecute);
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_cxltee_trust_control___024root___dump_triggers__act(Vtb_cxltee_trust_control___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_trust_control__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_trust_control___024root___dump_triggers__act\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1U & (~ vlSelfRef.__VactTriggered.any()))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelfRef.__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 0 is active: @(posedge tb_cxltee_trust_control.clk or negedge tb_cxltee_trust_control.rst_n)\n");
    }
    if ((2ULL & vlSelfRef.__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 1 is active: @([true] __VdlySched.awaitingCurrentTime())\n");
    }
    if ((4ULL & vlSelfRef.__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 2 is active: @(negedge tb_cxltee_trust_control.clk)\n");
    }
}
#endif  // VL_DEBUG

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_cxltee_trust_control___024root___dump_triggers__nba(Vtb_cxltee_trust_control___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_trust_control__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_trust_control___024root___dump_triggers__nba\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1U & (~ vlSelfRef.__VnbaTriggered.any()))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 0 is active: @(posedge tb_cxltee_trust_control.clk or negedge tb_cxltee_trust_control.rst_n)\n");
    }
    if ((2ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 1 is active: @([true] __VdlySched.awaitingCurrentTime())\n");
    }
    if ((4ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 2 is active: @(negedge tb_cxltee_trust_control.clk)\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD void Vtb_cxltee_trust_control___024root___ctor_var_reset(Vtb_cxltee_trust_control___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_trust_control__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_trust_control___024root___ctor_var_reset\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelf->tb_cxltee_trust_control__DOT__clk = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_trust_control__DOT__rst_n = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_trust_control__DOT__boot_wr_en = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_trust_control__DOT__boot_addr = VL_RAND_RESET_I(8);
    vlSelf->tb_cxltee_trust_control__DOT__boot_wdata = VL_RAND_RESET_I(32);
    vlSelf->tb_cxltee_trust_control__DOT__trust_wr_en = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_trust_control__DOT__trust_addr = VL_RAND_RESET_I(12);
    vlSelf->tb_cxltee_trust_control__DOT__trust_wdata = VL_RAND_RESET_I(32);
    vlSelf->tb_cxltee_trust_control__DOT__current_session_id = VL_RAND_RESET_Q(64);
    vlSelf->tb_cxltee_trust_control__DOT__session_ready = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_trust_control__DOT__session_revoke = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_trust_control__DOT__external_fatal_error = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_trust_control__DOT__crypto_direction = VL_RAND_RESET_I(1);
    VL_RAND_RESET_W(256, vlSelf->tb_cxltee_trust_control__DOT__active_key_to_crypto);
    vlSelf->tb_cxltee_trust_control__DOT__active_key_valid = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_trust_control__DOT__req_valid = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_trust_control__DOT__req_source = VL_RAND_RESET_I(4);
    vlSelf->tb_cxltee_trust_control__DOT__req_address = VL_RAND_RESET_Q(64);
    vlSelf->tb_cxltee_trust_control__DOT__req_length_bytes = VL_RAND_RESET_I(32);
    vlSelf->tb_cxltee_trust_control__DOT__request_grant = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_trust_control__DOT__request_deny = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_trust_control__DOT__policy_state = VL_RAND_RESET_I(3);
    vlSelf->tb_cxltee_trust_control__DOT__control_plane_enable = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_trust_control__DOT__bulk_data_enable = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_trust_control__DOT__security_zeroize = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_trust_control__DOT__iopmp_locked = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_trust_control__DOT__keys_ready = VL_RAND_RESET_I(1);
    VL_RAND_RESET_W(384, vlSelf->tb_cxltee_trust_control__DOT__runtime_measurement_digest);
    vlSelf->tb_cxltee_trust_control__DOT__runtime_security_version = VL_RAND_RESET_I(32);
    vlSelf->tb_cxltee_trust_control__DOT__authorized_session_id = VL_RAND_RESET_Q(64);
    vlSelf->tb_cxltee_trust_control__DOT__dut__DOT__measurement_commit = VL_RAND_RESET_I(1);
    VL_RAND_RESET_W(384, vlSelf->tb_cxltee_trust_control__DOT__dut__DOT__measurement_digest);
    vlSelf->tb_cxltee_trust_control__DOT__dut__DOT__security_version = VL_RAND_RESET_I(32);
    vlSelf->tb_cxltee_trust_control__DOT__dut__DOT__debug_commit = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_trust_control__DOT__dut__DOT__debug_allow = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_trust_control__DOT__dut__DOT__attestation_commit = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_trust_control__DOT__dut__DOT__attestation_allow = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_trust_control__DOT__dut__DOT__attested_session_id = VL_RAND_RESET_Q(64);
    vlSelf->tb_cxltee_trust_control__DOT__dut__DOT__runtime_measurement_valid = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_trust_control__DOT__dut__DOT__debug_policy_ok = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_trust_control__DOT__dut__DOT__attestation_authorized = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_trust_control__DOT__dut__DOT__evidence_error = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_trust_control__DOT__dut__DOT__iopmp_cfg_write = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_trust_control__DOT__dut__DOT__iopmp_cfg_entry_enable = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_trust_control__DOT__dut__DOT__iopmp_cfg_lock = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_trust_control__DOT__dut__DOT__iopmp_cfg_index = VL_RAND_RESET_I(2);
    vlSelf->tb_cxltee_trust_control__DOT__dut__DOT__iopmp_cfg_source_mask = VL_RAND_RESET_I(16);
    vlSelf->tb_cxltee_trust_control__DOT__dut__DOT__key_install_valid = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_trust_control__DOT__dut__DOT__key_install_direction = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_trust_control__DOT__dut__DOT__key_install_next = VL_RAND_RESET_I(1);
    VL_RAND_RESET_W(256, vlSelf->tb_cxltee_trust_control__DOT__dut__DOT__key_install_data);
    vlSelf->tb_cxltee_trust_control__DOT__dut__DOT__key_rotate_valid = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_trust_control__DOT__dut__DOT__key_rotate_direction = VL_RAND_RESET_I(1);
    for (int __Vi0 = 0; __Vi0 < 12; ++__Vi0) {
        vlSelf->tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__measurement_words[__Vi0] = VL_RAND_RESET_I(32);
    }
    for (int __Vi0 = 0; __Vi0 < 8; ++__Vi0) {
        vlSelf->tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words[__Vi0] = VL_RAND_RESET_I(32);
    }
    vlSelf->tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__attested_session_lo = VL_RAND_RESET_I(32);
    vlSelf->tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__attested_session_hi = VL_RAND_RESET_I(32);
    vlSelf->tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__iopmp_base_lo = VL_RAND_RESET_I(32);
    vlSelf->tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__iopmp_base_hi = VL_RAND_RESET_I(32);
    vlSelf->tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__iopmp_limit_lo = VL_RAND_RESET_I(32);
    vlSelf->tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__iopmp_limit_hi = VL_RAND_RESET_I(32);
    vlSelf->tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT____Vlvbound_h47dda98b__0 = VL_RAND_RESET_I(32);
    vlSelf->tb_cxltee_trust_control__DOT__dut__DOT__u_evidence__DOT__measurement_locked = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_trust_control__DOT__dut__DOT__u_evidence__DOT__debug_locked = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__iopmp_config_error = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__key_rotation_error = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__fatal_security_error = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT____Vcellinp__u_key_vault__install_authorized = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_boot_control__DOT__cmd_valid = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_boot_control__DOT__cmd = VL_RAND_RESET_I(8);
    vlSelf->tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_boot_control__DOT__u_policy__DOT__persistent_preconditions = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_boot_control__DOT__u_policy__DOT__run_preconditions = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_enable = VL_RAND_RESET_I(4);
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        vlSelf->tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_base[__Vi0] = VL_RAND_RESET_Q(64);
    }
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        vlSelf->tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_limit[__Vi0] = VL_RAND_RESET_Q(64);
    }
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        vlSelf->tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_source_mask[__Vi0] = VL_RAND_RESET_I(16);
    }
    vlSelf->tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__lock_validation_error = VL_RAND_RESET_I(1);
    VL_RAND_RESET_W(256, vlSelf->tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_active_key);
    VL_RAND_RESET_W(256, vlSelf->tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key);
    VL_RAND_RESET_W(256, vlSelf->tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_active_key);
    VL_RAND_RESET_W(256, vlSelf->tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key);
    vlSelf->tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_active_valid = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_valid = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_active_valid = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_valid = VL_RAND_RESET_I(1);
    vlSelf->__VdlyVal__tb_cxltee_trust_control__DOT__clk__v0 = VL_RAND_RESET_I(1);
    vlSelf->__VdlySet__tb_cxltee_trust_control__DOT__clk__v0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__tb_cxltee_trust_control__DOT__clk__0 = VL_RAND_RESET_I(1);
    vlSelf->__Vtrigprevexpr___TOP__tb_cxltee_trust_control__DOT__rst_n__0 = VL_RAND_RESET_I(1);
}
