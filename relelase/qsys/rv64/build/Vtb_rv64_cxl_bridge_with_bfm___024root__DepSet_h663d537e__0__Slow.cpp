// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_rv64_cxl_bridge_with_bfm.h for the primary calling header

#include "Vtb_rv64_cxl_bridge_with_bfm__pch.h"
#include "Vtb_rv64_cxl_bridge_with_bfm___024root.h"

VL_ATTR_COLD void Vtb_rv64_cxl_bridge_with_bfm___024root___eval_static__TOP(Vtb_rv64_cxl_bridge_with_bfm___024root* vlSelf);

VL_ATTR_COLD void Vtb_rv64_cxl_bridge_with_bfm___024root___eval_static(Vtb_rv64_cxl_bridge_with_bfm___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_rv64_cxl_bridge_with_bfm__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_rv64_cxl_bridge_with_bfm___024root___eval_static\n"); );
    // Body
    Vtb_rv64_cxl_bridge_with_bfm___024root___eval_static__TOP(vlSelf);
    vlSelf->__Vm_traceActivity[3U] = 1U;
    vlSelf->__Vm_traceActivity[2U] = 1U;
    vlSelf->__Vm_traceActivity[1U] = 1U;
    vlSelf->__Vm_traceActivity[0U] = 1U;
}

VL_ATTR_COLD void Vtb_rv64_cxl_bridge_with_bfm___024root___eval_static__TOP(Vtb_rv64_cxl_bridge_with_bfm___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_rv64_cxl_bridge_with_bfm__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_rv64_cxl_bridge_with_bfm___024root___eval_static__TOP\n"); );
    // Body
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__test_passed = 0U;
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__test_failed = 0U;
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__next_source_id = 0U;
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__acquire_count = 0U;
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__get_count = 0U;
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__put_count = 0U;
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__grant_count = 0U;
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__probe_count = 0U;
}

