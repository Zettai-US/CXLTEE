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
        bufp->chgBit(oldp+19,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_ready));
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
        bufp->chgCData(oldp+74,(((0x257fU >= ((IData)(0x20cU) 
                                              + (0x3fffU 
                                                 & ((IData)(0x258U) 
                                                    * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))
                                  ? (7U & (((0U == 
                                             (0x1fU 
                                              & ((IData)(0x20cU) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                                             ? 0U : 
                                            (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                             (((IData)(0x20eU) 
                                               + (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                              >> 5U)] 
                                             << ((IData)(0x20U) 
                                                 - 
                                                 (0x1fU 
                                                  & ((IData)(0x20cU) 
                                                     + 
                                                     (0x3fffU 
                                                      & ((IData)(0x258U) 
                                                         * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                                           | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                              (((IData)(0x20cU) 
                                                + (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                               >> 5U)] 
                                              >> (0x1fU 
                                                  & ((IData)(0x20cU) 
                                                     + 
                                                     (0x3fffU 
                                                      & ((IData)(0x258U) 
                                                         * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))))
                                  : 0U)),3);
        bufp->chgCData(oldp+75,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_d_source),8);
        bufp->chgSData(oldp+76,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_d_sink),12);
        if ((0x257fU >= ((IData)(2U) + (0x3fffU & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))) {
            __Vtemp_3[0U] = (((0U == (0x1fU & ((IData)(2U) 
                                               + (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                               ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                       ((IData)(1U) 
                                        + (((IData)(2U) 
                                            + (0x3fffU 
                                               & ((IData)(0x258U) 
                                                  * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                           >> 5U))] 
                                       << ((IData)(0x20U) 
                                           - (0x1fU 
                                              & ((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                             | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                (((IData)(2U) + (0x3fffU 
                                                 & ((IData)(0x258U) 
                                                    * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                 >> 5U)] >> (0x1fU 
                                             & ((IData)(2U) 
                                                + (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
            __Vtemp_3[1U] = (((0U == (0x1fU & ((IData)(2U) 
                                               + (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                               ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                       ((IData)(2U) 
                                        + (((IData)(2U) 
                                            + (0x3fffU 
                                               & ((IData)(0x258U) 
                                                  * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                           >> 5U))] 
                                       << ((IData)(0x20U) 
                                           - (0x1fU 
                                              & ((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                             | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                ((IData)(1U) + (((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                                >> 5U))] 
                                >> (0x1fU & ((IData)(2U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
            __Vtemp_3[2U] = (((0U == (0x1fU & ((IData)(2U) 
                                               + (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                               ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                       ((IData)(3U) 
                                        + (((IData)(2U) 
                                            + (0x3fffU 
                                               & ((IData)(0x258U) 
                                                  * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                           >> 5U))] 
                                       << ((IData)(0x20U) 
                                           - (0x1fU 
                                              & ((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                             | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                ((IData)(2U) + (((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                                >> 5U))] 
                                >> (0x1fU & ((IData)(2U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
            __Vtemp_3[3U] = (((0U == (0x1fU & ((IData)(2U) 
                                               + (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                               ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                       ((IData)(4U) 
                                        + (((IData)(2U) 
                                            + (0x3fffU 
                                               & ((IData)(0x258U) 
                                                  * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                           >> 5U))] 
                                       << ((IData)(0x20U) 
                                           - (0x1fU 
                                              & ((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                             | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                ((IData)(3U) + (((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                                >> 5U))] 
                                >> (0x1fU & ((IData)(2U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
            __Vtemp_3[4U] = (((0U == (0x1fU & ((IData)(2U) 
                                               + (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                               ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                       ((IData)(5U) 
                                        + (((IData)(2U) 
                                            + (0x3fffU 
                                               & ((IData)(0x258U) 
                                                  * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                           >> 5U))] 
                                       << ((IData)(0x20U) 
                                           - (0x1fU 
                                              & ((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                             | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                ((IData)(4U) + (((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                                >> 5U))] 
                                >> (0x1fU & ((IData)(2U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
            __Vtemp_3[5U] = (((0U == (0x1fU & ((IData)(2U) 
                                               + (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                               ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                       ((IData)(6U) 
                                        + (((IData)(2U) 
                                            + (0x3fffU 
                                               & ((IData)(0x258U) 
                                                  * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                           >> 5U))] 
                                       << ((IData)(0x20U) 
                                           - (0x1fU 
                                              & ((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                             | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                ((IData)(5U) + (((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                                >> 5U))] 
                                >> (0x1fU & ((IData)(2U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
            __Vtemp_3[6U] = (((0U == (0x1fU & ((IData)(2U) 
                                               + (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                               ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                       ((IData)(7U) 
                                        + (((IData)(2U) 
                                            + (0x3fffU 
                                               & ((IData)(0x258U) 
                                                  * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                           >> 5U))] 
                                       << ((IData)(0x20U) 
                                           - (0x1fU 
                                              & ((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                             | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                ((IData)(6U) + (((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                                >> 5U))] 
                                >> (0x1fU & ((IData)(2U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
            __Vtemp_3[7U] = (((0U == (0x1fU & ((IData)(2U) 
                                               + (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                               ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                       ((IData)(8U) 
                                        + (((IData)(2U) 
                                            + (0x3fffU 
                                               & ((IData)(0x258U) 
                                                  * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                           >> 5U))] 
                                       << ((IData)(0x20U) 
                                           - (0x1fU 
                                              & ((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                             | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                ((IData)(7U) + (((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                                >> 5U))] 
                                >> (0x1fU & ((IData)(2U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
            __Vtemp_3[8U] = (((0U == (0x1fU & ((IData)(2U) 
                                               + (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                               ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                       ((IData)(9U) 
                                        + (((IData)(2U) 
                                            + (0x3fffU 
                                               & ((IData)(0x258U) 
                                                  * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                           >> 5U))] 
                                       << ((IData)(0x20U) 
                                           - (0x1fU 
                                              & ((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                             | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                ((IData)(8U) + (((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                                >> 5U))] 
                                >> (0x1fU & ((IData)(2U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
            __Vtemp_3[9U] = (((0U == (0x1fU & ((IData)(2U) 
                                               + (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                               ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                       ((IData)(0xaU) 
                                        + (((IData)(2U) 
                                            + (0x3fffU 
                                               & ((IData)(0x258U) 
                                                  * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                           >> 5U))] 
                                       << ((IData)(0x20U) 
                                           - (0x1fU 
                                              & ((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                             | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                ((IData)(9U) + (((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                                >> 5U))] 
                                >> (0x1fU & ((IData)(2U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
            __Vtemp_3[0xaU] = (((0U == (0x1fU & ((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                                 ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                         ((IData)(0xbU) 
                                          + (((IData)(2U) 
                                              + (0x3fffU 
                                                 & ((IData)(0x258U) 
                                                    * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                             >> 5U))] 
                                         << ((IData)(0x20U) 
                                             - (0x1fU 
                                                & ((IData)(2U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x258U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                               | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                  ((IData)(0xaU) + 
                                   (((IData)(2U) + 
                                     (0x3fffU & ((IData)(0x258U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                    >> 5U))] >> (0x1fU 
                                                 & ((IData)(2U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x258U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
            __Vtemp_3[0xbU] = (((0U == (0x1fU & ((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                                 ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                         ((IData)(0xcU) 
                                          + (((IData)(2U) 
                                              + (0x3fffU 
                                                 & ((IData)(0x258U) 
                                                    * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                             >> 5U))] 
                                         << ((IData)(0x20U) 
                                             - (0x1fU 
                                                & ((IData)(2U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x258U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                               | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                  ((IData)(0xbU) + 
                                   (((IData)(2U) + 
                                     (0x3fffU & ((IData)(0x258U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                    >> 5U))] >> (0x1fU 
                                                 & ((IData)(2U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x258U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
            __Vtemp_3[0xcU] = (((0U == (0x1fU & ((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                                 ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                         ((IData)(0xdU) 
                                          + (((IData)(2U) 
                                              + (0x3fffU 
                                                 & ((IData)(0x258U) 
                                                    * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                             >> 5U))] 
                                         << ((IData)(0x20U) 
                                             - (0x1fU 
                                                & ((IData)(2U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x258U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                               | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                  ((IData)(0xcU) + 
                                   (((IData)(2U) + 
                                     (0x3fffU & ((IData)(0x258U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                    >> 5U))] >> (0x1fU 
                                                 & ((IData)(2U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x258U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
            __Vtemp_3[0xdU] = (((0U == (0x1fU & ((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                                 ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                         ((IData)(0xeU) 
                                          + (((IData)(2U) 
                                              + (0x3fffU 
                                                 & ((IData)(0x258U) 
                                                    * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                             >> 5U))] 
                                         << ((IData)(0x20U) 
                                             - (0x1fU 
                                                & ((IData)(2U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x258U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                               | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                  ((IData)(0xdU) + 
                                   (((IData)(2U) + 
                                     (0x3fffU & ((IData)(0x258U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                    >> 5U))] >> (0x1fU 
                                                 & ((IData)(2U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x258U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
            __Vtemp_3[0xeU] = (((0U == (0x1fU & ((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                                 ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                         ((IData)(0xfU) 
                                          + (((IData)(2U) 
                                              + (0x3fffU 
                                                 & ((IData)(0x258U) 
                                                    * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                             >> 5U))] 
                                         << ((IData)(0x20U) 
                                             - (0x1fU 
                                                & ((IData)(2U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x258U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                               | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                  ((IData)(0xeU) + 
                                   (((IData)(2U) + 
                                     (0x3fffU & ((IData)(0x258U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                    >> 5U))] >> (0x1fU 
                                                 & ((IData)(2U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x258U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
            __Vtemp_3[0xfU] = (((0U == (0x1fU & ((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                                 ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                         ((IData)(0x10U) 
                                          + (((IData)(2U) 
                                              + (0x3fffU 
                                                 & ((IData)(0x258U) 
                                                    * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                             >> 5U))] 
                                         << ((IData)(0x20U) 
                                             - (0x1fU 
                                                & ((IData)(2U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x258U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                               | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                  ((IData)(0xfU) + 
                                   (((IData)(2U) + 
                                     (0x3fffU & ((IData)(0x258U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                    >> 5U))] >> (0x1fU 
                                                 & ((IData)(2U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x258U) 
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
        bufp->chgBit(oldp+94,(((0x257fU >= ((IData)(1U) 
                                            + (0x3fffU 
                                               & ((IData)(0x258U) 
                                                  * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))) 
                               && (1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                         (((IData)(1U) 
                                           + (0x3fffU 
                                              & ((IData)(0x258U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                          >> 5U)] >> 
                                         (0x1fU & ((IData)(1U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x258U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))))));
        bufp->chgBit(oldp+95,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_e_valid));
        bufp->chgSData(oldp+96,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_e_sink),12);
        bufp->chgBit(oldp+97,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_pending));
        bufp->chgBit(oldp+98,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_awready));
        bufp->chgSData(oldp+99,(((0x257fU >= ((IData)(0x243U) 
                                              + (0x3fffU 
                                                 & ((IData)(0x258U) 
                                                    * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id)))))
                                  ? (0xfffU & (((0U 
                                                 == 
                                                 (0x1fU 
                                                  & ((IData)(0x243U) 
                                                     + 
                                                     (0x3fffU 
                                                      & ((IData)(0x258U) 
                                                         * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id))))))
                                                 ? 0U
                                                 : 
                                                (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                                 (((IData)(0x24eU) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x258U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id)))) 
                                                  >> 5U)] 
                                                 << 
                                                 ((IData)(0x20U) 
                                                  - 
                                                  (0x1fU 
                                                   & ((IData)(0x243U) 
                                                      + 
                                                      (0x3fffU 
                                                       & ((IData)(0x258U) 
                                                          * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id)))))))) 
                                               | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                                  (((IData)(0x243U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x258U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id)))) 
                                                   >> 5U)] 
                                                  >> 
                                                  (0x1fU 
                                                   & ((IData)(0x243U) 
                                                      + 
                                                      (0x3fffU 
                                                       & ((IData)(0x258U) 
                                                          * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id))))))))
                                  : 0U)),12);
        bufp->chgBit(oldp+100,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_pending));
        bufp->chgBit(oldp+101,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_wready));
        if ((0x257fU >= ((IData)(2U) + (0x3fffU & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))) {
            __Vtemp_6[0U] = (((0U == (0x1fU & ((IData)(2U) 
                                               + (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                               ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                       ((IData)(1U) 
                                        + (((IData)(2U) 
                                            + (0x3fffU 
                                               & ((IData)(0x258U) 
                                                  * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                           >> 5U))] 
                                       << ((IData)(0x20U) 
                                           - (0x1fU 
                                              & ((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                             | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                (((IData)(2U) + (0x3fffU 
                                                 & ((IData)(0x258U) 
                                                    * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                 >> 5U)] >> (0x1fU 
                                             & ((IData)(2U) 
                                                + (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
            __Vtemp_6[1U] = (((0U == (0x1fU & ((IData)(2U) 
                                               + (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                               ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                       ((IData)(2U) 
                                        + (((IData)(2U) 
                                            + (0x3fffU 
                                               & ((IData)(0x258U) 
                                                  * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                           >> 5U))] 
                                       << ((IData)(0x20U) 
                                           - (0x1fU 
                                              & ((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                             | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                ((IData)(1U) + (((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                                >> 5U))] 
                                >> (0x1fU & ((IData)(2U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
            __Vtemp_6[2U] = (((0U == (0x1fU & ((IData)(2U) 
                                               + (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                               ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                       ((IData)(3U) 
                                        + (((IData)(2U) 
                                            + (0x3fffU 
                                               & ((IData)(0x258U) 
                                                  * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                           >> 5U))] 
                                       << ((IData)(0x20U) 
                                           - (0x1fU 
                                              & ((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                             | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                ((IData)(2U) + (((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                                >> 5U))] 
                                >> (0x1fU & ((IData)(2U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
            __Vtemp_6[3U] = (((0U == (0x1fU & ((IData)(2U) 
                                               + (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                               ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                       ((IData)(4U) 
                                        + (((IData)(2U) 
                                            + (0x3fffU 
                                               & ((IData)(0x258U) 
                                                  * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                           >> 5U))] 
                                       << ((IData)(0x20U) 
                                           - (0x1fU 
                                              & ((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                             | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                ((IData)(3U) + (((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                                >> 5U))] 
                                >> (0x1fU & ((IData)(2U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
            __Vtemp_6[4U] = (((0U == (0x1fU & ((IData)(2U) 
                                               + (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                               ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                       ((IData)(5U) 
                                        + (((IData)(2U) 
                                            + (0x3fffU 
                                               & ((IData)(0x258U) 
                                                  * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                           >> 5U))] 
                                       << ((IData)(0x20U) 
                                           - (0x1fU 
                                              & ((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                             | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                ((IData)(4U) + (((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                                >> 5U))] 
                                >> (0x1fU & ((IData)(2U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
            __Vtemp_6[5U] = (((0U == (0x1fU & ((IData)(2U) 
                                               + (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                               ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                       ((IData)(6U) 
                                        + (((IData)(2U) 
                                            + (0x3fffU 
                                               & ((IData)(0x258U) 
                                                  * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                           >> 5U))] 
                                       << ((IData)(0x20U) 
                                           - (0x1fU 
                                              & ((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                             | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                ((IData)(5U) + (((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                                >> 5U))] 
                                >> (0x1fU & ((IData)(2U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
            __Vtemp_6[6U] = (((0U == (0x1fU & ((IData)(2U) 
                                               + (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                               ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                       ((IData)(7U) 
                                        + (((IData)(2U) 
                                            + (0x3fffU 
                                               & ((IData)(0x258U) 
                                                  * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                           >> 5U))] 
                                       << ((IData)(0x20U) 
                                           - (0x1fU 
                                              & ((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                             | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                ((IData)(6U) + (((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                                >> 5U))] 
                                >> (0x1fU & ((IData)(2U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
            __Vtemp_6[7U] = (((0U == (0x1fU & ((IData)(2U) 
                                               + (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                               ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                       ((IData)(8U) 
                                        + (((IData)(2U) 
                                            + (0x3fffU 
                                               & ((IData)(0x258U) 
                                                  * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                           >> 5U))] 
                                       << ((IData)(0x20U) 
                                           - (0x1fU 
                                              & ((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                             | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                ((IData)(7U) + (((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                                >> 5U))] 
                                >> (0x1fU & ((IData)(2U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
            __Vtemp_6[8U] = (((0U == (0x1fU & ((IData)(2U) 
                                               + (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                               ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                       ((IData)(9U) 
                                        + (((IData)(2U) 
                                            + (0x3fffU 
                                               & ((IData)(0x258U) 
                                                  * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                           >> 5U))] 
                                       << ((IData)(0x20U) 
                                           - (0x1fU 
                                              & ((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                             | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                ((IData)(8U) + (((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                                >> 5U))] 
                                >> (0x1fU & ((IData)(2U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
            __Vtemp_6[9U] = (((0U == (0x1fU & ((IData)(2U) 
                                               + (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                               ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                       ((IData)(0xaU) 
                                        + (((IData)(2U) 
                                            + (0x3fffU 
                                               & ((IData)(0x258U) 
                                                  * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                           >> 5U))] 
                                       << ((IData)(0x20U) 
                                           - (0x1fU 
                                              & ((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                             | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                ((IData)(9U) + (((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                                >> 5U))] 
                                >> (0x1fU & ((IData)(2U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
            __Vtemp_6[0xaU] = (((0U == (0x1fU & ((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                                 ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                         ((IData)(0xbU) 
                                          + (((IData)(2U) 
                                              + (0x3fffU 
                                                 & ((IData)(0x258U) 
                                                    * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                             >> 5U))] 
                                         << ((IData)(0x20U) 
                                             - (0x1fU 
                                                & ((IData)(2U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x258U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                               | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                  ((IData)(0xaU) + 
                                   (((IData)(2U) + 
                                     (0x3fffU & ((IData)(0x258U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                    >> 5U))] >> (0x1fU 
                                                 & ((IData)(2U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x258U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
            __Vtemp_6[0xbU] = (((0U == (0x1fU & ((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                                 ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                         ((IData)(0xcU) 
                                          + (((IData)(2U) 
                                              + (0x3fffU 
                                                 & ((IData)(0x258U) 
                                                    * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                             >> 5U))] 
                                         << ((IData)(0x20U) 
                                             - (0x1fU 
                                                & ((IData)(2U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x258U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                               | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                  ((IData)(0xbU) + 
                                   (((IData)(2U) + 
                                     (0x3fffU & ((IData)(0x258U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                    >> 5U))] >> (0x1fU 
                                                 & ((IData)(2U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x258U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
            __Vtemp_6[0xcU] = (((0U == (0x1fU & ((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                                 ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                         ((IData)(0xdU) 
                                          + (((IData)(2U) 
                                              + (0x3fffU 
                                                 & ((IData)(0x258U) 
                                                    * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                             >> 5U))] 
                                         << ((IData)(0x20U) 
                                             - (0x1fU 
                                                & ((IData)(2U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x258U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                               | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                  ((IData)(0xcU) + 
                                   (((IData)(2U) + 
                                     (0x3fffU & ((IData)(0x258U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                    >> 5U))] >> (0x1fU 
                                                 & ((IData)(2U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x258U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
            __Vtemp_6[0xdU] = (((0U == (0x1fU & ((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                                 ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                         ((IData)(0xeU) 
                                          + (((IData)(2U) 
                                              + (0x3fffU 
                                                 & ((IData)(0x258U) 
                                                    * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                             >> 5U))] 
                                         << ((IData)(0x20U) 
                                             - (0x1fU 
                                                & ((IData)(2U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x258U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                               | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                  ((IData)(0xdU) + 
                                   (((IData)(2U) + 
                                     (0x3fffU & ((IData)(0x258U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                    >> 5U))] >> (0x1fU 
                                                 & ((IData)(2U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x258U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
            __Vtemp_6[0xeU] = (((0U == (0x1fU & ((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                                 ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                         ((IData)(0xfU) 
                                          + (((IData)(2U) 
                                              + (0x3fffU 
                                                 & ((IData)(0x258U) 
                                                    * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                             >> 5U))] 
                                         << ((IData)(0x20U) 
                                             - (0x1fU 
                                                & ((IData)(2U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x258U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                               | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                  ((IData)(0xeU) + 
                                   (((IData)(2U) + 
                                     (0x3fffU & ((IData)(0x258U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                    >> 5U))] >> (0x1fU 
                                                 & ((IData)(2U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x258U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
            __Vtemp_6[0xfU] = (((0U == (0x1fU & ((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                                 ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                         ((IData)(0x10U) 
                                          + (((IData)(2U) 
                                              + (0x3fffU 
                                                 & ((IData)(0x258U) 
                                                    * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                             >> 5U))] 
                                         << ((IData)(0x20U) 
                                             - (0x1fU 
                                                & ((IData)(2U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x258U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                               | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                  ((IData)(0xfU) + 
                                   (((IData)(2U) + 
                                     (0x3fffU & ((IData)(0x258U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                    >> 5U))] >> (0x1fU 
                                                 & ((IData)(2U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x258U) 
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
        bufp->chgBit(oldp+118,(((0x257fU >= ((IData)(1U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))) 
                                && (1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                          (((IData)(1U) 
                                            + (0x3fffU 
                                               & ((IData)(0x258U) 
                                                  * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                           >> 5U)] 
                                          >> (0x1fU 
                                              & ((IData)(1U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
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
        bufp->chgBit(oldp+196,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x12U] 
                                      >> 0x17U))));
        bufp->chgCData(oldp+197,((0xffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x12U] 
                                           >> 0xfU))),8);
        bufp->chgSData(oldp+198,((0xfffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x12U] 
                                            >> 3U))),12);
        bufp->chgQData(oldp+199,((0xfffffffffffffULL 
                                  & (((QData)((IData)(
                                                      vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x12U])) 
                                      << 0x31U) | (
                                                   ((QData)((IData)(
                                                                    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x11U])) 
                                                    << 0x11U) 
                                                   | ((QData)((IData)(
                                                                      vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10U])) 
                                                      >> 0xfU))))),52);
        bufp->chgCData(oldp+201,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10U] 
                                        >> 0xcU))),3);
        bufp->chgCData(oldp+202,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10U] 
                                        >> 9U))),3);
        bufp->chgCData(oldp+203,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10U] 
                                        >> 6U))),3);
        bufp->chgCData(oldp+204,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10U] 
                                        >> 3U))),3);
        bufp->chgBit(oldp+205,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10U] 
                                      >> 2U))));
        __Vtemp_8[0U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[1U] 
                          << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0U] 
                                       >> 2U));
        __Vtemp_8[1U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[2U] 
                          << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[1U] 
                                       >> 2U));
        __Vtemp_8[2U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[3U] 
                          << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[2U] 
                                       >> 2U));
        __Vtemp_8[3U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[4U] 
                          << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[3U] 
                                       >> 2U));
        __Vtemp_8[4U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[5U] 
                          << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[4U] 
                                       >> 2U));
        __Vtemp_8[5U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[6U] 
                          << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[5U] 
                                       >> 2U));
        __Vtemp_8[6U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[7U] 
                          << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[6U] 
                                       >> 2U));
        __Vtemp_8[7U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[8U] 
                          << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[7U] 
                                       >> 2U));
        __Vtemp_8[8U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[9U] 
                          << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[8U] 
                                       >> 2U));
        __Vtemp_8[9U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xaU] 
                          << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[9U] 
                                       >> 2U));
        __Vtemp_8[0xaU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbU] 
                            << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xaU] 
                                         >> 2U));
        __Vtemp_8[0xbU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xcU] 
                            << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbU] 
                                         >> 2U));
        __Vtemp_8[0xcU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xdU] 
                            << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xcU] 
                                         >> 2U));
        __Vtemp_8[0xdU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xeU] 
                            << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xdU] 
                                         >> 2U));
        __Vtemp_8[0xeU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xfU] 
                            << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xeU] 
                                         >> 2U));
        __Vtemp_8[0xfU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10U] 
                            << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xfU] 
                                         >> 2U));
        bufp->chgWData(oldp+206,(__Vtemp_8),512);
        bufp->chgBit(oldp+222,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0U] 
                                      >> 1U))));
        bufp->chgBit(oldp+223,((1U & vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0U])));
        bufp->chgBit(oldp+224,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x25U] 
                                      >> 0xfU))));
        bufp->chgCData(oldp+225,((0xffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x25U] 
                                           >> 7U))),8);
        bufp->chgSData(oldp+226,((0xfffU & ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x25U] 
                                             << 5U) 
                                            | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x24U] 
                                               >> 0x1bU)))),12);
        bufp->chgQData(oldp+227,((0xfffffffffffffULL 
                                  & (((QData)((IData)(
                                                      vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x24U])) 
                                      << 0x19U) | ((QData)((IData)(
                                                                   vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x23U])) 
                                                   >> 7U)))),52);
        bufp->chgCData(oldp+229,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x23U] 
                                        >> 4U))),3);
        bufp->chgCData(oldp+230,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x23U] 
                                        >> 1U))),3);
        bufp->chgCData(oldp+231,((7U & ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x23U] 
                                         << 2U) | (
                                                   vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x22U] 
                                                   >> 0x1eU)))),3);
        bufp->chgCData(oldp+232,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x22U] 
                                        >> 0x1bU))),3);
        bufp->chgBit(oldp+233,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x22U] 
                                      >> 0x1aU))));
        __Vtemp_9[0U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x13U] 
                          << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x12U] 
                                    >> 0x1aU));
        __Vtemp_9[1U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x14U] 
                          << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x13U] 
                                    >> 0x1aU));
        __Vtemp_9[2U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x15U] 
                          << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x14U] 
                                    >> 0x1aU));
        __Vtemp_9[3U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x16U] 
                          << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x15U] 
                                    >> 0x1aU));
        __Vtemp_9[4U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x17U] 
                          << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x16U] 
                                    >> 0x1aU));
        __Vtemp_9[5U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x18U] 
                          << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x17U] 
                                    >> 0x1aU));
        __Vtemp_9[6U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x19U] 
                          << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x18U] 
                                    >> 0x1aU));
        __Vtemp_9[7U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x1aU] 
                          << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x19U] 
                                    >> 0x1aU));
        __Vtemp_9[8U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x1bU] 
                          << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x1aU] 
                                    >> 0x1aU));
        __Vtemp_9[9U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x1cU] 
                          << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x1bU] 
                                    >> 0x1aU));
        __Vtemp_9[0xaU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x1dU] 
                            << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x1cU] 
                                      >> 0x1aU));
        __Vtemp_9[0xbU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x1eU] 
                            << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x1dU] 
                                      >> 0x1aU));
        __Vtemp_9[0xcU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x1fU] 
                            << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x1eU] 
                                      >> 0x1aU));
        __Vtemp_9[0xdU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x20U] 
                            << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x1fU] 
                                      >> 0x1aU));
        __Vtemp_9[0xeU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x21U] 
                            << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x20U] 
                                      >> 0x1aU));
        __Vtemp_9[0xfU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x22U] 
                            << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x21U] 
                                      >> 0x1aU));
        bufp->chgWData(oldp+234,(__Vtemp_9),512);
        bufp->chgBit(oldp+250,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x12U] 
                                      >> 0x19U))));
        bufp->chgBit(oldp+251,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x12U] 
                                      >> 0x18U))));
        bufp->chgBit(oldp+252,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x38U] 
                                      >> 7U))));
        bufp->chgCData(oldp+253,((0xffU & ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x38U] 
                                            << 1U) 
                                           | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x37U] 
                                              >> 0x1fU)))),8);
        bufp->chgSData(oldp+254,((0xfffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x37U] 
                                            >> 0x13U))),12);
        bufp->chgQData(oldp+255,((0xfffffffffffffULL 
                                  & (((QData)((IData)(
                                                      vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x37U])) 
                                      << 0x21U) | (
                                                   ((QData)((IData)(
                                                                    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x36U])) 
                                                    << 1U) 
                                                   | ((QData)((IData)(
                                                                      vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x35U])) 
                                                      >> 0x1fU))))),52);
        bufp->chgCData(oldp+257,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x35U] 
                                        >> 0x1cU))),3);
        bufp->chgCData(oldp+258,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x35U] 
                                        >> 0x19U))),3);
        bufp->chgCData(oldp+259,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x35U] 
                                        >> 0x16U))),3);
        bufp->chgCData(oldp+260,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x35U] 
                                        >> 0x13U))),3);
        bufp->chgBit(oldp+261,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x35U] 
                                      >> 0x12U))));
        __Vtemp_10[0U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x26U] 
                           << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x25U] 
                                       >> 0x12U));
        __Vtemp_10[1U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x27U] 
                           << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x26U] 
                                       >> 0x12U));
        __Vtemp_10[2U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x28U] 
                           << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x27U] 
                                       >> 0x12U));
        __Vtemp_10[3U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x29U] 
                           << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x28U] 
                                       >> 0x12U));
        __Vtemp_10[4U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x2aU] 
                           << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x29U] 
                                       >> 0x12U));
        __Vtemp_10[5U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x2bU] 
                           << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x2aU] 
                                       >> 0x12U));
        __Vtemp_10[6U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x2cU] 
                           << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x2bU] 
                                       >> 0x12U));
        __Vtemp_10[7U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x2dU] 
                           << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x2cU] 
                                       >> 0x12U));
        __Vtemp_10[8U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x2eU] 
                           << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x2dU] 
                                       >> 0x12U));
        __Vtemp_10[9U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x2fU] 
                           << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x2eU] 
                                       >> 0x12U));
        __Vtemp_10[0xaU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x30U] 
                             << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x2fU] 
                                         >> 0x12U));
        __Vtemp_10[0xbU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x31U] 
                             << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x30U] 
                                         >> 0x12U));
        __Vtemp_10[0xcU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x32U] 
                             << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x31U] 
                                         >> 0x12U));
        __Vtemp_10[0xdU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x33U] 
                             << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x32U] 
                                         >> 0x12U));
        __Vtemp_10[0xeU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x34U] 
                             << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x33U] 
                                         >> 0x12U));
        __Vtemp_10[0xfU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x35U] 
                             << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x34U] 
                                         >> 0x12U));
        bufp->chgWData(oldp+262,(__Vtemp_10),512);
        bufp->chgBit(oldp+278,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x25U] 
                                      >> 0x11U))));
        bufp->chgBit(oldp+279,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x25U] 
                                      >> 0x10U))));
        bufp->chgBit(oldp+280,((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4aU] 
                                >> 0x1fU)));
        bufp->chgCData(oldp+281,((0xffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4aU] 
                                           >> 0x17U))),8);
        bufp->chgSData(oldp+282,((0xfffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4aU] 
                                            >> 0xbU))),12);
        bufp->chgQData(oldp+283,((0xfffffffffffffULL 
                                  & (((QData)((IData)(
                                                      vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4aU])) 
                                      << 0x29U) | (
                                                   ((QData)((IData)(
                                                                    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x49U])) 
                                                    << 9U) 
                                                   | ((QData)((IData)(
                                                                      vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x48U])) 
                                                      >> 0x17U))))),52);
        bufp->chgCData(oldp+285,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x48U] 
                                        >> 0x14U))),3);
        bufp->chgCData(oldp+286,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x48U] 
                                        >> 0x11U))),3);
        bufp->chgCData(oldp+287,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x48U] 
                                        >> 0xeU))),3);
        bufp->chgCData(oldp+288,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x48U] 
                                        >> 0xbU))),3);
        bufp->chgBit(oldp+289,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x48U] 
                                      >> 0xaU))));
        __Vtemp_11[0U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x39U] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x38U] 
                                        >> 0xaU));
        __Vtemp_11[1U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x3aU] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x39U] 
                                        >> 0xaU));
        __Vtemp_11[2U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x3bU] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x3aU] 
                                        >> 0xaU));
        __Vtemp_11[3U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x3cU] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x3bU] 
                                        >> 0xaU));
        __Vtemp_11[4U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x3dU] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x3cU] 
                                        >> 0xaU));
        __Vtemp_11[5U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x3eU] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x3dU] 
                                        >> 0xaU));
        __Vtemp_11[6U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x3fU] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x3eU] 
                                        >> 0xaU));
        __Vtemp_11[7U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x40U] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x3fU] 
                                        >> 0xaU));
        __Vtemp_11[8U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x41U] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x40U] 
                                        >> 0xaU));
        __Vtemp_11[9U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x42U] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x41U] 
                                        >> 0xaU));
        __Vtemp_11[0xaU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x43U] 
                             << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x42U] 
                                          >> 0xaU));
        __Vtemp_11[0xbU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x44U] 
                             << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x43U] 
                                          >> 0xaU));
        __Vtemp_11[0xcU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x45U] 
                             << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x44U] 
                                          >> 0xaU));
        __Vtemp_11[0xdU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x46U] 
                             << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x45U] 
                                          >> 0xaU));
        __Vtemp_11[0xeU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x47U] 
                             << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x46U] 
                                          >> 0xaU));
        __Vtemp_11[0xfU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x48U] 
                             << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x47U] 
                                          >> 0xaU));
        bufp->chgWData(oldp+290,(__Vtemp_11),512);
        bufp->chgBit(oldp+306,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x38U] 
                                      >> 9U))));
        bufp->chgBit(oldp+307,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x38U] 
                                      >> 8U))));
        bufp->chgBit(oldp+308,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5dU] 
                                      >> 0x17U))));
        bufp->chgCData(oldp+309,((0xffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5dU] 
                                           >> 0xfU))),8);
        bufp->chgSData(oldp+310,((0xfffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5dU] 
                                            >> 3U))),12);
        bufp->chgQData(oldp+311,((0xfffffffffffffULL 
                                  & (((QData)((IData)(
                                                      vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5dU])) 
                                      << 0x31U) | (
                                                   ((QData)((IData)(
                                                                    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5cU])) 
                                                    << 0x11U) 
                                                   | ((QData)((IData)(
                                                                      vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5bU])) 
                                                      >> 0xfU))))),52);
        bufp->chgCData(oldp+313,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5bU] 
                                        >> 0xcU))),3);
        bufp->chgCData(oldp+314,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5bU] 
                                        >> 9U))),3);
        bufp->chgCData(oldp+315,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5bU] 
                                        >> 6U))),3);
        bufp->chgCData(oldp+316,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5bU] 
                                        >> 3U))),3);
        bufp->chgBit(oldp+317,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5bU] 
                                      >> 2U))));
        __Vtemp_12[0U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4cU] 
                           << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4bU] 
                                        >> 2U));
        __Vtemp_12[1U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4dU] 
                           << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4cU] 
                                        >> 2U));
        __Vtemp_12[2U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4eU] 
                           << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4dU] 
                                        >> 2U));
        __Vtemp_12[3U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4fU] 
                           << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4eU] 
                                        >> 2U));
        __Vtemp_12[4U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x50U] 
                           << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4fU] 
                                        >> 2U));
        __Vtemp_12[5U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x51U] 
                           << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x50U] 
                                        >> 2U));
        __Vtemp_12[6U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x52U] 
                           << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x51U] 
                                        >> 2U));
        __Vtemp_12[7U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x53U] 
                           << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x52U] 
                                        >> 2U));
        __Vtemp_12[8U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x54U] 
                           << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x53U] 
                                        >> 2U));
        __Vtemp_12[9U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x55U] 
                           << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x54U] 
                                        >> 2U));
        __Vtemp_12[0xaU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x56U] 
                             << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x55U] 
                                          >> 2U));
        __Vtemp_12[0xbU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x57U] 
                             << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x56U] 
                                          >> 2U));
        __Vtemp_12[0xcU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x58U] 
                             << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x57U] 
                                          >> 2U));
        __Vtemp_12[0xdU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x59U] 
                             << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x58U] 
                                          >> 2U));
        __Vtemp_12[0xeU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5aU] 
                             << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x59U] 
                                          >> 2U));
        __Vtemp_12[0xfU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5bU] 
                             << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5aU] 
                                          >> 2U));
        bufp->chgWData(oldp+318,(__Vtemp_12),512);
        bufp->chgBit(oldp+334,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4bU] 
                                      >> 1U))));
        bufp->chgBit(oldp+335,((1U & vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4bU])));
        bufp->chgBit(oldp+336,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x70U] 
                                      >> 0xfU))));
        bufp->chgCData(oldp+337,((0xffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x70U] 
                                           >> 7U))),8);
        bufp->chgSData(oldp+338,((0xfffU & ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x70U] 
                                             << 5U) 
                                            | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x6fU] 
                                               >> 0x1bU)))),12);
        bufp->chgQData(oldp+339,((0xfffffffffffffULL 
                                  & (((QData)((IData)(
                                                      vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x6fU])) 
                                      << 0x19U) | ((QData)((IData)(
                                                                   vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x6eU])) 
                                                   >> 7U)))),52);
        bufp->chgCData(oldp+341,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x6eU] 
                                        >> 4U))),3);
        bufp->chgCData(oldp+342,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x6eU] 
                                        >> 1U))),3);
        bufp->chgCData(oldp+343,((7U & ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x6eU] 
                                         << 2U) | (
                                                   vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x6dU] 
                                                   >> 0x1eU)))),3);
        bufp->chgCData(oldp+344,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x6dU] 
                                        >> 0x1bU))),3);
        bufp->chgBit(oldp+345,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x6dU] 
                                      >> 0x1aU))));
        __Vtemp_13[0U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5eU] 
                           << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5dU] 
                                     >> 0x1aU));
        __Vtemp_13[1U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5fU] 
                           << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5eU] 
                                     >> 0x1aU));
        __Vtemp_13[2U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x60U] 
                           << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5fU] 
                                     >> 0x1aU));
        __Vtemp_13[3U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x61U] 
                           << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x60U] 
                                     >> 0x1aU));
        __Vtemp_13[4U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x62U] 
                           << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x61U] 
                                     >> 0x1aU));
        __Vtemp_13[5U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x63U] 
                           << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x62U] 
                                     >> 0x1aU));
        __Vtemp_13[6U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x64U] 
                           << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x63U] 
                                     >> 0x1aU));
        __Vtemp_13[7U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x65U] 
                           << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x64U] 
                                     >> 0x1aU));
        __Vtemp_13[8U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x66U] 
                           << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x65U] 
                                     >> 0x1aU));
        __Vtemp_13[9U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x67U] 
                           << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x66U] 
                                     >> 0x1aU));
        __Vtemp_13[0xaU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x68U] 
                             << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x67U] 
                                       >> 0x1aU));
        __Vtemp_13[0xbU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x69U] 
                             << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x68U] 
                                       >> 0x1aU));
        __Vtemp_13[0xcU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x6aU] 
                             << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x69U] 
                                       >> 0x1aU));
        __Vtemp_13[0xdU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x6bU] 
                             << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x6aU] 
                                       >> 0x1aU));
        __Vtemp_13[0xeU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x6cU] 
                             << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x6bU] 
                                       >> 0x1aU));
        __Vtemp_13[0xfU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x6dU] 
                             << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x6cU] 
                                       >> 0x1aU));
        bufp->chgWData(oldp+346,(__Vtemp_13),512);
        bufp->chgBit(oldp+362,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5dU] 
                                      >> 0x19U))));
        bufp->chgBit(oldp+363,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5dU] 
                                      >> 0x18U))));
        bufp->chgBit(oldp+364,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x83U] 
                                      >> 7U))));
        bufp->chgCData(oldp+365,((0xffU & ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x83U] 
                                            << 1U) 
                                           | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x82U] 
                                              >> 0x1fU)))),8);
        bufp->chgSData(oldp+366,((0xfffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x82U] 
                                            >> 0x13U))),12);
        bufp->chgQData(oldp+367,((0xfffffffffffffULL 
                                  & (((QData)((IData)(
                                                      vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x82U])) 
                                      << 0x21U) | (
                                                   ((QData)((IData)(
                                                                    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x81U])) 
                                                    << 1U) 
                                                   | ((QData)((IData)(
                                                                      vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x80U])) 
                                                      >> 0x1fU))))),52);
        bufp->chgCData(oldp+369,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x80U] 
                                        >> 0x1cU))),3);
        bufp->chgCData(oldp+370,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x80U] 
                                        >> 0x19U))),3);
        bufp->chgCData(oldp+371,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x80U] 
                                        >> 0x16U))),3);
        bufp->chgCData(oldp+372,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x80U] 
                                        >> 0x13U))),3);
        bufp->chgBit(oldp+373,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x80U] 
                                      >> 0x12U))));
        __Vtemp_14[0U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x71U] 
                           << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x70U] 
                                       >> 0x12U));
        __Vtemp_14[1U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x72U] 
                           << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x71U] 
                                       >> 0x12U));
        __Vtemp_14[2U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x73U] 
                           << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x72U] 
                                       >> 0x12U));
        __Vtemp_14[3U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x74U] 
                           << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x73U] 
                                       >> 0x12U));
        __Vtemp_14[4U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x75U] 
                           << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x74U] 
                                       >> 0x12U));
        __Vtemp_14[5U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x76U] 
                           << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x75U] 
                                       >> 0x12U));
        __Vtemp_14[6U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x77U] 
                           << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x76U] 
                                       >> 0x12U));
        __Vtemp_14[7U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x78U] 
                           << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x77U] 
                                       >> 0x12U));
        __Vtemp_14[8U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x79U] 
                           << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x78U] 
                                       >> 0x12U));
        __Vtemp_14[9U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x7aU] 
                           << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x79U] 
                                       >> 0x12U));
        __Vtemp_14[0xaU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x7bU] 
                             << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x7aU] 
                                         >> 0x12U));
        __Vtemp_14[0xbU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x7cU] 
                             << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x7bU] 
                                         >> 0x12U));
        __Vtemp_14[0xcU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x7dU] 
                             << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x7cU] 
                                         >> 0x12U));
        __Vtemp_14[0xdU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x7eU] 
                             << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x7dU] 
                                         >> 0x12U));
        __Vtemp_14[0xeU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x7fU] 
                             << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x7eU] 
                                         >> 0x12U));
        __Vtemp_14[0xfU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x80U] 
                             << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x7fU] 
                                         >> 0x12U));
        bufp->chgWData(oldp+374,(__Vtemp_14),512);
        bufp->chgBit(oldp+390,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x70U] 
                                      >> 0x11U))));
        bufp->chgBit(oldp+391,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x70U] 
                                      >> 0x10U))));
        bufp->chgBit(oldp+392,((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x95U] 
                                >> 0x1fU)));
        bufp->chgCData(oldp+393,((0xffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x95U] 
                                           >> 0x17U))),8);
        bufp->chgSData(oldp+394,((0xfffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x95U] 
                                            >> 0xbU))),12);
        bufp->chgQData(oldp+395,((0xfffffffffffffULL 
                                  & (((QData)((IData)(
                                                      vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x95U])) 
                                      << 0x29U) | (
                                                   ((QData)((IData)(
                                                                    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x94U])) 
                                                    << 9U) 
                                                   | ((QData)((IData)(
                                                                      vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x93U])) 
                                                      >> 0x17U))))),52);
        bufp->chgCData(oldp+397,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x93U] 
                                        >> 0x14U))),3);
        bufp->chgCData(oldp+398,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x93U] 
                                        >> 0x11U))),3);
        bufp->chgCData(oldp+399,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x93U] 
                                        >> 0xeU))),3);
        bufp->chgCData(oldp+400,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x93U] 
                                        >> 0xbU))),3);
        bufp->chgBit(oldp+401,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x93U] 
                                      >> 0xaU))));
        __Vtemp_15[0U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x84U] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x83U] 
                                        >> 0xaU));
        __Vtemp_15[1U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x85U] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x84U] 
                                        >> 0xaU));
        __Vtemp_15[2U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x86U] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x85U] 
                                        >> 0xaU));
        __Vtemp_15[3U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x87U] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x86U] 
                                        >> 0xaU));
        __Vtemp_15[4U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x88U] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x87U] 
                                        >> 0xaU));
        __Vtemp_15[5U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x89U] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x88U] 
                                        >> 0xaU));
        __Vtemp_15[6U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x8aU] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x89U] 
                                        >> 0xaU));
        __Vtemp_15[7U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x8bU] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x8aU] 
                                        >> 0xaU));
        __Vtemp_15[8U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x8cU] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x8bU] 
                                        >> 0xaU));
        __Vtemp_15[9U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x8dU] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x8cU] 
                                        >> 0xaU));
        __Vtemp_15[0xaU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x8eU] 
                             << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x8dU] 
                                          >> 0xaU));
        __Vtemp_15[0xbU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x8fU] 
                             << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x8eU] 
                                          >> 0xaU));
        __Vtemp_15[0xcU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x90U] 
                             << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x8fU] 
                                          >> 0xaU));
        __Vtemp_15[0xdU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x91U] 
                             << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x90U] 
                                          >> 0xaU));
        __Vtemp_15[0xeU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x92U] 
                             << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x91U] 
                                          >> 0xaU));
        __Vtemp_15[0xfU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x93U] 
                             << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x92U] 
                                          >> 0xaU));
        bufp->chgWData(oldp+402,(__Vtemp_15),512);
        bufp->chgBit(oldp+418,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x83U] 
                                      >> 9U))));
        bufp->chgBit(oldp+419,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x83U] 
                                      >> 8U))));
        bufp->chgBit(oldp+420,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa8U] 
                                      >> 0x17U))));
        bufp->chgCData(oldp+421,((0xffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa8U] 
                                           >> 0xfU))),8);
        bufp->chgSData(oldp+422,((0xfffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa8U] 
                                            >> 3U))),12);
        bufp->chgQData(oldp+423,((0xfffffffffffffULL 
                                  & (((QData)((IData)(
                                                      vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa8U])) 
                                      << 0x31U) | (
                                                   ((QData)((IData)(
                                                                    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa7U])) 
                                                    << 0x11U) 
                                                   | ((QData)((IData)(
                                                                      vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa6U])) 
                                                      >> 0xfU))))),52);
        bufp->chgCData(oldp+425,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa6U] 
                                        >> 0xcU))),3);
        bufp->chgCData(oldp+426,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa6U] 
                                        >> 9U))),3);
        bufp->chgCData(oldp+427,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa6U] 
                                        >> 6U))),3);
        bufp->chgCData(oldp+428,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa6U] 
                                        >> 3U))),3);
        bufp->chgBit(oldp+429,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa6U] 
                                      >> 2U))));
        __Vtemp_16[0U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x97U] 
                           << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x96U] 
                                        >> 2U));
        __Vtemp_16[1U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x98U] 
                           << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x97U] 
                                        >> 2U));
        __Vtemp_16[2U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x99U] 
                           << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x98U] 
                                        >> 2U));
        __Vtemp_16[3U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x9aU] 
                           << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x99U] 
                                        >> 2U));
        __Vtemp_16[4U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x9bU] 
                           << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x9aU] 
                                        >> 2U));
        __Vtemp_16[5U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x9cU] 
                           << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x9bU] 
                                        >> 2U));
        __Vtemp_16[6U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x9dU] 
                           << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x9cU] 
                                        >> 2U));
        __Vtemp_16[7U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x9eU] 
                           << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x9dU] 
                                        >> 2U));
        __Vtemp_16[8U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x9fU] 
                           << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x9eU] 
                                        >> 2U));
        __Vtemp_16[9U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa0U] 
                           << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x9fU] 
                                        >> 2U));
        __Vtemp_16[0xaU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa1U] 
                             << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa0U] 
                                          >> 2U));
        __Vtemp_16[0xbU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa2U] 
                             << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa1U] 
                                          >> 2U));
        __Vtemp_16[0xcU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa3U] 
                             << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa2U] 
                                          >> 2U));
        __Vtemp_16[0xdU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa4U] 
                             << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa3U] 
                                          >> 2U));
        __Vtemp_16[0xeU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa5U] 
                             << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa4U] 
                                          >> 2U));
        __Vtemp_16[0xfU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa6U] 
                             << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa5U] 
                                          >> 2U));
        bufp->chgWData(oldp+430,(__Vtemp_16),512);
        bufp->chgBit(oldp+446,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x96U] 
                                      >> 1U))));
        bufp->chgBit(oldp+447,((1U & vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x96U])));
        bufp->chgBit(oldp+448,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbbU] 
                                      >> 0xfU))));
        bufp->chgCData(oldp+449,((0xffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbbU] 
                                           >> 7U))),8);
        bufp->chgSData(oldp+450,((0xfffU & ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbbU] 
                                             << 5U) 
                                            | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbaU] 
                                               >> 0x1bU)))),12);
        bufp->chgQData(oldp+451,((0xfffffffffffffULL 
                                  & (((QData)((IData)(
                                                      vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbaU])) 
                                      << 0x19U) | ((QData)((IData)(
                                                                   vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb9U])) 
                                                   >> 7U)))),52);
        bufp->chgCData(oldp+453,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb9U] 
                                        >> 4U))),3);
        bufp->chgCData(oldp+454,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb9U] 
                                        >> 1U))),3);
        bufp->chgCData(oldp+455,((7U & ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb9U] 
                                         << 2U) | (
                                                   vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb8U] 
                                                   >> 0x1eU)))),3);
        bufp->chgCData(oldp+456,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb8U] 
                                        >> 0x1bU))),3);
        bufp->chgBit(oldp+457,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb8U] 
                                      >> 0x1aU))));
        __Vtemp_17[0U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa9U] 
                           << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa8U] 
                                     >> 0x1aU));
        __Vtemp_17[1U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xaaU] 
                           << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa9U] 
                                     >> 0x1aU));
        __Vtemp_17[2U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xabU] 
                           << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xaaU] 
                                     >> 0x1aU));
        __Vtemp_17[3U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xacU] 
                           << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xabU] 
                                     >> 0x1aU));
        __Vtemp_17[4U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xadU] 
                           << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xacU] 
                                     >> 0x1aU));
        __Vtemp_17[5U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xaeU] 
                           << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xadU] 
                                     >> 0x1aU));
        __Vtemp_17[6U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xafU] 
                           << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xaeU] 
                                     >> 0x1aU));
        __Vtemp_17[7U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb0U] 
                           << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xafU] 
                                     >> 0x1aU));
        __Vtemp_17[8U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb1U] 
                           << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb0U] 
                                     >> 0x1aU));
        __Vtemp_17[9U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb2U] 
                           << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb1U] 
                                     >> 0x1aU));
        __Vtemp_17[0xaU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb3U] 
                             << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb2U] 
                                       >> 0x1aU));
        __Vtemp_17[0xbU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb4U] 
                             << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb3U] 
                                       >> 0x1aU));
        __Vtemp_17[0xcU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb5U] 
                             << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb4U] 
                                       >> 0x1aU));
        __Vtemp_17[0xdU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb6U] 
                             << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb5U] 
                                       >> 0x1aU));
        __Vtemp_17[0xeU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb7U] 
                             << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb6U] 
                                       >> 0x1aU));
        __Vtemp_17[0xfU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb8U] 
                             << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb7U] 
                                       >> 0x1aU));
        bufp->chgWData(oldp+458,(__Vtemp_17),512);
        bufp->chgBit(oldp+474,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa8U] 
                                      >> 0x19U))));
        bufp->chgBit(oldp+475,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa8U] 
                                      >> 0x18U))));
        bufp->chgBit(oldp+476,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xceU] 
                                      >> 7U))));
        bufp->chgCData(oldp+477,((0xffU & ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xceU] 
                                            << 1U) 
                                           | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xcdU] 
                                              >> 0x1fU)))),8);
        bufp->chgSData(oldp+478,((0xfffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xcdU] 
                                            >> 0x13U))),12);
        bufp->chgQData(oldp+479,((0xfffffffffffffULL 
                                  & (((QData)((IData)(
                                                      vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xcdU])) 
                                      << 0x21U) | (
                                                   ((QData)((IData)(
                                                                    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xccU])) 
                                                    << 1U) 
                                                   | ((QData)((IData)(
                                                                      vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xcbU])) 
                                                      >> 0x1fU))))),52);
        bufp->chgCData(oldp+481,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xcbU] 
                                        >> 0x1cU))),3);
        bufp->chgCData(oldp+482,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xcbU] 
                                        >> 0x19U))),3);
        bufp->chgCData(oldp+483,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xcbU] 
                                        >> 0x16U))),3);
        bufp->chgCData(oldp+484,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xcbU] 
                                        >> 0x13U))),3);
        bufp->chgBit(oldp+485,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xcbU] 
                                      >> 0x12U))));
        __Vtemp_18[0U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbcU] 
                           << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbbU] 
                                       >> 0x12U));
        __Vtemp_18[1U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbdU] 
                           << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbcU] 
                                       >> 0x12U));
        __Vtemp_18[2U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbeU] 
                           << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbdU] 
                                       >> 0x12U));
        __Vtemp_18[3U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbfU] 
                           << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbeU] 
                                       >> 0x12U));
        __Vtemp_18[4U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc0U] 
                           << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbfU] 
                                       >> 0x12U));
        __Vtemp_18[5U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc1U] 
                           << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc0U] 
                                       >> 0x12U));
        __Vtemp_18[6U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc2U] 
                           << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc1U] 
                                       >> 0x12U));
        __Vtemp_18[7U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc3U] 
                           << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc2U] 
                                       >> 0x12U));
        __Vtemp_18[8U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc4U] 
                           << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc3U] 
                                       >> 0x12U));
        __Vtemp_18[9U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc5U] 
                           << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc4U] 
                                       >> 0x12U));
        __Vtemp_18[0xaU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc6U] 
                             << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc5U] 
                                         >> 0x12U));
        __Vtemp_18[0xbU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc7U] 
                             << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc6U] 
                                         >> 0x12U));
        __Vtemp_18[0xcU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc8U] 
                             << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc7U] 
                                         >> 0x12U));
        __Vtemp_18[0xdU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc9U] 
                             << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc8U] 
                                         >> 0x12U));
        __Vtemp_18[0xeU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xcaU] 
                             << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc9U] 
                                         >> 0x12U));
        __Vtemp_18[0xfU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xcbU] 
                             << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xcaU] 
                                         >> 0x12U));
        bufp->chgWData(oldp+486,(__Vtemp_18),512);
        bufp->chgBit(oldp+502,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbbU] 
                                      >> 0x11U))));
        bufp->chgBit(oldp+503,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbbU] 
                                      >> 0x10U))));
        bufp->chgBit(oldp+504,((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe0U] 
                                >> 0x1fU)));
        bufp->chgCData(oldp+505,((0xffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe0U] 
                                           >> 0x17U))),8);
        bufp->chgSData(oldp+506,((0xfffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe0U] 
                                            >> 0xbU))),12);
        bufp->chgQData(oldp+507,((0xfffffffffffffULL 
                                  & (((QData)((IData)(
                                                      vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe0U])) 
                                      << 0x29U) | (
                                                   ((QData)((IData)(
                                                                    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xdfU])) 
                                                    << 9U) 
                                                   | ((QData)((IData)(
                                                                      vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xdeU])) 
                                                      >> 0x17U))))),52);
        bufp->chgCData(oldp+509,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xdeU] 
                                        >> 0x14U))),3);
        bufp->chgCData(oldp+510,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xdeU] 
                                        >> 0x11U))),3);
        bufp->chgCData(oldp+511,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xdeU] 
                                        >> 0xeU))),3);
        bufp->chgCData(oldp+512,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xdeU] 
                                        >> 0xbU))),3);
        bufp->chgBit(oldp+513,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xdeU] 
                                      >> 0xaU))));
        __Vtemp_19[0U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xcfU] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xceU] 
                                        >> 0xaU));
        __Vtemp_19[1U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd0U] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xcfU] 
                                        >> 0xaU));
        __Vtemp_19[2U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd1U] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd0U] 
                                        >> 0xaU));
        __Vtemp_19[3U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd2U] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd1U] 
                                        >> 0xaU));
        __Vtemp_19[4U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd3U] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd2U] 
                                        >> 0xaU));
        __Vtemp_19[5U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd4U] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd3U] 
                                        >> 0xaU));
        __Vtemp_19[6U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd5U] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd4U] 
                                        >> 0xaU));
        __Vtemp_19[7U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd6U] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd5U] 
                                        >> 0xaU));
        __Vtemp_19[8U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd7U] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd6U] 
                                        >> 0xaU));
        __Vtemp_19[9U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd8U] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd7U] 
                                        >> 0xaU));
        __Vtemp_19[0xaU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd9U] 
                             << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd8U] 
                                          >> 0xaU));
        __Vtemp_19[0xbU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xdaU] 
                             << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd9U] 
                                          >> 0xaU));
        __Vtemp_19[0xcU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xdbU] 
                             << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xdaU] 
                                          >> 0xaU));
        __Vtemp_19[0xdU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xdcU] 
                             << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xdbU] 
                                          >> 0xaU));
        __Vtemp_19[0xeU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xddU] 
                             << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xdcU] 
                                          >> 0xaU));
        __Vtemp_19[0xfU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xdeU] 
                             << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xddU] 
                                          >> 0xaU));
        bufp->chgWData(oldp+514,(__Vtemp_19),512);
        bufp->chgBit(oldp+530,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xceU] 
                                      >> 9U))));
        bufp->chgBit(oldp+531,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xceU] 
                                      >> 8U))));
        bufp->chgBit(oldp+532,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf3U] 
                                      >> 0x17U))));
        bufp->chgCData(oldp+533,((0xffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf3U] 
                                           >> 0xfU))),8);
        bufp->chgSData(oldp+534,((0xfffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf3U] 
                                            >> 3U))),12);
        bufp->chgQData(oldp+535,((0xfffffffffffffULL 
                                  & (((QData)((IData)(
                                                      vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf3U])) 
                                      << 0x31U) | (
                                                   ((QData)((IData)(
                                                                    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf2U])) 
                                                    << 0x11U) 
                                                   | ((QData)((IData)(
                                                                      vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf1U])) 
                                                      >> 0xfU))))),52);
        bufp->chgCData(oldp+537,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf1U] 
                                        >> 0xcU))),3);
        bufp->chgCData(oldp+538,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf1U] 
                                        >> 9U))),3);
        bufp->chgCData(oldp+539,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf1U] 
                                        >> 6U))),3);
        bufp->chgCData(oldp+540,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf1U] 
                                        >> 3U))),3);
        bufp->chgBit(oldp+541,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf1U] 
                                      >> 2U))));
        __Vtemp_20[0U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe2U] 
                           << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe1U] 
                                        >> 2U));
        __Vtemp_20[1U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe3U] 
                           << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe2U] 
                                        >> 2U));
        __Vtemp_20[2U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe4U] 
                           << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe3U] 
                                        >> 2U));
        __Vtemp_20[3U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe5U] 
                           << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe4U] 
                                        >> 2U));
        __Vtemp_20[4U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe6U] 
                           << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe5U] 
                                        >> 2U));
        __Vtemp_20[5U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe7U] 
                           << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe6U] 
                                        >> 2U));
        __Vtemp_20[6U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe8U] 
                           << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe7U] 
                                        >> 2U));
        __Vtemp_20[7U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe9U] 
                           << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe8U] 
                                        >> 2U));
        __Vtemp_20[8U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xeaU] 
                           << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe9U] 
                                        >> 2U));
        __Vtemp_20[9U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xebU] 
                           << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xeaU] 
                                        >> 2U));
        __Vtemp_20[0xaU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xecU] 
                             << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xebU] 
                                          >> 2U));
        __Vtemp_20[0xbU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xedU] 
                             << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xecU] 
                                          >> 2U));
        __Vtemp_20[0xcU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xeeU] 
                             << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xedU] 
                                          >> 2U));
        __Vtemp_20[0xdU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xefU] 
                             << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xeeU] 
                                          >> 2U));
        __Vtemp_20[0xeU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf0U] 
                             << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xefU] 
                                          >> 2U));
        __Vtemp_20[0xfU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf1U] 
                             << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf0U] 
                                          >> 2U));
        bufp->chgWData(oldp+542,(__Vtemp_20),512);
        bufp->chgBit(oldp+558,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe1U] 
                                      >> 1U))));
        bufp->chgBit(oldp+559,((1U & vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe1U])));
        bufp->chgBit(oldp+560,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x106U] 
                                      >> 0xfU))));
        bufp->chgCData(oldp+561,((0xffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x106U] 
                                           >> 7U))),8);
        bufp->chgSData(oldp+562,((0xfffU & ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x106U] 
                                             << 5U) 
                                            | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x105U] 
                                               >> 0x1bU)))),12);
        bufp->chgQData(oldp+563,((0xfffffffffffffULL 
                                  & (((QData)((IData)(
                                                      vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x105U])) 
                                      << 0x19U) | ((QData)((IData)(
                                                                   vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x104U])) 
                                                   >> 7U)))),52);
        bufp->chgCData(oldp+565,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x104U] 
                                        >> 4U))),3);
        bufp->chgCData(oldp+566,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x104U] 
                                        >> 1U))),3);
        bufp->chgCData(oldp+567,((7U & ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x104U] 
                                         << 2U) | (
                                                   vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x103U] 
                                                   >> 0x1eU)))),3);
        bufp->chgCData(oldp+568,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x103U] 
                                        >> 0x1bU))),3);
        bufp->chgBit(oldp+569,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x103U] 
                                      >> 0x1aU))));
        __Vtemp_21[0U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf4U] 
                           << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf3U] 
                                     >> 0x1aU));
        __Vtemp_21[1U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf5U] 
                           << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf4U] 
                                     >> 0x1aU));
        __Vtemp_21[2U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf6U] 
                           << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf5U] 
                                     >> 0x1aU));
        __Vtemp_21[3U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf7U] 
                           << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf6U] 
                                     >> 0x1aU));
        __Vtemp_21[4U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf8U] 
                           << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf7U] 
                                     >> 0x1aU));
        __Vtemp_21[5U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf9U] 
                           << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf8U] 
                                     >> 0x1aU));
        __Vtemp_21[6U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xfaU] 
                           << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf9U] 
                                     >> 0x1aU));
        __Vtemp_21[7U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xfbU] 
                           << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xfaU] 
                                     >> 0x1aU));
        __Vtemp_21[8U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xfcU] 
                           << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xfbU] 
                                     >> 0x1aU));
        __Vtemp_21[9U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xfdU] 
                           << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xfcU] 
                                     >> 0x1aU));
        __Vtemp_21[0xaU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xfeU] 
                             << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xfdU] 
                                       >> 0x1aU));
        __Vtemp_21[0xbU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xffU] 
                             << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xfeU] 
                                       >> 0x1aU));
        __Vtemp_21[0xcU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x100U] 
                             << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xffU] 
                                       >> 0x1aU));
        __Vtemp_21[0xdU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x101U] 
                             << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x100U] 
                                       >> 0x1aU));
        __Vtemp_21[0xeU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x102U] 
                             << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x101U] 
                                       >> 0x1aU));
        __Vtemp_21[0xfU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x103U] 
                             << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x102U] 
                                       >> 0x1aU));
        bufp->chgWData(oldp+570,(__Vtemp_21),512);
        bufp->chgBit(oldp+586,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf3U] 
                                      >> 0x19U))));
        bufp->chgBit(oldp+587,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf3U] 
                                      >> 0x18U))));
        bufp->chgBit(oldp+588,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x119U] 
                                      >> 7U))));
        bufp->chgCData(oldp+589,((0xffU & ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x119U] 
                                            << 1U) 
                                           | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x118U] 
                                              >> 0x1fU)))),8);
        bufp->chgSData(oldp+590,((0xfffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x118U] 
                                            >> 0x13U))),12);
        bufp->chgQData(oldp+591,((0xfffffffffffffULL 
                                  & (((QData)((IData)(
                                                      vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x118U])) 
                                      << 0x21U) | (
                                                   ((QData)((IData)(
                                                                    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x117U])) 
                                                    << 1U) 
                                                   | ((QData)((IData)(
                                                                      vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x116U])) 
                                                      >> 0x1fU))))),52);
        bufp->chgCData(oldp+593,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x116U] 
                                        >> 0x1cU))),3);
        bufp->chgCData(oldp+594,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x116U] 
                                        >> 0x19U))),3);
        bufp->chgCData(oldp+595,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x116U] 
                                        >> 0x16U))),3);
        bufp->chgCData(oldp+596,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x116U] 
                                        >> 0x13U))),3);
        bufp->chgBit(oldp+597,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x116U] 
                                      >> 0x12U))));
        __Vtemp_22[0U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x107U] 
                           << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x106U] 
                                       >> 0x12U));
        __Vtemp_22[1U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x108U] 
                           << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x107U] 
                                       >> 0x12U));
        __Vtemp_22[2U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x109U] 
                           << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x108U] 
                                       >> 0x12U));
        __Vtemp_22[3U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10aU] 
                           << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x109U] 
                                       >> 0x12U));
        __Vtemp_22[4U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10bU] 
                           << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10aU] 
                                       >> 0x12U));
        __Vtemp_22[5U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10cU] 
                           << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10bU] 
                                       >> 0x12U));
        __Vtemp_22[6U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10dU] 
                           << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10cU] 
                                       >> 0x12U));
        __Vtemp_22[7U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10eU] 
                           << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10dU] 
                                       >> 0x12U));
        __Vtemp_22[8U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10fU] 
                           << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10eU] 
                                       >> 0x12U));
        __Vtemp_22[9U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x110U] 
                           << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10fU] 
                                       >> 0x12U));
        __Vtemp_22[0xaU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x111U] 
                             << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x110U] 
                                         >> 0x12U));
        __Vtemp_22[0xbU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x112U] 
                             << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x111U] 
                                         >> 0x12U));
        __Vtemp_22[0xcU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x113U] 
                             << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x112U] 
                                         >> 0x12U));
        __Vtemp_22[0xdU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x114U] 
                             << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x113U] 
                                         >> 0x12U));
        __Vtemp_22[0xeU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x115U] 
                             << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x114U] 
                                         >> 0x12U));
        __Vtemp_22[0xfU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x116U] 
                             << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x115U] 
                                         >> 0x12U));
        bufp->chgWData(oldp+598,(__Vtemp_22),512);
        bufp->chgBit(oldp+614,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x106U] 
                                      >> 0x11U))));
        bufp->chgBit(oldp+615,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x106U] 
                                      >> 0x10U))));
        bufp->chgBit(oldp+616,((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x12bU] 
                                >> 0x1fU)));
        bufp->chgCData(oldp+617,((0xffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x12bU] 
                                           >> 0x17U))),8);
        bufp->chgSData(oldp+618,((0xfffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x12bU] 
                                            >> 0xbU))),12);
        bufp->chgQData(oldp+619,((0xfffffffffffffULL 
                                  & (((QData)((IData)(
                                                      vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x12bU])) 
                                      << 0x29U) | (
                                                   ((QData)((IData)(
                                                                    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x12aU])) 
                                                    << 9U) 
                                                   | ((QData)((IData)(
                                                                      vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x129U])) 
                                                      >> 0x17U))))),52);
        bufp->chgCData(oldp+621,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x129U] 
                                        >> 0x14U))),3);
        bufp->chgCData(oldp+622,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x129U] 
                                        >> 0x11U))),3);
        bufp->chgCData(oldp+623,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x129U] 
                                        >> 0xeU))),3);
        bufp->chgCData(oldp+624,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x129U] 
                                        >> 0xbU))),3);
        bufp->chgBit(oldp+625,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x129U] 
                                      >> 0xaU))));
        __Vtemp_23[0U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x11aU] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x119U] 
                                        >> 0xaU));
        __Vtemp_23[1U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x11bU] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x11aU] 
                                        >> 0xaU));
        __Vtemp_23[2U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x11cU] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x11bU] 
                                        >> 0xaU));
        __Vtemp_23[3U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x11dU] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x11cU] 
                                        >> 0xaU));
        __Vtemp_23[4U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x11eU] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x11dU] 
                                        >> 0xaU));
        __Vtemp_23[5U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x11fU] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x11eU] 
                                        >> 0xaU));
        __Vtemp_23[6U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x120U] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x11fU] 
                                        >> 0xaU));
        __Vtemp_23[7U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x121U] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x120U] 
                                        >> 0xaU));
        __Vtemp_23[8U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x122U] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x121U] 
                                        >> 0xaU));
        __Vtemp_23[9U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x123U] 
                           << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x122U] 
                                        >> 0xaU));
        __Vtemp_23[0xaU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x124U] 
                             << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x123U] 
                                          >> 0xaU));
        __Vtemp_23[0xbU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x125U] 
                             << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x124U] 
                                          >> 0xaU));
        __Vtemp_23[0xcU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x126U] 
                             << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x125U] 
                                          >> 0xaU));
        __Vtemp_23[0xdU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x127U] 
                             << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x126U] 
                                          >> 0xaU));
        __Vtemp_23[0xeU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x128U] 
                             << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x127U] 
                                          >> 0xaU));
        __Vtemp_23[0xfU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x129U] 
                             << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x128U] 
                                          >> 0xaU));
        bufp->chgWData(oldp+626,(__Vtemp_23),512);
        bufp->chgBit(oldp+642,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x119U] 
                                      >> 9U))));
        bufp->chgBit(oldp+643,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x119U] 
                                      >> 8U))));
        bufp->chgSData(oldp+644,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__tracker_free),16);
        bufp->chgCData(oldp+645,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id),4);
        bufp->chgCData(oldp+646,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__lookup_tracker_id),4);
        bufp->chgBit(oldp+647,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__tracker_alloc_valid));
        bufp->chgBit(oldp+648,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__tracker_lookup_valid));
        bufp->chgBit(oldp+649,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ch_a_fire));
        bufp->chgCData(oldp+650,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ar_tracker_id),4);
        bufp->chgBit(oldp+651,(((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_arready) 
                                & (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ar_pending))));
        bufp->chgCData(oldp+652,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id),4);
        bufp->chgBit(oldp+653,(((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_awready) 
                                & (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_pending))));
        bufp->chgCData(oldp+654,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id),4);
        bufp->chgBit(oldp+655,(((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_wready) 
                                & (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_pending))));
        bufp->chgCData(oldp+656,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__b_tracker_id),4);
        bufp->chgBit(oldp+657,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__b_tracker_valid));
        bufp->chgCData(oldp+658,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id),4);
        bufp->chgBit(oldp+659,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_fire));
        bufp->chgBit(oldp+660,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__needs_grant_ack));
        bufp->chgCData(oldp+661,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__e_tracker_id),4);
        bufp->chgBit(oldp+662,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__e_tracker_valid));
        bufp->chgIData(oldp+663,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk1__DOT__i),32);
        bufp->chgIData(oldp+664,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk2__DOT__i),32);
        bufp->chgIData(oldp+665,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk3__DOT__i),32);
        bufp->chgIData(oldp+666,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk4__DOT__i),32);
        bufp->chgIData(oldp+667,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk5__DOT__i),32);
        bufp->chgIData(oldp+668,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk6__DOT__i),32);
        bufp->chgIData(oldp+669,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk7__DOT__i),32);
        bufp->chgIData(oldp+670,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk8__DOT__i),32);
        bufp->chgIData(oldp+671,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk9__DOT__i),32);
        bufp->chgQData(oldp+672,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__unnamedblk1__DOT__cache_line),46);
        bufp->chgQData(oldp+674,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__unnamedblk2__DOT__cache_line),46);
    }
    bufp->chgBit(oldp+676,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__clk));
    bufp->chgBit(oldp+677,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__rstn));
    bufp->chgQData(oldp+678,((0xfffffffffffffULL & 
                              (((0x257fU >= ((IData)(0x20fU) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id)))))
                                 ? (((QData)((IData)(
                                                     vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                                     (((IData)(0x242U) 
                                                       + 
                                                       (0x3fffU 
                                                        & ((IData)(0x258U) 
                                                           * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id)))) 
                                                      >> 5U)])) 
                                     << ((0U == (0x1fU 
                                                 & ((IData)(0x20fU) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x258U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id))))))
                                          ? 0x20U : 
                                         ((IData)(0x40U) 
                                          - (0x1fU 
                                             & ((IData)(0x20fU) 
                                                + (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id)))))))) 
                                    | (((0U == (0x1fU 
                                                & ((IData)(0x20fU) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x258U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id))))))
                                         ? 0ULL : ((QData)((IData)(
                                                                   vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                                                   (((IData)(0x22eU) 
                                                                     + 
                                                                     (0x3fffU 
                                                                      & ((IData)(0x258U) 
                                                                         * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id)))) 
                                                                    >> 5U)])) 
                                                   << 
                                                   ((IData)(0x20U) 
                                                    - 
                                                    (0x1fU 
                                                     & ((IData)(0x20fU) 
                                                        + 
                                                        (0x3fffU 
                                                         & ((IData)(0x258U) 
                                                            * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id)))))))) 
                                       | ((QData)((IData)(
                                                          vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                                          (((IData)(0x20fU) 
                                                            + 
                                                            (0x3fffU 
                                                             & ((IData)(0x258U) 
                                                                * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id)))) 
                                                           >> 5U)])) 
                                          >> (0x1fU 
                                              & ((IData)(0x20fU) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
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
