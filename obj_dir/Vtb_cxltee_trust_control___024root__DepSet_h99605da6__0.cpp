// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_cxltee_trust_control.h for the primary calling header

#include "Vtb_cxltee_trust_control__pch.h"
#include "Vtb_cxltee_trust_control___024root.h"

VlCoroutine Vtb_cxltee_trust_control___024root___eval_initial__TOP__Vtiming__0(Vtb_cxltee_trust_control___024root* vlSelf);
VlCoroutine Vtb_cxltee_trust_control___024root___eval_initial__TOP__Vtiming__1(Vtb_cxltee_trust_control___024root* vlSelf);

void Vtb_cxltee_trust_control___024root___eval_initial(Vtb_cxltee_trust_control___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_trust_control__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_trust_control___024root___eval_initial\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    Vtb_cxltee_trust_control___024root___eval_initial__TOP__Vtiming__0(vlSelf);
    Vtb_cxltee_trust_control___024root___eval_initial__TOP__Vtiming__1(vlSelf);
    vlSelfRef.__Vtrigprevexpr___TOP__tb_cxltee_trust_control__DOT__clk__0 
        = vlSelfRef.tb_cxltee_trust_control__DOT__clk;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_cxltee_trust_control__DOT__rst_n__0 
        = vlSelfRef.tb_cxltee_trust_control__DOT__rst_n;
}

VL_INLINE_OPT VlCoroutine Vtb_cxltee_trust_control___024root___eval_initial__TOP__Vtiming__1(Vtb_cxltee_trust_control___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_trust_control__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_trust_control___024root___eval_initial__TOP__Vtiming__1\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    while (1U) {
        co_await vlSelfRef.__VdlySched.delay(0x1388ULL, 
                                             nullptr, 
                                             "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                             5);
        vlSelfRef.__VdlyVal__tb_cxltee_trust_control__DOT__clk__v0 
            = (1U & (~ (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__clk)));
        vlSelfRef.__VdlySet__tb_cxltee_trust_control__DOT__clk__v0 = 1U;
    }
}

void Vtb_cxltee_trust_control___024root___act_comb__TOP__0(Vtb_cxltee_trust_control___024root* vlSelf);

void Vtb_cxltee_trust_control___024root___eval_act(Vtb_cxltee_trust_control___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_trust_control__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_trust_control___024root___eval_act\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((6ULL & vlSelfRef.__VactTriggered.word(0U))) {
        Vtb_cxltee_trust_control___024root___act_comb__TOP__0(vlSelf);
    }
}

extern const VlWide<8>/*255:0*/ Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0;

VL_INLINE_OPT void Vtb_cxltee_trust_control___024root___act_comb__TOP__0(Vtb_cxltee_trust_control___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_trust_control__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_trust_control___024root___act_comb__TOP__0\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Init
    CData/*0:0*/ tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__range_match;
    tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__range_match = 0;
    VlWide<3>/*64:0*/ tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__request_end_extended;
    VL_ZERO_W(65, tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__request_end_extended);
    VlWide<3>/*95:0*/ __Vtemp_4;
    VlWide<3>/*95:0*/ __Vtemp_5;
    VlWide<3>/*95:0*/ __Vtemp_6;
    VlWide<3>/*95:0*/ __Vtemp_7;
    VlWide<3>/*95:0*/ __Vtemp_8;
    // Body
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
    vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_boot_control__DOT__u_policy__DOT__run_preconditions 
        = ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_boot_control__DOT__u_policy__DOT__persistent_preconditions) 
           & ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__attestation_authorized) 
              & ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__keys_ready) 
                 & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__session_ready))));
    vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__fatal_security_error 
        = (((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__evidence_error) 
            | (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__external_fatal_error)) 
           | ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__iopmp_config_error) 
              | (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__key_rotation_error)));
    vlSelfRef.tb_cxltee_trust_control__DOT__security_zeroize 
        = ((0U == (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__policy_state)) 
           | ((5U == (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__policy_state)) 
              | ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__fatal_security_error) 
                 | (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__session_revoke))));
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
        __Vtemp_4[0U] = (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__req_address);
        __Vtemp_4[1U] = (IData)((vlSelfRef.tb_cxltee_trust_control__DOT__req_address 
                                 >> 0x20U));
        __Vtemp_4[2U] = 0U;
        __Vtemp_5[0U] = vlSelfRef.tb_cxltee_trust_control__DOT__req_length_bytes;
        __Vtemp_5[1U] = 0U;
        __Vtemp_5[2U] = 0U;
        VL_ADD_W(3, __Vtemp_6, __Vtemp_4, __Vtemp_5);
        __Vtemp_7[0U] = 1U;
        __Vtemp_7[1U] = 0U;
        __Vtemp_7[2U] = 0U;
        VL_SUB_W(3, __Vtemp_8, __Vtemp_6, __Vtemp_7);
        tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__request_end_extended[0U] 
            = __Vtemp_8[0U];
        tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__request_end_extended[1U] 
            = __Vtemp_8[1U];
        tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__request_end_extended[2U] 
            = (1U & __Vtemp_8[2U]);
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

void Vtb_cxltee_trust_control___024root___nba_sequent__TOP__0(Vtb_cxltee_trust_control___024root* vlSelf);
void Vtb_cxltee_trust_control___024root___nba_sequent__TOP__1(Vtb_cxltee_trust_control___024root* vlSelf);
void Vtb_cxltee_trust_control___024root___nba_comb__TOP__0(Vtb_cxltee_trust_control___024root* vlSelf);

