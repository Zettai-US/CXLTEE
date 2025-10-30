// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_rv64_cxl_bridge_with_bfm.h for the primary calling header

#include "Vtb_rv64_cxl_bridge_with_bfm__pch.h"
#include "Vtb_rv64_cxl_bridge_with_bfm__Syms.h"
#include "Vtb_rv64_cxl_bridge_with_bfm___024root.h"

VL_ATTR_COLD void Vtb_rv64_cxl_bridge_with_bfm___024root___eval_initial__TOP(Vtb_rv64_cxl_bridge_with_bfm___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_rv64_cxl_bridge_with_bfm__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_rv64_cxl_bridge_with_bfm___024root___eval_initial__TOP\n"); );
    // Init
    VlWide<5>/*159:0*/ __Vtemp_1;
    // Body
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__base_start_address = 0x20000000000ULL;
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__enable_coherence = 1U;
    __Vtemp_1[0U] = 0x2e766364U;
    __Vtemp_1[1U] = 0x69646765U;
    __Vtemp_1[2U] = 0x6c5f6272U;
    __Vtemp_1[3U] = 0x345f6378U;
    __Vtemp_1[4U] = 0x727636U;
    vlSymsp->_vm_contextp__->dumpfile(VL_CVT_PACK_STR_NW(5, __Vtemp_1));
    vlSymsp->_traceDumpOpen();
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_rv64_cxl_bridge_with_bfm___024root___dump_triggers__stl(Vtb_rv64_cxl_bridge_with_bfm___024root* vlSelf);
#endif  // VL_DEBUG

VL_ATTR_COLD void Vtb_rv64_cxl_bridge_with_bfm___024root___eval_triggers__stl(Vtb_rv64_cxl_bridge_with_bfm___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_rv64_cxl_bridge_with_bfm__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_rv64_cxl_bridge_with_bfm___024root___eval_triggers__stl\n"); );
    // Body
    vlSelf->__VstlTriggered.set(0U, (IData)(vlSelf->__VstlFirstIteration));
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vtb_rv64_cxl_bridge_with_bfm___024root___dump_triggers__stl(vlSelf);
    }
#endif
}