VL_ATTR_COLD void Vtb_rv64_cxl_bridge_with_bfm___024root___eval_final(Vtb_rv64_cxl_bridge_with_bfm___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_rv64_cxl_bridge_with_bfm__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_rv64_cxl_bridge_with_bfm___024root___eval_final\n"); );
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_rv64_cxl_bridge_with_bfm___024root___dump_triggers__stl(Vtb_rv64_cxl_bridge_with_bfm___024root* vlSelf);
#endif  // VL_DEBUG
VL_ATTR_COLD bool Vtb_rv64_cxl_bridge_with_bfm___024root___eval_phase__stl(Vtb_rv64_cxl_bridge_with_bfm___024root* vlSelf);

VL_ATTR_COLD void Vtb_rv64_cxl_bridge_with_bfm___024root___eval_settle(Vtb_rv64_cxl_bridge_with_bfm___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_rv64_cxl_bridge_with_bfm__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_rv64_cxl_bridge_with_bfm___024root___eval_settle\n"); );
    // Init
    IData/*31:0*/ __VstlIterCount;
    CData/*0:0*/ __VstlContinue;
    // Body
    __VstlIterCount = 0U;
    vlSelf->__VstlFirstIteration = 1U;
    __VstlContinue = 1U;
    while (__VstlContinue) {
        if (VL_UNLIKELY((0x64U < __VstlIterCount))) {
#ifdef VL_DEBUG
            Vtb_rv64_cxl_bridge_with_bfm___024root___dump_triggers__stl(vlSelf);
#endif
            VL_FATAL_MT("tb_rv64_cxl_bridge_with_bfm.sv", 9, "", "Settle region did not converge.");
        }
        __VstlIterCount = ((IData)(1U) + __VstlIterCount);
        __VstlContinue = 0U;
        if (Vtb_rv64_cxl_bridge_with_bfm___024root___eval_phase__stl(vlSelf)) {
            __VstlContinue = 1U;
        }
        vlSelf->__VstlFirstIteration = 0U;
    }
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_rv64_cxl_bridge_with_bfm___024root___dump_triggers__stl(Vtb_rv64_cxl_bridge_with_bfm___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_rv64_cxl_bridge_with_bfm__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_rv64_cxl_bridge_with_bfm___024root___dump_triggers__stl\n"); );
    // Body
    if ((1U & (~ (IData)(vlSelf->__VstlTriggered.any())))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelf->__VstlTriggered.word(0U))) {
        VL_DBG_MSGF("         'stl' region trigger index 0 is active: Internal 'stl' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD void Vtb_rv64_cxl_bridge_with_bfm___024root___stl_sequent__TOP__0(Vtb_rv64_cxl_bridge_with_bfm___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_rv64_cxl_bridge_with_bfm__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_rv64_cxl_bridge_with_bfm___024root___stl_sequent__TOP__0\n"); );
    // Body
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_pending = 0U;
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id = 0U;
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk5__DOT__i = 0U;
    {
        while (VL_GTS_III(32, 0x10U, vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk5__DOT__i)) {
            if (((((0x257fU >= ((IData)(0x257U) + (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk5__DOT__i)))) 
                   && (1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                             (((IData)(0x257U) + (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk5__DOT__i))) 
                              >> 5U)] >> (0x1fU & ((IData)(0x257U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x258U) 
                                                       * vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk5__DOT__i))))))) 
                  & (3U == ((0x257fU >= ((IData)(0x203U) 
                                         + (0x3fffU 
                                            & ((IData)(0x258U) 
                                               * vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk5__DOT__i))))
                             ? (7U & (((0U == (0x1fU 
                                               & ((IData)(0x203U) 
                                                  + 
                                                  (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk5__DOT__i)))))
                                        ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                                (((IData)(0x205U) 
                                                  + 
                                                  (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk5__DOT__i))) 
                                                 >> 5U)] 
                                                << 
                                                ((IData)(0x20U) 
                                                 - 
                                                 (0x1fU 
                                                  & ((IData)(0x203U) 
                                                     + 
                                                     (0x3fffU 
                                                      & ((IData)(0x258U) 
                                                         * vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk5__DOT__i))))))) 
                                      | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                         (((IData)(0x203U) 
                                           + (0x3fffU 
                                              & ((IData)(0x258U) 
                                                 * vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk5__DOT__i))) 
                                          >> 5U)] >> 
                                         (0x1fU & ((IData)(0x203U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x258U) 
                                                       * vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk5__DOT__i)))))))
                             : 0U))) & (~ ((0x257fU 
                                            >= ((IData)(0x202U) 
                                                + (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk5__DOT__i)))) 
                                           && (1U & 
                                               (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                                (((IData)(0x202U) 
                                                  + 
                                                  (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk5__DOT__i))) 
                                                 >> 5U)] 
                                                >> 
                                                (0x1fU 
                                                 & ((IData)(0x202U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x258U) 
                                                        * vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk5__DOT__i)))))))))) {
                vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_pending = 1U;
                vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id 
                    = (0xfU & vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk5__DOT__i);
                goto __Vlabel1;
            }
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk5__DOT__i 
                = ((IData)(1U) + vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk5__DOT__i);
        }
        __Vlabel1: ;
    }
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_pending = 0U;
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id = 0U;
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk6__DOT__i = 0U;
    {
        while (VL_GTS_III(32, 0x10U, vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk6__DOT__i)) {
            if ((((0x257fU >= ((IData)(0x257U) + (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk6__DOT__i)))) 
                  && (1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                            (((IData)(0x257U) + (0x3fffU 
                                                 & ((IData)(0x258U) 
                                                    * vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk6__DOT__i))) 
                             >> 5U)] >> (0x1fU & ((IData)(0x257U) 
                                                  + 
                                                  (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk6__DOT__i))))))) 
                 & (4U == ((0x257fU >= ((IData)(0x203U) 
                                        + (0x3fffU 
                                           & ((IData)(0x258U) 
                                              * vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk6__DOT__i))))
                            ? (7U & (((0U == (0x1fU 
                                              & ((IData)(0x203U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk6__DOT__i)))))
                                       ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                               (((IData)(0x205U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk6__DOT__i))) 
                                                >> 5U)] 
                                               << ((IData)(0x20U) 
                                                   - 
                                                   (0x1fU 
                                                    & ((IData)(0x203U) 
                                                       + 
                                                       (0x3fffU 
                                                        & ((IData)(0x258U) 
                                                           * vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk6__DOT__i))))))) 
                                     | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                        (((IData)(0x203U) 
                                          + (0x3fffU 
                                             & ((IData)(0x258U) 
                                                * vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk6__DOT__i))) 
                                         >> 5U)] >> 
                                        (0x1fU & ((IData)(0x203U) 
                                                  + 
                                                  (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk6__DOT__i)))))))
                            : 0U)))) {
                vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_pending = 1U;
                vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id 
                    = (0xfU & vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk6__DOT__i);
                goto __Vlabel2;
            }
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk6__DOT__i 
                = ((IData)(1U) + vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk6__DOT__i);
        }
        __Vlabel2: ;
    }
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__lookup_tracker_id = 0U;
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__tracker_lookup_valid = 0U;
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk2__DOT__i = 0U;
    {
        while (VL_GTS_III(32, 0x10U, vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk2__DOT__i)) {
            if ((((0x257fU >= ((IData)(0x257U) + (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk2__DOT__i)))) 
                  && (1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                            (((IData)(0x257U) + (0x3fffU 
                                                 & ((IData)(0x258U) 
                                                    * vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk2__DOT__i))) 
                             >> 5U)] >> (0x1fU & ((IData)(0x257U) 
                                                  + 
                                                  (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk2__DOT__i))))))) 
                 & (((0x257fU >= ((IData)(0x243U) + 
                                  (0x3fffU & ((IData)(0x258U) 
                                              * vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk2__DOT__i))))
                      ? (0xfffU & (((0U == (0x1fU & 
                                            ((IData)(0x243U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk2__DOT__i)))))
                                     ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                             (((IData)(0x24eU) 
                                               + (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk2__DOT__i))) 
                                              >> 5U)] 
                                             << ((IData)(0x20U) 
                                                 - 
                                                 (0x1fU 
                                                  & ((IData)(0x243U) 
                                                     + 
                                                     (0x3fffU 
                                                      & ((IData)(0x258U) 
                                                         * vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk2__DOT__i))))))) 
                                   | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                      (((IData)(0x243U) 
                                        + (0x3fffU 
                                           & ((IData)(0x258U) 
                                              * vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk2__DOT__i))) 
                                       >> 5U)] >> (0x1fU 
                                                   & ((IData)(0x243U) 
                                                      + 
                                                      (0x3fffU 
                                                       & ((IData)(0x258U) 
                                                          * vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk2__DOT__i)))))))
                      : 0U) == (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rid)))) {
                vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__lookup_tracker_id 
                    = (0xfU & vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk2__DOT__i);
                vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__tracker_lookup_valid = 1U;
                goto __Vlabel3;
            }
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk2__DOT__i 
                = ((IData)(1U) + vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk2__DOT__i);
        }
        __Vlabel3: ;
    }
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__b_tracker_valid = 0U;
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__b_tracker_id = 0U;
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk7__DOT__i = 0U;
    {
        while (VL_GTS_III(32, 0x10U, vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk7__DOT__i)) {
            if ((((0x257fU >= ((IData)(0x257U) + (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk7__DOT__i)))) 
                  && (1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                            (((IData)(0x257U) + (0x3fffU 
                                                 & ((IData)(0x258U) 
                                                    * vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk7__DOT__i))) 
                             >> 5U)] >> (0x1fU & ((IData)(0x257U) 
                                                  + 
                                                  (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk7__DOT__i))))))) 
                 & (((0x257fU >= ((IData)(0x243U) + 
                                  (0x3fffU & ((IData)(0x258U) 
                                              * vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk7__DOT__i))))
                      ? (0xfffU & (((0U == (0x1fU & 
                                            ((IData)(0x243U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk7__DOT__i)))))
                                     ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                             (((IData)(0x24eU) 
                                               + (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk7__DOT__i))) 
                                              >> 5U)] 
                                             << ((IData)(0x20U) 
                                                 - 
                                                 (0x1fU 
                                                  & ((IData)(0x243U) 
                                                     + 
                                                     (0x3fffU 
                                                      & ((IData)(0x258U) 
                                                         * vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk7__DOT__i))))))) 
                                   | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                      (((IData)(0x243U) 
                                        + (0x3fffU 
                                           & ((IData)(0x258U) 
                                              * vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk7__DOT__i))) 
                                       >> 5U)] >> (0x1fU 
                                                   & ((IData)(0x243U) 
                                                      + 
                                                      (0x3fffU 
                                                       & ((IData)(0x258U) 
                                                          * vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk7__DOT__i)))))))
                      : 0U) == (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_bid)))) {
                vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__b_tracker_valid = 1U;
                vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__b_tracker_id 
                    = (0xfU & vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk7__DOT__i);
                goto __Vlabel4;
            }
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk7__DOT__i 
                = ((IData)(1U) + vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk7__DOT__i);
        }
        __Vlabel4: ;
    }
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__e_tracker_valid = 0U;
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__e_tracker_id = 0U;
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk9__DOT__i = 0U;
    {
        while (VL_GTS_III(32, 0x10U, vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk9__DOT__i)) {
            if ((((0x257fU >= ((IData)(0x257U) + (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk9__DOT__i)))) 
                  && (1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                            (((IData)(0x257U) + (0x3fffU 
                                                 & ((IData)(0x258U) 
                                                    * vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk9__DOT__i))) 
                             >> 5U)] >> (0x1fU & ((IData)(0x257U) 
                                                  + 
                                                  (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk9__DOT__i))))))) 
                 & (((0x257fU >= ((IData)(0x243U) + 
                                  (0x3fffU & ((IData)(0x258U) 
                                              * vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk9__DOT__i))))
                      ? (0xfffU & (((0U == (0x1fU & 
                                            ((IData)(0x243U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk9__DOT__i)))))
                                     ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                             (((IData)(0x24eU) 
                                               + (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk9__DOT__i))) 
                                              >> 5U)] 
                                             << ((IData)(0x20U) 
                                                 - 
                                                 (0x1fU 
                                                  & ((IData)(0x243U) 
                                                     + 
                                                     (0x3fffU 
                                                      & ((IData)(0x258U) 
                                                         * vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk9__DOT__i))))))) 
                                   | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                      (((IData)(0x243U) 
                                        + (0x3fffU 
                                           & ((IData)(0x258U) 
                                              * vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk9__DOT__i))) 
                                       >> 5U)] >> (0x1fU 
                                                   & ((IData)(0x243U) 
                                                      + 
                                                      (0x3fffU 
                                                       & ((IData)(0x258U) 
                                                          * vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk9__DOT__i)))))))
                      : 0U) == (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_e_sink)))) {
                vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__e_tracker_valid = 1U;
                vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__e_tracker_id 
                    = (0xfU & vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk9__DOT__i);
                goto __Vlabel5;
            }
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk9__DOT__i 
                = ((IData)(1U) + vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk9__DOT__i);
        }
        __Vlabel5: ;
    }
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id = 0U;
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__tracker_alloc_valid = 0U;
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk1__DOT__i = 0U;
    {
        while (VL_GTS_III(32, 0x10U, vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk1__DOT__i)) {
            if ((1U & ((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__tracker_free) 
                       >> (0xfU & vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk1__DOT__i)))) {
                vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id 
                    = (0xfU & vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk1__DOT__i);
                vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__tracker_alloc_valid = 1U;
                goto __Vlabel6;
            }
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk1__DOT__i 
                = ((IData)(1U) + vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk1__DOT__i);
        }
        __Vlabel6: ;
    }
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ar_pending = 0U;
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ar_tracker_id = 0U;
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk4__DOT__i = 0U;
    {
        while (VL_GTS_III(32, 0x10U, vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk4__DOT__i)) {
            if (((((0x257fU >= ((IData)(0x257U) + (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk4__DOT__i)))) 
                   && (1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                             (((IData)(0x257U) + (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk4__DOT__i))) 
                              >> 5U)] >> (0x1fU & ((IData)(0x257U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x258U) 
                                                       * vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk4__DOT__i))))))) 
                  & (1U == ((0x257fU >= ((IData)(0x203U) 
                                         + (0x3fffU 
                                            & ((IData)(0x258U) 
                                               * vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk4__DOT__i))))
                             ? (7U & (((0U == (0x1fU 
                                               & ((IData)(0x203U) 
                                                  + 
                                                  (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk4__DOT__i)))))
                                        ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                                (((IData)(0x205U) 
                                                  + 
                                                  (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk4__DOT__i))) 
                                                 >> 5U)] 
                                                << 
                                                ((IData)(0x20U) 
                                                 - 
                                                 (0x1fU 
                                                  & ((IData)(0x203U) 
                                                     + 
                                                     (0x3fffU 
                                                      & ((IData)(0x258U) 
                                                         * vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk4__DOT__i))))))) 
                                      | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                         (((IData)(0x203U) 
                                           + (0x3fffU 
                                              & ((IData)(0x258U) 
                                                 * vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk4__DOT__i))) 
                                          >> 5U)] >> 
                                         (0x1fU & ((IData)(0x203U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x258U) 
                                                       * vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk4__DOT__i)))))))
                             : 0U))) & ((0x257fU >= 
                                         ((IData)(0x202U) 
                                          + (0x3fffU 
                                             & ((IData)(0x258U) 
                                                * vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk4__DOT__i)))) 
                                        && (1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                                  (((IData)(0x202U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x258U) 
                                                        * vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk4__DOT__i))) 
                                                   >> 5U)] 
                                                  >> 
                                                  (0x1fU 
                                                   & ((IData)(0x202U) 
                                                      + 
                                                      (0x3fffU 
                                                       & ((IData)(0x258U) 
                                                          * vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk4__DOT__i))))))))) {
                vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ar_pending = 1U;
                vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ar_tracker_id 
                    = (0xfU & vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk4__DOT__i);
                goto __Vlabel7;
            }
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk4__DOT__i 
                = ((IData)(1U) + vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk4__DOT__i);
        }
        __Vlabel7: ;
    }
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_pending = 0U;
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id = 0U;
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk8__DOT__i = 0U;
    {
        while (VL_GTS_III(32, 0x10U, vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk8__DOT__i)) {
            if ((((0x257fU >= ((IData)(0x257U) + (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk8__DOT__i)))) 
                  && (1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                            (((IData)(0x257U) + (0x3fffU 
                                                 & ((IData)(0x258U) 
                                                    * vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk8__DOT__i))) 
                             >> 5U)] >> (0x1fU & ((IData)(0x257U) 
                                                  + 
                                                  (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk8__DOT__i))))))) 
                 & (6U == ((0x257fU >= ((IData)(0x203U) 
                                        + (0x3fffU 
                                           & ((IData)(0x258U) 
                                              * vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk8__DOT__i))))
                            ? (7U & (((0U == (0x1fU 
                                              & ((IData)(0x203U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk8__DOT__i)))))
                                       ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                               (((IData)(0x205U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk8__DOT__i))) 
                                                >> 5U)] 
                                               << ((IData)(0x20U) 
                                                   - 
                                                   (0x1fU 
                                                    & ((IData)(0x203U) 
                                                       + 
                                                       (0x3fffU 
                                                        & ((IData)(0x258U) 
                                                           * vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk8__DOT__i))))))) 
                                     | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                        (((IData)(0x203U) 
                                          + (0x3fffU 
                                             & ((IData)(0x258U) 
                                                * vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk8__DOT__i))) 
                                         >> 5U)] >> 
                                        (0x1fU & ((IData)(0x203U) 
                                                  + 
                                                  (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk8__DOT__i)))))))
                            : 0U)))) {
                vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_pending = 1U;
                vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id 
                    = (0xfU & vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk8__DOT__i);
                goto __Vlabel8;
            }
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk8__DOT__i 
                = ((IData)(1U) + vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk8__DOT__i);
        }
        __Vlabel8: ;
    }
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_ready 
        = ((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__tracker_alloc_valid) 
           & ((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__enable_coherence) 
              | ((4U == (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_opcode)) 
                 | (0U == (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_opcode)))));
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_arid 
        = ((0x257fU >= ((IData)(0x243U) + (0x3fffU 
                                           & ((IData)(0x258U) 
                                              * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ar_tracker_id)))))
            ? (0xfffU & (((0U == (0x1fU & ((IData)(0x243U) 
                                           + (0x3fffU 
                                              & ((IData)(0x258U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ar_tracker_id))))))
                           ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                   (((IData)(0x24eU) 
                                     + (0x3fffU & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ar_tracker_id)))) 
                                    >> 5U)] << ((IData)(0x20U) 
                                                - (0x1fU 
                                                   & ((IData)(0x243U) 
                                                      + 
                                                      (0x3fffU 
                                                       & ((IData)(0x258U) 
                                                          * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ar_tracker_id)))))))) 
                         | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                            (((IData)(0x243U) + (0x3fffU 
                                                 & ((IData)(0x258U) 
                                                    * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ar_tracker_id)))) 
                             >> 5U)] >> (0x1fU & ((IData)(0x243U) 
                                                  + 
                                                  (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ar_tracker_id))))))))
            : 0U);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_araddr 
        = (0xfffffffffffffULL & (((0x257fU >= ((IData)(0x20fU) 
                                               + (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ar_tracker_id)))))
                                   ? (((QData)((IData)(
                                                       vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                                       (((IData)(0x242U) 
                                                         + 
                                                         (0x3fffU 
                                                          & ((IData)(0x258U) 
                                                             * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ar_tracker_id)))) 
                                                        >> 5U)])) 
                                       << ((0U == (0x1fU 
                                                   & ((IData)(0x20fU) 
                                                      + 
                                                      (0x3fffU 
                                                       & ((IData)(0x258U) 
                                                          * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ar_tracker_id))))))
                                            ? 0x20U
                                            : ((IData)(0x40U) 
                                               - (0x1fU 
                                                  & ((IData)(0x20fU) 
                                                     + 
                                                     (0x3fffU 
                                                      & ((IData)(0x258U) 
                                                         * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ar_tracker_id)))))))) 
                                      | (((0U == (0x1fU 
                                                  & ((IData)(0x20fU) 
                                                     + 
                                                     (0x3fffU 
                                                      & ((IData)(0x258U) 
                                                         * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ar_tracker_id))))))
                                           ? 0ULL : 
                                          ((QData)((IData)(
                                                           vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                                           (((IData)(0x22eU) 
                                                             + 
                                                             (0x3fffU 
                                                              & ((IData)(0x258U) 
                                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ar_tracker_id)))) 
                                                            >> 5U)])) 
                                           << ((IData)(0x20U) 
                                               - (0x1fU 
                                                  & ((IData)(0x20fU) 
                                                     + 
                                                     (0x3fffU 
                                                      & ((IData)(0x258U) 
                                                         * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ar_tracker_id)))))))) 
                                         | ((QData)((IData)(
                                                            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                                            (((IData)(0x20fU) 
                                                              + 
                                                              (0x3fffU 
                                                               & ((IData)(0x258U) 
                                                                  * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ar_tracker_id)))) 
                                                             >> 5U)])) 
                                            >> (0x1fU 
                                                & ((IData)(0x20fU) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x258U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ar_tracker_id))))))))
                                   : 0ULL) + vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__base_start_address));
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_aruser 
        = ((7U & (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_aruser)) 
           | (8U & ((~ (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__enable_coherence)) 
                    << 3U)));
    VL_ASSIGNSEL_II(5,3,0U, vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_aruser, 
                    (((6U == ((0x257fU >= ((IData)(0x209U) 
                                           + (0x3fffU 
                                              & ((IData)(0x258U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ar_tracker_id)))))
                               ? (7U & (((0U == (0x1fU 
                                                 & ((IData)(0x209U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x258U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ar_tracker_id))))))
                                          ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                                  (((IData)(0x20bU) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x258U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ar_tracker_id)))) 
                                                   >> 5U)] 
                                                  << 
                                                  ((IData)(0x20U) 
                                                   - 
                                                   (0x1fU 
                                                    & ((IData)(0x209U) 
                                                       + 
                                                       (0x3fffU 
                                                        & ((IData)(0x258U) 
                                                           * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ar_tracker_id)))))))) 
                                        | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                           (((IData)(0x209U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ar_tracker_id)))) 
                                            >> 5U)] 
                                           >> (0x1fU 
                                               & ((IData)(0x209U) 
                                                  + 
                                                  (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ar_tracker_id))))))))
                               : 0U)) | (7U == ((0x257fU 
                                                 >= 
                                                 ((IData)(0x209U) 
                                                  + 
                                                  (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ar_tracker_id)))))
                                                 ? 
                                                (7U 
                                                 & (((0U 
                                                      == 
                                                      (0x1fU 
                                                       & ((IData)(0x209U) 
                                                          + 
                                                          (0x3fffU 
                                                           & ((IData)(0x258U) 
                                                              * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ar_tracker_id))))))
                                                      ? 0U
                                                      : 
                                                     (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                                      (((IData)(0x20bU) 
                                                        + 
                                                        (0x3fffU 
                                                         & ((IData)(0x258U) 
                                                            * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ar_tracker_id)))) 
                                                       >> 5U)] 
                                                      << 
                                                      ((IData)(0x20U) 
                                                       - 
                                                       (0x1fU 
                                                        & ((IData)(0x209U) 
                                                           + 
                                                           (0x3fffU 
                                                            & ((IData)(0x258U) 
                                                               * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ar_tracker_id)))))))) 
                                                    | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                                       (((IData)(0x209U) 
                                                         + 
                                                         (0x3fffU 
                                                          & ((IData)(0x258U) 
                                                             * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ar_tracker_id)))) 
                                                        >> 5U)] 
                                                       >> 
                                                       (0x1fU 
                                                        & ((IData)(0x209U) 
                                                           + 
                                                           (0x3fffU 
                                                            & ((IData)(0x258U) 
                                                               * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ar_tracker_id))))))))
                                                 : 0U)))
                      ? ([&]() {
                    vlSelf->__Vfunc_acquire_to_cxl_read_opcode__7__tl_param 
                        = ((0x257fU >= ((IData)(0x206U) 
                                        + (0x3fffU 
                                           & ((IData)(0x258U) 
                                              * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ar_tracker_id)))))
                            ? (7U & (((0U == (0x1fU 
                                              & ((IData)(0x206U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ar_tracker_id))))))
                                       ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                               (((IData)(0x208U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ar_tracker_id)))) 
                                                >> 5U)] 
                                               << ((IData)(0x20U) 
                                                   - 
                                                   (0x1fU 
                                                    & ((IData)(0x206U) 
                                                       + 
                                                       (0x3fffU 
                                                        & ((IData)(0x258U) 
                                                           * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ar_tracker_id)))))))) 
                                     | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                        (((IData)(0x206U) 
                                          + (0x3fffU 
                                             & ((IData)(0x258U) 
                                                * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ar_tracker_id)))) 
                                         >> 5U)] >> 
                                        (0x1fU & ((IData)(0x206U) 
                                                  + 
                                                  (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ar_tracker_id))))))))
                            : 0U);
                    {
                        if ((0U == (IData)(vlSelf->__Vfunc_acquire_to_cxl_read_opcode__7__tl_param))) {
                            vlSelf->__Vfunc_acquire_to_cxl_read_opcode__7__Vfuncout = 2U;
                            goto __Vlabel9;
                        } else if ((1U == (IData)(vlSelf->__Vfunc_acquire_to_cxl_read_opcode__7__tl_param))) {
                            vlSelf->__Vfunc_acquire_to_cxl_read_opcode__7__Vfuncout = 1U;
                            goto __Vlabel9;
                        } else if ((2U == (IData)(vlSelf->__Vfunc_acquire_to_cxl_read_opcode__7__tl_param))) {
                            vlSelf->__Vfunc_acquire_to_cxl_read_opcode__7__Vfuncout = 4U;
                            goto __Vlabel9;
                        } else {
                            vlSelf->__Vfunc_acquire_to_cxl_read_opcode__7__Vfuncout = 2U;
                            goto __Vlabel9;
                        }
                        __Vlabel9: ;
                    }
                }(), (IData)(vlSelf->__Vfunc_acquire_to_cxl_read_opcode__7__Vfuncout))
                      : 2U));
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_fire 
        = ((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_pending) 
           & (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_d_ready));
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_d_source 
        = ((0x257fU >= ((IData)(0x24fU) + (0x3fffU 
                                           & ((IData)(0x258U) 
                                              * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))
            ? (0xffU & (((0U == (0x1fU & ((IData)(0x24fU) 
                                          + (0x3fffU 
                                             & ((IData)(0x258U) 
                                                * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                          ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                  (((IData)(0x256U) 
                                    + (0x3fffU & ((IData)(0x258U) 
                                                  * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                   >> 5U)] << ((IData)(0x20U) 
                                               - (0x1fU 
                                                  & ((IData)(0x24fU) 
                                                     + 
                                                     (0x3fffU 
                                                      & ((IData)(0x258U) 
                                                         * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                        | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                           (((IData)(0x24fU) + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                            >> 5U)] >> (0x1fU & ((IData)(0x24fU) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))))
            : 0U);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_d_sink 
        = ((0x257fU >= ((IData)(0x243U) + (0x3fffU 
                                           & ((IData)(0x258U) 
                                              * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))
            ? (0xfffU & (((0U == (0x1fU & ((IData)(0x243U) 
                                           + (0x3fffU 
                                              & ((IData)(0x258U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                           ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                   (((IData)(0x24eU) 
                                     + (0x3fffU & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                    >> 5U)] << ((IData)(0x20U) 
                                                - (0x1fU 
                                                   & ((IData)(0x243U) 
                                                      + 
                                                      (0x3fffU 
                                                       & ((IData)(0x258U) 
                                                          * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                         | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                            (((IData)(0x243U) + (0x3fffU 
                                                 & ((IData)(0x258U) 
                                                    * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                             >> 5U)] >> (0x1fU & ((IData)(0x243U) 
                                                  + 
                                                  (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))))
            : 0U);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_d_denied 
        = ((0x257fU >= (0x3fffU & ((IData)(0x258U) 
                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
           && (1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                     (0x1ffU & (((IData)(0x258U) * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)) 
                                >> 5U))] >> (0x1fU 
                                             & ((IData)(0x258U) 
                                                * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))));
    if (((0x257fU >= ((IData)(0x209U) + (0x3fffU & 
                                         ((IData)(0x258U) 
                                          * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))
          ? (4U & (((0U == (0x1fU & ((IData)(0x209U) 
                                     + (0x3fffU & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                     ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                             (((IData)(0x20bU) + (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                              >> 5U)] << ((IData)(0x20U) 
                                          - (0x1fU 
                                             & ((IData)(0x209U) 
                                                + (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                   | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                      (((IData)(0x209U) + (0x3fffU 
                                           & ((IData)(0x258U) 
                                              * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                       >> 5U)] >> (0x1fU & ((IData)(0x209U) 
                                            + (0x3fffU 
                                               & ((IData)(0x258U) 
                                                  * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))))
          : 0U)) {
        if (((0x257fU >= ((IData)(0x209U) + (0x3fffU 
                                             & ((IData)(0x258U) 
                                                * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))
              ? (2U & (((0U == (0x1fU & ((IData)(0x209U) 
                                         + (0x3fffU 
                                            & ((IData)(0x258U) 
                                               * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                         ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                 (((IData)(0x20bU) 
                                   + (0x3fffU & ((IData)(0x258U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                  >> 5U)] << ((IData)(0x20U) 
                                              - (0x1fU 
                                                 & ((IData)(0x209U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x258U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                       | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                          (((IData)(0x209U) + (0x3fffU 
                                               & ((IData)(0x258U) 
                                                  * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                           >> 5U)] >> (0x1fU & ((IData)(0x209U) 
                                                + (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))))
              : 0U)) {
            if (((0x257fU >= ((IData)(0x209U) + (0x3fffU 
                                                 & ((IData)(0x258U) 
                                                    * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))
                  ? (1U & (((0U == (0x1fU & ((IData)(0x209U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                             ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                     (((IData)(0x20bU) 
                                       + (0x3fffU & 
                                          ((IData)(0x258U) 
                                           * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                      >> 5U)] << ((IData)(0x20U) 
                                                  - 
                                                  (0x1fU 
                                                   & ((IData)(0x209U) 
                                                      + 
                                                      (0x3fffU 
                                                       & ((IData)(0x258U) 
                                                          * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                           | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                              (((IData)(0x209U) + (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                               >> 5U)] >> (0x1fU & 
                                           ((IData)(0x209U) 
                                            + (0x3fffU 
                                               & ((IData)(0x258U) 
                                                  * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))))
                  : 0U)) {
                vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_d_opcode = 4U;
                vlSelf->__Vfunc_grant_param_from_acquire__8__grant_exclusive = 1U;
                vlSelf->__Vfunc_grant_param_from_acquire__8__acquire_param 
                    = ((0x257fU >= ((IData)(0x206U) 
                                    + (0x3fffU & ((IData)(0x258U) 
                                                  * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))
                        ? (7U & (((0U == (0x1fU & ((IData)(0x206U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x258U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                                   ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                           (((IData)(0x208U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                            >> 5U)] 
                                           << ((IData)(0x20U) 
                                               - (0x1fU 
                                                  & ((IData)(0x206U) 
                                                     + 
                                                     (0x3fffU 
                                                      & ((IData)(0x258U) 
                                                         * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                                 | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                    (((IData)(0x206U) 
                                      + (0x3fffU & 
                                         ((IData)(0x258U) 
                                          * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                     >> 5U)] >> (0x1fU 
                                                 & ((IData)(0x206U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x258U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))))
                        : 0U);
                {
                    if ((0U == (IData)(vlSelf->__Vfunc_grant_param_from_acquire__8__acquire_param))) {
                        vlSelf->__Vfunc_grant_param_from_acquire__8__Vfuncout = 1U;
                        goto __Vlabel10;
                    } else if ((1U == (IData)(vlSelf->__Vfunc_grant_param_from_acquire__8__acquire_param))) {
                        vlSelf->__Vfunc_grant_param_from_acquire__8__Vfuncout 
                            = ((IData)(vlSelf->__Vfunc_grant_param_from_acquire__8__grant_exclusive)
                                ? 0U : 1U);
                        goto __Vlabel10;
                    } else if ((2U == (IData)(vlSelf->__Vfunc_grant_param_from_acquire__8__acquire_param))) {
                        vlSelf->__Vfunc_grant_param_from_acquire__8__Vfuncout 
                            = ((IData)(vlSelf->__Vfunc_grant_param_from_acquire__8__grant_exclusive)
                                ? 0U : 1U);
                        goto __Vlabel10;
                    } else {
                        vlSelf->__Vfunc_grant_param_from_acquire__8__Vfuncout = 1U;
                        goto __Vlabel10;
                    }
                    __Vlabel10: ;
                }
                vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_d_param 
                    = vlSelf->__Vfunc_grant_param_from_acquire__8__Vfuncout;
            } else {
                vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_d_opcode = 5U;
                vlSelf->__Vfunc_grant_param_from_acquire__9__grant_exclusive = 1U;
                vlSelf->__Vfunc_grant_param_from_acquire__9__acquire_param 
                    = ((0x257fU >= ((IData)(0x206U) 
                                    + (0x3fffU & ((IData)(0x258U) 
                                                  * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))
                        ? (7U & (((0U == (0x1fU & ((IData)(0x206U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x258U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                                   ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                           (((IData)(0x208U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                            >> 5U)] 
                                           << ((IData)(0x20U) 
                                               - (0x1fU 
                                                  & ((IData)(0x206U) 
                                                     + 
                                                     (0x3fffU 
                                                      & ((IData)(0x258U) 
                                                         * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                                 | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                    (((IData)(0x206U) 
                                      + (0x3fffU & 
                                         ((IData)(0x258U) 
                                          * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                     >> 5U)] >> (0x1fU 
                                                 & ((IData)(0x206U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x258U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))))
                        : 0U);
                {
                    if ((0U == (IData)(vlSelf->__Vfunc_grant_param_from_acquire__9__acquire_param))) {
                        vlSelf->__Vfunc_grant_param_from_acquire__9__Vfuncout = 1U;
                        goto __Vlabel11;
                    } else if ((1U == (IData)(vlSelf->__Vfunc_grant_param_from_acquire__9__acquire_param))) {
                        vlSelf->__Vfunc_grant_param_from_acquire__9__Vfuncout 
                            = ((IData)(vlSelf->__Vfunc_grant_param_from_acquire__9__grant_exclusive)
                                ? 0U : 1U);
                        goto __Vlabel11;
                    } else if ((2U == (IData)(vlSelf->__Vfunc_grant_param_from_acquire__9__acquire_param))) {
                        vlSelf->__Vfunc_grant_param_from_acquire__9__Vfuncout 
                            = ((IData)(vlSelf->__Vfunc_grant_param_from_acquire__9__grant_exclusive)
                                ? 0U : 1U);
                        goto __Vlabel11;
                    } else {
                        vlSelf->__Vfunc_grant_param_from_acquire__9__Vfuncout = 1U;
                        goto __Vlabel11;
                    }
                    __Vlabel11: ;
                }
                vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_d_param 
                    = vlSelf->__Vfunc_grant_param_from_acquire__9__Vfuncout;
            }
        } else if (((0x257fU >= ((IData)(0x209U) + 
                                 (0x3fffU & ((IData)(0x258U) 
                                             * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))
                     ? (1U & (((0U == (0x1fU & ((IData)(0x209U) 
                                                + (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                                ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                        (((IData)(0x20bU) 
                                          + (0x3fffU 
                                             & ((IData)(0x258U) 
                                                * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                         >> 5U)] << 
                                        ((IData)(0x20U) 
                                         - (0x1fU & 
                                            ((IData)(0x209U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                              | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                 (((IData)(0x209U) 
                                   + (0x3fffU & ((IData)(0x258U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                  >> 5U)] >> (0x1fU 
                                              & ((IData)(0x209U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))))
                     : 0U)) {
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_d_opcode = 0U;
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_d_param = 0U;
        } else {
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_d_opcode = 1U;
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_d_param = 0U;
        }
    } else if (((0x257fU >= ((IData)(0x209U) + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))
                 ? (2U & (((0U == (0x1fU & ((IData)(0x209U) 
                                            + (0x3fffU 
                                               & ((IData)(0x258U) 
                                                  * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                            ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                    (((IData)(0x20bU) 
                                      + (0x3fffU & 
                                         ((IData)(0x258U) 
                                          * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                     >> 5U)] << ((IData)(0x20U) 
                                                 - 
                                                 (0x1fU 
                                                  & ((IData)(0x209U) 
                                                     + 
                                                     (0x3fffU 
                                                      & ((IData)(0x258U) 
                                                         * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                          | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                             (((IData)(0x209U) + (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                              >> 5U)] >> (0x1fU & ((IData)(0x209U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x258U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))))
                 : 0U)) {
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_d_opcode = 0U;
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_d_param = 0U;
    } else {
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_d_opcode = 0U;
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_d_param = 0U;
    }
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ch_a_fire 
        = ((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_valid) 
           & (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_ready));
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__needs_grant_ack 
        = ((4U == (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_d_opcode)) 
           | (5U == (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_d_opcode)));
}

VL_ATTR_COLD void Vtb_rv64_cxl_bridge_with_bfm___024root___eval_stl(Vtb_rv64_cxl_bridge_with_bfm___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_rv64_cxl_bridge_with_bfm__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_rv64_cxl_bridge_with_bfm___024root___eval_stl\n"); );
    // Body
    if ((1ULL & vlSelf->__VstlTriggered.word(0U))) {
        Vtb_rv64_cxl_bridge_with_bfm___024root___stl_sequent__TOP__0(vlSelf);
        vlSelf->__Vm_traceActivity[3U] = 1U;
        vlSelf->__Vm_traceActivity[2U] = 1U;
        vlSelf->__Vm_traceActivity[1U] = 1U;
        vlSelf->__Vm_traceActivity[0U] = 1U;
    }
}

VL_ATTR_COLD void Vtb_rv64_cxl_bridge_with_bfm___024root___eval_triggers__stl(Vtb_rv64_cxl_bridge_with_bfm___024root* vlSelf);

VL_ATTR_COLD bool Vtb_rv64_cxl_bridge_with_bfm___024root___eval_phase__stl(Vtb_rv64_cxl_bridge_with_bfm___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_rv64_cxl_bridge_with_bfm__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_rv64_cxl_bridge_with_bfm___024root___eval_phase__stl\n"); );
    // Init
    CData/*0:0*/ __VstlExecute;
    // Body
    Vtb_rv64_cxl_bridge_with_bfm___024root___eval_triggers__stl(vlSelf);
    __VstlExecute = vlSelf->__VstlTriggered.any();
    if (__VstlExecute) {
        Vtb_rv64_cxl_bridge_with_bfm___024root___eval_stl(vlSelf);
    }
    return (__VstlExecute);
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_rv64_cxl_bridge_with_bfm___024root___dump_triggers__act(Vtb_rv64_cxl_bridge_with_bfm___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_rv64_cxl_bridge_with_bfm__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_rv64_cxl_bridge_with_bfm___024root___dump_triggers__act\n"); );
    // Body
    if ((1U & (~ (IData)(vlSelf->__VactTriggered.any())))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelf->__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 0 is active: @(posedge tb_rv64_cxl_bridge_with_bfm.clk)\n");
    }
    if ((2ULL & vlSelf->__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 1 is active: @([true] __VdlySched.awaitingCurrentTime())\n");
    }
    if ((4ULL & vlSelf->__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 2 is active: @([changed] tb_rv64_cxl_bridge_with_bfm.rstn)\n");
    }
    if ((8ULL & vlSelf->__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 3 is active: @(posedge tb_rv64_cxl_bridge_with_bfm.dut.ar_pending)\n");
    }
}
#endif  // VL_DEBUG

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_rv64_cxl_bridge_with_bfm___024root___dump_triggers__nba(Vtb_rv64_cxl_bridge_with_bfm___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_rv64_cxl_bridge_with_bfm__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_rv64_cxl_bridge_with_bfm___024root___dump_triggers__nba\n"); );
    // Body
    if ((1U & (~ (IData)(vlSelf->__VnbaTriggered.any())))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelf->__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 0 is active: @(posedge tb_rv64_cxl_bridge_with_bfm.clk)\n");
    }
    if ((2ULL & vlSelf->__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 1 is active: @([true] __VdlySched.awaitingCurrentTime())\n");
    }
    if ((4ULL & vlSelf->__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 2 is active: @([changed] tb_rv64_cxl_bridge_with_bfm.rstn)\n");
    }
    if ((8ULL & vlSelf->__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 3 is active: @(posedge tb_rv64_cxl_bridge_with_bfm.dut.ar_pending)\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD void Vtb_rv64_cxl_bridge_with_bfm___024root___ctor_var_reset(Vtb_rv64_cxl_bridge_with_bfm___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_rv64_cxl_bridge_with_bfm__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_rv64_cxl_bridge_with_bfm___024root___ctor_var_reset\n"); );
    // Body
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__clk = VL_RAND_RESET_I(1);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__rstn = VL_RAND_RESET_I(1);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_valid = VL_RAND_RESET_I(1);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_ready = VL_RAND_RESET_I(1);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_opcode = VL_RAND_RESET_I(3);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_param = VL_RAND_RESET_I(3);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_size = VL_RAND_RESET_I(3);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_source = VL_RAND_RESET_I(8);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_address = VL_RAND_RESET_Q(52);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_mask = VL_RAND_RESET_Q(64);
    VL_RAND_RESET_W(512, vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_data);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_corrupt = VL_RAND_RESET_I(1);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_b_ready = VL_RAND_RESET_I(1);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_c_valid = VL_RAND_RESET_I(1);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_c_opcode = VL_RAND_RESET_I(3);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_c_param = VL_RAND_RESET_I(3);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_c_size = VL_RAND_RESET_I(3);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_c_source = VL_RAND_RESET_I(8);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_c_address = VL_RAND_RESET_Q(52);
    VL_RAND_RESET_W(512, vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_c_data);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_c_corrupt = VL_RAND_RESET_I(1);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_d_ready = VL_RAND_RESET_I(1);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_d_opcode = VL_RAND_RESET_I(3);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_d_param = VL_RAND_RESET_I(3);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_d_source = VL_RAND_RESET_I(8);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_d_sink = VL_RAND_RESET_I(12);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_d_denied = VL_RAND_RESET_I(1);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_e_valid = VL_RAND_RESET_I(1);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_e_sink = VL_RAND_RESET_I(12);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_awready = VL_RAND_RESET_I(1);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_wready = VL_RAND_RESET_I(1);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_bvalid = VL_RAND_RESET_I(1);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_bid = VL_RAND_RESET_I(12);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_bresp = VL_RAND_RESET_I(2);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_arready = VL_RAND_RESET_I(1);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_arid = VL_RAND_RESET_I(12);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_araddr = VL_RAND_RESET_Q(52);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_aruser = VL_RAND_RESET_I(5);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rvalid = VL_RAND_RESET_I(1);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rid = VL_RAND_RESET_I(12);
    VL_RAND_RESET_W(512, vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rdata);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rlast = VL_RAND_RESET_I(1);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rresp = VL_RAND_RESET_I(2);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_ruser = VL_RAND_RESET_I(1);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__base_start_address = VL_RAND_RESET_Q(52);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__enable_coherence = VL_RAND_RESET_I(1);
    VL_RAND_RESET_W(512, vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__host_memory.atDefault().data());
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__pending_awid = VL_RAND_RESET_I(12);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__pending_awaddr = VL_RAND_RESET_Q(52);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__pending_awuser = VL_RAND_RESET_I(5);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__aw_received = VL_RAND_RESET_I(1);
    VL_RAND_RESET_W(512, vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__w_received = VL_RAND_RESET_I(1);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__test_passed = 0;
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__test_failed = 0;
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__unnamedblk1__DOT__cache_line = VL_RAND_RESET_Q(46);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__unnamedblk2__DOT__cache_line = VL_RAND_RESET_Q(46);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__check_write__DOT__cxl_addr = VL_RAND_RESET_Q(52);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__addr_check__DOT__expected_addr = VL_RAND_RESET_Q(52);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__unnamedblk3__DOT__i = 0;
    VL_RAND_RESET_W(581, vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__a_fifo.atDefault().data());
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__pending_grant_acks.atDefault() = VL_RAND_RESET_I(12);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__next_source_id = VL_RAND_RESET_I(8);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__acquire_count = 0;
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__get_count = 0;
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__put_count = 0;
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__grant_count = 0;
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__probe_count = 0;
    VL_RAND_RESET_W(581, vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn);
    VL_RAND_RESET_W(9600, vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__tracker_free = VL_RAND_RESET_I(16);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id = VL_RAND_RESET_I(4);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__lookup_tracker_id = VL_RAND_RESET_I(4);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__tracker_alloc_valid = VL_RAND_RESET_I(1);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__tracker_lookup_valid = VL_RAND_RESET_I(1);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ch_a_fire = VL_RAND_RESET_I(1);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ar_pending = VL_RAND_RESET_I(1);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ar_tracker_id = VL_RAND_RESET_I(4);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_pending = VL_RAND_RESET_I(1);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id = VL_RAND_RESET_I(4);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_pending = VL_RAND_RESET_I(1);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id = VL_RAND_RESET_I(4);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__b_tracker_id = VL_RAND_RESET_I(4);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__b_tracker_valid = VL_RAND_RESET_I(1);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_pending = VL_RAND_RESET_I(1);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id = VL_RAND_RESET_I(4);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_fire = VL_RAND_RESET_I(1);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__needs_grant_ack = VL_RAND_RESET_I(1);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__e_tracker_id = VL_RAND_RESET_I(4);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__e_tracker_valid = VL_RAND_RESET_I(1);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk1__DOT__i = 0;
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk2__DOT__i = 0;
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk3__DOT__i = 0;
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk4__DOT__i = 0;
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk5__DOT__i = 0;
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk6__DOT__i = 0;
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk7__DOT__i = 0;
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk8__DOT__i = 0;
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk9__DOT__i = 0;
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_hdceb0024__0 = VL_RAND_RESET_I(1);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_hd0cefcdf__0 = VL_RAND_RESET_I(8);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h0e1312d9__0 = VL_RAND_RESET_I(12);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_hd03aa783__0 = VL_RAND_RESET_Q(52);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h60c066c2__0 = VL_RAND_RESET_I(3);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h6bd4f97b__0 = VL_RAND_RESET_I(3);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h60c36431__0 = VL_RAND_RESET_I(3);
    VL_RAND_RESET_W(512, vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h81eadd43__0);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_hd37dc76e__0 = VL_RAND_RESET_I(1);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h4fc5eff3__0 = VL_RAND_RESET_I(1);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_hd1f581de__0 = VL_RAND_RESET_I(1);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h6b9f6206__0 = VL_RAND_RESET_I(3);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_hd1f581de__1 = VL_RAND_RESET_I(1);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h6b9f6206__1 = VL_RAND_RESET_I(3);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_hd1f581de__2 = VL_RAND_RESET_I(1);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h6b9f6206__2 = VL_RAND_RESET_I(3);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_hb8bcfbd3__0 = VL_RAND_RESET_I(3);
    VL_RAND_RESET_W(512, vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_hc33553fe__0);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h840dfc11__0 = VL_RAND_RESET_I(1);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_hf5295e5c__0 = VL_RAND_RESET_I(1);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h47dad727__0 = VL_RAND_RESET_I(3);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h1b4b3850__0 = VL_RAND_RESET_I(3);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h4366bbb7__0 = VL_RAND_RESET_I(3);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h9839a551__0 = VL_RAND_RESET_I(1);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_ha4ca1594__0 = VL_RAND_RESET_I(3);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h932cf12d__0 = VL_RAND_RESET_I(3);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h619a35fd__0 = VL_RAND_RESET_I(1);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_hcc3024fb__0 = VL_RAND_RESET_I(1);
    vlSelf->__Vfunc_acquire_to_cxl_read_opcode__7__Vfuncout = VL_RAND_RESET_I(3);
    vlSelf->__Vfunc_acquire_to_cxl_read_opcode__7__tl_param = VL_RAND_RESET_I(3);
    vlSelf->__Vfunc_grant_param_from_acquire__8__Vfuncout = VL_RAND_RESET_I(3);
    vlSelf->__Vfunc_grant_param_from_acquire__8__acquire_param = VL_RAND_RESET_I(3);
    vlSelf->__Vfunc_grant_param_from_acquire__8__grant_exclusive = VL_RAND_RESET_I(1);
    vlSelf->__Vfunc_grant_param_from_acquire__9__Vfuncout = VL_RAND_RESET_I(3);
    vlSelf->__Vfunc_grant_param_from_acquire__9__acquire_param = VL_RAND_RESET_I(3);
    vlSelf->__Vfunc_grant_param_from_acquire__9__grant_exclusive = VL_RAND_RESET_I(1);
    vlSelf->__Vtrigprevexpr___TOP__tb_rv64_cxl_bridge_with_bfm__DOT__clk__0 = VL_RAND_RESET_I(1);
    vlSelf->__Vtrigprevexpr___TOP__tb_rv64_cxl_bridge_with_bfm__DOT__rstn__0 = VL_RAND_RESET_I(1);
    vlSelf->__Vtrigprevexpr___TOP__tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ar_pending__0 = VL_RAND_RESET_I(1);
    vlSelf->__VactDidInit = 0;
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        vlSelf->__Vm_traceActivity[__Vi0] = 0;
    }
}