void Vtb_cxltee_trust_control___024root___eval_nba(Vtb_cxltee_trust_control___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_trust_control__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_trust_control___024root___eval_nba\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        Vtb_cxltee_trust_control___024root___nba_sequent__TOP__0(vlSelf);
    }
    if ((2ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        Vtb_cxltee_trust_control___024root___nba_sequent__TOP__1(vlSelf);
    }
    if ((7ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        Vtb_cxltee_trust_control___024root___nba_comb__TOP__0(vlSelf);
    }
}

extern const VlWide<12>/*383:0*/ Vtb_cxltee_trust_control__ConstPool__CONST_h997e551f_0;

VL_INLINE_OPT void Vtb_cxltee_trust_control___024root___nba_sequent__TOP__0(Vtb_cxltee_trust_control___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_trust_control__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_trust_control___024root___nba_sequent__TOP__0\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Init
    IData/*31:0*/ __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v0;
    __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v0 = 0;
    CData/*2:0*/ __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v0;
    __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v0 = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v1;
    __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v1 = 0;
    CData/*2:0*/ __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v1;
    __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v1 = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v2;
    __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v2 = 0;
    CData/*2:0*/ __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v2;
    __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v2 = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v3;
    __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v3 = 0;
    CData/*2:0*/ __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v3;
    __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v3 = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v4;
    __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v4 = 0;
    CData/*2:0*/ __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v4;
    __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v4 = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v5;
    __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v5 = 0;
    CData/*2:0*/ __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v5;
    __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v5 = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v6;
    __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v6 = 0;
    CData/*2:0*/ __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v6;
    __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v6 = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v7;
    __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v7 = 0;
    CData/*2:0*/ __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v7;
    __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v7 = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v8;
    __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v8 = 0;
    CData/*2:0*/ __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v8;
    __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v8 = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v9;
    __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v9 = 0;
    CData/*2:0*/ __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v9;
    __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v9 = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v18;
    __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v18 = 0;
    CData/*2:0*/ __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v18;
    __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v18 = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v19;
    __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v19 = 0;
    CData/*2:0*/ __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v19;
    __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v19 = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v20;
    __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v20 = 0;
    CData/*2:0*/ __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v20;
    __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v20 = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v21;
    __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v21 = 0;
    CData/*2:0*/ __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v21;
    __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v21 = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v22;
    __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v22 = 0;
    CData/*2:0*/ __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v22;
    __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v22 = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v23;
    __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v23 = 0;
    CData/*2:0*/ __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v23;
    __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v23 = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v24;
    __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v24 = 0;
    CData/*2:0*/ __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v24;
    __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v24 = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v25;
    __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v25 = 0;
    CData/*2:0*/ __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v25;
    __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v25 = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v26;
    __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v26 = 0;
    CData/*2:0*/ __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v26;
    __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v26 = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v27;
    __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v27 = 0;
    CData/*2:0*/ __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v27;
    __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v27 = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v28;
    __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v28 = 0;
    CData/*2:0*/ __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v28;
    __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v28 = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v29;
    __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v29 = 0;
    CData/*2:0*/ __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v29;
    __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v29 = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v30;
    __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v30 = 0;
    CData/*2:0*/ __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v30;
    __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v30 = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v31;
    __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v31 = 0;
    CData/*2:0*/ __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v31;
    __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v31 = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v32;
    __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v32 = 0;
    CData/*2:0*/ __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v32;
    __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v32 = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v33;
    __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v33 = 0;
    CData/*2:0*/ __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v33;
    __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v33 = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v34;
    __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v34 = 0;
    CData/*2:0*/ __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v34;
    __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v34 = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v35;
    __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v35 = 0;
    CData/*2:0*/ __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v35;
    __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v35 = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v36;
    __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v36 = 0;
    CData/*2:0*/ __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v36;
    __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v36 = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v37;
    __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v37 = 0;
    CData/*2:0*/ __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v37;
    __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v37 = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v38;
    __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v38 = 0;
    CData/*2:0*/ __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v38;
    __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v38 = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v39;
    __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v39 = 0;
    CData/*2:0*/ __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v39;
    __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v39 = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v40;
    __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v40 = 0;
    CData/*2:0*/ __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v40;
    __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v40 = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v41;
    __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v41 = 0;
    CData/*2:0*/ __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v41;
    __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v41 = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v42;
    __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v42 = 0;
    CData/*2:0*/ __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v42;
    __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v42 = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v43;
    __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v43 = 0;
    CData/*2:0*/ __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v43;
    __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v43 = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v44;
    __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v44 = 0;
    CData/*2:0*/ __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v44;
    __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v44 = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v45;
    __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v45 = 0;
    CData/*2:0*/ __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v45;
    __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v45 = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v46;
    __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v46 = 0;
    CData/*2:0*/ __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v46;
    __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v46 = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v47;
    __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v47 = 0;
    CData/*2:0*/ __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v47;
    __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v47 = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v48;
    __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v48 = 0;
    CData/*2:0*/ __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v48;
    __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v48 = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v49;
    __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v49 = 0;
    CData/*2:0*/ __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v49;
    __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v49 = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v50;
    __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v50 = 0;
    CData/*2:0*/ __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v50;
    __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v50 = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v51;
    __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v51 = 0;
    CData/*2:0*/ __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v51;
    __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v51 = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v52;
    __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v52 = 0;
    CData/*2:0*/ __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v52;
    __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v52 = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v53;
    __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v53 = 0;
    CData/*2:0*/ __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v53;
    __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v53 = 0;
    IData/*31:0*/ __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__measurement_words__v0;
    __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__measurement_words__v0 = 0;
    CData/*3:0*/ __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__measurement_words__v0;
    __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__measurement_words__v0 = 0;
    CData/*2:0*/ __Vdly__tb_cxltee_trust_control__DOT__policy_state;
    __Vdly__tb_cxltee_trust_control__DOT__policy_state = 0;
    QData/*63:0*/ __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_base__v0;
    __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_base__v0 = 0;
    CData/*1:0*/ __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_base__v0;
    __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_base__v0 = 0;
    QData/*63:0*/ __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_limit__v0;
    __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_limit__v0 = 0;
    CData/*1:0*/ __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_limit__v0;
    __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_limit__v0 = 0;
    SData/*15:0*/ __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_source_mask__v0;
    __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_source_mask__v0 = 0;
    CData/*1:0*/ __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_source_mask__v0;
    __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_source_mask__v0 = 0;
    VlWide<8>/*255:0*/ __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key;
    VL_ZERO_W(256, __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key);
    VlWide<8>/*255:0*/ __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key;
    VL_ZERO_W(256, __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key);
    CData/*0:0*/ __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_valid;
    __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_valid = 0;
    CData/*0:0*/ __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_valid;
    __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_valid = 0;
    CData/*0:0*/ __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v0;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v0 = 0;
    CData/*0:0*/ __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v1;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v1 = 0;
    CData/*0:0*/ __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v2;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v2 = 0;
    CData/*0:0*/ __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v3;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v3 = 0;
    CData/*0:0*/ __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v4;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v4 = 0;
    CData/*0:0*/ __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v5;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v5 = 0;
    CData/*0:0*/ __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v6;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v6 = 0;
    CData/*0:0*/ __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v7;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v7 = 0;
    CData/*0:0*/ __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v8;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v8 = 0;
    CData/*0:0*/ __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v9;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v9 = 0;
    CData/*0:0*/ __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v10;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v10 = 0;
    CData/*0:0*/ __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v18;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v18 = 0;
    CData/*0:0*/ __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v19;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v19 = 0;
    CData/*0:0*/ __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v20;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v20 = 0;
    CData/*0:0*/ __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v21;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v21 = 0;
    CData/*0:0*/ __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v22;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v22 = 0;
    CData/*0:0*/ __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v23;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v23 = 0;
    CData/*0:0*/ __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v24;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v24 = 0;
    CData/*0:0*/ __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v25;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v25 = 0;
    CData/*0:0*/ __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v26;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v26 = 0;
    CData/*0:0*/ __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v27;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v27 = 0;
    CData/*0:0*/ __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v28;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v28 = 0;
    CData/*0:0*/ __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v29;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v29 = 0;
    CData/*0:0*/ __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v30;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v30 = 0;
    CData/*0:0*/ __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v31;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v31 = 0;
    CData/*0:0*/ __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v32;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v32 = 0;
    CData/*0:0*/ __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v33;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v33 = 0;
    CData/*0:0*/ __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v34;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v34 = 0;
    CData/*0:0*/ __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v35;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v35 = 0;
    CData/*0:0*/ __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v36;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v36 = 0;
    CData/*0:0*/ __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v37;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v37 = 0;
    CData/*0:0*/ __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v38;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v38 = 0;
    CData/*0:0*/ __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v39;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v39 = 0;
    CData/*0:0*/ __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v40;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v40 = 0;
    CData/*0:0*/ __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v41;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v41 = 0;
    CData/*0:0*/ __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v42;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v42 = 0;
    CData/*0:0*/ __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v43;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v43 = 0;
    CData/*0:0*/ __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v44;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v44 = 0;
    CData/*0:0*/ __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v45;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v45 = 0;
    CData/*0:0*/ __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v46;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v46 = 0;
    CData/*0:0*/ __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v47;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v47 = 0;
    CData/*0:0*/ __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v48;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v48 = 0;
    CData/*0:0*/ __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v49;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v49 = 0;
    CData/*0:0*/ __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v50;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v50 = 0;
    CData/*0:0*/ __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v51;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v51 = 0;
    CData/*0:0*/ __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v52;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v52 = 0;
    CData/*0:0*/ __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v53;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v53 = 0;
    CData/*0:0*/ __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v54;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v54 = 0;
    CData/*0:0*/ __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__measurement_words__v0;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__measurement_words__v0 = 0;
    CData/*0:0*/ __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__measurement_words__v1;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__measurement_words__v1 = 0;
    CData/*0:0*/ __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_base__v0;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_base__v0 = 0;
    CData/*0:0*/ __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_base__v1;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_base__v1 = 0;
    // Body
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__measurement_words__v0 = 0U;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__measurement_words__v1 = 0U;
    __Vdly__tb_cxltee_trust_control__DOT__policy_state 
        = vlSelfRef.tb_cxltee_trust_control__DOT__policy_state;
    __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_valid 
        = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_valid;
    __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_valid 
        = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_valid;
    __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[0U] 
        = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[0U];
    __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[1U] 
        = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[1U];
    __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[2U] 
        = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[2U];
    __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[3U] 
        = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[3U];
    __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[4U] 
        = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[4U];
    __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[5U] 
        = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[5U];
    __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[6U] 
        = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[6U];
    __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[7U] 
        = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[7U];
    __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[0U] 
        = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[0U];
    __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[1U] 
        = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[1U];
    __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[2U] 
        = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[2U];
    __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[3U] 
        = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[3U];
    __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[4U] 
        = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[4U];
    __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[5U] 
        = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[5U];
    __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[6U] 
        = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[6U];
    __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[7U] 
        = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[7U];
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_base__v0 = 0U;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_base__v1 = 0U;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v0 = 0U;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v1 = 0U;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v2 = 0U;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v3 = 0U;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v4 = 0U;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v5 = 0U;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v6 = 0U;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v7 = 0U;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v8 = 0U;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v9 = 0U;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v10 = 0U;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v18 = 0U;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v19 = 0U;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v20 = 0U;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v21 = 0U;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v22 = 0U;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v23 = 0U;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v24 = 0U;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v25 = 0U;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v26 = 0U;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v27 = 0U;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v28 = 0U;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v29 = 0U;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v30 = 0U;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v31 = 0U;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v32 = 0U;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v33 = 0U;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v34 = 0U;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v35 = 0U;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v36 = 0U;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v37 = 0U;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v38 = 0U;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v39 = 0U;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v40 = 0U;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v41 = 0U;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v42 = 0U;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v43 = 0U;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v44 = 0U;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v45 = 0U;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v46 = 0U;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v47 = 0U;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v48 = 0U;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v49 = 0U;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v50 = 0U;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v51 = 0U;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v52 = 0U;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v53 = 0U;
    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v54 = 0U;
    if (vlSelfRef.tb_cxltee_trust_control__DOT__rst_n) {
        if (vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__fatal_security_error) {
            __Vdly__tb_cxltee_trust_control__DOT__policy_state = 5U;
        } else if ((4U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__policy_state))) {
            if ((2U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__policy_state))) {
                __Vdly__tb_cxltee_trust_control__DOT__policy_state = 5U;
            } else if ((1U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__policy_state))) {
                __Vdly__tb_cxltee_trust_control__DOT__policy_state = 5U;
            } else if (vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_boot_control__DOT__u_policy__DOT__persistent_preconditions) {
                if (vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_boot_control__DOT__cmd_valid) {
                    __Vdly__tb_cxltee_trust_control__DOT__policy_state = 5U;
                } else if ((1U & ((((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__session_revoke) 
                                    | (~ (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__keys_ready))) 
                                   | (~ (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__session_ready))) 
                                  | (~ (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__attestation_authorized))))) {
                    __Vdly__tb_cxltee_trust_control__DOT__policy_state = 3U;
                }
            } else {
                __Vdly__tb_cxltee_trust_control__DOT__policy_state = 5U;
            }
        } else if ((2U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__policy_state))) {
            if ((1U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__policy_state))) {
                if (vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_boot_control__DOT__u_policy__DOT__persistent_preconditions) {
                    if (vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_boot_control__DOT__cmd_valid) {
                        __Vdly__tb_cxltee_trust_control__DOT__policy_state = 5U;
                    } else if (vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_boot_control__DOT__u_policy__DOT__run_preconditions) {
                        __Vdly__tb_cxltee_trust_control__DOT__policy_state = 4U;
                    }
                } else {
                    __Vdly__tb_cxltee_trust_control__DOT__policy_state = 5U;
                }
            } else if (vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_boot_control__DOT__cmd_valid) {
                __Vdly__tb_cxltee_trust_control__DOT__policy_state 
                    = ((0x7fU == (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_boot_control__DOT__cmd))
                        ? 5U : ((3U != (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_boot_control__DOT__cmd))
                                 ? 5U : ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_boot_control__DOT__u_policy__DOT__persistent_preconditions)
                                          ? 3U : 5U)));
            }
        } else if ((1U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__policy_state))) {
            if (vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_boot_control__DOT__cmd_valid) {
                __Vdly__tb_cxltee_trust_control__DOT__policy_state 
                    = ((2U == (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_boot_control__DOT__cmd))
                        ? 2U : 5U);
            }
        } else if (vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_boot_control__DOT__cmd_valid) {
            __Vdly__tb_cxltee_trust_control__DOT__policy_state 
                = ((1U == (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_boot_control__DOT__cmd))
                    ? 1U : 5U);
        }
        if (((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__session_revoke) 
             | (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__security_zeroize))) {
            vlSelfRef.tb_cxltee_trust_control__DOT__authorized_session_id = 0ULL;
            vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__attestation_authorized = 0U;
        } else if (vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__attestation_commit) {
            vlSelfRef.tb_cxltee_trust_control__DOT__authorized_session_id 
                = (((3U != (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__policy_state)) 
                    & (4U != (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__policy_state)))
                    ? 0ULL : ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__attestation_allow)
                               ? (((0ULL == vlSelfRef.tb_cxltee_trust_control__DOT__current_session_id) 
                                   | (vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__attested_session_id 
                                      != vlSelfRef.tb_cxltee_trust_control__DOT__current_session_id))
                                   ? 0ULL : vlSelfRef.tb_cxltee_trust_control__DOT__current_session_id)
                               : 0ULL));
            vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__attestation_authorized 
                = ((1U & (~ ((3U != (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__policy_state)) 
                             & (4U != (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__policy_state))))) 
                   && ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__attestation_allow) 
                       && (1U & (~ ((0ULL == vlSelfRef.tb_cxltee_trust_control__DOT__current_session_id) 
                                    | (vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__attested_session_id 
                                       != vlSelfRef.tb_cxltee_trust_control__DOT__current_session_id))))));
        }
        if (vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__measurement_commit) {
            if ((((2U != (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__policy_state)) 
                  | (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_evidence__DOT__measurement_locked)) 
                 | (0U == ((((((((((((Vtb_cxltee_trust_control__ConstPool__CONST_h997e551f_0[0U] 
                                      ^ vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__measurement_digest[0U]) 
                                     | (Vtb_cxltee_trust_control__ConstPool__CONST_h997e551f_0[1U] 
                                        ^ vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__measurement_digest[1U])) 
                                    | (Vtb_cxltee_trust_control__ConstPool__CONST_h997e551f_0[2U] 
                                       ^ vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__measurement_digest[2U])) 
                                   | (Vtb_cxltee_trust_control__ConstPool__CONST_h997e551f_0[3U] 
                                      ^ vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__measurement_digest[3U])) 
                                  | (Vtb_cxltee_trust_control__ConstPool__CONST_h997e551f_0[4U] 
                                     ^ vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__measurement_digest[4U])) 
                                 | (Vtb_cxltee_trust_control__ConstPool__CONST_h997e551f_0[5U] 
                                    ^ vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__measurement_digest[5U])) 
                                | (Vtb_cxltee_trust_control__ConstPool__CONST_h997e551f_0[6U] 
                                   ^ vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__measurement_digest[6U])) 
                               | (Vtb_cxltee_trust_control__ConstPool__CONST_h997e551f_0[7U] 
                                  ^ vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__measurement_digest[7U])) 
                              | (Vtb_cxltee_trust_control__ConstPool__CONST_h997e551f_0[8U] 
                                 ^ vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__measurement_digest[8U])) 
                             | (Vtb_cxltee_trust_control__ConstPool__CONST_h997e551f_0[9U] 
                                ^ vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__measurement_digest[9U])) 
                            | (Vtb_cxltee_trust_control__ConstPool__CONST_h997e551f_0[0xaU] 
                               ^ vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__measurement_digest[0xaU])) 
                           | (Vtb_cxltee_trust_control__ConstPool__CONST_h997e551f_0[0xbU] 
                              ^ vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__measurement_digest[0xbU]))))) {
                vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__evidence_error = 1U;
            } else {
                vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_evidence__DOT__measurement_locked = 1U;
                vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__runtime_measurement_valid = 1U;
                vlSelfRef.tb_cxltee_trust_control__DOT__runtime_measurement_digest[0U] 
                    = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__measurement_digest[0U];
                vlSelfRef.tb_cxltee_trust_control__DOT__runtime_measurement_digest[1U] 
                    = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__measurement_digest[1U];
                vlSelfRef.tb_cxltee_trust_control__DOT__runtime_measurement_digest[2U] 
                    = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__measurement_digest[2U];
                vlSelfRef.tb_cxltee_trust_control__DOT__runtime_measurement_digest[3U] 
                    = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__measurement_digest[3U];
                vlSelfRef.tb_cxltee_trust_control__DOT__runtime_measurement_digest[4U] 
                    = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__measurement_digest[4U];
                vlSelfRef.tb_cxltee_trust_control__DOT__runtime_measurement_digest[5U] 
                    = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__measurement_digest[5U];
                vlSelfRef.tb_cxltee_trust_control__DOT__runtime_measurement_digest[6U] 
                    = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__measurement_digest[6U];
                vlSelfRef.tb_cxltee_trust_control__DOT__runtime_measurement_digest[7U] 
                    = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__measurement_digest[7U];
                vlSelfRef.tb_cxltee_trust_control__DOT__runtime_measurement_digest[8U] 
                    = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__measurement_digest[8U];
                vlSelfRef.tb_cxltee_trust_control__DOT__runtime_measurement_digest[9U] 
                    = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__measurement_digest[9U];
                vlSelfRef.tb_cxltee_trust_control__DOT__runtime_measurement_digest[0xaU] 
                    = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__measurement_digest[0xaU];
                vlSelfRef.tb_cxltee_trust_control__DOT__runtime_measurement_digest[0xbU] 
                    = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__measurement_digest[0xbU];
                vlSelfRef.tb_cxltee_trust_control__DOT__runtime_security_version 
                    = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__security_version;
            }
        }
        if (vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__debug_commit) {
            if (((2U != (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__policy_state)) 
                 | (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_evidence__DOT__debug_locked))) {
                vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__evidence_error = 1U;
            } else {
                vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_evidence__DOT__debug_locked = 1U;
                vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__debug_policy_ok 
                    = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__debug_allow;
            }
        }
        if ((1U & (~ ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__session_revoke) 
                      | (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__security_zeroize))))) {
            if (vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__attestation_commit) {
                if (((3U != (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__policy_state)) 
                     & (4U != (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__policy_state)))) {
                    vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__evidence_error = 1U;
                } else if (vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__attestation_allow) {
                    if (((0ULL == vlSelfRef.tb_cxltee_trust_control__DOT__current_session_id) 
                         | (vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__attested_session_id 
                            != vlSelfRef.tb_cxltee_trust_control__DOT__current_session_id))) {
                        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__evidence_error = 1U;
                    }
                }
            }
        }
        if (vlSelfRef.tb_cxltee_trust_control__DOT__security_zeroize) {
            vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_active_key[0U] 
                = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[0U];
            vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_active_key[1U] 
                = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[1U];
            vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_active_key[2U] 
                = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[2U];
            vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_active_key[3U] 
                = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[3U];
            vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_active_key[4U] 
                = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[4U];
            vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_active_key[5U] 
                = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[5U];
            vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_active_key[6U] 
                = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[6U];
            vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_active_key[7U] 
                = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[7U];
            __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[0U] 
                = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[0U];
            __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[1U] 
                = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[1U];
            __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[2U] 
                = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[2U];
            __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[3U] 
                = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[3U];
            __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[4U] 
                = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[4U];
            __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[5U] 
                = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[5U];
            __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[6U] 
                = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[6U];
            __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[7U] 
                = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[7U];
            vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_active_key[0U] 
                = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[0U];
            vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_active_key[1U] 
                = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[1U];
            vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_active_key[2U] 
                = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[2U];
            vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_active_key[3U] 
                = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[3U];
            vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_active_key[4U] 
                = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[4U];
            vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_active_key[5U] 
                = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[5U];
            vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_active_key[6U] 
                = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[6U];
            vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_active_key[7U] 
                = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[7U];
            __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[0U] 
                = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[0U];
            __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[1U] 
                = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[1U];
            __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[2U] 
                = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[2U];
            __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[3U] 
                = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[3U];
            __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[4U] 
                = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[4U];
            __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[5U] 
                = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[5U];
            __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[6U] 
                = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[6U];
            __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[7U] 
                = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[7U];
            vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_active_valid = 0U;
            __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_valid = 0U;
            vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_active_valid = 0U;
            __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_valid = 0U;
            vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__key_rotation_error = 0U;
        } else if (vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_rotate_valid) {
            if (((~ (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_rotate_direction)) 
                 & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_valid))) {
                vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_active_key[0U] 
                    = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[0U];
                vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_active_key[1U] 
                    = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[1U];
                vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_active_key[2U] 
                    = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[2U];
                vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_active_key[3U] 
                    = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[3U];
                vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_active_key[4U] 
                    = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[4U];
                vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_active_key[5U] 
                    = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[5U];
                vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_active_key[6U] 
                    = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[6U];
                vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_active_key[7U] 
                    = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[7U];
                vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_active_valid = 1U;
                __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_valid = 0U;
                __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[0U] 
                    = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[0U];
                __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[1U] 
                    = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[1U];
                __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[2U] 
                    = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[2U];
                __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[3U] 
                    = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[3U];
                __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[4U] 
                    = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[4U];
                __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[5U] 
                    = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[5U];
                __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[6U] 
                    = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[6U];
                __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[7U] 
                    = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[7U];
            } else if (((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_rotate_direction) 
                        & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_valid))) {
                vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_active_key[0U] 
                    = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[0U];
                vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_active_key[1U] 
                    = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[1U];
                vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_active_key[2U] 
                    = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[2U];
                vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_active_key[3U] 
                    = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[3U];
                vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_active_key[4U] 
                    = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[4U];
                vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_active_key[5U] 
                    = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[5U];
                vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_active_key[6U] 
                    = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[6U];
                vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_active_key[7U] 
                    = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[7U];
                vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_active_valid = 1U;
                __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_valid = 0U;
                __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[0U] 
                    = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[0U];
                __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[1U] 
                    = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[1U];
                __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[2U] 
                    = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[2U];
                __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[3U] 
                    = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[3U];
                __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[4U] 
                    = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[4U];
                __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[5U] 
                    = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[5U];
                __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[6U] 
                    = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[6U];
                __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[7U] 
                    = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[7U];
            } else {
                vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__key_rotation_error = 1U;
            }
        } else if (((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_install_valid) 
                    & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT____Vcellinp__u_key_vault__install_authorized))) {
            if ((1U & ((~ (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_install_direction)) 
                       & (~ (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_install_next))))) {
                vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_active_key[0U] 
                    = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_install_data[0U];
                vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_active_key[1U] 
                    = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_install_data[1U];
                vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_active_key[2U] 
                    = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_install_data[2U];
                vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_active_key[3U] 
                    = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_install_data[3U];
                vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_active_key[4U] 
                    = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_install_data[4U];
                vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_active_key[5U] 
                    = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_install_data[5U];
                vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_active_key[6U] 
                    = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_install_data[6U];
                vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_active_key[7U] 
                    = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_install_data[7U];
                vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_active_valid = 1U;
            } else if (((~ (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_install_direction)) 
                        & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_install_next))) {
                __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[0U] 
                    = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_install_data[0U];
                __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[1U] 
                    = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_install_data[1U];
                __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[2U] 
                    = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_install_data[2U];
                __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[3U] 
                    = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_install_data[3U];
                __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[4U] 
                    = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_install_data[4U];
                __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[5U] 
                    = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_install_data[5U];
                __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[6U] 
                    = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_install_data[6U];
                __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[7U] 
                    = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_install_data[7U];
                __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_valid = 1U;
            } else if (((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_install_direction) 
                        & (~ (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_install_next)))) {
                vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_active_key[0U] 
                    = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_install_data[0U];
                vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_active_key[1U] 
                    = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_install_data[1U];
                vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_active_key[2U] 
                    = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_install_data[2U];
                vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_active_key[3U] 
                    = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_install_data[3U];
                vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_active_key[4U] 
                    = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_install_data[4U];
                vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_active_key[5U] 
                    = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_install_data[5U];
                vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_active_key[6U] 
                    = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_install_data[6U];
                vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_active_key[7U] 
                    = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_install_data[7U];
                vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_active_valid = 1U;
            } else {
                __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[0U] 
                    = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_install_data[0U];
                __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[1U] 
                    = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_install_data[1U];
                __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[2U] 
                    = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_install_data[2U];
                __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[3U] 
                    = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_install_data[3U];
                __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[4U] 
                    = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_install_data[4U];
                __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[5U] 
                    = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_install_data[5U];
                __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[6U] 
                    = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_install_data[6U];
                __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[7U] 
                    = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_install_data[7U];
                __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_valid = 1U;
            }
        }
        if ((((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__iopmp_cfg_write) 
              & (~ (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__iopmp_locked))) 
             & VL_GTS_III(32, 4U, (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__iopmp_cfg_index)))) {
            vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_enable 
                = (((~ ((IData)(1U) << (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__iopmp_cfg_index))) 
                    & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_enable)) 
                   | (0xfU & ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__iopmp_cfg_entry_enable) 
                              << (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__iopmp_cfg_index))));
            __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_base__v0 
                = (((QData)((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__iopmp_base_hi)) 
                    << 0x20U) | (QData)((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__iopmp_base_lo)));
            __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_base__v0 
                = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__iopmp_cfg_index;
            __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_base__v0 = 1U;
            __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_limit__v0 
                = (((QData)((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__iopmp_limit_hi)) 
                    << 0x20U) | (QData)((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__iopmp_limit_lo)));
            __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_limit__v0 
                = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__iopmp_cfg_index;
            __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_source_mask__v0 
                = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__iopmp_cfg_source_mask;
            __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_source_mask__v0 
                = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__iopmp_cfg_index;
        }
        if (((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__iopmp_cfg_lock) 
             & (~ (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__iopmp_locked)))) {
            vlSelfRef.tb_cxltee_trust_control__DOT__iopmp_locked = 1U;
            vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__iopmp_config_error 
                = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__lock_validation_error;
        }
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_boot_control__DOT__cmd_valid = 0U;
        if (((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__boot_wr_en) 
             & (0x84U == (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__boot_addr)))) {
            vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_boot_control__DOT__cmd_valid = 1U;
            vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_boot_control__DOT__cmd 
                = (0xffU & vlSelfRef.tb_cxltee_trust_control__DOT__boot_wdata);
        }
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__measurement_commit = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__debug_commit = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_rotate_valid = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_install_valid = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_install_data[0U] 
            = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[0U];
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_install_data[1U] 
            = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[1U];
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_install_data[2U] 
            = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[2U];
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_install_data[3U] 
            = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[3U];
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_install_data[4U] 
            = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[4U];
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_install_data[5U] 
            = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[5U];
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_install_data[6U] 
            = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[6U];
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_install_data[7U] 
            = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[7U];
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__iopmp_cfg_write = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__iopmp_cfg_lock = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__attestation_commit = 0U;
        if (vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en) {
            if ((((0x100U <= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr)) 
                  & (0x12cU >= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) 
                 & (0U == (3U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))))) {
                vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT____Vlvbound_h47dda98b__0 
                    = vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata;
                if ((0xbU >= (0xfU & ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                      >> 2U)))) {
                    __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__measurement_words__v0 
                        = vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT____Vlvbound_h47dda98b__0;
                    __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__measurement_words__v0 
                        = (0xfU & ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                   >> 2U));
                    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__measurement_words__v0 = 1U;
                }
            }
            if ((1U & (~ (((0x100U <= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr)) 
                           & (0x12cU >= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) 
                          & (0U == (3U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))))))) {
                if ((0x800U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                    if ((((0x200U <= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr)) 
                          & (0x21cU >= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) 
                         & (0U == (3U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))))) {
                        __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v0 
                            = vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata;
                        __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v0 
                            = (7U & ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                     >> 2U));
                        __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v0 = 1U;
                    }
                } else if ((0x400U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                    if ((((0x200U <= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr)) 
                          & (0x21cU >= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) 
                         & (0U == (3U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))))) {
                        __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v1 
                            = vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata;
                        __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v1 
                            = (7U & ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                     >> 2U));
                        __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v1 = 1U;
                    }
                } else if ((0x200U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                    if ((0x100U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                        if ((((0x200U <= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr)) 
                              & (0x21cU >= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) 
                             & (0U == (3U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))))) {
                            __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v2 
                                = vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata;
                            __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v2 
                                = (7U & ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                         >> 2U));
                            __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v2 = 1U;
                        }
                    } else if ((0x80U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                        if ((((0x200U <= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr)) 
                              & (0x21cU >= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) 
                             & (0U == (3U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))))) {
                            __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v3 
                                = vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata;
                            __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v3 
                                = (7U & ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                         >> 2U));
                            __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v3 = 1U;
                        }
                    } else if ((0x40U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                        if ((((0x200U <= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr)) 
                              & (0x21cU >= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) 
                             & (0U == (3U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))))) {
                            __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v4 
                                = vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata;
                            __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v4 
                                = (7U & ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                         >> 2U));
                            __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v4 = 1U;
                        }
                    } else if ((0x20U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                        if ((0x10U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                            if ((((0x200U <= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr)) 
                                  & (0x21cU >= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) 
                                 & (0U == (3U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))))) {
                                __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v5 
                                    = vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata;
                                __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v5 
                                    = (7U & ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                             >> 2U));
                                __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v5 = 1U;
                            }
                        } else if ((8U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                            if ((((0x200U <= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr)) 
                                  & (0x21cU >= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) 
                                 & (0U == (3U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))))) {
                                __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v6 
                                    = vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata;
                                __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v6 
                                    = (7U & ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                             >> 2U));
                                __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v6 = 1U;
                            }
                        } else if ((4U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                            if ((((0x200U <= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr)) 
                                  & (0x21cU >= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) 
                                 & (0U == (3U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))))) {
                                __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v7 
                                    = vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata;
                                __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v7 
                                    = (7U & ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                             >> 2U));
                                __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v7 = 1U;
                            }
                        } else if ((2U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                            if ((((0x200U <= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr)) 
                                  & (0x21cU >= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) 
                                 & (0U == (3U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))))) {
                                __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v8 
                                    = vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata;
                                __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v8 
                                    = (7U & ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                             >> 2U));
                                __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v8 = 1U;
                            }
                        } else if ((1U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                            if ((((0x200U <= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr)) 
                                  & (0x21cU >= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) 
                                 & (0U == (3U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))))) {
                                __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v9 
                                    = vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata;
                                __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v9 
                                    = (7U & ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                             >> 2U));
                                __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v9 = 1U;
                            }
                        } else if ((1U & vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata)) {
                            __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v10 = 1U;
                        }
                    } else if ((((0x200U <= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr)) 
                                 & (0x21cU >= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) 
                                & (0U == (3U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))))) {
                        __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v18 
                            = vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata;
                        __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v18 
                            = (7U & ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                     >> 2U));
                        __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v18 = 1U;
                    }
                } else if ((0x100U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                    if ((0x80U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                        if ((0x40U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                            if ((((0x200U <= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr)) 
                                  & (0x21cU >= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) 
                                 & (0U == (3U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))))) {
                                __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v19 
                                    = vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata;
                                __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v19 
                                    = (7U & ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                             >> 2U));
                                __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v19 = 1U;
                            }
                        } else if ((0x20U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                            if ((((0x200U <= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr)) 
                                  & (0x21cU >= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) 
                                 & (0U == (3U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))))) {
                                __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v20 
                                    = vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata;
                                __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v20 
                                    = (7U & ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                             >> 2U));
                                __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v20 = 1U;
                            }
                        } else if ((0x10U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                            if ((8U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                                if ((4U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                                    if ((2U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                                        if ((((0x200U 
                                               <= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr)) 
                                              & (0x21cU 
                                                 >= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) 
                                             & (0U 
                                                == 
                                                (3U 
                                                 & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))))) {
                                            __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v21 
                                                = vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata;
                                            __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v21 
                                                = (7U 
                                                   & ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                                      >> 2U));
                                            __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v21 = 1U;
                                        }
                                    } else if ((1U 
                                                & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                                        if ((((0x200U 
                                               <= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr)) 
                                              & (0x21cU 
                                                 >= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) 
                                             & (0U 
                                                == 
                                                (3U 
                                                 & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))))) {
                                            __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v22 
                                                = vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata;
                                            __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v22 
                                                = (7U 
                                                   & ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                                      >> 2U));
                                            __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v22 = 1U;
                                        }
                                    }
                                } else if ((2U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                                    if ((((0x200U <= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr)) 
                                          & (0x21cU 
                                             >= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) 
                                         & (0U == (3U 
                                                   & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))))) {
                                        __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v23 
                                            = vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata;
                                        __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v23 
                                            = (7U & 
                                               ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                                >> 2U));
                                        __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v23 = 1U;
                                    }
                                } else if ((1U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                                    if ((((0x200U <= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr)) 
                                          & (0x21cU 
                                             >= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) 
                                         & (0U == (3U 
                                                   & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))))) {
                                        __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v24 
                                            = vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata;
                                        __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v24 
                                            = (7U & 
                                               ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                                >> 2U));
                                        __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v24 = 1U;
                                    }
                                }
                            } else if ((4U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                                if ((2U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                                    if ((((0x200U <= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr)) 
                                          & (0x21cU 
                                             >= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) 
                                         & (0U == (3U 
                                                   & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))))) {
                                        __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v25 
                                            = vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata;
                                        __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v25 
                                            = (7U & 
                                               ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                                >> 2U));
                                        __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v25 = 1U;
                                    }
                                } else if ((1U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                                    if ((((0x200U <= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr)) 
                                          & (0x21cU 
                                             >= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) 
                                         & (0U == (3U 
                                                   & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))))) {
                                        __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v26 
                                            = vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata;
                                        __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v26 
                                            = (7U & 
                                               ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                                >> 2U));
                                        __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v26 = 1U;
                                    }
                                }
                            } else if ((2U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                                if ((((0x200U <= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr)) 
                                      & (0x21cU >= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) 
                                     & (0U == (3U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))))) {
                                    __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v27 
                                        = vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata;
                                    __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v27 
                                        = (7U & ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                                 >> 2U));
                                    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v27 = 1U;
                                }
                            } else if ((1U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                                if ((((0x200U <= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr)) 
                                      & (0x21cU >= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) 
                                     & (0U == (3U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))))) {
                                    __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v28 
                                        = vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata;
                                    __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v28 
                                        = (7U & ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                                 >> 2U));
                                    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v28 = 1U;
                                }
                            }
                        } else if ((8U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                            if ((4U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                                if ((2U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                                    if ((((0x200U <= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr)) 
                                          & (0x21cU 
                                             >= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) 
                                         & (0U == (3U 
                                                   & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))))) {
                                        __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v29 
                                            = vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata;
                                        __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v29 
                                            = (7U & 
                                               ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                                >> 2U));
                                        __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v29 = 1U;
                                    }
                                } else if ((1U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                                    if ((((0x200U <= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr)) 
                                          & (0x21cU 
                                             >= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) 
                                         & (0U == (3U 
                                                   & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))))) {
                                        __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v30 
                                            = vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata;
                                        __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v30 
                                            = (7U & 
                                               ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                                >> 2U));
                                        __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v30 = 1U;
                                    }
                                }
                            } else if ((2U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                                if ((((0x200U <= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr)) 
                                      & (0x21cU >= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) 
                                     & (0U == (3U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))))) {
                                    __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v31 
                                        = vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata;
                                    __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v31 
                                        = (7U & ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                                 >> 2U));
                                    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v31 = 1U;
                                }
                            } else if ((1U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                                if ((((0x200U <= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr)) 
                                      & (0x21cU >= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) 
                                     & (0U == (3U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))))) {
                                    __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v32 
                                        = vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata;
                                    __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v32 
                                        = (7U & ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                                 >> 2U));
                                    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v32 = 1U;
                                }
                            }
                        } else if ((4U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                            if ((2U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                                if ((((0x200U <= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr)) 
                                      & (0x21cU >= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) 
                                     & (0U == (3U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))))) {
                                    __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v33 
                                        = vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata;
                                    __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v33 
                                        = (7U & ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                                 >> 2U));
                                    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v33 = 1U;
                                }
                            } else if ((1U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                                if ((((0x200U <= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr)) 
                                      & (0x21cU >= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) 
                                     & (0U == (3U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))))) {
                                    __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v34 
                                        = vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata;
                                    __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v34 
                                        = (7U & ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                                 >> 2U));
                                    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v34 = 1U;
                                }
                            }
                        } else if ((2U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                            if ((((0x200U <= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr)) 
                                  & (0x21cU >= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) 
                                 & (0U == (3U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))))) {
                                __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v35 
                                    = vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata;
                                __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v35 
                                    = (7U & ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                             >> 2U));
                                __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v35 = 1U;
                            }
                        } else if ((1U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                            if ((((0x200U <= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr)) 
                                  & (0x21cU >= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) 
                                 & (0U == (3U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))))) {
                                __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v36 
                                    = vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata;
                                __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v36 
                                    = (7U & ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                             >> 2U));
                                __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v36 = 1U;
                            }
                        }
                    } else if ((0x40U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                        if ((0x20U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                            if ((((0x200U <= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr)) 
                                  & (0x21cU >= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) 
                                 & (0U == (3U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))))) {
                                __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v37 
                                    = vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata;
                                __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v37 
                                    = (7U & ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                             >> 2U));
                                __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v37 = 1U;
                            }
                        } else if ((0x10U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                            if ((((0x200U <= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr)) 
                                  & (0x21cU >= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) 
                                 & (0U == (3U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))))) {
                                __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v38 
                                    = vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata;
                                __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v38 
                                    = (7U & ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                             >> 2U));
                                __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v38 = 1U;
                            }
                        } else if ((8U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                            if ((((0x200U <= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr)) 
                                  & (0x21cU >= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) 
                                 & (0U == (3U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))))) {
                                __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v39 
                                    = vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata;
                                __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v39 
                                    = (7U & ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                             >> 2U));
                                __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v39 = 1U;
                            }
                        } else if ((4U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                            if ((((0x200U <= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr)) 
                                  & (0x21cU >= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) 
                                 & (0U == (3U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))))) {
                                __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v40 
                                    = vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata;
                                __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v40 
                                    = (7U & ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                             >> 2U));
                                __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v40 = 1U;
                            }
                        } else if ((2U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                            if ((((0x200U <= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr)) 
                                  & (0x21cU >= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) 
                                 & (0U == (3U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))))) {
                                __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v41 
                                    = vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata;
                                __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v41 
                                    = (7U & ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                             >> 2U));
                                __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v41 = 1U;
                            }
                        } else if ((1U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                            if ((((0x200U <= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr)) 
                                  & (0x21cU >= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) 
                                 & (0U == (3U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))))) {
                                __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v42 
                                    = vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata;
                                __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v42 
                                    = (7U & ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                             >> 2U));
                                __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v42 = 1U;
                            }
                        }
                    } else if ((0x20U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                        if ((0x10U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                            if ((8U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                                if ((4U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                                    if ((2U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                                        if ((((0x200U 
                                               <= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr)) 
                                              & (0x21cU 
                                                 >= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) 
                                             & (0U 
                                                == 
                                                (3U 
                                                 & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))))) {
                                            __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v43 
                                                = vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata;
                                            __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v43 
                                                = (7U 
                                                   & ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                                      >> 2U));
                                            __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v43 = 1U;
                                        }
                                    } else if ((1U 
                                                & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                                        if ((((0x200U 
                                               <= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr)) 
                                              & (0x21cU 
                                                 >= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) 
                                             & (0U 
                                                == 
                                                (3U 
                                                 & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))))) {
                                            __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v44 
                                                = vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata;
                                            __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v44 
                                                = (7U 
                                                   & ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                                      >> 2U));
                                            __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v44 = 1U;
                                        }
                                    }
                                } else if ((2U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                                    if ((((0x200U <= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr)) 
                                          & (0x21cU 
                                             >= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) 
                                         & (0U == (3U 
                                                   & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))))) {
                                        __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v45 
                                            = vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata;
                                        __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v45 
                                            = (7U & 
                                               ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                                >> 2U));
                                        __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v45 = 1U;
                                    }
                                } else if ((1U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                                    if ((((0x200U <= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr)) 
                                          & (0x21cU 
                                             >= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) 
                                         & (0U == (3U 
                                                   & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))))) {
                                        __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v46 
                                            = vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata;
                                        __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v46 
                                            = (7U & 
                                               ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                                >> 2U));
                                        __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v46 = 1U;
                                    }
                                }
                            } else if ((4U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                                if ((2U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                                    if ((((0x200U <= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr)) 
                                          & (0x21cU 
                                             >= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) 
                                         & (0U == (3U 
                                                   & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))))) {
                                        __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v47 
                                            = vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata;
                                        __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v47 
                                            = (7U & 
                                               ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                                >> 2U));
                                        __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v47 = 1U;
                                    }
                                } else if ((1U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                                    if ((((0x200U <= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr)) 
                                          & (0x21cU 
                                             >= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) 
                                         & (0U == (3U 
                                                   & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))))) {
                                        __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v48 
                                            = vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata;
                                        __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v48 
                                            = (7U & 
                                               ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                                >> 2U));
                                        __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v48 = 1U;
                                    }
                                }
                            } else if ((2U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                                if ((((0x200U <= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr)) 
                                      & (0x21cU >= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) 
                                     & (0U == (3U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))))) {
                                    __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v49 
                                        = vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata;
                                    __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v49 
                                        = (7U & ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                                 >> 2U));
                                    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v49 = 1U;
                                }
                            } else if ((1U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                                if ((((0x200U <= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr)) 
                                      & (0x21cU >= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) 
                                     & (0U == (3U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))))) {
                                    __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v50 
                                        = vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata;
                                    __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v50 
                                        = (7U & ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                                 >> 2U));
                                    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v50 = 1U;
                                }
                            }
                        } else if ((((0x200U <= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr)) 
                                     & (0x21cU >= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) 
                                    & (0U == (3U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))))) {
                            __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v51 
                                = vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata;
                            __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v51 
                                = (7U & ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                         >> 2U));
                            __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v51 = 1U;
                        }
                    } else if ((((0x200U <= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr)) 
                                 & (0x21cU >= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) 
                                & (0U == (3U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))))) {
                        __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v52 
                            = vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata;
                        __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v52 
                            = (7U & ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                     >> 2U));
                        __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v52 = 1U;
                    }
                } else if ((((0x200U <= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr)) 
                             & (0x21cU >= (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) 
                            & (0U == (3U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))))) {
                    __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v53 
                        = vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata;
                    __VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v53 
                        = (7U & ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                 >> 2U));
                    __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v53 = 1U;
                }
                if ((1U & (~ ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                              >> 0xbU)))) {
                    if ((1U & (~ ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                  >> 0xaU)))) {
                        if ((1U & (~ ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                      >> 9U)))) {
                            if ((0x100U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                                if ((1U & (~ ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                              >> 7U)))) {
                                    if ((1U & (~ ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                                  >> 6U)))) {
                                        if ((0x20U 
                                             & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                                            if ((0x10U 
                                                 & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                                                if (
                                                    (8U 
                                                     & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                                                    if (
                                                        (1U 
                                                         & (~ 
                                                            ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                                             >> 2U)))) {
                                                        if (
                                                            (1U 
                                                             & (~ 
                                                                ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                                                 >> 1U)))) {
                                                            if (
                                                                (1U 
                                                                 & (~ (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr)))) {
                                                                vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__attested_session_lo 
                                                                    = vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata;
                                                            }
                                                        }
                                                    }
                                                    if (
                                                        (4U 
                                                         & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                                                        if (
                                                            (1U 
                                                             & (~ 
                                                                ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                                                 >> 1U)))) {
                                                            if (
                                                                (1U 
                                                                 & (~ (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr)))) {
                                                                vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__attested_session_hi 
                                                                    = vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata;
                                                            }
                                                        }
                                                    }
                                                }
                                                if (
                                                    (1U 
                                                     & (~ 
                                                        ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                                         >> 3U)))) {
                                                    if (
                                                        (4U 
                                                         & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                                                        if (
                                                            (1U 
                                                             & (~ 
                                                                ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                                                 >> 1U)))) {
                                                            if (
                                                                (1U 
                                                                 & (~ (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr)))) {
                                                                vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__measurement_commit 
                                                                    = 
                                                                    (1U 
                                                                     & vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata);
                                                                vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__debug_commit 
                                                                    = 
                                                                    (1U 
                                                                     & (vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata 
                                                                        >> 1U));
                                                                vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__debug_allow 
                                                                    = 
                                                                    (1U 
                                                                     & (vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata 
                                                                        >> 2U));
                                                            }
                                                        }
                                                    }
                                                    if (
                                                        (1U 
                                                         & (~ 
                                                            ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                                             >> 2U)))) {
                                                        if (
                                                            (1U 
                                                             & (~ 
                                                                ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                                                 >> 1U)))) {
                                                            if (
                                                                (1U 
                                                                 & (~ (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr)))) {
                                                                vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__security_version 
                                                                    = vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata;
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                    if ((0x40U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                                        if ((1U & (~ 
                                                   ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                                    >> 5U)))) {
                                            if ((1U 
                                                 & (~ 
                                                    ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                                     >> 4U)))) {
                                                if (
                                                    (1U 
                                                     & (~ 
                                                        ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                                         >> 3U)))) {
                                                    if (
                                                        (1U 
                                                         & (~ 
                                                            ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                                             >> 2U)))) {
                                                        if (
                                                            (1U 
                                                             & (~ 
                                                                ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                                                 >> 1U)))) {
                                                            if (
                                                                (1U 
                                                                 & (~ (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr)))) {
                                                                vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__attestation_commit 
                                                                    = 
                                                                    (1U 
                                                                     & vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata);
                                                                vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__attestation_allow 
                                                                    = 
                                                                    (1U 
                                                                     & (vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata 
                                                                        >> 1U));
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                                if ((0x80U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                                    if ((1U & (~ ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                                  >> 6U)))) {
                                        if ((1U & (~ 
                                                   ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                                    >> 5U)))) {
                                            if ((0x10U 
                                                 & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                                                if (
                                                    (8U 
                                                     & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                                                    if (
                                                        (4U 
                                                         & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                                                        if (
                                                            (1U 
                                                             & (~ 
                                                                ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                                                 >> 1U)))) {
                                                            if (
                                                                (1U 
                                                                 & (~ (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr)))) {
                                                                if (
                                                                    (1U 
                                                                     & vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata)) {
                                                                    vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__iopmp_cfg_write = 1U;
                                                                }
                                                                if (
                                                                    (1U 
                                                                     & (~ vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata))) {
                                                                    if (
                                                                        (2U 
                                                                         & vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata)) {
                                                                        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__iopmp_cfg_lock = 1U;
                                                                    }
                                                                }
                                                            }
                                                        }
                                                    }
                                                    if (
                                                        (1U 
                                                         & (~ 
                                                            ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                                             >> 2U)))) {
                                                        if (
                                                            (1U 
                                                             & (~ 
                                                                ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                                                 >> 1U)))) {
                                                            if (
                                                                (1U 
                                                                 & (~ (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr)))) {
                                                                vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__iopmp_cfg_source_mask 
                                                                    = 
                                                                    (0xffffU 
                                                                     & vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata);
                                                            }
                                                        }
                                                    }
                                                }
                                                if (
                                                    (1U 
                                                     & (~ 
                                                        ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                                         >> 3U)))) {
                                                    if (
                                                        (4U 
                                                         & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                                                        if (
                                                            (1U 
                                                             & (~ 
                                                                ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                                                 >> 1U)))) {
                                                            if (
                                                                (1U 
                                                                 & (~ (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr)))) {
                                                                vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__iopmp_limit_hi 
                                                                    = vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata;
                                                            }
                                                        }
                                                    }
                                                    if (
                                                        (1U 
                                                         & (~ 
                                                            ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                                             >> 2U)))) {
                                                        if (
                                                            (1U 
                                                             & (~ 
                                                                ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                                                 >> 1U)))) {
                                                            if (
                                                                (1U 
                                                                 & (~ (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr)))) {
                                                                vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__iopmp_limit_lo 
                                                                    = vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata;
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                            if ((1U 
                                                 & (~ 
                                                    ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                                     >> 4U)))) {
                                                if (
                                                    (1U 
                                                     & (~ 
                                                        ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                                         >> 3U)))) {
                                                    if (
                                                        (1U 
                                                         & (~ 
                                                            ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                                             >> 2U)))) {
                                                        if (
                                                            (1U 
                                                             & (~ 
                                                                ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                                                 >> 1U)))) {
                                                            if (
                                                                (1U 
                                                                 & (~ (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr)))) {
                                                                vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__iopmp_cfg_index 
                                                                    = 
                                                                    (3U 
                                                                     & vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata);
                                                            }
                                                        }
                                                    }
                                                    if (
                                                        (4U 
                                                         & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                                                        if (
                                                            (1U 
                                                             & (~ 
                                                                ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                                                 >> 1U)))) {
                                                            if (
                                                                (1U 
                                                                 & (~ (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr)))) {
                                                                vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__iopmp_cfg_entry_enable 
                                                                    = 
                                                                    (1U 
                                                                     & vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata);
                                                            }
                                                        }
                                                    }
                                                }
                                                if (
                                                    (8U 
                                                     & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                                                    if (
                                                        (4U 
                                                         & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                                                        if (
                                                            (1U 
                                                             & (~ 
                                                                ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                                                 >> 1U)))) {
                                                            if (
                                                                (1U 
                                                                 & (~ (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr)))) {
                                                                vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__iopmp_base_hi 
                                                                    = vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata;
                                                            }
                                                        }
                                                    }
                                                    if (
                                                        (1U 
                                                         & (~ 
                                                            ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                                             >> 2U)))) {
                                                        if (
                                                            (1U 
                                                             & (~ 
                                                                ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                                                 >> 1U)))) {
                                                            if (
                                                                (1U 
                                                                 & (~ (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr)))) {
                                                                vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__iopmp_base_lo 
                                                                    = vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata;
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                        if ((0x200U & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                            if ((1U & (~ ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                          >> 8U)))) {
                                if ((1U & (~ ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                              >> 7U)))) {
                                    if ((1U & (~ ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                                  >> 6U)))) {
                                        if ((0x20U 
                                             & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr))) {
                                            if ((1U 
                                                 & (~ 
                                                    ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                                     >> 4U)))) {
                                                if (
                                                    (1U 
                                                     & (~ 
                                                        ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                                         >> 3U)))) {
                                                    if (
                                                        (1U 
                                                         & (~ 
                                                            ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                                             >> 2U)))) {
                                                        if (
                                                            (1U 
                                                             & (~ 
                                                                ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr) 
                                                                 >> 1U)))) {
                                                            if (
                                                                (1U 
                                                                 & (~ (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr)))) {
                                                                if (
                                                                    (1U 
                                                                     & (~ vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata))) {
                                                                    if (
                                                                        (0x100U 
                                                                         & vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata)) {
                                                                        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_rotate_valid = 1U;
                                                                        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_rotate_direction 
                                                                            = 
                                                                            (1U 
                                                                             & (vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata 
                                                                                >> 9U));
                                                                    }
                                                                }
                                                                if (
                                                                    (1U 
                                                                     & vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata)) {
                                                                    vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_install_valid = 1U;
                                                                    vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_install_direction 
                                                                        = 
                                                                        (1U 
                                                                         & (vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata 
                                                                            >> 1U));
                                                                    vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_install_next 
                                                                        = 
                                                                        (1U 
                                                                         & (vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata 
                                                                            >> 2U));
                                                                    vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_install_data[0U] 
                                                                        = 
                                                                        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words
                                                                        [0U];
                                                                    vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_install_data[1U] 
                                                                        = 
                                                                        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words
                                                                        [1U];
                                                                    vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_install_data[2U] 
                                                                        = 
                                                                        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words
                                                                        [2U];
                                                                    vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_install_data[3U] 
                                                                        = 
                                                                        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words
                                                                        [3U];
                                                                    vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_install_data[4U] 
                                                                        = 
                                                                        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words
                                                                        [4U];
                                                                    vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_install_data[5U] 
                                                                        = 
                                                                        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words
                                                                        [5U];
                                                                    vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_install_data[6U] 
                                                                        = (IData)(
                                                                                (((QData)((IData)(
                                                                                vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words
                                                                                [7U])) 
                                                                                << 0x20U) 
                                                                                | (QData)((IData)(
                                                                                vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words
                                                                                [6U]))));
                                                                    vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_install_data[7U] 
                                                                        = (IData)(
                                                                                ((((QData)((IData)(
                                                                                vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words
                                                                                [7U])) 
                                                                                << 0x20U) 
                                                                                | (QData)((IData)(
                                                                                vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words
                                                                                [6U]))) 
                                                                                >> 0x20U));
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    } else {
        __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__measurement_words__v1 = 1U;
        __Vdly__tb_cxltee_trust_control__DOT__policy_state = 0U;
        __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v54 = 1U;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__attested_session_lo = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__attested_session_hi = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__authorized_session_id = 0ULL;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_evidence__DOT__measurement_locked = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_evidence__DOT__debug_locked = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__runtime_measurement_valid = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__runtime_measurement_digest[0U] 
            = Vtb_cxltee_trust_control__ConstPool__CONST_h997e551f_0[0U];
        vlSelfRef.tb_cxltee_trust_control__DOT__runtime_measurement_digest[1U] 
            = Vtb_cxltee_trust_control__ConstPool__CONST_h997e551f_0[1U];
        vlSelfRef.tb_cxltee_trust_control__DOT__runtime_measurement_digest[2U] 
            = Vtb_cxltee_trust_control__ConstPool__CONST_h997e551f_0[2U];
        vlSelfRef.tb_cxltee_trust_control__DOT__runtime_measurement_digest[3U] 
            = Vtb_cxltee_trust_control__ConstPool__CONST_h997e551f_0[3U];
        vlSelfRef.tb_cxltee_trust_control__DOT__runtime_measurement_digest[4U] 
            = Vtb_cxltee_trust_control__ConstPool__CONST_h997e551f_0[4U];
        vlSelfRef.tb_cxltee_trust_control__DOT__runtime_measurement_digest[5U] 
            = Vtb_cxltee_trust_control__ConstPool__CONST_h997e551f_0[5U];
        vlSelfRef.tb_cxltee_trust_control__DOT__runtime_measurement_digest[6U] 
            = Vtb_cxltee_trust_control__ConstPool__CONST_h997e551f_0[6U];
        vlSelfRef.tb_cxltee_trust_control__DOT__runtime_measurement_digest[7U] 
            = Vtb_cxltee_trust_control__ConstPool__CONST_h997e551f_0[7U];
        vlSelfRef.tb_cxltee_trust_control__DOT__runtime_measurement_digest[8U] 
            = Vtb_cxltee_trust_control__ConstPool__CONST_h997e551f_0[8U];
        vlSelfRef.tb_cxltee_trust_control__DOT__runtime_measurement_digest[9U] 
            = Vtb_cxltee_trust_control__ConstPool__CONST_h997e551f_0[9U];
        vlSelfRef.tb_cxltee_trust_control__DOT__runtime_measurement_digest[0xaU] 
            = Vtb_cxltee_trust_control__ConstPool__CONST_h997e551f_0[0xaU];
        vlSelfRef.tb_cxltee_trust_control__DOT__runtime_measurement_digest[0xbU] 
            = Vtb_cxltee_trust_control__ConstPool__CONST_h997e551f_0[0xbU];
        vlSelfRef.tb_cxltee_trust_control__DOT__runtime_security_version = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__debug_policy_ok = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__evidence_error = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_active_key[0U] 
            = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[0U];
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_active_key[1U] 
            = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[1U];
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_active_key[2U] 
            = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[2U];
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_active_key[3U] 
            = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[3U];
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_active_key[4U] 
            = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[4U];
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_active_key[5U] 
            = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[5U];
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_active_key[6U] 
            = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[6U];
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_active_key[7U] 
            = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[7U];
        __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[0U] 
            = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[0U];
        __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[1U] 
            = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[1U];
        __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[2U] 
            = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[2U];
        __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[3U] 
            = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[3U];
        __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[4U] 
            = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[4U];
        __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[5U] 
            = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[5U];
        __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[6U] 
            = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[6U];
        __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[7U] 
            = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[7U];
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_active_key[0U] 
            = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[0U];
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_active_key[1U] 
            = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[1U];
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_active_key[2U] 
            = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[2U];
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_active_key[3U] 
            = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[3U];
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_active_key[4U] 
            = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[4U];
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_active_key[5U] 
            = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[5U];
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_active_key[6U] 
            = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[6U];
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_active_key[7U] 
            = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[7U];
        __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[0U] 
            = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[0U];
        __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[1U] 
            = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[1U];
        __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[2U] 
            = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[2U];
        __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[3U] 
            = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[3U];
        __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[4U] 
            = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[4U];
        __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[5U] 
            = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[5U];
        __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[6U] 
            = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[6U];
        __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[7U] 
            = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[7U];
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_active_valid = 0U;
        __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_valid = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_active_valid = 0U;
        __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_valid = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__key_rotation_error = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__iopmp_locked = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__iopmp_config_error = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_enable = 0U;
        __VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_base__v1 = 1U;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_boot_control__DOT__cmd_valid = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_boot_control__DOT__cmd = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__attestation_authorized = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__measurement_commit = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__security_version = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__debug_commit = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__debug_allow = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_rotate_valid = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_rotate_direction = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_install_valid = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_install_direction = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_install_next = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_install_data[0U] 
            = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[0U];
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_install_data[1U] 
            = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[1U];
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_install_data[2U] 
            = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[2U];
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_install_data[3U] 
            = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[3U];
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_install_data[4U] 
            = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[4U];
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_install_data[5U] 
            = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[5U];
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_install_data[6U] 
            = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[6U];
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__key_install_data[7U] 
            = Vtb_cxltee_trust_control__ConstPool__CONST_h9e67c271_0[7U];
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__iopmp_cfg_write = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__iopmp_cfg_index = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__iopmp_cfg_entry_enable = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__iopmp_base_hi = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__iopmp_base_lo = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__iopmp_limit_hi = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__iopmp_limit_lo = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__iopmp_cfg_source_mask = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__iopmp_cfg_lock = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__attestation_commit = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__attestation_allow = 0U;
    }
    if (__VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__measurement_words__v0) {
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__measurement_words[__VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__measurement_words__v0] 
            = __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__measurement_words__v0;
    }
    if (__VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__measurement_words__v1) {
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__measurement_words[0U] = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__measurement_words[1U] = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__measurement_words[2U] = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__measurement_words[3U] = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__measurement_words[4U] = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__measurement_words[5U] = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__measurement_words[6U] = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__measurement_words[7U] = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__measurement_words[8U] = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__measurement_words[9U] = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__measurement_words[0xaU] = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__measurement_words[0xbU] = 0U;
    }
    vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[0U] 
        = __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[0U];
    vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[1U] 
        = __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[1U];
    vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[2U] 
        = __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[2U];
    vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[3U] 
        = __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[3U];
    vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[4U] 
        = __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[4U];
    vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[5U] 
        = __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[5U];
    vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[6U] 
        = __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[6U];
    vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[7U] 
        = __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key[7U];
    vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[0U] 
        = __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[0U];
    vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[1U] 
        = __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[1U];
    vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[2U] 
        = __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[2U];
    vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[3U] 
        = __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[3U];
    vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[4U] 
        = __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[4U];
    vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[5U] 
        = __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[5U];
    vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[6U] 
        = __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[6U];
    vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[7U] 
        = __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key[7U];
    vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_valid 
        = __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_valid;
    vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_valid 
        = __Vdly__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_valid;
    if (__VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_base__v0) {
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_source_mask[__VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_source_mask__v0] 
            = __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_source_mask__v0;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_limit[__VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_limit__v0] 
            = __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_limit__v0;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_base[__VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_base__v0] 
            = __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_base__v0;
    }
    if (__VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_base__v1) {
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_source_mask[0U] = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_source_mask[1U] = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_source_mask[2U] = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_source_mask[3U] = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_limit[0U] = 0ULL;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_limit[1U] = 0ULL;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_limit[2U] = 0ULL;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_limit[3U] = 0ULL;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_base[0U] = 0ULL;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_base[1U] = 0ULL;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_base[2U] = 0ULL;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_base[3U] = 0ULL;
    }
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
    vlSelfRef.tb_cxltee_trust_control__DOT__keys_ready 
        = ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_active_valid) 
           & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_active_valid));
    vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_boot_control__DOT__u_policy__DOT__persistent_preconditions 
        = ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__runtime_measurement_valid) 
           & ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__debug_policy_ok) 
              & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__iopmp_locked)));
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
    vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__attested_session_id 
        = (((QData)((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__attested_session_hi)) 
            << 0x20U) | (QData)((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__attested_session_lo)));
    vlSelfRef.tb_cxltee_trust_control__DOT__policy_state 
        = __Vdly__tb_cxltee_trust_control__DOT__policy_state;
    if (__VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v0) {
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words[__VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v0] 
            = __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v0;
    }
    if (__VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v1) {
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words[__VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v1] 
            = __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v1;
    }
    if (__VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v2) {
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words[__VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v2] 
            = __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v2;
    }
    if (__VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v3) {
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words[__VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v3] 
            = __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v3;
    }
    if (__VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v4) {
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words[__VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v4] 
            = __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v4;
    }
    if (__VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v5) {
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words[__VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v5] 
            = __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v5;
    }
    if (__VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v6) {
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words[__VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v6] 
            = __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v6;
    }
    if (__VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v7) {
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words[__VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v7] 
            = __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v7;
    }
    if (__VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v8) {
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words[__VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v8] 
            = __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v8;
    }
    if (__VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v9) {
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words[__VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v9] 
            = __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v9;
    }
    if (__VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v10) {
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words[0U] = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words[1U] = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words[2U] = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words[3U] = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words[4U] = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words[5U] = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words[6U] = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words[7U] = 0U;
    }
    if (__VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v18) {
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words[__VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v18] 
            = __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v18;
    }
    if (__VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v19) {
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words[__VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v19] 
            = __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v19;
    }
    if (__VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v20) {
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words[__VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v20] 
            = __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v20;
    }
    if (__VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v21) {
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words[__VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v21] 
            = __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v21;
    }
    if (__VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v22) {
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words[__VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v22] 
            = __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v22;
    }
    if (__VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v23) {
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words[__VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v23] 
            = __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v23;
    }
    if (__VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v24) {
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words[__VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v24] 
            = __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v24;
    }
    if (__VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v25) {
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words[__VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v25] 
            = __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v25;
    }
    if (__VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v26) {
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words[__VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v26] 
            = __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v26;
    }
    if (__VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v27) {
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words[__VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v27] 
            = __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v27;
    }
    if (__VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v28) {
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words[__VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v28] 
            = __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v28;
    }
    if (__VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v29) {
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words[__VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v29] 
            = __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v29;
    }
    if (__VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v30) {
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words[__VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v30] 
            = __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v30;
    }
    if (__VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v31) {
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words[__VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v31] 
            = __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v31;
    }
    if (__VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v32) {
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words[__VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v32] 
            = __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v32;
    }
    if (__VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v33) {
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words[__VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v33] 
            = __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v33;
    }
    if (__VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v34) {
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words[__VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v34] 
            = __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v34;
    }
    if (__VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v35) {
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words[__VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v35] 
            = __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v35;
    }
    if (__VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v36) {
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words[__VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v36] 
            = __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v36;
    }
    if (__VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v37) {
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words[__VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v37] 
            = __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v37;
    }
    if (__VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v38) {
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words[__VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v38] 
            = __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v38;
    }
    if (__VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v39) {
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words[__VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v39] 
            = __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v39;
    }
    if (__VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v40) {
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words[__VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v40] 
            = __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v40;
    }
    if (__VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v41) {
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words[__VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v41] 
            = __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v41;
    }
    if (__VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v42) {
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words[__VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v42] 
            = __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v42;
    }
    if (__VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v43) {
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words[__VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v43] 
            = __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v43;
    }
    if (__VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v44) {
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words[__VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v44] 
            = __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v44;
    }
    if (__VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v45) {
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words[__VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v45] 
            = __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v45;
    }
    if (__VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v46) {
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words[__VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v46] 
            = __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v46;
    }
    if (__VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v47) {
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words[__VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v47] 
            = __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v47;
    }
    if (__VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v48) {
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words[__VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v48] 
            = __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v48;
    }
    if (__VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v49) {
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words[__VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v49] 
            = __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v49;
    }
    if (__VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v50) {
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words[__VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v50] 
            = __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v50;
    }
    if (__VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v51) {
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words[__VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v51] 
            = __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v51;
    }
    if (__VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v52) {
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words[__VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v52] 
            = __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v52;
    }
    if (__VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v53) {
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words[__VdlyDim0__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v53] 
            = __VdlyVal__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v53;
    }
    if (__VdlySet__tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words__v54) {
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words[0U] = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words[1U] = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words[2U] = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words[3U] = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words[4U] = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words[5U] = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words[6U] = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words[7U] = 0U;
    }
    vlSelfRef.tb_cxltee_trust_control__DOT__control_plane_enable 
        = ((3U == (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__policy_state)) 
           | (4U == (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__policy_state)));
    vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT____Vcellinp__u_key_vault__install_authorized 
        = ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__attestation_authorized) 
           & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__control_plane_enable));
}

VL_INLINE_OPT void Vtb_cxltee_trust_control___024root___nba_sequent__TOP__1(Vtb_cxltee_trust_control___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_trust_control__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_trust_control___024root___nba_sequent__TOP__1\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if (vlSelfRef.__VdlySet__tb_cxltee_trust_control__DOT__clk__v0) {
        vlSelfRef.__VdlySet__tb_cxltee_trust_control__DOT__clk__v0 = 0U;
        vlSelfRef.tb_cxltee_trust_control__DOT__clk 
            = vlSelfRef.__VdlyVal__tb_cxltee_trust_control__DOT__clk__v0;
    }
}

VL_INLINE_OPT void Vtb_cxltee_trust_control___024root___nba_comb__TOP__0(Vtb_cxltee_trust_control___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_trust_control__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_trust_control___024root___nba_comb__TOP__0\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Init
    CData/*0:0*/ tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__range_match;
    tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__range_match = 0;
    VlWide<3>/*64:0*/ tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__request_end_extended;
    VL_ZERO_W(65, tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__request_end_extended);
    VlWide<3>/*95:0*/ __Vtemp_4;
    VlWide<3>/*95:0*/ __Vtemp_5;
    VlWide<3>/*95:0*/ __Vtemp_6;
    VlWide<3>/*95:0*/ __Vtemp_7;
    VlWide<3>/*95:0*/ __Vtemp_8;
    // Body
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
    vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__fatal_security_error 
        = (((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__evidence_error) 
            | (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__external_fatal_error)) 
           | ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__iopmp_config_error) 
              | (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__key_rotation_error)));
    vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_boot_control__DOT__u_policy__DOT__run_preconditions 
        = ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_boot_control__DOT__u_policy__DOT__persistent_preconditions) 
           & ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__attestation_authorized) 
              & ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__keys_ready) 
                 & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__session_ready))));
    vlSelfRef.tb_cxltee_trust_control__DOT__security_zeroize 
        = ((0U == (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__policy_state)) 
           | ((5U == (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__policy_state)) 
              | ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__fatal_security_error) 
                 | (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__session_revoke))));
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
        __Vtemp_4[0U] = (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__req_address);
        __Vtemp_4[1U] = (IData)((vlSelfRef.tb_cxltee_trust_control__DOT__req_address 
                                 >> 0x20U));
        __Vtemp_4[2U] = 0U;
        __Vtemp_5[0U] = vlSelfRef.tb_cxltee_trust_control__DOT__req_length_bytes;
        __Vtemp_5[1U] = 0U;
        __Vtemp_5[2U] = 0U;
        VL_ADD_W(3, __Vtemp_6, __Vtemp_4, __Vtemp_5);
        __Vtemp_7[0U] = 1U;
        __Vtemp_7[1U] = 0U;
        __Vtemp_7[2U] = 0U;
        VL_SUB_W(3, __Vtemp_8, __Vtemp_6, __Vtemp_7);
        tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__request_end_extended[0U] 
            = __Vtemp_8[0U];
        tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__request_end_extended[1U] 
            = __Vtemp_8[1U];
        tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__request_end_extended[2U] 
            = (1U & __Vtemp_8[2U]);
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

