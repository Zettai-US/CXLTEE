// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_stream_router.h for the primary calling header

#include "Vtb_stream_router__pch.h"
#include "Vtb_stream_router__Syms.h"
#include "Vtb_stream_router___024root.h"

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_stream_router___024root___dump_triggers__stl(Vtb_stream_router___024root* vlSelf);
#endif  // VL_DEBUG

VL_ATTR_COLD void Vtb_stream_router___024root___eval_triggers__stl(Vtb_stream_router___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_stream_router__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_stream_router___024root___eval_triggers__stl\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__VstlTriggered.set(0U, (IData)(vlSelfRef.__VstlFirstIteration));
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vtb_stream_router___024root___dump_triggers__stl(vlSelf);
    }
#endif
}
