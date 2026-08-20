// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_secure_session_cdc.h for the primary calling header

#include "Vtb_secure_session_cdc__pch.h"
#include "Vtb_secure_session_cdc__Syms.h"
#include "Vtb_secure_session_cdc___024root.h"

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_secure_session_cdc___024root___dump_triggers__act(Vtb_secure_session_cdc___024root* vlSelf);
#endif  // VL_DEBUG

void Vtb_secure_session_cdc___024root___eval_triggers__act(Vtb_secure_session_cdc___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_secure_session_cdc__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_secure_session_cdc___024root___eval_triggers__act\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    CData/*0:0*/ __Vtrigcurrexpr_h16d0f798__0;
    __Vtrigcurrexpr_h16d0f798__0 = 0;
    __Vtrigcurrexpr_h16d0f798__0 = (2U == vlSelfRef.tb_secure_session_cdc__DOT__update_count);
    vlSelfRef.__VactTriggered.set(0U, ((IData)(vlSelfRef.tb_secure_session_cdc__DOT__dst_clk) 
                                       & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_secure_session_cdc__DOT__dst_clk__0))));
    vlSelfRef.__VactTriggered.set(1U, (((IData)(vlSelfRef.tb_secure_session_cdc__DOT__src_clk) 
                                        & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_secure_session_cdc__DOT__src_clk__0))) 
                                       | ((~ (IData)(vlSelfRef.tb_secure_session_cdc__DOT__src_rst_n)) 
                                          & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_secure_session_cdc__DOT__src_rst_n__0))));
    vlSelfRef.__VactTriggered.set(2U, (((IData)(vlSelfRef.tb_secure_session_cdc__DOT__dst_clk) 
                                        & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_secure_session_cdc__DOT__dst_clk__0))) 
                                       | ((~ (IData)(vlSelfRef.tb_secure_session_cdc__DOT__dst_rst_n)) 
                                          & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_secure_session_cdc__DOT__dst_rst_n__0))));
    vlSelfRef.__VactTriggered.set(3U, ((IData)(vlSelfRef.tb_secure_session_cdc__DOT__src_clk) 
                                       & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_secure_session_cdc__DOT__src_clk__0))));
    vlSelfRef.__VactTriggered.set(4U, ((~ (IData)(vlSelfRef.tb_secure_session_cdc__DOT__src_clk)) 
                                       & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_secure_session_cdc__DOT__src_clk__0)));
    vlSelfRef.__VactTriggered.set(5U, ((IData)(vlSelfRef.tb_secure_session_cdc__DOT__session_update_dst) 
                                       != (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_secure_session_cdc__DOT__session_update_dst__0)));
    vlSelfRef.__VactTriggered.set(6U, ((~ (IData)(vlSelfRef.tb_secure_session_cdc__DOT__dst_clk)) 
                                       & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_secure_session_cdc__DOT__dst_clk__0)));
    vlSelfRef.__VactTriggered.set(7U, ((IData)(__Vtrigcurrexpr_h16d0f798__0) 
                                       != (IData)(vlSelfRef.__Vtrigprevexpr_h16d0f798__0)));
    vlSelfRef.__VactTriggered.set(8U, ((IData)(vlSelfRef.tb_secure_session_cdc__DOT__session_revoke_dst) 
                                       != (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_secure_session_cdc__DOT__session_revoke_dst__0)));
    vlSelfRef.__VactTriggered.set(9U, vlSelfRef.__VdlySched.awaitingCurrentTime());
    vlSelfRef.__Vtrigprevexpr___TOP__tb_secure_session_cdc__DOT__dst_clk__0 
        = vlSelfRef.tb_secure_session_cdc__DOT__dst_clk;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_secure_session_cdc__DOT__src_clk__0 
        = vlSelfRef.tb_secure_session_cdc__DOT__src_clk;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_secure_session_cdc__DOT__src_rst_n__0 
        = vlSelfRef.tb_secure_session_cdc__DOT__src_rst_n;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_secure_session_cdc__DOT__dst_rst_n__0 
        = vlSelfRef.tb_secure_session_cdc__DOT__dst_rst_n;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_secure_session_cdc__DOT__session_update_dst__0 
        = vlSelfRef.tb_secure_session_cdc__DOT__session_update_dst;
    vlSelfRef.__Vtrigprevexpr_h16d0f798__0 = __Vtrigcurrexpr_h16d0f798__0;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_secure_session_cdc__DOT__session_revoke_dst__0 
        = vlSelfRef.tb_secure_session_cdc__DOT__session_revoke_dst;
    if (VL_UNLIKELY((1U & (~ (IData)(vlSelfRef.__VactDidInit))))) {
        vlSelfRef.__VactDidInit = 1U;
        vlSelfRef.__VactTriggered.set(5U, 1U);
        vlSelfRef.__VactTriggered.set(7U, 1U);
        vlSelfRef.__VactTriggered.set(8U, 1U);
    }
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vtb_secure_session_cdc___024root___dump_triggers__act(vlSelf);
    }
#endif
}