void Vtb_cxltee_trust_control___024root___timing_resume(Vtb_cxltee_trust_control___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_trust_control__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_trust_control___024root___timing_resume\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((4ULL & vlSelfRef.__VactTriggered.word(0U))) {
        vlSelfRef.__VtrigSched_h7605322c__0.resume(
                                                   "@(negedge tb_cxltee_trust_control.clk)");
    }
    if ((2ULL & vlSelfRef.__VactTriggered.word(0U))) {
        vlSelfRef.__VdlySched.resume();
    }
}

void Vtb_cxltee_trust_control___024root___timing_commit(Vtb_cxltee_trust_control___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_trust_control__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_trust_control___024root___timing_commit\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((! (4ULL & vlSelfRef.__VactTriggered.word(0U)))) {
        vlSelfRef.__VtrigSched_h7605322c__0.commit(
                                                   "@(negedge tb_cxltee_trust_control.clk)");
    }
}

void Vtb_cxltee_trust_control___024root___eval_triggers__act(Vtb_cxltee_trust_control___024root* vlSelf);

bool Vtb_cxltee_trust_control___024root___eval_phase__act(Vtb_cxltee_trust_control___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_trust_control__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_trust_control___024root___eval_phase__act\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Init
    VlTriggerVec<3> __VpreTriggered;
    CData/*0:0*/ __VactExecute;
    // Body
    Vtb_cxltee_trust_control___024root___eval_triggers__act(vlSelf);
    Vtb_cxltee_trust_control___024root___timing_commit(vlSelf);
    __VactExecute = vlSelfRef.__VactTriggered.any();
    if (__VactExecute) {
        __VpreTriggered.andNot(vlSelfRef.__VactTriggered, vlSelfRef.__VnbaTriggered);
        vlSelfRef.__VnbaTriggered.thisOr(vlSelfRef.__VactTriggered);
        Vtb_cxltee_trust_control___024root___timing_resume(vlSelf);
        Vtb_cxltee_trust_control___024root___eval_act(vlSelf);
    }
    return (__VactExecute);
}

