// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Tracing implementation internals
#include "verilated_vcd_c.h"
#include "Vtb_rv64_cxl_bridge_with_bfm__Syms.h"


void Vtb_rv64_cxl_bridge_with_bfm___024root__trace_chg_0_sub_0(Vtb_rv64_cxl_bridge_with_bfm___024root* vlSelf, VerilatedVcd::Buffer* bufp);

void Vtb_rv64_cxl_bridge_with_bfm___024root__trace_chg_0(void* voidSelf, VerilatedVcd::Buffer* bufp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_rv64_cxl_bridge_with_bfm___024root__trace_chg_0\n"); );
    // Init
    Vtb_rv64_cxl_bridge_with_bfm___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vtb_rv64_cxl_bridge_with_bfm___024root*>(voidSelf);
    Vtb_rv64_cxl_bridge_with_bfm__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    if (VL_UNLIKELY(!vlSymsp->__Vm_activity)) return;
    // Body
    Vtb_rv64_cxl_bridge_with_bfm___024root__trace_chg_0_sub_0((&vlSymsp->TOP), bufp);
}

extern const VlWide<16>/*511:0*/ Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0;

void Vtb_rv64_cxl_bridge_with_bfm___024root__trace_chg_0_sub_0(Vtb_rv64_cxl_bridge_with_bfm___024root* vlSelf, VerilatedVcd::Buffer* bufp) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_rv64_cxl_bridge_with_bfm__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_rv64_cxl_bridge_with_bfm___024root__trace_chg_0_sub_0\n"); );
    // Init
    uint32_t* const oldp VL_ATTR_UNUSED = bufp->oldp(vlSymsp->__Vm_baseCode + 1);
    VlWide<16>/*511:0*/ __Vtemp_3;
    VlWide<16>/*511:0*/ __Vtemp_6;
    VlWide<16>/*511:0*/ __Vtemp_7;
    VlWide<16>/*511:0*/ __Vtemp_8;
    VlWide<16>/*511:0*/ __Vtemp_9;
    VlWide<16>/*511:0*/ __Vtemp_10;
    VlWide<16>/*511:0*/ __Vtemp_11;
    VlWide<16>/*511:0*/ __Vtemp_12;
    VlWide<16>/*511:0*/ __Vtemp_13;
    VlWide<16>/*511:0*/ __Vtemp_14;
    VlWide<16>/*511:0*/ __Vtemp_15;
    VlWide<16>/*511:0*/ __Vtemp_16;
    VlWide<16>/*511:0*/ __Vtemp_17;
    VlWide<16>/*511:0*/ __Vtemp_18;
    VlWide<16>/*511:0*/ __Vtemp_19;
    VlWide<16>/*511:0*/ __Vtemp_20;
    VlWide<16>/*511:0*/ __Vtemp_21;
    VlWide<16>/*511:0*/ __Vtemp_22;
    VlWide<16>/*511:0*/ __Vtemp_23;
    // Body
    if (VL_UNLIKELY(vlSelf->__Vm_traceActivity[0U])) {
        bufp->chgIData(oldp+0,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__probe_count),32);
    }
    if (VL_UNLIKELY(vlSelf->__Vm_traceActivity[1U])) {
        bufp->chgBit(oldp+1,(0U));
        bufp->chgBit(oldp+2,((1U & (~ (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__enable_coherence)))));
        bufp->chgCData(oldp+3,(0U),3);
        bufp->chgQData(oldp+4,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__base_start_address),52);
        bufp->chgBit(oldp+6,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__enable_coherence));
    }
    if (VL_UNLIKELY((vlSelf->__Vm_traceActivity[1U] 
                     | vlSelf->__Vm_traceActivity[2U]))) {
        bufp->chgIData(oldp+7,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__test_passed),32);
        bufp->chgIData(oldp+8,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__test_failed),32);
        bufp->chgQData(oldp+9,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__addr_check__DOT__expected_addr),52);
        bufp->chgCData(oldp+11,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__next_source_id),8);
        bufp->chgIData(oldp+12,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__acquire_count),32);
        bufp->chgIData(oldp+13,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__get_count),32);
        bufp->chgIData(oldp+14,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__put_count),32);
        bufp->chgQData(oldp+15,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__check_write__DOT__cxl_addr),52);
        bufp->chgIData(oldp+17,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__unnamedblk3__DOT__i),32);
    }
    if (VL_UNLIKELY(vlSelf->__Vm_traceActivity[3U])) {
        bufp->chgBit(oldp+18,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_valid));
        bufp->chgBit(oldp+19,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__tracker_alloc_valid));
        bufp->chgCData(oldp+20,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_opcode),3);
        bufp->chgCData(oldp+21,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_param),3);
        bufp->chgCData(oldp+22,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_size),3);
        bufp->chgCData(oldp+23,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_source),8);
        bufp->chgQData(oldp+24,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_address),52);
        bufp->chgQData(oldp+26,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_mask),64);
        bufp->chgWData(oldp+28,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_data),512);
        bufp->chgBit(oldp+44,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_corrupt));
        bufp->chgBit(oldp+45,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_b_ready));
        bufp->chgBit(oldp+46,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_c_valid));
        bufp->chgCData(oldp+47,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_c_opcode),3);
        bufp->chgCData(oldp+48,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_c_param),3);
        bufp->chgCData(oldp+49,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_c_size),3);
        bufp->chgCData(oldp+50,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_c_source),8);
        bufp->chgQData(oldp+51,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_c_address),52);
        bufp->chgWData(oldp+53,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_c_data),512);
        bufp->chgBit(oldp+69,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_c_corrupt));
        bufp->chgBit(oldp+70,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_pending));
        bufp->chgBit(oldp+71,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_d_ready));
        bufp->chgCData(oldp+72,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_d_opcode),3);
        bufp->chgCData(oldp+73,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_d_param),3);
        bufp->chgCData(oldp+74,(((0x267fU >= ((IData)(0x21cU) 
                                              + (0x3fffU 
                                                 & ((IData)(0x268U) 
                                                    * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))
                                  ? (7U & (((0U == 
                                             (0x1fU 
                                              & ((IData)(0x21cU) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                                             ? 0U : 
                                            (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                             (((IData)(0x21eU) 
                                               + (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                              >> 5U)] 
                                             << ((IData)(0x20U) 
                                                 - 
                                                 (0x1fU 
                                                  & ((IData)(0x21cU) 
                                                     + 
                                                     (0x3fffU 
                                                      & ((IData)(0x268U) 
                                                         * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                                           | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                              (((IData)(0x21cU) 
                                                + (0x3fffU 
                                                   & ((IData)(0x268U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                               >> 5U)] 
                                              >> (0x1fU 
                                                  & ((IData)(0x21cU) 
                                                     + 
                                                     (0x3fffU 
                                                      & ((IData)(0x268U) 
                                                         * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))))
                                  : 0U)),3);
        bufp->chgCData(oldp+75,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_d_source),8);
        bufp->chgSData(oldp+76,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_d_sink),12);
        if ((0x267fU >= ((IData)(0x12U) + (0x3fffU 
                                           & ((IData)(0x268U) 
                                              * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))) {
            __Vtemp_3[0U] = (((0U == (0x1fU & ((IData)(0x12U) 
                                               + (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                               ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                       ((IData)(1U) 
                                        + (((IData)(0x12U) 
                                            + (0x3fffU 
                                               & ((IData)(0x268U) 
                                                  * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                           >> 5U))] 
                                       << ((IData)(0x20U) 
                                           - (0x1fU 
                                              & ((IData)(0x12U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                             | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                (((IData)(0x12U) + 
                                  (0x3fffU & ((IData)(0x268U) 
                                              * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                 >> 5U)] >> (0x1fU 
                                             & ((IData)(0x12U) 
                                                + (0x3fffU 
                                                   & ((IData)(0x268U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
            __Vtemp_3[1U] = (((0U == (0x1fU & ((IData)(0x12U) 
                                               + (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                               ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                       ((IData)(2U) 
                                        + (((IData)(0x12U) 
                                            + (0x3fffU 
                                               & ((IData)(0x268U) 
                                                  * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                           >> 5U))] 
                                       << ((IData)(0x20U) 
                                           - (0x1fU 
                                              & ((IData)(0x12U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                             | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                ((IData)(1U) + (((IData)(0x12U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                                >> 5U))] 
                                >> (0x1fU & ((IData)(0x12U) 
                                             + (0x3fffU 
                                                & ((IData)(0x268U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
            __Vtemp_3[2U] = (((0U == (0x1fU & ((IData)(0x12U) 
                                               + (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                               ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                       ((IData)(3U) 
                                        + (((IData)(0x12U) 
                                            + (0x3fffU 
                                               & ((IData)(0x268U) 
                                                  * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                           >> 5U))] 
                                       << ((IData)(0x20U) 
                                           - (0x1fU 
                                              & ((IData)(0x12U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                             | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                ((IData)(2U) + (((IData)(0x12U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                                >> 5U))] 
                                >> (0x1fU & ((IData)(0x12U) 
                                             + (0x3fffU 
                                                & ((IData)(0x268U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
            __Vtemp_3[3U] = (((0U == (0x1fU & ((IData)(0x12U) 
                                               + (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                               ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                       ((IData)(4U) 
                                        + (((IData)(0x12U) 
                                            + (0x3fffU 
                                               & ((IData)(0x268U) 
                                                  * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                           >> 5U))] 
                                       << ((IData)(0x20U) 
                                           - (0x1fU 
                                              & ((IData)(0x12U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                             | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                ((IData)(3U) + (((IData)(0x12U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                                >> 5U))] 
                                >> (0x1fU & ((IData)(0x12U) 
                                             + (0x3fffU 
                                                & ((IData)(0x268U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
            __Vtemp_3[4U] = (((0U == (0x1fU & ((IData)(0x12U) 
                                               + (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                               ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                       ((IData)(5U) 
                                        + (((IData)(0x12U) 
                                            + (0x3fffU 
                                               & ((IData)(0x268U) 
                                                  * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                           >> 5U))] 
                                       << ((IData)(0x20U) 
                                           - (0x1fU 
                                              & ((IData)(0x12U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                             | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                ((IData)(4U) + (((IData)(0x12U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                                >> 5U))] 
                                >> (0x1fU & ((IData)(0x12U) 
                                             + (0x3fffU 
                                                & ((IData)(0x268U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
            __Vtemp_3[5U] = (((0U == (0x1fU & ((IData)(0x12U) 
                                               + (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                               ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                       ((IData)(6U) 
                                        + (((IData)(0x12U) 
                                            + (0x3fffU 
                                               & ((IData)(0x268U) 
                                                  * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                           >> 5U))] 
                                       << ((IData)(0x20U) 
                                           - (0x1fU 
                                              & ((IData)(0x12U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                             | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                ((IData)(5U) + (((IData)(0x12U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                                >> 5U))] 
                                >> (0x1fU & ((IData)(0x12U) 
                                             + (0x3fffU 
                                                & ((IData)(0x268U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
            __Vtemp_3[6U] = (((0U == (0x1fU & ((IData)(0x12U) 
                                               + (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                               ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                       ((IData)(7U) 
                                        + (((IData)(0x12U) 
                                            + (0x3fffU 
                                               & ((IData)(0x268U) 
                                                  * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                           >> 5U))] 
                                       << ((IData)(0x20U) 
                                           - (0x1fU 
                                              & ((IData)(0x12U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                             | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                ((IData)(6U) + (((IData)(0x12U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                                >> 5U))] 
                                >> (0x1fU & ((IData)(0x12U) 
                                             + (0x3fffU 
                                                & ((IData)(0x268U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
            __Vtemp_3[7U] = (((0U == (0x1fU & ((IData)(0x12U) 
                                               + (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                               ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                       ((IData)(8U) 
                                        + (((IData)(0x12U) 
                                            + (0x3fffU 
                                               & ((IData)(0x268U) 
                                                  * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                           >> 5U))] 
                                       << ((IData)(0x20U) 
                                           - (0x1fU 
                                              & ((IData)(0x12U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                             | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                ((IData)(7U) + (((IData)(0x12U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                                >> 5U))] 
                                >> (0x1fU & ((IData)(0x12U) 
                                             + (0x3fffU 
                                                & ((IData)(0x268U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
            __Vtemp_3[8U] = (((0U == (0x1fU & ((IData)(0x12U) 
                                               + (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                               ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                       ((IData)(9U) 
                                        + (((IData)(0x12U) 
                                            + (0x3fffU 
                                               & ((IData)(0x268U) 
                                                  * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                           >> 5U))] 
                                       << ((IData)(0x20U) 
                                           - (0x1fU 
                                              & ((IData)(0x12U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                             | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                ((IData)(8U) + (((IData)(0x12U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                                >> 5U))] 
                                >> (0x1fU & ((IData)(0x12U) 
                                             + (0x3fffU 
                                                & ((IData)(0x268U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
            __Vtemp_3[9U] = (((0U == (0x1fU & ((IData)(0x12U) 
                                               + (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                               ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                       ((IData)(0xaU) 
                                        + (((IData)(0x12U) 
                                            + (0x3fffU 
                                               & ((IData)(0x268U) 
                                                  * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                           >> 5U))] 
                                       << ((IData)(0x20U) 
                                           - (0x1fU 
                                              & ((IData)(0x12U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                             | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                ((IData)(9U) + (((IData)(0x12U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                                >> 5U))] 
                                >> (0x1fU & ((IData)(0x12U) 
                                             + (0x3fffU 
                                                & ((IData)(0x268U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
            __Vtemp_3[0xaU] = (((0U == (0x1fU & ((IData)(0x12U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                                 ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                         ((IData)(0xbU) 
                                          + (((IData)(0x12U) 
                                              + (0x3fffU 
                                                 & ((IData)(0x268U) 
                                                    * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                             >> 5U))] 
                                         << ((IData)(0x20U) 
                                             - (0x1fU 
                                                & ((IData)(0x12U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x268U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                               | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                  ((IData)(0xaU) + 
                                   (((IData)(0x12U) 
                                     + (0x3fffU & ((IData)(0x268U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                    >> 5U))] >> (0x1fU 
                                                 & ((IData)(0x12U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x268U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
            __Vtemp_3[0xbU] = (((0U == (0x1fU & ((IData)(0x12U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                                 ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                         ((IData)(0xcU) 
                                          + (((IData)(0x12U) 
                                              + (0x3fffU 
                                                 & ((IData)(0x268U) 
                                                    * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                             >> 5U))] 
                                         << ((IData)(0x20U) 
                                             - (0x1fU 
                                                & ((IData)(0x12U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x268U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                               | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                  ((IData)(0xbU) + 
                                   (((IData)(0x12U) 
                                     + (0x3fffU & ((IData)(0x268U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                    >> 5U))] >> (0x1fU 
                                                 & ((IData)(0x12U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x268U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
            __Vtemp_3[0xcU] = (((0U == (0x1fU & ((IData)(0x12U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                                 ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                         ((IData)(0xdU) 
                                          + (((IData)(0x12U) 
                                              + (0x3fffU 
                                                 & ((IData)(0x268U) 
                                                    * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                             >> 5U))] 
                                         << ((IData)(0x20U) 
                                             - (0x1fU 
                                                & ((IData)(0x12U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x268U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                               | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                  ((IData)(0xcU) + 
                                   (((IData)(0x12U) 
                                     + (0x3fffU & ((IData)(0x268U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                    >> 5U))] >> (0x1fU 
                                                 & ((IData)(0x12U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x268U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
            __Vtemp_3[0xdU] = (((0U == (0x1fU & ((IData)(0x12U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                                 ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                         ((IData)(0xeU) 
                                          + (((IData)(0x12U) 
                                              + (0x3fffU 
                                                 & ((IData)(0x268U) 
                                                    * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                             >> 5U))] 
                                         << ((IData)(0x20U) 
                                             - (0x1fU 
                                                & ((IData)(0x12U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x268U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                               | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                  ((IData)(0xdU) + 
                                   (((IData)(0x12U) 
                                     + (0x3fffU & ((IData)(0x268U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                    >> 5U))] >> (0x1fU 
                                                 & ((IData)(0x12U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x268U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
            __Vtemp_3[0xeU] = (((0U == (0x1fU & ((IData)(0x12U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                                 ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                         ((IData)(0xfU) 
                                          + (((IData)(0x12U) 
                                              + (0x3fffU 
                                                 & ((IData)(0x268U) 
                                                    * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                             >> 5U))] 
                                         << ((IData)(0x20U) 
                                             - (0x1fU 
                                                & ((IData)(0x12U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x268U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                               | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                  ((IData)(0xeU) + 
                                   (((IData)(0x12U) 
                                     + (0x3fffU & ((IData)(0x268U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                    >> 5U))] >> (0x1fU 
                                                 & ((IData)(0x12U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x268U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
            __Vtemp_3[0xfU] = (((0U == (0x1fU & ((IData)(0x12U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                                 ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                         ((IData)(0x10U) 
                                          + (((IData)(0x12U) 
                                              + (0x3fffU 
                                                 & ((IData)(0x268U) 
                                                    * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                             >> 5U))] 
                                         << ((IData)(0x20U) 
                                             - (0x1fU 
                                                & ((IData)(0x12U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x268U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                               | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                  ((IData)(0xfU) + 
                                   (((IData)(0x12U) 
                                     + (0x3fffU & ((IData)(0x268U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                    >> 5U))] >> (0x1fU 
                                                 & ((IData)(0x12U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x268U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
        } else {
            __Vtemp_3[0U] = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0U];
            __Vtemp_3[1U] = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[1U];
            __Vtemp_3[2U] = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[2U];
            __Vtemp_3[3U] = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[3U];
            __Vtemp_3[4U] = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[4U];
            __Vtemp_3[5U] = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[5U];
            __Vtemp_3[6U] = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[6U];
            __Vtemp_3[7U] = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[7U];
            __Vtemp_3[8U] = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[8U];
            __Vtemp_3[9U] = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[9U];
            __Vtemp_3[0xaU] = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xaU];
            __Vtemp_3[0xbU] = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xbU];
            __Vtemp_3[0xcU] = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xcU];
            __Vtemp_3[0xdU] = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xdU];
            __Vtemp_3[0xeU] = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xeU];
            __Vtemp_3[0xfU] = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xfU];
        }
        bufp->chgWData(oldp+77,(__Vtemp_3),512);
        bufp->chgBit(oldp+93,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_d_denied));
        bufp->chgBit(oldp+94,(((0x267fU >= ((IData)(0x11U) 
                                            + (0x3fffU 
                                               & ((IData)(0x268U) 
                                                  * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))) 
                               && (1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                         (((IData)(0x11U) 
                                           + (0x3fffU 
                                              & ((IData)(0x268U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                          >> 5U)] >> 
                                         (0x1fU & ((IData)(0x11U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x268U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))))));
        bufp->chgBit(oldp+95,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_e_valid));
        bufp->chgSData(oldp+96,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_e_sink),12);
        bufp->chgBit(oldp+97,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_pending));
        bufp->chgBit(oldp+98,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_awready));
        bufp->chgSData(oldp+99,(((0x267fU >= ((IData)(0x253U) 
                                              + (0x3fffU 
                                                 & ((IData)(0x268U) 
                                                    * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id)))))
                                  ? (0xfffU & (((0U 
                                                 == 
                                                 (0x1fU 
                                                  & ((IData)(0x253U) 
                                                     + 
                                                     (0x3fffU 
                                                      & ((IData)(0x268U) 
                                                         * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id))))))
                                                 ? 0U
                                                 : 
                                                (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                                 (((IData)(0x25eU) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x268U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id)))) 
                                                  >> 5U)] 
                                                 << 
                                                 ((IData)(0x20U) 
                                                  - 
                                                  (0x1fU 
                                                   & ((IData)(0x253U) 
                                                      + 
                                                      (0x3fffU 
                                                       & ((IData)(0x268U) 
                                                          * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id)))))))) 
                                               | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                                  (((IData)(0x253U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x268U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id)))) 
                                                   >> 5U)] 
                                                  >> 
                                                  (0x1fU 
                                                   & ((IData)(0x253U) 
                                                      + 
                                                      (0x3fffU 
                                                       & ((IData)(0x268U) 
                                                          * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id))))))))
                                  : 0U)),12);
        bufp->chgBit(oldp+100,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_pending));
        bufp->chgBit(oldp+101,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_wready));
        if ((0x267fU >= ((IData)(0x12U) + (0x3fffU 
                                           & ((IData)(0x268U) 
                                              * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))) {
            __Vtemp_6[0U] = (((0U == (0x1fU & ((IData)(0x12U) 
                                               + (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                               ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                       ((IData)(1U) 
                                        + (((IData)(0x12U) 
                                            + (0x3fffU 
                                               & ((IData)(0x268U) 
                                                  * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                           >> 5U))] 
                                       << ((IData)(0x20U) 
                                           - (0x1fU 
                                              & ((IData)(0x12U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                             | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                (((IData)(0x12U) + 
                                  (0x3fffU & ((IData)(0x268U) 
                                              * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                 >> 5U)] >> (0x1fU 
                                             & ((IData)(0x12U) 
                                                + (0x3fffU 
                                                   & ((IData)(0x268U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
            __Vtemp_6[1U] = (((0U == (0x1fU & ((IData)(0x12U) 
                                               + (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                               ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                       ((IData)(2U) 
                                        + (((IData)(0x12U) 
                                            + (0x3fffU 
                                               & ((IData)(0x268U) 
                                                  * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                           >> 5U))] 
                                       << ((IData)(0x20U) 
                                           - (0x1fU 
                                              & ((IData)(0x12U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                             | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                ((IData)(1U) + (((IData)(0x12U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                                >> 5U))] 
                                >> (0x1fU & ((IData)(0x12U) 
                                             + (0x3fffU 
                                                & ((IData)(0x268U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
            __Vtemp_6[2U] = (((0U == (0x1fU & ((IData)(0x12U) 
                                               + (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                               ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                       ((IData)(3U) 
                                        + (((IData)(0x12U) 
                                            + (0x3fffU 
                                               & ((IData)(0x268U) 
                                                  * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                           >> 5U))] 
                                       << ((IData)(0x20U) 
                                           - (0x1fU 
                                              & ((IData)(0x12U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                             | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                ((IData)(2U) + (((IData)(0x12U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                                >> 5U))] 
                                >> (0x1fU & ((IData)(0x12U) 
                                             + (0x3fffU 
                                                & ((IData)(0x268U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
            __Vtemp_6[3U] = (((0U == (0x1fU & ((IData)(0x12U) 
                                               + (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                               ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                       ((IData)(4U) 
                                        + (((IData)(0x12U) 
                                            + (0x3fffU 
                                               & ((IData)(0x268U) 
                                                  * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                           >> 5U))] 
                                       << ((IData)(0x20U) 
                                           - (0x1fU 
                                              & ((IData)(0x12U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                             | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                ((IData)(3U) + (((IData)(0x12U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                                >> 5U))] 
                                >> (0x1fU & ((IData)(0x12U) 
                                             + (0x3fffU 
                                                & ((IData)(0x268U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
            __Vtemp_6[4U] = (((0U == (0x1fU & ((IData)(0x12U) 
                                               + (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                               ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                       ((IData)(5U) 
                                        + (((IData)(0x12U) 
                                            + (0x3fffU 
                                               & ((IData)(0x268U) 
                                                  * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                           >> 5U))] 
                                       << ((IData)(0x20U) 
                                           - (0x1fU 
                                              & ((IData)(0x12U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                             | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                ((IData)(4U) + (((IData)(0x12U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                                >> 5U))] 
                                >> (0x1fU & ((IData)(0x12U) 
                                             + (0x3fffU 
                                                & ((IData)(0x268U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
            __Vtemp_6[5U] = (((0U == (0x1fU & ((IData)(0x12U) 
                                               + (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                               ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                       ((IData)(6U) 
                                        + (((IData)(0x12U) 
                                            + (0x3fffU 
                                               & ((IData)(0x268U) 
                                                  * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                           >> 5U))] 
                                       << ((IData)(0x20U) 
                                           - (0x1fU 
                                              & ((IData)(0x12U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                             | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                ((IData)(5U) + (((IData)(0x12U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                                >> 5U))] 
                                >> (0x1fU & ((IData)(0x12U) 
                                             + (0x3fffU 
                                                & ((IData)(0x268U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
            __Vtemp_6[6U] = (((0U == (0x1fU & ((IData)(0x12U) 
                                               + (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                               ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                       ((IData)(7U) 
                                        + (((IData)(0x12U) 
                                            + (0x3fffU 
                                               & ((IData)(0x268U) 
                                                  * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                           >> 5U))] 
                                       << ((IData)(0x20U) 
                                           - (0x1fU 
                                              & ((IData)(0x12U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                             | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                ((IData)(6U) + (((IData)(0x12U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                                >> 5U))] 
                                >> (0x1fU & ((IData)(0x12U) 
                                             + (0x3fffU 
                                                & ((IData)(0x268U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
            __Vtemp_6[7U] = (((0U == (0x1fU & ((IData)(0x12U) 
                                               + (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                               ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                       ((IData)(8U) 
                                        + (((IData)(0x12U) 
                                            + (0x3fffU 
                                               & ((IData)(0x268U) 
                                                  * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                           >> 5U))] 
                                       << ((IData)(0x20U) 
                                           - (0x1fU 
                                              & ((IData)(0x12U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                             | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                ((IData)(7U) + (((IData)(0x12U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                                >> 5U))] 
                                >> (0x1fU & ((IData)(0x12U) 
                                             + (0x3fffU 
                                                & ((IData)(0x268U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
            __Vtemp_6[8U] = (((0U == (0x1fU & ((IData)(0x12U) 
                                               + (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                               ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                       ((IData)(9U) 
                                        + (((IData)(0x12U) 
                                            + (0x3fffU 
                                               & ((IData)(0x268U) 
                                                  * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                           >> 5U))] 
                                       << ((IData)(0x20U) 
                                           - (0x1fU 
                                              & ((IData)(0x12U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                             | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                ((IData)(8U) + (((IData)(0x12U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                                >> 5U))] 
                                >> (0x1fU & ((IData)(0x12U) 
                                             + (0x3fffU 
                                                & ((IData)(0x268U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
            __Vtemp_6[9U] = (((0U == (0x1fU & ((IData)(0x12U) 
                                               + (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                               ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                       ((IData)(0xaU) 
                                        + (((IData)(0x12U) 
                                            + (0x3fffU 
                                               & ((IData)(0x268U) 
                                                  * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                           >> 5U))] 
                                       << ((IData)(0x20U) 
                                           - (0x1fU 
                                              & ((IData)(0x12U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                             | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                ((IData)(9U) + (((IData)(0x12U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                                >> 5U))] 
                                >> (0x1fU & ((IData)(0x12U) 
                                             + (0x3fffU 
                                                & ((IData)(0x268U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
            __Vtemp_6[0xaU] = (((0U == (0x1fU & ((IData)(0x12U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                                 ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                         ((IData)(0xbU) 
                                          + (((IData)(0x12U) 
                                              + (0x3fffU 
                                                 & ((IData)(0x268U) 
                                                    * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                             >> 5U))] 
                                         << ((IData)(0x20U) 
                                             - (0x1fU 
                                                & ((IData)(0x12U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x268U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                               | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                  ((IData)(0xaU) + 
                                   (((IData)(0x12U) 
                                     + (0x3fffU & ((IData)(0x268U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                    >> 5U))] >> (0x1fU 
                                                 & ((IData)(0x12U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x268U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
            __Vtemp_6[0xbU] = (((0U == (0x1fU & ((IData)(0x12U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                                 ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                         ((IData)(0xcU) 
                                          + (((IData)(0x12U) 
                                              + (0x3fffU 
                                                 & ((IData)(0x268U) 
                                                    * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                             >> 5U))] 
                                         << ((IData)(0x20U) 
                                             - (0x1fU 
                                                & ((IData)(0x12U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x268U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                               | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                  ((IData)(0xbU) + 
                                   (((IData)(0x12U) 
                                     + (0x3fffU & ((IData)(0x268U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                    >> 5U))] >> (0x1fU 
                                                 & ((IData)(0x12U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x268U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
            __Vtemp_6[0xcU] = (((0U == (0x1fU & ((IData)(0x12U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                                 ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                         ((IData)(0xdU) 
                                          + (((IData)(0x12U) 
                                              + (0x3fffU 
                                                 & ((IData)(0x268U) 
                                                    * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                             >> 5U))] 
                                         << ((IData)(0x20U) 
                                             - (0x1fU 
                                                & ((IData)(0x12U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x268U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                               | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                  ((IData)(0xcU) + 
                                   (((IData)(0x12U) 
                                     + (0x3fffU & ((IData)(0x268U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                    >> 5U))] >> (0x1fU 
                                                 & ((IData)(0x12U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x268U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
            __Vtemp_6[0xdU] = (((0U == (0x1fU & ((IData)(0x12U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                                 ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                         ((IData)(0xeU) 
                                          + (((IData)(0x12U) 
                                              + (0x3fffU 
                                                 & ((IData)(0x268U) 
                                                    * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                             >> 5U))] 
                                         << ((IData)(0x20U) 
                                             - (0x1fU 
                                                & ((IData)(0x12U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x268U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                               | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                  ((IData)(0xdU) + 
                                   (((IData)(0x12U) 
                                     + (0x3fffU & ((IData)(0x268U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                    >> 5U))] >> (0x1fU 
                                                 & ((IData)(0x12U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x268U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
            __Vtemp_6[0xeU] = (((0U == (0x1fU & ((IData)(0x12U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                                 ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                         ((IData)(0xfU) 
                                          + (((IData)(0x12U) 
                                              + (0x3fffU 
                                                 & ((IData)(0x268U) 
                                                    * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                             >> 5U))] 
                                         << ((IData)(0x20U) 
                                             - (0x1fU 
                                                & ((IData)(0x12U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x268U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                               | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                  ((IData)(0xeU) + 
                                   (((IData)(0x12U) 
                                     + (0x3fffU & ((IData)(0x268U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                    >> 5U))] >> (0x1fU 
                                                 & ((IData)(0x12U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x268U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
            __Vtemp_6[0xfU] = (((0U == (0x1fU & ((IData)(0x12U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                                 ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                         ((IData)(0x10U) 
                                          + (((IData)(0x12U) 
                                              + (0x3fffU 
                                                 & ((IData)(0x268U) 
                                                    * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                             >> 5U))] 
                                         << ((IData)(0x20U) 
                                             - (0x1fU 
                                                & ((IData)(0x12U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x268U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                               | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                  ((IData)(0xfU) + 
                                   (((IData)(0x12U) 
                                     + (0x3fffU & ((IData)(0x268U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                    >> 5U))] >> (0x1fU 
                                                 & ((IData)(0x12U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x268U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
        } else {
            __Vtemp_6[0U] = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0U];
            __Vtemp_6[1U] = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[1U];
            __Vtemp_6[2U] = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[2U];
            __Vtemp_6[3U] = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[3U];
            __Vtemp_6[4U] = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[4U];
            __Vtemp_6[5U] = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[5U];
            __Vtemp_6[6U] = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[6U];
            __Vtemp_6[7U] = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[7U];
            __Vtemp_6[8U] = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[8U];
            __Vtemp_6[9U] = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[9U];
            __Vtemp_6[0xaU] = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xaU];
            __Vtemp_6[0xbU] = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xbU];
            __Vtemp_6[0xcU] = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xcU];
            __Vtemp_6[0xdU] = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xdU];
            __Vtemp_6[0xeU] = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xeU];
            __Vtemp_6[0xfU] = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xfU];
        }
        bufp->chgWData(oldp+102,(__Vtemp_6),512);
        bufp->chgBit(oldp+118,(((0x267fU >= ((IData)(0x11U) 
                                             + (0x3fffU 
                                                & ((IData)(0x268U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))) 
                                && (1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                          (((IData)(0x11U) 
                                            + (0x3fffU 
                                               & ((IData)(0x268U) 
                                                  * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                           >> 5U)] 
                                          >> (0x1fU 
                                              & ((IData)(0x11U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))))));
        bufp->chgBit(oldp+119,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_bvalid));
        bufp->chgSData(oldp+120,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_bid),12);
        bufp->chgCData(oldp+121,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_bresp),2);
        bufp->chgBit(oldp+122,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ar_pending));
        bufp->chgBit(oldp+123,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_arready));
        bufp->chgSData(oldp+124,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_arid),12);
        bufp->chgQData(oldp+125,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_araddr),52);
        bufp->chgBit(oldp+127,((1U & ((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_aruser) 
                                      >> 4U))));
        bufp->chgBit(oldp+128,((1U & ((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_aruser) 
                                      >> 3U))));
        bufp->chgCData(oldp+129,((7U & (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_aruser))),3);
        bufp->chgBit(oldp+130,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rvalid));
        bufp->chgSData(oldp+131,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rid),12);
        bufp->chgWData(oldp+132,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rdata),512);
        bufp->chgBit(oldp+148,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rlast));
        bufp->chgCData(oldp+149,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rresp),2);
        bufp->chgBit(oldp+150,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_ruser));
        bufp->chgSData(oldp+151,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__pending_awid),12);
        bufp->chgQData(oldp+152,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__pending_awaddr),52);
        bufp->chgCData(oldp+154,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__pending_awuser),5);
        bufp->chgBit(oldp+155,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__aw_received));
        bufp->chgWData(oldp+156,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata),512);
        bufp->chgBit(oldp+172,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__w_received));
        bufp->chgIData(oldp+173,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__grant_count),32);
        bufp->chgCData(oldp+174,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[0x12U] 
                                        >> 2U))),3);
        bufp->chgCData(oldp+175,((7U & ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[0x12U] 
                                         << 1U) | (
                                                   vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[0x11U] 
                                                   >> 0x1fU)))),3);
        bufp->chgCData(oldp+176,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[0x11U] 
                                        >> 0x1cU))),3);
        bufp->chgCData(oldp+177,((0xffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[0x11U] 
                                           >> 0x14U))),8);
        bufp->chgQData(oldp+178,((0xfffffffffffffULL 
                                  & (((QData)((IData)(
                                                      vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[0x11U])) 
                                      << 0x20U) | (QData)((IData)(
                                                                  vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[0x10U]))))),52);
        __Vtemp_7[0U] = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[0U];
        __Vtemp_7[1U] = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[1U];
        __Vtemp_7[2U] = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[2U];
        __Vtemp_7[3U] = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[3U];
        __Vtemp_7[4U] = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[4U];
        __Vtemp_7[5U] = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[5U];
        __Vtemp_7[6U] = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[6U];
        __Vtemp_7[7U] = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[7U];
        __Vtemp_7[8U] = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[8U];
        __Vtemp_7[9U] = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[9U];
        __Vtemp_7[0xaU] = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[0xaU];
        __Vtemp_7[0xbU] = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[0xbU];
        __Vtemp_7[0xcU] = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[0xcU];
        __Vtemp_7[0xdU] = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[0xdU];
        __Vtemp_7[0xeU] = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[0xeU];
        __Vtemp_7[0xfU] = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[0xfU];
        bufp->chgWData(oldp+180,(__Vtemp_7),512);
        bufp->chgBit(oldp+196,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x13U] 
                                      >> 7U))));
        bufp->chgCData(oldp+197,((0xffU & ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x13U] 
                                            << 1U) 
                                           | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x12U] 
                                              >> 0x1fU)))),8);
        bufp->chgSData(oldp+198,((0xfffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x12U] 
                                            >> 0x13U))),12);
        bufp->chgQData(oldp+199,((0xfffffffffffffULL 
                                  & (((QData)((IData)(
                                                      vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x12U])) 
                                      << 0x21U) | (
                                                   ((QData)((IData)(
                                                                    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x11U])) 
                                                    << 1U) 
                                                   | ((QData)((IData)(
                                                                      vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10U])) 
                                                      >> 0x1fU))))),52);
        bufp->chgCData(oldp+201,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10U] 
                                        >> 0x1cU))),3);
        bufp->chgCData(oldp+202,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10U] 
                                        >> 0x19U))),3);
        bufp->chgCData(oldp+203,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10U] 
                                        >> 0x16U))),3);
        bufp->chgCData(oldp+204,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10U] 
                                        >> 0x13U))),3);
        bufp->chgBit(oldp+205,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10U] 
                                      >> 0x12U))));
        __Vtemp_8[0U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[1U] 
                          << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0U] 
                                      >> 0x12U));
        __Vtemp_8[1U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[2U] 
                          << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[1U] 
                                      >> 0x12U));
        __Vtemp_8[2U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[3U] 
                          << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[2U] 
                                      >> 0x12U));
        __Vtemp_8[3U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[4U] 
                          << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[3U] 
                                      >> 0x12U));
        __Vtemp_8[4U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[5U] 
                          << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[4U] 
                                      >> 0x12U));
        __Vtemp_8[5U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[6U] 
                          << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[5U] 
                                      >> 0x12U));
        __Vtemp_8[6U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[7U] 
                          << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[6U] 
                                      >> 0x12U));
        __Vtemp_8[7U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[8U] 
                          << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[7U] 
                                      >> 0x12U));
        __Vtemp_8[8U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[9U] 
                          << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[8U] 
                                      >> 0x12U));
        __Vtemp_8[9U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xaU] 
                          << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[9U] 
                                      >> 0x12U));
        __Vtemp_8[0xaU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbU] 
                            << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xaU] 
                                        >> 0x12U));
        __Vtemp_8[0xbU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xcU] 
                            << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbU] 
                                        >> 0x12U));
        __Vtemp_8[0xcU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xdU] 
                            << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xcU] 
                                        >> 0x12U));
        __Vtemp_8[0xdU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xeU] 
                            << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xdU] 
                                        >> 0x12U));
        __Vtemp_8[0xeU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xfU] 
                            << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xeU] 
                                        >> 0x12U));
        __Vtemp_8[0xfU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10U] 
                            << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xfU] 
                                        >> 0x12U));
        bufp->chgWData(oldp+206,(__Vtemp_8),512);
        bufp->chgBit(oldp+222,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0U] 
                                      >> 0x11U))));
        bufp->chgBit(oldp+223,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0U] 
                                      >> 0x10U))));
        bufp->chgSData(oldp+224,((0xffffU & vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0U])),16);
        bufp->chgBit(oldp+225,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x26U] 
                                      >> 0xfU))));
        bufp->chgCData(oldp+226,((0xffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x26U] 
                                           >> 7U))),8);
        bufp->chgSData(oldp+227,((0xfffU & ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x26U] 
                                             << 5U) 
                                            | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x25U] 
                                               >> 0x1bU)))),12);
        bufp->chgQData(oldp+228,((0xfffffffffffffULL 
                                  & (((QData)((IData)(
                                                      vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x25U])) 
                                      << 0x19U) | ((QData)((IData)(
                                                                   vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x24U])) 
                                                   >> 7U)))),52);
        bufp->chgCData(oldp+230,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x24U] 
                                        >> 4U))),3);
        bufp->chgCData(oldp+231,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x24U] 
                                        >> 1U))),3);
        bufp->chgCData(oldp+232,((7U & ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x24U] 
                                         << 2U) | (
                                                   vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x23U] 
                                                   >> 0x1eU)))),3);
        bufp->chgCData(oldp+233,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x23U] 
                                        >> 0x1bU))),3);
        bufp->chgBit(oldp+234,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x23U] 
                                      >> 0x1aU))));
        __Vtemp_9[0U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x14U] 
                          << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x13U] 
                                    >> 0x1aU));
        __Vtemp_9[1U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x15U] 
                          << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x14U] 
                                    >> 0x1aU));
        __Vtemp_9[2U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x16U] 
                          << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x15U] 
                                    >> 0x1aU));
        __Vtemp_9[3U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x17U] 
                          << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x16U] 
                                    >> 0x1aU));
        __Vtemp_9[4U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x18U] 
                          << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x17U] 
                                    >> 0x1aU));
        __Vtemp_9[5U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x19U] 
                          << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x18U] 
                                    >> 0x1aU));
        __Vtemp_9[6U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x1aU] 
                          << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x19U] 
                                    >> 0x1aU));
        __Vtemp_9[7U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x1bU] 
                          << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x1aU] 
                                    >> 0x1aU));
        __Vtemp_9[8U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x1cU] 
                          << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x1bU] 
                                    >> 0x1aU));
        __Vtemp_9[9U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x1dU] 
                          << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x1cU] 
                                    >> 0x1aU));
        __Vtemp_9[0xaU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x1eU] 
                            << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x1dU] 
                                      >> 0x1aU));
        __Vtemp_9[0xbU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x1fU] 
                            << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x1eU] 
                                      >> 0x1aU));
        __Vtemp_9[0xcU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x20U] 
                            << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x1fU] 
                                      >> 0x1aU));
        __Vtemp_9[0xdU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x21U] 
                            << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x20U] 
                                      >> 0x1aU));
        __Vtemp_9[0xeU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x22U] 
                            << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x21U] 
                                      >> 0x1aU));
        __Vtemp_9[0xfU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x23U] 
                            << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x22U] 
                                      >> 0x1aU));
        bufp->chgWData(oldp+235,(__Vtemp_9),512);
        bufp->chgBit(oldp+251,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x13U] 
                                      >> 0x19U))));
        bufp->chgBit(oldp+252,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x13U] 
                                      >> 0x18U))));
        bufp->chgSData(oldp+253,((0xffffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x13U] 
                                             >> 8U))),16);
        bufp->chgBit(oldp+254,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x39U] 
                                      >> 0x17U))));
        bufp->chgCData(oldp+255,((0xffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x39U] 
                                           >> 0xfU))),8);
        bufp->chgSData(oldp+256,((0xfffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x39U] 
                                            >> 3U))),12);
        bufp->chgQData(oldp+257,((0xfffffffffffffULL 
                                  & (((QData)((IData)(
                                                      vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x39U])) 
                                      << 0x31U) | (
                                                   ((QData)((IData)(
                                                                    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x38U])) 
                                                    << 0x11U) 
                                                   | ((QData)((IData)(
                                                                      vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x37U])) 
                                                      >> 0xfU))))),52);
        bufp->chgCData(oldp+259,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x37U] 
                                        >> 0xcU))),3);
        bufp->chgCData(oldp+260,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x37U] 
                                        >> 9U))),3);
        bufp->chgCData(oldp+261,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x37U] 
                                        >> 6U))),3);
        bufp->chgCData(oldp+262,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x37U] 
                                        >> 3U))),3);
        bufp->chgBit(oldp+263,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x37U] 
                                      >> 2U))));
        __Vtemp_10[0U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x28U] 
                           << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x27U] 
                                        >> 2U));
        __Vtemp_10[1U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x29U] 
                           << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x28U] 
                                        >> 2U));
        __Vtemp_10[2U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x2aU] 
                           << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x29U] 
                                        >> 2U));
        __Vtemp_10[3U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x2bU] 
                           << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x2aU] 
                                        >> 2U));
        __Vtemp_10[4U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x2cU] 
                           << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x2bU] 
                                        >> 2U));
        __Vtemp_10[5U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x2dU] 
                           << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x2cU] 
                                        >> 2U));
        __Vtemp_10[6U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x2eU] 
                           << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x2dU] 
                                        >> 2U));
        __Vtemp_10[7U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x2fU] 
                           << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x2eU] 
                                        >> 2U));
        __Vtemp_10[8U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x30U] 
                           << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x2fU] 
                                        >> 2U));
        __Vtemp_10[9U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x31U] 
                           << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x30U] 
                                        >> 2U));
        __Vtemp_10[0xaU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x32U] 
                             << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x31U] 
                                          >> 2U));
        __Vtemp_10[0xbU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x33U] 
                             << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x32U] 
                                          >> 2U));
        __Vtemp_10[0xcU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x34U] 
                             << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x33U] 
                                          >> 2U));
        __Vtemp_10[0xdU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x35U] 
                             << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x34U] 
                                          >> 2U));
        __Vtemp_10[0xeU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x36U] 
                             << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x35U] 
                                          >> 2U));
        __Vtemp_10[0xfU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x37U] 
                             << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x36U] 
                                          >> 2U));
        bufp->chgWData(oldp+264,(__Vtemp_10),512);
        bufp->chgBit(oldp+280,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x27U] 
                                      >> 1U))));
        bufp->chgBit(oldp+281,((1U & vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x27U])));
        bufp->chgSData(oldp+282,((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x26U] 
                                  >> 0x10U)),16);
        bufp->chgBit(oldp+283,((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4cU] 
                                >> 0x1fU)));
        bufp->chgCData(oldp+284,((0xffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4cU] 
                                           >> 0x17U))),8);
        bufp->chgSData(oldp+285,((0xfffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4cU] 
                                            >> 0xbU))),12);
        bufp->chgQData(oldp+286,((0xfffffffffffffULL 
                                  & (((QData)((IData)(
                                                      vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4cU])) 
                                      << 0x29U) | (
                                                   ((QData)((IData)(
                                                                    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4bU])) 
                                                    << 9U) 
                                                   | ((QData)((IData)(
                                                                      vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4aU])) 
                                                      >> 0x17U))))),52);
        bufp->chgCData(oldp+288,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4aU] 
                                        >> 0x14U))),3);
        bufp->chgCData(oldp+289,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4aU] 
                                        >> 0x11U))),3);
        bufp->chgCData(oldp+290,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4aU] 
                                        >> 0xeU))),3);
        bufp->chgCData(oldp+291,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4aU] 
                                        >> 0xbU))),3);
        bufp->chgBit(oldp+292,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4aU] 
                                      >> 0xaU))));
        __Vtemp_11[0U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x3bU] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x3aU] 
                                        >> 0xaU));
        __Vtemp_11[1U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x3cU] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x3bU] 
                                        >> 0xaU));
        __Vtemp_11[2U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x3dU] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x3cU] 
                                        >> 0xaU));
        __Vtemp_11[3U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x3eU] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x3dU] 
                                        >> 0xaU));
        __Vtemp_11[4U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x3fU] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x3eU] 
                                        >> 0xaU));
        __Vtemp_11[5U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x40U] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x3fU] 
                                        >> 0xaU));
        __Vtemp_11[6U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x41U] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x40U] 
                                        >> 0xaU));
        __Vtemp_11[7U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x42U] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x41U] 
                                        >> 0xaU));
        __Vtemp_11[8U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x43U] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x42U] 
                                        >> 0xaU));
        __Vtemp_11[9U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x44U] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x43U] 
                                        >> 0xaU));
        __Vtemp_11[0xaU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x45U] 
                             << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x44U] 
                                          >> 0xaU));
        __Vtemp_11[0xbU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x46U] 
                             << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x45U] 
                                          >> 0xaU));
        __Vtemp_11[0xcU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x47U] 
                             << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x46U] 
                                          >> 0xaU));
        __Vtemp_11[0xdU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x48U] 
                             << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x47U] 
                                          >> 0xaU));
        __Vtemp_11[0xeU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x49U] 
                             << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x48U] 
                                          >> 0xaU));
        __Vtemp_11[0xfU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4aU] 
                             << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x49U] 
                                          >> 0xaU));
        bufp->chgWData(oldp+293,(__Vtemp_11),512);
        bufp->chgBit(oldp+309,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x3aU] 
                                      >> 9U))));
        bufp->chgBit(oldp+310,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x3aU] 
                                      >> 8U))));
        bufp->chgSData(oldp+311,((0xffffU & ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x3aU] 
                                              << 8U) 
                                             | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x39U] 
                                                >> 0x18U)))),16);
        bufp->chgBit(oldp+312,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x60U] 
                                      >> 7U))));
        bufp->chgCData(oldp+313,((0xffU & ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x60U] 
                                            << 1U) 
                                           | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5fU] 
                                              >> 0x1fU)))),8);
        bufp->chgSData(oldp+314,((0xfffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5fU] 
                                            >> 0x13U))),12);
        bufp->chgQData(oldp+315,((0xfffffffffffffULL 
                                  & (((QData)((IData)(
                                                      vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5fU])) 
                                      << 0x21U) | (
                                                   ((QData)((IData)(
                                                                    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5eU])) 
                                                    << 1U) 
                                                   | ((QData)((IData)(
                                                                      vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5dU])) 
                                                      >> 0x1fU))))),52);
        bufp->chgCData(oldp+317,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5dU] 
                                        >> 0x1cU))),3);
        bufp->chgCData(oldp+318,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5dU] 
                                        >> 0x19U))),3);
        bufp->chgCData(oldp+319,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5dU] 
                                        >> 0x16U))),3);
        bufp->chgCData(oldp+320,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5dU] 
                                        >> 0x13U))),3);
        bufp->chgBit(oldp+321,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5dU] 
                                      >> 0x12U))));
        __Vtemp_12[0U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4eU] 
                           << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4dU] 
                                       >> 0x12U));
        __Vtemp_12[1U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4fU] 
                           << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4eU] 
                                       >> 0x12U));
        __Vtemp_12[2U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x50U] 
                           << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4fU] 
                                       >> 0x12U));
        __Vtemp_12[3U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x51U] 
                           << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x50U] 
                                       >> 0x12U));
        __Vtemp_12[4U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x52U] 
                           << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x51U] 
                                       >> 0x12U));
        __Vtemp_12[5U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x53U] 
                           << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x52U] 
                                       >> 0x12U));
        __Vtemp_12[6U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x54U] 
                           << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x53U] 
                                       >> 0x12U));
        __Vtemp_12[7U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x55U] 
                           << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x54U] 
                                       >> 0x12U));
        __Vtemp_12[8U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x56U] 
                           << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x55U] 
                                       >> 0x12U));
        __Vtemp_12[9U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x57U] 
                           << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x56U] 
                                       >> 0x12U));
        __Vtemp_12[0xaU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x58U] 
                             << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x57U] 
                                         >> 0x12U));
        __Vtemp_12[0xbU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x59U] 
                             << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x58U] 
                                         >> 0x12U));
        __Vtemp_12[0xcU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5aU] 
                             << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x59U] 
                                         >> 0x12U));
        __Vtemp_12[0xdU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5bU] 
                             << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5aU] 
                                         >> 0x12U));
        __Vtemp_12[0xeU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5cU] 
                             << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5bU] 
                                         >> 0x12U));
        __Vtemp_12[0xfU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5dU] 
                             << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5cU] 
                                         >> 0x12U));
        bufp->chgWData(oldp+322,(__Vtemp_12),512);
        bufp->chgBit(oldp+338,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4dU] 
                                      >> 0x11U))));
        bufp->chgBit(oldp+339,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4dU] 
                                      >> 0x10U))));
        bufp->chgSData(oldp+340,((0xffffU & vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4dU])),16);
        bufp->chgBit(oldp+341,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x73U] 
                                      >> 0xfU))));
        bufp->chgCData(oldp+342,((0xffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x73U] 
                                           >> 7U))),8);
        bufp->chgSData(oldp+343,((0xfffU & ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x73U] 
                                             << 5U) 
                                            | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x72U] 
                                               >> 0x1bU)))),12);
        bufp->chgQData(oldp+344,((0xfffffffffffffULL 
                                  & (((QData)((IData)(
                                                      vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x72U])) 
                                      << 0x19U) | ((QData)((IData)(
                                                                   vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x71U])) 
                                                   >> 7U)))),52);
        bufp->chgCData(oldp+346,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x71U] 
                                        >> 4U))),3);
        bufp->chgCData(oldp+347,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x71U] 
                                        >> 1U))),3);
        bufp->chgCData(oldp+348,((7U & ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x71U] 
                                         << 2U) | (
                                                   vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x70U] 
                                                   >> 0x1eU)))),3);
        bufp->chgCData(oldp+349,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x70U] 
                                        >> 0x1bU))),3);
        bufp->chgBit(oldp+350,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x70U] 
                                      >> 0x1aU))));
        __Vtemp_13[0U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x61U] 
                           << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x60U] 
                                     >> 0x1aU));
        __Vtemp_13[1U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x62U] 
                           << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x61U] 
                                     >> 0x1aU));
        __Vtemp_13[2U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x63U] 
                           << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x62U] 
                                     >> 0x1aU));
        __Vtemp_13[3U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x64U] 
                           << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x63U] 
                                     >> 0x1aU));
        __Vtemp_13[4U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x65U] 
                           << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x64U] 
                                     >> 0x1aU));
        __Vtemp_13[5U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x66U] 
                           << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x65U] 
                                     >> 0x1aU));
        __Vtemp_13[6U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x67U] 
                           << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x66U] 
                                     >> 0x1aU));
        __Vtemp_13[7U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x68U] 
                           << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x67U] 
                                     >> 0x1aU));
        __Vtemp_13[8U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x69U] 
                           << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x68U] 
                                     >> 0x1aU));
        __Vtemp_13[9U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x6aU] 
                           << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x69U] 
                                     >> 0x1aU));
        __Vtemp_13[0xaU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x6bU] 
                             << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x6aU] 
                                       >> 0x1aU));
        __Vtemp_13[0xbU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x6cU] 
                             << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x6bU] 
                                       >> 0x1aU));
        __Vtemp_13[0xcU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x6dU] 
                             << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x6cU] 
                                       >> 0x1aU));
        __Vtemp_13[0xdU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x6eU] 
                             << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x6dU] 
                                       >> 0x1aU));
        __Vtemp_13[0xeU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x6fU] 
                             << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x6eU] 
                                       >> 0x1aU));
        __Vtemp_13[0xfU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x70U] 
                             << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x6fU] 
                                       >> 0x1aU));
        bufp->chgWData(oldp+351,(__Vtemp_13),512);
        bufp->chgBit(oldp+367,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x60U] 
                                      >> 0x19U))));
        bufp->chgBit(oldp+368,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x60U] 
                                      >> 0x18U))));
        bufp->chgSData(oldp+369,((0xffffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x60U] 
                                             >> 8U))),16);
        bufp->chgBit(oldp+370,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x86U] 
                                      >> 0x17U))));
        bufp->chgCData(oldp+371,((0xffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x86U] 
                                           >> 0xfU))),8);
        bufp->chgSData(oldp+372,((0xfffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x86U] 
                                            >> 3U))),12);
        bufp->chgQData(oldp+373,((0xfffffffffffffULL 
                                  & (((QData)((IData)(
                                                      vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x86U])) 
                                      << 0x31U) | (
                                                   ((QData)((IData)(
                                                                    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x85U])) 
                                                    << 0x11U) 
                                                   | ((QData)((IData)(
                                                                      vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x84U])) 
                                                      >> 0xfU))))),52);
        bufp->chgCData(oldp+375,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x84U] 
                                        >> 0xcU))),3);
        bufp->chgCData(oldp+376,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x84U] 
                                        >> 9U))),3);
        bufp->chgCData(oldp+377,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x84U] 
                                        >> 6U))),3);
        bufp->chgCData(oldp+378,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x84U] 
                                        >> 3U))),3);
        bufp->chgBit(oldp+379,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x84U] 
                                      >> 2U))));
        __Vtemp_14[0U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x75U] 
                           << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x74U] 
                                        >> 2U));
        __Vtemp_14[1U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x76U] 
                           << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x75U] 
                                        >> 2U));
        __Vtemp_14[2U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x77U] 
                           << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x76U] 
                                        >> 2U));
        __Vtemp_14[3U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x78U] 
                           << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x77U] 
                                        >> 2U));
        __Vtemp_14[4U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x79U] 
                           << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x78U] 
                                        >> 2U));
        __Vtemp_14[5U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x7aU] 
                           << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x79U] 
                                        >> 2U));
        __Vtemp_14[6U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x7bU] 
                           << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x7aU] 
                                        >> 2U));
        __Vtemp_14[7U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x7cU] 
                           << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x7bU] 
                                        >> 2U));
        __Vtemp_14[8U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x7dU] 
                           << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x7cU] 
                                        >> 2U));
        __Vtemp_14[9U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x7eU] 
                           << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x7dU] 
                                        >> 2U));
        __Vtemp_14[0xaU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x7fU] 
                             << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x7eU] 
                                          >> 2U));
        __Vtemp_14[0xbU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x80U] 
                             << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x7fU] 
                                          >> 2U));
        __Vtemp_14[0xcU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x81U] 
                             << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x80U] 
                                          >> 2U));
        __Vtemp_14[0xdU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x82U] 
                             << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x81U] 
                                          >> 2U));
        __Vtemp_14[0xeU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x83U] 
                             << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x82U] 
                                          >> 2U));
        __Vtemp_14[0xfU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x84U] 
                             << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x83U] 
                                          >> 2U));
        bufp->chgWData(oldp+380,(__Vtemp_14),512);
        bufp->chgBit(oldp+396,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x74U] 
                                      >> 1U))));
        bufp->chgBit(oldp+397,((1U & vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x74U])));
        bufp->chgSData(oldp+398,((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x73U] 
                                  >> 0x10U)),16);
        bufp->chgBit(oldp+399,((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x99U] 
                                >> 0x1fU)));
        bufp->chgCData(oldp+400,((0xffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x99U] 
                                           >> 0x17U))),8);
        bufp->chgSData(oldp+401,((0xfffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x99U] 
                                            >> 0xbU))),12);
        bufp->chgQData(oldp+402,((0xfffffffffffffULL 
                                  & (((QData)((IData)(
                                                      vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x99U])) 
                                      << 0x29U) | (
                                                   ((QData)((IData)(
                                                                    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x98U])) 
                                                    << 9U) 
                                                   | ((QData)((IData)(
                                                                      vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x97U])) 
                                                      >> 0x17U))))),52);
        bufp->chgCData(oldp+404,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x97U] 
                                        >> 0x14U))),3);
        bufp->chgCData(oldp+405,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x97U] 
                                        >> 0x11U))),3);
        bufp->chgCData(oldp+406,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x97U] 
                                        >> 0xeU))),3);
        bufp->chgCData(oldp+407,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x97U] 
                                        >> 0xbU))),3);
        bufp->chgBit(oldp+408,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x97U] 
                                      >> 0xaU))));
        __Vtemp_15[0U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x88U] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x87U] 
                                        >> 0xaU));
        __Vtemp_15[1U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x89U] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x88U] 
                                        >> 0xaU));
        __Vtemp_15[2U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x8aU] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x89U] 
                                        >> 0xaU));
        __Vtemp_15[3U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x8bU] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x8aU] 
                                        >> 0xaU));
        __Vtemp_15[4U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x8cU] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x8bU] 
                                        >> 0xaU));
        __Vtemp_15[5U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x8dU] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x8cU] 
                                        >> 0xaU));
        __Vtemp_15[6U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x8eU] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x8dU] 
                                        >> 0xaU));
        __Vtemp_15[7U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x8fU] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x8eU] 
                                        >> 0xaU));
        __Vtemp_15[8U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x90U] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x8fU] 
                                        >> 0xaU));
        __Vtemp_15[9U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x91U] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x90U] 
                                        >> 0xaU));
        __Vtemp_15[0xaU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x92U] 
                             << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x91U] 
                                          >> 0xaU));
        __Vtemp_15[0xbU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x93U] 
                             << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x92U] 
                                          >> 0xaU));
        __Vtemp_15[0xcU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x94U] 
                             << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x93U] 
                                          >> 0xaU));
        __Vtemp_15[0xdU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x95U] 
                             << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x94U] 
                                          >> 0xaU));
        __Vtemp_15[0xeU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x96U] 
                             << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x95U] 
                                          >> 0xaU));
        __Vtemp_15[0xfU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x97U] 
                             << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x96U] 
                                          >> 0xaU));
        bufp->chgWData(oldp+409,(__Vtemp_15),512);
        bufp->chgBit(oldp+425,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x87U] 
                                      >> 9U))));
        bufp->chgBit(oldp+426,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x87U] 
                                      >> 8U))));
        bufp->chgSData(oldp+427,((0xffffU & ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x87U] 
                                              << 8U) 
                                             | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x86U] 
                                                >> 0x18U)))),16);
        bufp->chgBit(oldp+428,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xadU] 
                                      >> 7U))));
        bufp->chgCData(oldp+429,((0xffU & ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xadU] 
                                            << 1U) 
                                           | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xacU] 
                                              >> 0x1fU)))),8);
        bufp->chgSData(oldp+430,((0xfffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xacU] 
                                            >> 0x13U))),12);
        bufp->chgQData(oldp+431,((0xfffffffffffffULL 
                                  & (((QData)((IData)(
                                                      vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xacU])) 
                                      << 0x21U) | (
                                                   ((QData)((IData)(
                                                                    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xabU])) 
                                                    << 1U) 
                                                   | ((QData)((IData)(
                                                                      vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xaaU])) 
                                                      >> 0x1fU))))),52);
        bufp->chgCData(oldp+433,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xaaU] 
                                        >> 0x1cU))),3);
        bufp->chgCData(oldp+434,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xaaU] 
                                        >> 0x19U))),3);
        bufp->chgCData(oldp+435,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xaaU] 
                                        >> 0x16U))),3);
        bufp->chgCData(oldp+436,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xaaU] 
                                        >> 0x13U))),3);
        bufp->chgBit(oldp+437,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xaaU] 
                                      >> 0x12U))));
        __Vtemp_16[0U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x9bU] 
                           << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x9aU] 
                                       >> 0x12U));
        __Vtemp_16[1U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x9cU] 
                           << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x9bU] 
                                       >> 0x12U));
        __Vtemp_16[2U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x9dU] 
                           << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x9cU] 
                                       >> 0x12U));
        __Vtemp_16[3U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x9eU] 
                           << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x9dU] 
                                       >> 0x12U));
        __Vtemp_16[4U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x9fU] 
                           << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x9eU] 
                                       >> 0x12U));
        __Vtemp_16[5U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa0U] 
                           << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x9fU] 
                                       >> 0x12U));
        __Vtemp_16[6U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa1U] 
                           << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa0U] 
                                       >> 0x12U));
        __Vtemp_16[7U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa2U] 
                           << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa1U] 
                                       >> 0x12U));
        __Vtemp_16[8U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa3U] 
                           << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa2U] 
                                       >> 0x12U));
        __Vtemp_16[9U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa4U] 
                           << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa3U] 
                                       >> 0x12U));
        __Vtemp_16[0xaU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa5U] 
                             << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa4U] 
                                         >> 0x12U));
        __Vtemp_16[0xbU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa6U] 
                             << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa5U] 
                                         >> 0x12U));
        __Vtemp_16[0xcU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa7U] 
                             << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa6U] 
                                         >> 0x12U));
        __Vtemp_16[0xdU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa8U] 
                             << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa7U] 
                                         >> 0x12U));
        __Vtemp_16[0xeU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa9U] 
                             << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa8U] 
                                         >> 0x12U));
        __Vtemp_16[0xfU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xaaU] 
                             << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa9U] 
                                         >> 0x12U));
        bufp->chgWData(oldp+438,(__Vtemp_16),512);
        bufp->chgBit(oldp+454,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x9aU] 
                                      >> 0x11U))));
        bufp->chgBit(oldp+455,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x9aU] 
                                      >> 0x10U))));
        bufp->chgSData(oldp+456,((0xffffU & vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x9aU])),16);
        bufp->chgBit(oldp+457,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc0U] 
                                      >> 0xfU))));
        bufp->chgCData(oldp+458,((0xffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc0U] 
                                           >> 7U))),8);
        bufp->chgSData(oldp+459,((0xfffU & ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc0U] 
                                             << 5U) 
                                            | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbfU] 
                                               >> 0x1bU)))),12);
        bufp->chgQData(oldp+460,((0xfffffffffffffULL 
                                  & (((QData)((IData)(
                                                      vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbfU])) 
                                      << 0x19U) | ((QData)((IData)(
                                                                   vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbeU])) 
                                                   >> 7U)))),52);
        bufp->chgCData(oldp+462,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbeU] 
                                        >> 4U))),3);
        bufp->chgCData(oldp+463,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbeU] 
                                        >> 1U))),3);
        bufp->chgCData(oldp+464,((7U & ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbeU] 
                                         << 2U) | (
                                                   vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbdU] 
                                                   >> 0x1eU)))),3);
        bufp->chgCData(oldp+465,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbdU] 
                                        >> 0x1bU))),3);
        bufp->chgBit(oldp+466,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbdU] 
                                      >> 0x1aU))));
        __Vtemp_17[0U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xaeU] 
                           << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xadU] 
                                     >> 0x1aU));
        __Vtemp_17[1U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xafU] 
                           << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xaeU] 
                                     >> 0x1aU));
        __Vtemp_17[2U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb0U] 
                           << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xafU] 
                                     >> 0x1aU));
        __Vtemp_17[3U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb1U] 
                           << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb0U] 
                                     >> 0x1aU));
        __Vtemp_17[4U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb2U] 
                           << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb1U] 
                                     >> 0x1aU));
        __Vtemp_17[5U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb3U] 
                           << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb2U] 
                                     >> 0x1aU));
        __Vtemp_17[6U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb4U] 
                           << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb3U] 
                                     >> 0x1aU));
        __Vtemp_17[7U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb5U] 
                           << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb4U] 
                                     >> 0x1aU));
        __Vtemp_17[8U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb6U] 
                           << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb5U] 
                                     >> 0x1aU));
        __Vtemp_17[9U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb7U] 
                           << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb6U] 
                                     >> 0x1aU));
        __Vtemp_17[0xaU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb8U] 
                             << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb7U] 
                                       >> 0x1aU));
        __Vtemp_17[0xbU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb9U] 
                             << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb8U] 
                                       >> 0x1aU));
        __Vtemp_17[0xcU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbaU] 
                             << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb9U] 
                                       >> 0x1aU));
        __Vtemp_17[0xdU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbbU] 
                             << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbaU] 
                                       >> 0x1aU));
        __Vtemp_17[0xeU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbcU] 
                             << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbbU] 
                                       >> 0x1aU));
        __Vtemp_17[0xfU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbdU] 
                             << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbcU] 
                                       >> 0x1aU));
        bufp->chgWData(oldp+467,(__Vtemp_17),512);
        bufp->chgBit(oldp+483,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xadU] 
                                      >> 0x19U))));
        bufp->chgBit(oldp+484,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xadU] 
                                      >> 0x18U))));
        bufp->chgSData(oldp+485,((0xffffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xadU] 
                                             >> 8U))),16);
        bufp->chgBit(oldp+486,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd3U] 
                                      >> 0x17U))));
        bufp->chgCData(oldp+487,((0xffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd3U] 
                                           >> 0xfU))),8);
        bufp->chgSData(oldp+488,((0xfffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd3U] 
                                            >> 3U))),12);
        bufp->chgQData(oldp+489,((0xfffffffffffffULL 
                                  & (((QData)((IData)(
                                                      vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd3U])) 
                                      << 0x31U) | (
                                                   ((QData)((IData)(
                                                                    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd2U])) 
                                                    << 0x11U) 
                                                   | ((QData)((IData)(
                                                                      vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd1U])) 
                                                      >> 0xfU))))),52);
        bufp->chgCData(oldp+491,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd1U] 
                                        >> 0xcU))),3);
        bufp->chgCData(oldp+492,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd1U] 
                                        >> 9U))),3);
        bufp->chgCData(oldp+493,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd1U] 
                                        >> 6U))),3);
        bufp->chgCData(oldp+494,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd1U] 
                                        >> 3U))),3);
        bufp->chgBit(oldp+495,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd1U] 
                                      >> 2U))));
        __Vtemp_18[0U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc2U] 
                           << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc1U] 
                                        >> 2U));
        __Vtemp_18[1U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc3U] 
                           << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc2U] 
                                        >> 2U));
        __Vtemp_18[2U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc4U] 
                           << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc3U] 
                                        >> 2U));
        __Vtemp_18[3U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc5U] 
                           << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc4U] 
                                        >> 2U));
        __Vtemp_18[4U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc6U] 
                           << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc5U] 
                                        >> 2U));
        __Vtemp_18[5U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc7U] 
                           << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc6U] 
                                        >> 2U));
        __Vtemp_18[6U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc8U] 
                           << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc7U] 
                                        >> 2U));
        __Vtemp_18[7U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc9U] 
                           << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc8U] 
                                        >> 2U));
        __Vtemp_18[8U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xcaU] 
                           << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc9U] 
                                        >> 2U));
        __Vtemp_18[9U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xcbU] 
                           << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xcaU] 
                                        >> 2U));
        __Vtemp_18[0xaU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xccU] 
                             << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xcbU] 
                                          >> 2U));
        __Vtemp_18[0xbU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xcdU] 
                             << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xccU] 
                                          >> 2U));
        __Vtemp_18[0xcU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xceU] 
                             << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xcdU] 
                                          >> 2U));
        __Vtemp_18[0xdU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xcfU] 
                             << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xceU] 
                                          >> 2U));
        __Vtemp_18[0xeU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd0U] 
                             << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xcfU] 
                                          >> 2U));
        __Vtemp_18[0xfU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd1U] 
                             << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd0U] 
                                          >> 2U));
        bufp->chgWData(oldp+496,(__Vtemp_18),512);
        bufp->chgBit(oldp+512,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc1U] 
                                      >> 1U))));
        bufp->chgBit(oldp+513,((1U & vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc1U])));
        bufp->chgSData(oldp+514,((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc0U] 
                                  >> 0x10U)),16);
        bufp->chgBit(oldp+515,((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe6U] 
                                >> 0x1fU)));
        bufp->chgCData(oldp+516,((0xffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe6U] 
                                           >> 0x17U))),8);
        bufp->chgSData(oldp+517,((0xfffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe6U] 
                                            >> 0xbU))),12);
        bufp->chgQData(oldp+518,((0xfffffffffffffULL 
                                  & (((QData)((IData)(
                                                      vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe6U])) 
                                      << 0x29U) | (
                                                   ((QData)((IData)(
                                                                    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe5U])) 
                                                    << 9U) 
                                                   | ((QData)((IData)(
                                                                      vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe4U])) 
                                                      >> 0x17U))))),52);
        bufp->chgCData(oldp+520,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe4U] 
                                        >> 0x14U))),3);
        bufp->chgCData(oldp+521,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe4U] 
                                        >> 0x11U))),3);
        bufp->chgCData(oldp+522,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe4U] 
                                        >> 0xeU))),3);
        bufp->chgCData(oldp+523,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe4U] 
                                        >> 0xbU))),3);
        bufp->chgBit(oldp+524,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe4U] 
                                      >> 0xaU))));
        __Vtemp_19[0U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd5U] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd4U] 
                                        >> 0xaU));
        __Vtemp_19[1U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd6U] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd5U] 
                                        >> 0xaU));
        __Vtemp_19[2U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd7U] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd6U] 
                                        >> 0xaU));
        __Vtemp_19[3U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd8U] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd7U] 
                                        >> 0xaU));
        __Vtemp_19[4U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd9U] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd8U] 
                                        >> 0xaU));
        __Vtemp_19[5U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xdaU] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd9U] 
                                        >> 0xaU));
        __Vtemp_19[6U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xdbU] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xdaU] 
                                        >> 0xaU));
        __Vtemp_19[7U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xdcU] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xdbU] 
                                        >> 0xaU));
        __Vtemp_19[8U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xddU] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xdcU] 
                                        >> 0xaU));
        __Vtemp_19[9U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xdeU] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xddU] 
                                        >> 0xaU));
        __Vtemp_19[0xaU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xdfU] 
                             << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xdeU] 
                                          >> 0xaU));
        __Vtemp_19[0xbU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe0U] 
                             << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xdfU] 
                                          >> 0xaU));
        __Vtemp_19[0xcU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe1U] 
                             << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe0U] 
                                          >> 0xaU));
        __Vtemp_19[0xdU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe2U] 
                             << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe1U] 
                                          >> 0xaU));
        __Vtemp_19[0xeU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe3U] 
                             << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe2U] 
                                          >> 0xaU));
        __Vtemp_19[0xfU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe4U] 
                             << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe3U] 
                                          >> 0xaU));
        bufp->chgWData(oldp+525,(__Vtemp_19),512);
        bufp->chgBit(oldp+541,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd4U] 
                                      >> 9U))));
        bufp->chgBit(oldp+542,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd4U] 
                                      >> 8U))));
        bufp->chgSData(oldp+543,((0xffffU & ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd4U] 
                                              << 8U) 
                                             | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd3U] 
                                                >> 0x18U)))),16);
        bufp->chgBit(oldp+544,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xfaU] 
                                      >> 7U))));
        bufp->chgCData(oldp+545,((0xffU & ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xfaU] 
                                            << 1U) 
                                           | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf9U] 
                                              >> 0x1fU)))),8);
        bufp->chgSData(oldp+546,((0xfffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf9U] 
                                            >> 0x13U))),12);
        bufp->chgQData(oldp+547,((0xfffffffffffffULL 
                                  & (((QData)((IData)(
                                                      vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf9U])) 
                                      << 0x21U) | (
                                                   ((QData)((IData)(
                                                                    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf8U])) 
                                                    << 1U) 
                                                   | ((QData)((IData)(
                                                                      vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf7U])) 
                                                      >> 0x1fU))))),52);
        bufp->chgCData(oldp+549,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf7U] 
                                        >> 0x1cU))),3);
        bufp->chgCData(oldp+550,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf7U] 
                                        >> 0x19U))),3);
        bufp->chgCData(oldp+551,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf7U] 
                                        >> 0x16U))),3);
        bufp->chgCData(oldp+552,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf7U] 
                                        >> 0x13U))),3);
        bufp->chgBit(oldp+553,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf7U] 
                                      >> 0x12U))));
        __Vtemp_20[0U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe8U] 
                           << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe7U] 
                                       >> 0x12U));
        __Vtemp_20[1U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe9U] 
                           << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe8U] 
                                       >> 0x12U));
        __Vtemp_20[2U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xeaU] 
                           << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe9U] 
                                       >> 0x12U));
        __Vtemp_20[3U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xebU] 
                           << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xeaU] 
                                       >> 0x12U));
        __Vtemp_20[4U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xecU] 
                           << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xebU] 
                                       >> 0x12U));
        __Vtemp_20[5U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xedU] 
                           << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xecU] 
                                       >> 0x12U));
        __Vtemp_20[6U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xeeU] 
                           << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xedU] 
                                       >> 0x12U));
        __Vtemp_20[7U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xefU] 
                           << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xeeU] 
                                       >> 0x12U));
        __Vtemp_20[8U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf0U] 
                           << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xefU] 
                                       >> 0x12U));
        __Vtemp_20[9U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf1U] 
                           << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf0U] 
                                       >> 0x12U));
        __Vtemp_20[0xaU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf2U] 
                             << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf1U] 
                                         >> 0x12U));
        __Vtemp_20[0xbU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf3U] 
                             << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf2U] 
                                         >> 0x12U));
        __Vtemp_20[0xcU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf4U] 
                             << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf3U] 
                                         >> 0x12U));
        __Vtemp_20[0xdU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf5U] 
                             << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf4U] 
                                         >> 0x12U));
        __Vtemp_20[0xeU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf6U] 
                             << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf5U] 
                                         >> 0x12U));
        __Vtemp_20[0xfU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf7U] 
                             << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf6U] 
                                         >> 0x12U));
        bufp->chgWData(oldp+554,(__Vtemp_20),512);
        bufp->chgBit(oldp+570,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe7U] 
                                      >> 0x11U))));
        bufp->chgBit(oldp+571,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe7U] 
                                      >> 0x10U))));
        bufp->chgSData(oldp+572,((0xffffU & vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe7U])),16);
        bufp->chgBit(oldp+573,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10dU] 
                                      >> 0xfU))));
        bufp->chgCData(oldp+574,((0xffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10dU] 
                                           >> 7U))),8);
        bufp->chgSData(oldp+575,((0xfffU & ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10dU] 
                                             << 5U) 
                                            | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10cU] 
                                               >> 0x1bU)))),12);
        bufp->chgQData(oldp+576,((0xfffffffffffffULL 
                                  & (((QData)((IData)(
                                                      vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10cU])) 
                                      << 0x19U) | ((QData)((IData)(
                                                                   vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10bU])) 
                                                   >> 7U)))),52);
        bufp->chgCData(oldp+578,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10bU] 
                                        >> 4U))),3);
        bufp->chgCData(oldp+579,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10bU] 
                                        >> 1U))),3);
        bufp->chgCData(oldp+580,((7U & ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10bU] 
                                         << 2U) | (
                                                   vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10aU] 
                                                   >> 0x1eU)))),3);
        bufp->chgCData(oldp+581,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10aU] 
                                        >> 0x1bU))),3);
        bufp->chgBit(oldp+582,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10aU] 
                                      >> 0x1aU))));
        __Vtemp_21[0U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xfbU] 
                           << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xfaU] 
                                     >> 0x1aU));
        __Vtemp_21[1U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xfcU] 
                           << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xfbU] 
                                     >> 0x1aU));
        __Vtemp_21[2U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xfdU] 
                           << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xfcU] 
                                     >> 0x1aU));
        __Vtemp_21[3U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xfeU] 
                           << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xfdU] 
                                     >> 0x1aU));
        __Vtemp_21[4U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xffU] 
                           << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xfeU] 
                                     >> 0x1aU));
        __Vtemp_21[5U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x100U] 
                           << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xffU] 
                                     >> 0x1aU));
        __Vtemp_21[6U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x101U] 
                           << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x100U] 
                                     >> 0x1aU));
        __Vtemp_21[7U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x102U] 
                           << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x101U] 
                                     >> 0x1aU));
        __Vtemp_21[8U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x103U] 
                           << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x102U] 
                                     >> 0x1aU));
        __Vtemp_21[9U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x104U] 
                           << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x103U] 
                                     >> 0x1aU));
        __Vtemp_21[0xaU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x105U] 
                             << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x104U] 
                                       >> 0x1aU));
        __Vtemp_21[0xbU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x106U] 
                             << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x105U] 
                                       >> 0x1aU));
        __Vtemp_21[0xcU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x107U] 
                             << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x106U] 
                                       >> 0x1aU));
        __Vtemp_21[0xdU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x108U] 
                             << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x107U] 
                                       >> 0x1aU));
        __Vtemp_21[0xeU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x109U] 
                             << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x108U] 
                                       >> 0x1aU));
        __Vtemp_21[0xfU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10aU] 
                             << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x109U] 
                                       >> 0x1aU));
        bufp->chgWData(oldp+583,(__Vtemp_21),512);
        bufp->chgBit(oldp+599,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xfaU] 
                                      >> 0x19U))));
        bufp->chgBit(oldp+600,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xfaU] 
                                      >> 0x18U))));
        bufp->chgSData(oldp+601,((0xffffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xfaU] 
                                             >> 8U))),16);
        bufp->chgBit(oldp+602,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x120U] 
                                      >> 0x17U))));
        bufp->chgCData(oldp+603,((0xffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x120U] 
                                           >> 0xfU))),8);
        bufp->chgSData(oldp+604,((0xfffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x120U] 
                                            >> 3U))),12);
        bufp->chgQData(oldp+605,((0xfffffffffffffULL 
                                  & (((QData)((IData)(
                                                      vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x120U])) 
                                      << 0x31U) | (
                                                   ((QData)((IData)(
                                                                    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x11fU])) 
                                                    << 0x11U) 
                                                   | ((QData)((IData)(
                                                                      vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x11eU])) 
                                                      >> 0xfU))))),52);
        bufp->chgCData(oldp+607,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x11eU] 
                                        >> 0xcU))),3);
        bufp->chgCData(oldp+608,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x11eU] 
                                        >> 9U))),3);
        bufp->chgCData(oldp+609,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x11eU] 
                                        >> 6U))),3);
        bufp->chgCData(oldp+610,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x11eU] 
                                        >> 3U))),3);
        bufp->chgBit(oldp+611,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x11eU] 
                                      >> 2U))));
        __Vtemp_22[0U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10fU] 
                           << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10eU] 
                                        >> 2U));
        __Vtemp_22[1U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x110U] 
                           << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10fU] 
                                        >> 2U));
        __Vtemp_22[2U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x111U] 
                           << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x110U] 
                                        >> 2U));
        __Vtemp_22[3U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x112U] 
                           << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x111U] 
                                        >> 2U));
        __Vtemp_22[4U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x113U] 
                           << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x112U] 
                                        >> 2U));
        __Vtemp_22[5U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x114U] 
                           << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x113U] 
                                        >> 2U));
        __Vtemp_22[6U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x115U] 
                           << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x114U] 
                                        >> 2U));
        __Vtemp_22[7U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x116U] 
                           << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x115U] 
                                        >> 2U));
        __Vtemp_22[8U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x117U] 
                           << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x116U] 
                                        >> 2U));
        __Vtemp_22[9U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x118U] 
                           << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x117U] 
                                        >> 2U));
        __Vtemp_22[0xaU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x119U] 
                             << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x118U] 
                                          >> 2U));
        __Vtemp_22[0xbU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x11aU] 
                             << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x119U] 
                                          >> 2U));
        __Vtemp_22[0xcU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x11bU] 
                             << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x11aU] 
                                          >> 2U));
        __Vtemp_22[0xdU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x11cU] 
                             << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x11bU] 
                                          >> 2U));
        __Vtemp_22[0xeU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x11dU] 
                             << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x11cU] 
                                          >> 2U));
        __Vtemp_22[0xfU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x11eU] 
                             << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x11dU] 
                                          >> 2U));
        bufp->chgWData(oldp+612,(__Vtemp_22),512);
        bufp->chgBit(oldp+628,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10eU] 
                                      >> 1U))));
        bufp->chgBit(oldp+629,((1U & vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10eU])));
        bufp->chgSData(oldp+630,((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10dU] 
                                  >> 0x10U)),16);
        bufp->chgBit(oldp+631,((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x133U] 
                                >> 0x1fU)));
        bufp->chgCData(oldp+632,((0xffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x133U] 
                                           >> 0x17U))),8);
        bufp->chgSData(oldp+633,((0xfffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x133U] 
                                            >> 0xbU))),12);
        bufp->chgQData(oldp+634,((0xfffffffffffffULL 
                                  & (((QData)((IData)(
                                                      vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x133U])) 
                                      << 0x29U) | (
                                                   ((QData)((IData)(
                                                                    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x132U])) 
                                                    << 9U) 
                                                   | ((QData)((IData)(
                                                                      vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x131U])) 
                                                      >> 0x17U))))),52);
        bufp->chgCData(oldp+636,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x131U] 
                                        >> 0x14U))),3);
        bufp->chgCData(oldp+637,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x131U] 
                                        >> 0x11U))),3);
        bufp->chgCData(oldp+638,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x131U] 
                                        >> 0xeU))),3);
        bufp->chgCData(oldp+639,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x131U] 
                                        >> 0xbU))),3);
        bufp->chgBit(oldp+640,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x131U] 
                                      >> 0xaU))));
        __Vtemp_23[0U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x122U] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x121U] 
                                        >> 0xaU));
        __Vtemp_23[1U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x123U] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x122U] 
                                        >> 0xaU));
        __Vtemp_23[2U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x124U] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x123U] 
                                        >> 0xaU));
        __Vtemp_23[3U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x125U] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x124U] 
                                        >> 0xaU));
        __Vtemp_23[4U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x126U] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x125U] 
                                        >> 0xaU));
        __Vtemp_23[5U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x127U] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x126U] 
                                        >> 0xaU));
        __Vtemp_23[6U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x128U] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x127U] 
                                        >> 0xaU));
        __Vtemp_23[7U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x129U] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x128U] 
                                        >> 0xaU));
        __Vtemp_23[8U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x12aU] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x129U] 
                                        >> 0xaU));
        __Vtemp_23[9U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x12bU] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x12aU] 
                                        >> 0xaU));
        __Vtemp_23[0xaU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x12cU] 
                             << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x12bU] 
                                          >> 0xaU));
        __Vtemp_23[0xbU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x12dU] 
                             << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x12cU] 
                                          >> 0xaU));
        __Vtemp_23[0xcU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x12eU] 
                             << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x12dU] 
                                          >> 0xaU));
        __Vtemp_23[0xdU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x12fU] 
                             << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x12eU] 
                                          >> 0xaU));
        __Vtemp_23[0xeU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x130U] 
                             << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x12fU] 
                                          >> 0xaU));
        __Vtemp_23[0xfU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x131U] 
                             << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x130U] 
                                          >> 0xaU));
        bufp->chgWData(oldp+641,(__Vtemp_23),512);
        bufp->chgBit(oldp+657,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x121U] 
                                      >> 9U))));
        bufp->chgBit(oldp+658,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x121U] 
                                      >> 8U))));
        bufp->chgSData(oldp+659,((0xffffU & ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x121U] 
                                              << 8U) 
                                             | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x120U] 
                                                >> 0x18U)))),16);
        bufp->chgSData(oldp+660,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__tracker_free),16);
        bufp->chgCData(oldp+661,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id),4);
        bufp->chgCData(oldp+662,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__lookup_tracker_id),4);
        bufp->chgBit(oldp+663,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__tracker_lookup_valid));
        bufp->chgBit(oldp+664,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ch_a_fire));
        bufp->chgCData(oldp+665,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ar_tracker_id),4);
        bufp->chgBit(oldp+666,(((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_arready) 
                                & (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ar_pending))));
        bufp->chgCData(oldp+667,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id),4);
        bufp->chgBit(oldp+668,(((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_awready) 
                                & (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_pending))));
        bufp->chgCData(oldp+669,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id),4);
        bufp->chgBit(oldp+670,(((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_wready) 
                                & (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_pending))));
        bufp->chgCData(oldp+671,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__b_tracker_id),4);
        bufp->chgBit(oldp+672,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__b_tracker_valid));
        bufp->chgCData(oldp+673,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id),4);
        bufp->chgBit(oldp+674,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_fire));
        bufp->chgBit(oldp+675,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__needs_grant_ack));
        bufp->chgCData(oldp+676,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__e_tracker_id),4);
        bufp->chgBit(oldp+677,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__e_tracker_valid));
        bufp->chgIData(oldp+678,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk1__DOT__i),32);
        bufp->chgIData(oldp+679,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk10__DOT__i),32);
        bufp->chgIData(oldp+680,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk2__DOT__i),32);
        bufp->chgIData(oldp+681,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk3__DOT__i),32);
        bufp->chgIData(oldp+682,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk4__DOT__i),32);
        bufp->chgIData(oldp+683,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk5__DOT__i),32);
        bufp->chgIData(oldp+684,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk6__DOT__i),32);
        bufp->chgIData(oldp+685,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk7__DOT__i),32);
        bufp->chgIData(oldp+686,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk8__DOT__i),32);
        bufp->chgIData(oldp+687,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk9__DOT__i),32);
        bufp->chgQData(oldp+688,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__unnamedblk1__DOT__cache_line),46);
        bufp->chgQData(oldp+690,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__unnamedblk2__DOT__cache_line),46);
    }
    bufp->chgBit(oldp+692,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__clk));
    bufp->chgBit(oldp+693,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__rstn));
    bufp->chgQData(oldp+694,((0xfffffffffffffULL & 
                              (((0x267fU >= ((IData)(0x21fU) 
                                             + (0x3fffU 
                                                & ((IData)(0x268U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id)))))
                                 ? (((QData)((IData)(
                                                     vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                                     (((IData)(0x252U) 
                                                       + 
                                                       (0x3fffU 
                                                        & ((IData)(0x268U) 
                                                           * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id)))) 
                                                      >> 5U)])) 
                                     << ((0U == (0x1fU 
                                                 & ((IData)(0x21fU) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x268U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id))))))
                                          ? 0x20U : 
                                         ((IData)(0x40U) 
                                          - (0x1fU 
                                             & ((IData)(0x21fU) 
                                                + (0x3fffU 
                                                   & ((IData)(0x268U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id)))))))) 
                                    | (((0U == (0x1fU 
                                                & ((IData)(0x21fU) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x268U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id))))))
                                         ? 0ULL : ((QData)((IData)(
                                                                   vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                                                   (((IData)(0x23eU) 
                                                                     + 
                                                                     (0x3fffU 
                                                                      & ((IData)(0x268U) 
                                                                         * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id)))) 
                                                                    >> 5U)])) 
                                                   << 
                                                   ((IData)(0x20U) 
                                                    - 
                                                    (0x1fU 
                                                     & ((IData)(0x21fU) 
                                                        + 
                                                        (0x3fffU 
                                                         & ((IData)(0x268U) 
                                                            * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id)))))))) 
                                       | ((QData)((IData)(
                                                          vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                                          (((IData)(0x21fU) 
                                                            + 
                                                            (0x3fffU 
                                                             & ((IData)(0x268U) 
                                                                * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id)))) 
                                                           >> 5U)])) 
                                          >> (0x1fU 
                                              & ((IData)(0x21fU) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id))))))))
                                 : 0ULL) + vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__base_start_address))),52);
}

void Vtb_rv64_cxl_bridge_with_bfm___024root__trace_cleanup(void* voidSelf, VerilatedVcd* /*unused*/) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_rv64_cxl_bridge_with_bfm___024root__trace_cleanup\n"); );
    // Init
    Vtb_rv64_cxl_bridge_with_bfm___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vtb_rv64_cxl_bridge_with_bfm___024root*>(voidSelf);
    Vtb_rv64_cxl_bridge_with_bfm__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    // Body
    vlSymsp->__Vm_activity = false;
    vlSymsp->TOP.__Vm_traceActivity[0U] = 0U;
    vlSymsp->TOP.__Vm_traceActivity[1U] = 0U;
    vlSymsp->TOP.__Vm_traceActivity[2U] = 0U;
    vlSymsp->TOP.__Vm_traceActivity[3U] = 0U;
}
