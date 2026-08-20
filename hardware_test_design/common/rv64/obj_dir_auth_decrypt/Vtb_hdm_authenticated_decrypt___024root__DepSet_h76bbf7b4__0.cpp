// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_hdm_authenticated_decrypt.h for the primary calling header

#include "Vtb_hdm_authenticated_decrypt__pch.h"
#include "Vtb_hdm_authenticated_decrypt__Syms.h"
#include "Vtb_hdm_authenticated_decrypt___024root.h"

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_hdm_authenticated_decrypt___024root___dump_triggers__act(Vtb_hdm_authenticated_decrypt___024root* vlSelf);
#endif  // VL_DEBUG

void Vtb_hdm_authenticated_decrypt___024root___eval_triggers__act(Vtb_hdm_authenticated_decrypt___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_authenticated_decrypt__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_authenticated_decrypt___024root___eval_triggers__act\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    CData/*0:0*/ __Vtrigcurrexpr_h982cb61e__0;
    __Vtrigcurrexpr_h982cb61e__0 = 0;
    CData/*0:0*/ __Vtrigcurrexpr_h70d14270__0;
    __Vtrigcurrexpr_h70d14270__0 = 0;
    CData/*0:0*/ __Vtrigcurrexpr_h1e8d25ba__0;
    __Vtrigcurrexpr_h1e8d25ba__0 = 0;
    __Vtrigcurrexpr_h982cb61e__0 = (1U == vlSelfRef.tb_hdm_authenticated_decrypt__DOT__accepted_count);
    __Vtrigcurrexpr_h70d14270__0 = (8U == vlSelfRef.tb_hdm_authenticated_decrypt__DOT__received_count);
    __Vtrigcurrexpr_h1e8d25ba__0 = (1U == vlSelfRef.tb_hdm_authenticated_decrypt__DOT__rejected_count);
    vlSelfRef.__VactTriggered.set(0U, ((IData)(vlSelfRef.tb_hdm_authenticated_decrypt__DOT__clk) 
                                       & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_hdm_authenticated_decrypt__DOT__clk__0))));
    vlSelfRef.__VactTriggered.set(1U, (((IData)(vlSelfRef.tb_hdm_authenticated_decrypt__DOT__clk) 
                                        & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_hdm_authenticated_decrypt__DOT__clk__0))) 
                                       | ((~ (IData)(vlSelfRef.tb_hdm_authenticated_decrypt__DOT__rst_n)) 
                                          & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_hdm_authenticated_decrypt__DOT__rst_n__0))));
    vlSelfRef.__VactTriggered.set(2U, ((~ (IData)(vlSelfRef.tb_hdm_authenticated_decrypt__DOT__clk)) 
                                       & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_hdm_authenticated_decrypt__DOT__clk__0)));
    vlSelfRef.__VactTriggered.set(3U, ((IData)(__Vtrigcurrexpr_h982cb61e__0) 
                                       != (IData)(vlSelfRef.__Vtrigprevexpr_h982cb61e__0)));
    vlSelfRef.__VactTriggered.set(4U, ((IData)(__Vtrigcurrexpr_h70d14270__0) 
                                       != (IData)(vlSelfRef.__Vtrigprevexpr_h70d14270__0)));
    vlSelfRef.__VactTriggered.set(5U, ((IData)(__Vtrigcurrexpr_h1e8d25ba__0) 
                                       != (IData)(vlSelfRef.__Vtrigprevexpr_h1e8d25ba__0)));
    vlSelfRef.__VactTriggered.set(6U, vlSelfRef.__VdlySched.awaitingCurrentTime());
    vlSelfRef.__Vtrigprevexpr___TOP__tb_hdm_authenticated_decrypt__DOT__clk__0 
        = vlSelfRef.tb_hdm_authenticated_decrypt__DOT__clk;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_hdm_authenticated_decrypt__DOT__rst_n__0 
        = vlSelfRef.tb_hdm_authenticated_decrypt__DOT__rst_n;
    vlSelfRef.__Vtrigprevexpr_h982cb61e__0 = __Vtrigcurrexpr_h982cb61e__0;
    vlSelfRef.__Vtrigprevexpr_h70d14270__0 = __Vtrigcurrexpr_h70d14270__0;
    vlSelfRef.__Vtrigprevexpr_h1e8d25ba__0 = __Vtrigcurrexpr_h1e8d25ba__0;
    if (VL_UNLIKELY((1U & (~ (IData)(vlSelfRef.__VactDidInit))))) {
        vlSelfRef.__VactDidInit = 1U;
        vlSelfRef.__VactTriggered.set(3U, 1U);
        vlSelfRef.__VactTriggered.set(4U, 1U);
        vlSelfRef.__VactTriggered.set(5U, 1U);
    }
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vtb_hdm_authenticated_decrypt___024root___dump_triggers__act(vlSelf);
    }
#endif
}