bool Vtb_cxltee_trust_control___024root___eval_phase__nba(Vtb_cxltee_trust_control___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_trust_control__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_trust_control___024root___eval_phase__nba\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Init
    CData/*0:0*/ __VnbaExecute;
    // Body
    __VnbaExecute = vlSelfRef.__VnbaTriggered.any();
    if (__VnbaExecute) {
        Vtb_cxltee_trust_control___024root___eval_nba(vlSelf);
        vlSelfRef.__VnbaTriggered.clear();
    }
    return (__VnbaExecute);
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_cxltee_trust_control___024root___dump_triggers__nba(Vtb_cxltee_trust_control___024root* vlSelf);
#endif  // VL_DEBUG
#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_cxltee_trust_control___024root___dump_triggers__act(Vtb_cxltee_trust_control___024root* vlSelf);
#endif  // VL_DEBUG

void Vtb_cxltee_trust_control___024root___eval(Vtb_cxltee_trust_control___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_trust_control__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_trust_control___024root___eval\n"); );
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
            Vtb_cxltee_trust_control___024root___dump_triggers__nba(vlSelf);
#endif
            VL_FATAL_MT("hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 3, "", "NBA region did not converge.");
        }
        __VnbaIterCount = ((IData)(1U) + __VnbaIterCount);
        __VnbaContinue = 0U;
        vlSelfRef.__VactIterCount = 0U;
        vlSelfRef.__VactContinue = 1U;
        while (vlSelfRef.__VactContinue) {
            if (VL_UNLIKELY((0x64U < vlSelfRef.__VactIterCount))) {
#ifdef VL_DEBUG
                Vtb_cxltee_trust_control___024root___dump_triggers__act(vlSelf);
#endif
                VL_FATAL_MT("hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 3, "", "Active region did not converge.");
            }
            vlSelfRef.__VactIterCount = ((IData)(1U) 
                                         + vlSelfRef.__VactIterCount);
            vlSelfRef.__VactContinue = 0U;
            if (Vtb_cxltee_trust_control___024root___eval_phase__act(vlSelf)) {
                vlSelfRef.__VactContinue = 1U;
            }
        }
        if (Vtb_cxltee_trust_control___024root___eval_phase__nba(vlSelf)) {
            __VnbaContinue = 1U;
        }
    }
}

#ifdef VL_DEBUG
void Vtb_cxltee_trust_control___024root___eval_debug_assertions(Vtb_cxltee_trust_control___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_trust_control__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_trust_control___024root___eval_debug_assertions\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
}
#endif  // VL_DEBUG
