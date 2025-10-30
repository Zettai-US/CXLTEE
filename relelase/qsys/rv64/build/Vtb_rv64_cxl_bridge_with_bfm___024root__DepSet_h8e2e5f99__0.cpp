// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_rv64_cxl_bridge_with_bfm.h for the primary calling header

#include "Vtb_rv64_cxl_bridge_with_bfm__pch.h"
#include "Vtb_rv64_cxl_bridge_with_bfm__Syms.h"
#include "Vtb_rv64_cxl_bridge_with_bfm___024root.h"

extern const VlWide<16>/*511:0*/ Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0;
extern const VlWide<16>/*511:0*/ Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h4f1800aa_0;

VL_INLINE_OPT VlCoroutine Vtb_rv64_cxl_bridge_with_bfm___024root___eval_initial__TOP__Vtiming__2(Vtb_rv64_cxl_bridge_with_bfm___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_rv64_cxl_bridge_with_bfm__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_rv64_cxl_bridge_with_bfm___024root___eval_initial__TOP__Vtiming__2\n"); );
    // Init
    IData/*31:0*/ tb_rv64_cxl_bridge_with_bfm__DOT____Vrepeat1;
    tb_rv64_cxl_bridge_with_bfm__DOT____Vrepeat1 = 0;
    IData/*31:0*/ tb_rv64_cxl_bridge_with_bfm__DOT____Vrepeat2;
    tb_rv64_cxl_bridge_with_bfm__DOT____Vrepeat2 = 0;
    IData/*31:0*/ tb_rv64_cxl_bridge_with_bfm__DOT____Vrepeat3;
    tb_rv64_cxl_bridge_with_bfm__DOT____Vrepeat3 = 0;
    IData/*31:0*/ tb_rv64_cxl_bridge_with_bfm__DOT____Vrepeat4;
    tb_rv64_cxl_bridge_with_bfm__DOT____Vrepeat4 = 0;
    IData/*31:0*/ tb_rv64_cxl_bridge_with_bfm__DOT____Vrepeat5;
    tb_rv64_cxl_bridge_with_bfm__DOT____Vrepeat5 = 0;
    IData/*31:0*/ tb_rv64_cxl_bridge_with_bfm__DOT____Vrepeat6;
    tb_rv64_cxl_bridge_with_bfm__DOT____Vrepeat6 = 0;
    QData/*51:0*/ __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__0__address;
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__0__address = 0;
    CData/*2:0*/ __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__0__grow_param;
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__0__grow_param = 0;
    CData/*0:0*/ __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__0__block_acquire;
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__0__block_acquire = 0;
    CData/*7:0*/ __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__0____Vincrement1;
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__0____Vincrement1 = 0;
    VlWide<19>/*580:0*/ __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__0__txn;
    VL_ZERO_W(581, __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__0__txn);
    QData/*51:0*/ __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__1__address;
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__1__address = 0;
    CData/*2:0*/ __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__1__grow_param;
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__1__grow_param = 0;
    CData/*0:0*/ __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__1__block_acquire;
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__1__block_acquire = 0;
    CData/*7:0*/ __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__1____Vincrement1;
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__1____Vincrement1 = 0;
    VlWide<19>/*580:0*/ __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__1__txn;
    VL_ZERO_W(581, __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__1__txn);
    QData/*51:0*/ __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_get__2__address;
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_get__2__address = 0;
    CData/*2:0*/ __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_get__2__size;
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_get__2__size = 0;
    CData/*7:0*/ __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_get__2____Vincrement2;
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_get__2____Vincrement2 = 0;
    VlWide<19>/*580:0*/ __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_get__2__txn;
    VL_ZERO_W(581, __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_get__2__txn);
    QData/*51:0*/ __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__address;
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__address = 0;
    CData/*2:0*/ __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__size;
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__size = 0;
    VlWide<16>/*511:0*/ __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__data;
    VL_ZERO_W(512, __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__data);
    CData/*0:0*/ __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__partial;
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__partial = 0;
    CData/*7:0*/ __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3____Vincrement3;
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3____Vincrement3 = 0;
    VlWide<19>/*580:0*/ __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__txn;
    VL_ZERO_W(581, __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__txn);
    QData/*51:0*/ __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__4__address;
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__4__address = 0;
    CData/*2:0*/ __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__4__grow_param;
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__4__grow_param = 0;
    CData/*0:0*/ __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__4__block_acquire;
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__4__block_acquire = 0;
    CData/*7:0*/ __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__4____Vincrement1;
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__4____Vincrement1 = 0;
    VlWide<19>/*580:0*/ __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__4__txn;
    VL_ZERO_W(581, __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__4__txn);
    QData/*51:0*/ __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__address;
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__address = 0;
    CData/*2:0*/ __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__grow_param;
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__grow_param = 0;
    CData/*0:0*/ __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__block_acquire;
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__block_acquire = 0;
    CData/*7:0*/ __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5____Vincrement1;
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5____Vincrement1 = 0;
    VlWide<19>/*580:0*/ __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn;
    VL_ZERO_W(581, __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn);
    // Body
    while ((1U & (~ (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__rstn)))) {
        co_await vlSelf->__VtrigSched_h7a3aa82e__0.trigger(1U, 
                                                           nullptr, 
                                                           "@([changed] tb_rv64_cxl_bridge_with_bfm.rstn)", 
                                                           "tb_rv64_cxl_bridge_with_bfm.sv", 
                                                           387);
        vlSelf->__Vm_traceActivity[2U] = 1U;
    }
    co_await vlSelf->__VtrigSched_hd313acee__0.trigger(0U, 
                                                       nullptr, 
                                                       "@(posedge tb_rv64_cxl_bridge_with_bfm.clk)", 
                                                       "tb_rv64_cxl_bridge_with_bfm.sv", 
                                                       388);
    vlSelf->__Vm_traceActivity[2U] = 1U;
    co_await vlSelf->__VtrigSched_hd313acee__0.trigger(0U, 
                                                       nullptr, 
                                                       "@(posedge tb_rv64_cxl_bridge_with_bfm.clk)", 
                                                       "tb_rv64_cxl_bridge_with_bfm.sv", 
                                                       388);
    vlSelf->__Vm_traceActivity[2U] = 1U;
    co_await vlSelf->__VtrigSched_hd313acee__0.trigger(0U, 
                                                       nullptr, 
                                                       "@(posedge tb_rv64_cxl_bridge_with_bfm.clk)", 
                                                       "tb_rv64_cxl_bridge_with_bfm.sv", 
                                                       388);
    vlSelf->__Vm_traceActivity[2U] = 1U;
    co_await vlSelf->__VtrigSched_hd313acee__0.trigger(0U, 
                                                       nullptr, 
                                                       "@(posedge tb_rv64_cxl_bridge_with_bfm.clk)", 
                                                       "tb_rv64_cxl_bridge_with_bfm.sv", 
                                                       388);
    vlSelf->__Vm_traceActivity[2U] = 1U;
    co_await vlSelf->__VtrigSched_hd313acee__0.trigger(0U, 
                                                       nullptr, 
                                                       "@(posedge tb_rv64_cxl_bridge_with_bfm.clk)", 
                                                       "tb_rv64_cxl_bridge_with_bfm.sv", 
                                                       388);
    vlSelf->__Vm_traceActivity[2U] = 1U;
    co_await vlSelf->__VtrigSched_hd313acee__0.trigger(0U, 
                                                       nullptr, 
                                                       "@(posedge tb_rv64_cxl_bridge_with_bfm.clk)", 
                                                       "tb_rv64_cxl_bridge_with_bfm.sv", 
                                                       388);
    vlSelf->__Vm_traceActivity[2U] = 1U;
    co_await vlSelf->__VtrigSched_hd313acee__0.trigger(0U, 
                                                       nullptr, 
                                                       "@(posedge tb_rv64_cxl_bridge_with_bfm.clk)", 
                                                       "tb_rv64_cxl_bridge_with_bfm.sv", 
                                                       388);
    vlSelf->__Vm_traceActivity[2U] = 1U;
    co_await vlSelf->__VtrigSched_hd313acee__0.trigger(0U, 
                                                       nullptr, 
                                                       "@(posedge tb_rv64_cxl_bridge_with_bfm.clk)", 
                                                       "tb_rv64_cxl_bridge_with_bfm.sv", 
                                                       388);
    vlSelf->__Vm_traceActivity[2U] = 1U;
    co_await vlSelf->__VtrigSched_hd313acee__0.trigger(0U, 
                                                       nullptr, 
                                                       "@(posedge tb_rv64_cxl_bridge_with_bfm.clk)", 
                                                       "tb_rv64_cxl_bridge_with_bfm.sv", 
                                                       388);
    vlSelf->__Vm_traceActivity[2U] = 1U;
    co_await vlSelf->__VtrigSched_hd313acee__0.trigger(0U, 
                                                       nullptr, 
                                                       "@(posedge tb_rv64_cxl_bridge_with_bfm.clk)", 
                                                       "tb_rv64_cxl_bridge_with_bfm.sv", 
                                                       388);
    vlSelf->__Vm_traceActivity[2U] = 1U;
    VL_WRITEF("\n==================================================\nTileLink-CXL Bridge Comprehensive Test\n==================================================\n\n\n--- Test 1: Acquire NtoB (Read Shared) ---\n");
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__0__block_acquire = 1U;
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__0__grow_param = 0U;
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__0__address = 0x400010000ULL;
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__0__txn[0x11U] 
        = ((0xfffffffU & __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__0__txn[0x11U]) 
           | (0xf0000000U & (0x60000000U | ((IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__0__grow_param) 
                                            << 0x1fU))));
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__0__txn[0x12U] 
        = (0x1fU & ((0xffffffcU & (((IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__0__block_acquire)
                                     ? 6U : 7U) << 2U)) 
                    | (0xfffffffU & ((IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__0__grow_param) 
                                     >> 1U))));
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__0____Vincrement1 
        = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__next_source_id;
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__next_source_id 
        = (0xffU & ((IData)(1U) + (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__next_source_id)));
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__0__txn[0U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__0__txn[1U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[1U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__0__txn[2U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[2U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__0__txn[3U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[3U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__0__txn[4U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[4U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__0__txn[5U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[5U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__0__txn[6U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[6U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__0__txn[7U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[7U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__0__txn[8U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[8U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__0__txn[9U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[9U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__0__txn[0xaU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xaU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__0__txn[0xbU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xbU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__0__txn[0xcU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xcU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__0__txn[0xdU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xdU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__0__txn[0xeU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xeU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__0__txn[0xfU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xfU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__0__txn[0x10U] 
        = (IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__0__address);
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__0__txn[0x11U] 
        = ((0xf0000000U & __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__0__txn[0x11U]) 
           | (((IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__0____Vincrement1) 
               << 0x14U) | (IData)((__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__0__address 
                                    >> 0x20U))));
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__a_fifo.push_back(
                                                                         VL_CVT_W_A(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__0__txn, vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__a_fifo
                                                                                .atDefault()));
    VL_WRITEF("[%0t] BFM: Enqueued Acquire addr=0x%x param=0x%0x source=%0#\n",
              64,VL_TIME_UNITED_Q(1000),-9,52,__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__0__address,
              3,(IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__0__grow_param),
              8,(0xffU & (__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__0__txn[0x11U] 
                          >> 0x14U)));
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__acquire_count 
        = ((IData)(1U) + vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__acquire_count);
    tb_rv64_cxl_bridge_with_bfm__DOT____Vrepeat1 = 0x64U;
    while (VL_LTS_III(32, 0U, tb_rv64_cxl_bridge_with_bfm__DOT____Vrepeat1)) {
        co_await vlSelf->__VtrigSched_hd313acee__0.trigger(0U, 
                                                           nullptr, 
                                                           "@(posedge tb_rv64_cxl_bridge_with_bfm.clk)", 
                                                           "tb_rv64_cxl_bridge_with_bfm.sv", 
                                                           401);
        vlSelf->__Vm_traceActivity[2U] = 1U;
        tb_rv64_cxl_bridge_with_bfm__DOT____Vrepeat1 
            = (tb_rv64_cxl_bridge_with_bfm__DOT____Vrepeat1 
               - (IData)(1U));
    }
    if (VL_LIKELY((2U == (7U & (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_aruser))))) {
        VL_WRITEF("\342\234\223 Test 1 PASSED: Correct CXL opcode (RD_SHARED)\n");
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__test_passed 
            = ((IData)(1U) + vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__test_passed);
    } else {
        VL_WRITEF("[%0t] %%Error: tb_rv64_cxl_bridge_with_bfm.sv:408: Assertion failed in %Ntb_rv64_cxl_bridge_with_bfm: \342\234\227 Test 1 FAILED: Expected RD_SHARED (0x2), got 0x%0x\n",
                  64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name(),
                  3,(7U & (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_aruser)));
        VL_STOP_MT("tb_rv64_cxl_bridge_with_bfm.sv", 408, "");
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__test_failed 
            = ((IData)(1U) + vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__test_failed);
    }
    VL_WRITEF("\n--- Test 2: Acquire NtoT (Read for Ownership) ---\n");
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__1__block_acquire = 1U;
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__1__grow_param = 1U;
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__1__address = 0x400020000ULL;
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__1__txn[0x11U] 
        = ((0xfffffffU & __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__1__txn[0x11U]) 
           | (0xf0000000U & (0x60000000U | ((IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__1__grow_param) 
                                            << 0x1fU))));
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__1__txn[0x12U] 
        = (0x1fU & ((0xffffffcU & (((IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__1__block_acquire)
                                     ? 6U : 7U) << 2U)) 
                    | (0xfffffffU & ((IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__1__grow_param) 
                                     >> 1U))));
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__1____Vincrement1 
        = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__next_source_id;
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__next_source_id 
        = (0xffU & ((IData)(1U) + (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__next_source_id)));
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__1__txn[0U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__1__txn[1U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[1U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__1__txn[2U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[2U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__1__txn[3U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[3U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__1__txn[4U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[4U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__1__txn[5U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[5U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__1__txn[6U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[6U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__1__txn[7U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[7U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__1__txn[8U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[8U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__1__txn[9U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[9U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__1__txn[0xaU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xaU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__1__txn[0xbU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xbU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__1__txn[0xcU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xcU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__1__txn[0xdU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xdU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__1__txn[0xeU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xeU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__1__txn[0xfU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xfU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__1__txn[0x10U] 
        = (IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__1__address);
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__1__txn[0x11U] 
        = ((0xf0000000U & __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__1__txn[0x11U]) 
           | (((IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__1____Vincrement1) 
               << 0x14U) | (IData)((__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__1__address 
                                    >> 0x20U))));
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__a_fifo.push_back(
                                                                         VL_CVT_W_A(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__1__txn, vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__a_fifo
                                                                                .atDefault()));
    VL_WRITEF("[%0t] BFM: Enqueued Acquire addr=0x%x param=0x%0x source=%0#\n",
              64,VL_TIME_UNITED_Q(1000),-9,52,__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__1__address,
              3,(IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__1__grow_param),
              8,(0xffU & (__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__1__txn[0x11U] 
                          >> 0x14U)));
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__acquire_count 
        = ((IData)(1U) + vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__acquire_count);
    tb_rv64_cxl_bridge_with_bfm__DOT____Vrepeat2 = 0x64U;
    while (VL_LTS_III(32, 0U, tb_rv64_cxl_bridge_with_bfm__DOT____Vrepeat2)) {
        co_await vlSelf->__VtrigSched_hd313acee__0.trigger(0U, 
                                                           nullptr, 
                                                           "@(posedge tb_rv64_cxl_bridge_with_bfm.clk)", 
                                                           "tb_rv64_cxl_bridge_with_bfm.sv", 
                                                           418);
        vlSelf->__Vm_traceActivity[2U] = 1U;
        tb_rv64_cxl_bridge_with_bfm__DOT____Vrepeat2 
            = (tb_rv64_cxl_bridge_with_bfm__DOT____Vrepeat2 
               - (IData)(1U));
    }
    if (VL_LIKELY((1U == (7U & (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_aruser))))) {
        VL_WRITEF("\342\234\223 Test 2 PASSED: Correct CXL opcode (RD_OWN)\n");
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__test_passed 
            = ((IData)(1U) + vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__test_passed);
    } else {
        VL_WRITEF("[%0t] %%Error: tb_rv64_cxl_bridge_with_bfm.sv:424: Assertion failed in %Ntb_rv64_cxl_bridge_with_bfm: \342\234\227 Test 2 FAILED: Expected RD_OWN (0x1), got 0x%0x\n",
                  64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name(),
                  3,(7U & (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_aruser)));
        VL_STOP_MT("tb_rv64_cxl_bridge_with_bfm.sv", 424, "");
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__test_failed 
            = ((IData)(1U) + vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__test_failed);
    }
    VL_WRITEF("\n--- Test 3: Get (Uncached Read) ---\n");
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_get__2__size = 3U;
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_get__2__address = 0x400030000ULL;
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_get__2__txn[0x11U] 
        = ((0xfffffffU & __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_get__2__txn[0x11U]) 
           | ((IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_get__2__size) 
              << 0x1cU));
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_get__2__txn[0x12U] 
        = (0x1fU & (0x10U | ((IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_get__2__size) 
                             >> 4U)));
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_get__2____Vincrement2 
        = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__next_source_id;
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__next_source_id 
        = (0xffU & ((IData)(1U) + (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__next_source_id)));
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_get__2__txn[0U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_get__2__txn[1U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[1U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_get__2__txn[2U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[2U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_get__2__txn[3U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[3U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_get__2__txn[4U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[4U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_get__2__txn[5U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[5U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_get__2__txn[6U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[6U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_get__2__txn[7U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[7U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_get__2__txn[8U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[8U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_get__2__txn[9U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[9U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_get__2__txn[0xaU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xaU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_get__2__txn[0xbU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xbU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_get__2__txn[0xcU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xcU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_get__2__txn[0xdU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xdU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_get__2__txn[0xeU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xeU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_get__2__txn[0xfU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xfU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_get__2__txn[0x10U] 
        = (IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_get__2__address);
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_get__2__txn[0x11U] 
        = ((0xf0000000U & __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_get__2__txn[0x11U]) 
           | (((IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_get__2____Vincrement2) 
               << 0x14U) | (IData)((__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_get__2__address 
                                    >> 0x20U))));
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__a_fifo.push_back(
                                                                         VL_CVT_W_A(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_get__2__txn, vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__a_fifo
                                                                                .atDefault()));
    VL_WRITEF("[%0t] BFM: Enqueued Get addr=0x%x size=%0d source=%0#\n",
              64,VL_TIME_UNITED_Q(1000),-9,52,__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_get__2__address,
              32,((IData)(1U) << (IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_get__2__size)),
              8,(0xffU & (__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_get__2__txn[0x11U] 
                          >> 0x14U)));
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__get_count 
        = ((IData)(1U) + vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__get_count);
    tb_rv64_cxl_bridge_with_bfm__DOT____Vrepeat3 = 0x64U;
    while (VL_LTS_III(32, 0U, tb_rv64_cxl_bridge_with_bfm__DOT____Vrepeat3)) {
        co_await vlSelf->__VtrigSched_hd313acee__0.trigger(0U, 
                                                           nullptr, 
                                                           "@(posedge tb_rv64_cxl_bridge_with_bfm.clk)", 
                                                           "tb_rv64_cxl_bridge_with_bfm.sv", 
                                                           434);
        vlSelf->__Vm_traceActivity[2U] = 1U;
        tb_rv64_cxl_bridge_with_bfm__DOT____Vrepeat3 
            = (tb_rv64_cxl_bridge_with_bfm__DOT____Vrepeat3 
               - (IData)(1U));
    }
    VL_WRITEF("\342\234\223 Test 3 PASSED: Get operation completed\n");
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__test_passed 
        = ((IData)(1U) + vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__test_passed);
    VL_WRITEF("\n--- Test 4: Put (Uncached Write) ---\n");
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__partial = 0U;
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__data[0U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h4f1800aa_0[0U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__data[1U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h4f1800aa_0[1U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__data[2U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h4f1800aa_0[2U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__data[3U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h4f1800aa_0[3U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__data[4U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h4f1800aa_0[4U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__data[5U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h4f1800aa_0[5U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__data[6U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h4f1800aa_0[6U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__data[7U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h4f1800aa_0[7U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__data[8U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h4f1800aa_0[8U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__data[9U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h4f1800aa_0[9U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__data[0xaU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h4f1800aa_0[0xaU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__data[0xbU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h4f1800aa_0[0xbU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__data[0xcU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h4f1800aa_0[0xcU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__data[0xdU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h4f1800aa_0[0xdU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__data[0xeU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h4f1800aa_0[0xeU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__data[0xfU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h4f1800aa_0[0xfU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__size = 6U;
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__address = 0x400040000ULL;
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__txn[0x11U] 
        = ((0xfffffffU & __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__txn[0x11U]) 
           | ((IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__size) 
              << 0x1cU));
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__txn[0x12U] 
        = (0x1fU & ((0xffffffcU & (((IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__partial)
                                     ? 1U : 0U) << 2U)) 
                    | ((IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__size) 
                       >> 4U)));
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3____Vincrement3 
        = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__next_source_id;
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__next_source_id 
        = (0xffU & ((IData)(1U) + (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__next_source_id)));
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__txn[0U] 
        = __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__data[0U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__txn[1U] 
        = __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__data[1U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__txn[2U] 
        = __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__data[2U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__txn[3U] 
        = __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__data[3U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__txn[4U] 
        = __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__data[4U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__txn[5U] 
        = __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__data[5U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__txn[6U] 
        = __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__data[6U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__txn[7U] 
        = __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__data[7U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__txn[8U] 
        = __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__data[8U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__txn[9U] 
        = __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__data[9U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__txn[0xaU] 
        = __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__data[0xaU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__txn[0xbU] 
        = __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__data[0xbU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__txn[0xcU] 
        = __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__data[0xcU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__txn[0xdU] 
        = __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__data[0xdU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__txn[0xeU] 
        = __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__data[0xeU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__txn[0xfU] 
        = __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__data[0xfU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__txn[0x10U] 
        = (IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__address);
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__txn[0x11U] 
        = ((0xf0000000U & __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__txn[0x11U]) 
           | (((IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3____Vincrement3) 
               << 0x14U) | (IData)((__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__address 
                                    >> 0x20U))));
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__a_fifo.push_back(
                                                                         VL_CVT_W_A(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__txn, vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__a_fifo
                                                                                .atDefault()));
    VL_WRITEF("[%0t] BFM: Enqueued Put addr=0x%x size=%0d data=0x%x source=%0#\n",
              64,VL_TIME_UNITED_Q(1000),-9,52,__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__address,
              32,((IData)(1U) << (IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__size)),
              64,(((QData)((IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__data[1U])) 
                   << 0x20U) | (QData)((IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__data[0U]))),
              8,(0xffU & (__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_put__3__txn[0x11U] 
                          >> 0x14U)));
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__put_count 
        = ((IData)(1U) + vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__put_count);
    tb_rv64_cxl_bridge_with_bfm__DOT____Vrepeat4 = 0x64U;
    while (VL_LTS_III(32, 0U, tb_rv64_cxl_bridge_with_bfm__DOT____Vrepeat4)) {
        co_await vlSelf->__VtrigSched_hd313acee__0.trigger(0U, 
                                                           nullptr, 
                                                           "@(posedge tb_rv64_cxl_bridge_with_bfm.clk)", 
                                                           "tb_rv64_cxl_bridge_with_bfm.sv", 
                                                           446);
        vlSelf->__Vm_traceActivity[2U] = 1U;
        tb_rv64_cxl_bridge_with_bfm__DOT____Vrepeat4 
            = (tb_rv64_cxl_bridge_with_bfm__DOT____Vrepeat4 
               - (IData)(1U));
    }
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__check_write__DOT__cxl_addr 
        = (0xfffffffffffffULL & (0x400040000ULL + vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__base_start_address));
    if (VL_LIKELY((0U != vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__host_memory.exists(
                                                                                (0x3fffffffffffULL 
                                                                                & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__check_write__DOT__cxl_addr 
                                                                                >> 6U)))))) {
        VL_WRITEF("\342\234\223 Test 4 PASSED: Data written to host memory at 0x%x\n",
                  52,vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__check_write__DOT__cxl_addr);
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__test_passed 
            = ((IData)(1U) + vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__test_passed);
    } else {
        VL_WRITEF("[%0t] %%Error: tb_rv64_cxl_bridge_with_bfm.sv:456: Assertion failed in %Ntb_rv64_cxl_bridge_with_bfm.check_write: \342\234\227 Test 4 FAILED: Data not found at CXL addr 0x%x\n",
                  64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name(),
                  52,vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__check_write__DOT__cxl_addr);
        VL_STOP_MT("tb_rv64_cxl_bridge_with_bfm.sv", 456, "");
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__test_failed 
            = ((IData)(1U) + vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__test_failed);
    }
    VL_WRITEF("\n--- Test 5: Address Translation ---\n");
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__4__block_acquire = 1U;
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__4__grow_param = 0U;
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__4__address = 0x400050000ULL;
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__4__txn[0x11U] 
        = ((0xfffffffU & __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__4__txn[0x11U]) 
           | (0xf0000000U & (0x60000000U | ((IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__4__grow_param) 
                                            << 0x1fU))));
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__4__txn[0x12U] 
        = (0x1fU & ((0xffffffcU & (((IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__4__block_acquire)
                                     ? 6U : 7U) << 2U)) 
                    | (0xfffffffU & ((IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__4__grow_param) 
                                     >> 1U))));
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__4____Vincrement1 
        = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__next_source_id;
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__next_source_id 
        = (0xffU & ((IData)(1U) + (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__next_source_id)));
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__4__txn[0U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__4__txn[1U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[1U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__4__txn[2U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[2U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__4__txn[3U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[3U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__4__txn[4U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[4U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__4__txn[5U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[5U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__4__txn[6U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[6U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__4__txn[7U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[7U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__4__txn[8U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[8U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__4__txn[9U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[9U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__4__txn[0xaU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xaU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__4__txn[0xbU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xbU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__4__txn[0xcU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xcU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__4__txn[0xdU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xdU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__4__txn[0xeU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xeU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__4__txn[0xfU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xfU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__4__txn[0x10U] 
        = (IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__4__address);
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__4__txn[0x11U] 
        = ((0xf0000000U & __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__4__txn[0x11U]) 
           | (((IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__4____Vincrement1) 
               << 0x14U) | (IData)((__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__4__address 
                                    >> 0x20U))));
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__a_fifo.push_back(
                                                                         VL_CVT_W_A(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__4__txn, vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__a_fifo
                                                                                .atDefault()));
    VL_WRITEF("[%0t] BFM: Enqueued Acquire addr=0x%x param=0x%0x source=%0#\n",
              64,VL_TIME_UNITED_Q(1000),-9,52,__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__4__address,
              3,(IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__4__grow_param),
              8,(0xffU & (__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__4__txn[0x11U] 
                          >> 0x14U)));
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__acquire_count 
        = ((IData)(1U) + vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__acquire_count);
    co_await vlSelf->__VtrigSched_h8e9c3add__0.trigger(0U, 
                                                       nullptr, 
                                                       "@(posedge tb_rv64_cxl_bridge_with_bfm.dut.ar_pending)", 
                                                       "tb_rv64_cxl_bridge_with_bfm.sv", 
                                                       470);
    vlSelf->__Vm_traceActivity[2U] = 1U;
    co_await vlSelf->__VtrigSched_hd313acee__0.trigger(0U, 
                                                       nullptr, 
                                                       "@(posedge tb_rv64_cxl_bridge_with_bfm.clk)", 
                                                       "tb_rv64_cxl_bridge_with_bfm.sv", 
                                                       471);
    vlSelf->__Vm_traceActivity[2U] = 1U;
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__addr_check__DOT__expected_addr 
        = (0xfffffffffffffULL & (0x400050000ULL + vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__base_start_address));
    if (VL_LIKELY((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_araddr 
                   == vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__addr_check__DOT__expected_addr))) {
        VL_WRITEF("\342\234\223 Test 5 PASSED: Address translation correct (0x%x)\n",
                  52,vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_araddr);
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__test_passed 
            = ((IData)(1U) + vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__test_passed);
    } else {
        VL_WRITEF("[%0t] %%Error: tb_rv64_cxl_bridge_with_bfm.sv:480: Assertion failed in %Ntb_rv64_cxl_bridge_with_bfm.addr_check: \342\234\227 Test 5 FAILED: Expected 0x%x, got 0x%x\n",
                  64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name(),
                  52,vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__addr_check__DOT__expected_addr,
                  52,vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_araddr);
        VL_STOP_MT("tb_rv64_cxl_bridge_with_bfm.sv", 480, "");
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__test_failed 
            = ((IData)(1U) + vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__test_failed);
    }
    VL_WRITEF("\n--- Test 6: Multiple Outstanding Transactions ---\n");
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__block_acquire = 1U;
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__grow_param = 0U;
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__address = 0x400060000ULL;
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0x11U] 
        = ((0xfffffffU & __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0x11U]) 
           | (0xf0000000U & (0x60000000U | ((IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__grow_param) 
                                            << 0x1fU))));
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0x12U] 
        = (0x1fU & ((0xffffffcU & (((IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__block_acquire)
                                     ? 6U : 7U) << 2U)) 
                    | (0xfffffffU & ((IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__grow_param) 
                                     >> 1U))));
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5____Vincrement1 
        = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__next_source_id;
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__next_source_id 
        = (0xffU & ((IData)(1U) + (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__next_source_id)));
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[1U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[1U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[2U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[2U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[3U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[3U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[4U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[4U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[5U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[5U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[6U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[6U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[7U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[7U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[8U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[8U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[9U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[9U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0xaU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xaU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0xbU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xbU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0xcU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xcU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0xdU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xdU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0xeU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xeU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0xfU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xfU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0x10U] 
        = (IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__address);
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0x11U] 
        = ((0xf0000000U & __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0x11U]) 
           | (((IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5____Vincrement1) 
               << 0x14U) | (IData)((__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__address 
                                    >> 0x20U))));
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__a_fifo.push_back(
                                                                         VL_CVT_W_A(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn, vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__a_fifo
                                                                                .atDefault()));
    VL_WRITEF("[%0t] BFM: Enqueued Acquire addr=0x%x param=0x%0x source=%0#\n",
              64,VL_TIME_UNITED_Q(1000),-9,52,__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__address,
              3,(IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__grow_param),
              8,(0xffU & (__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0x11U] 
                          >> 0x14U)));
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__acquire_count 
        = ((IData)(1U) + vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__acquire_count);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__unnamedblk3__DOT__i = 1U;
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__block_acquire = 1U;
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__grow_param = 0U;
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__address = 0x400060040ULL;
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0x11U] 
        = ((0xfffffffU & __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0x11U]) 
           | (0xf0000000U & (0x60000000U | ((IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__grow_param) 
                                            << 0x1fU))));
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0x12U] 
        = (0x1fU & ((0xffffffcU & (((IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__block_acquire)
                                     ? 6U : 7U) << 2U)) 
                    | (0xfffffffU & ((IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__grow_param) 
                                     >> 1U))));
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5____Vincrement1 
        = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__next_source_id;
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__next_source_id 
        = (0xffU & ((IData)(1U) + (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__next_source_id)));
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[1U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[1U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[2U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[2U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[3U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[3U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[4U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[4U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[5U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[5U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[6U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[6U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[7U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[7U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[8U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[8U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[9U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[9U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0xaU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xaU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0xbU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xbU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0xcU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xcU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0xdU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xdU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0xeU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xeU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0xfU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xfU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0x10U] 
        = (IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__address);
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0x11U] 
        = ((0xf0000000U & __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0x11U]) 
           | (((IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5____Vincrement1) 
               << 0x14U) | (IData)((__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__address 
                                    >> 0x20U))));
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__a_fifo.push_back(
                                                                         VL_CVT_W_A(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn, vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__a_fifo
                                                                                .atDefault()));
    VL_WRITEF("[%0t] BFM: Enqueued Acquire addr=0x%x param=0x%0x source=%0#\n",
              64,VL_TIME_UNITED_Q(1000),-9,52,__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__address,
              3,(IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__grow_param),
              8,(0xffU & (__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0x11U] 
                          >> 0x14U)));
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__acquire_count 
        = ((IData)(1U) + vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__acquire_count);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__unnamedblk3__DOT__i = 2U;
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__block_acquire = 1U;
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__grow_param = 0U;
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__address = 0x400060080ULL;
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0x11U] 
        = ((0xfffffffU & __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0x11U]) 
           | (0xf0000000U & (0x60000000U | ((IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__grow_param) 
                                            << 0x1fU))));
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0x12U] 
        = (0x1fU & ((0xffffffcU & (((IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__block_acquire)
                                     ? 6U : 7U) << 2U)) 
                    | (0xfffffffU & ((IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__grow_param) 
                                     >> 1U))));
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5____Vincrement1 
        = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__next_source_id;
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__next_source_id 
        = (0xffU & ((IData)(1U) + (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__next_source_id)));
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[1U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[1U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[2U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[2U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[3U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[3U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[4U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[4U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[5U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[5U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[6U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[6U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[7U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[7U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[8U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[8U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[9U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[9U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0xaU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xaU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0xbU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xbU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0xcU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xcU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0xdU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xdU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0xeU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xeU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0xfU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xfU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0x10U] 
        = (IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__address);
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0x11U] 
        = ((0xf0000000U & __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0x11U]) 
           | (((IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5____Vincrement1) 
               << 0x14U) | (IData)((__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__address 
                                    >> 0x20U))));
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__a_fifo.push_back(
                                                                         VL_CVT_W_A(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn, vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__a_fifo
                                                                                .atDefault()));
    VL_WRITEF("[%0t] BFM: Enqueued Acquire addr=0x%x param=0x%0x source=%0#\n",
              64,VL_TIME_UNITED_Q(1000),-9,52,__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__address,
              3,(IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__grow_param),
              8,(0xffU & (__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0x11U] 
                          >> 0x14U)));
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__acquire_count 
        = ((IData)(1U) + vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__acquire_count);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__unnamedblk3__DOT__i = 3U;
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__block_acquire = 1U;
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__grow_param = 0U;
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__address = 0x4000600c0ULL;
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0x11U] 
        = ((0xfffffffU & __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0x11U]) 
           | (0xf0000000U & (0x60000000U | ((IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__grow_param) 
                                            << 0x1fU))));
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0x12U] 
        = (0x1fU & ((0xffffffcU & (((IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__block_acquire)
                                     ? 6U : 7U) << 2U)) 
                    | (0xfffffffU & ((IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__grow_param) 
                                     >> 1U))));
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5____Vincrement1 
        = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__next_source_id;
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__next_source_id 
        = (0xffU & ((IData)(1U) + (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__next_source_id)));
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[1U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[1U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[2U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[2U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[3U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[3U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[4U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[4U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[5U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[5U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[6U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[6U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[7U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[7U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[8U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[8U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[9U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[9U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0xaU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xaU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0xbU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xbU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0xcU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xcU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0xdU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xdU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0xeU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xeU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0xfU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xfU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0x10U] 
        = (IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__address);
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0x11U] 
        = ((0xf0000000U & __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0x11U]) 
           | (((IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5____Vincrement1) 
               << 0x14U) | (IData)((__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__address 
                                    >> 0x20U))));
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__a_fifo.push_back(
                                                                         VL_CVT_W_A(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn, vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__a_fifo
                                                                                .atDefault()));
    VL_WRITEF("[%0t] BFM: Enqueued Acquire addr=0x%x param=0x%0x source=%0#\n",
              64,VL_TIME_UNITED_Q(1000),-9,52,__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__address,
              3,(IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__grow_param),
              8,(0xffU & (__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0x11U] 
                          >> 0x14U)));
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__acquire_count 
        = ((IData)(1U) + vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__acquire_count);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__unnamedblk3__DOT__i = 4U;
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__block_acquire = 1U;
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__grow_param = 0U;
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__address = 0x400060100ULL;
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0x11U] 
        = ((0xfffffffU & __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0x11U]) 
           | (0xf0000000U & (0x60000000U | ((IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__grow_param) 
                                            << 0x1fU))));
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0x12U] 
        = (0x1fU & ((0xffffffcU & (((IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__block_acquire)
                                     ? 6U : 7U) << 2U)) 
                    | (0xfffffffU & ((IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__grow_param) 
                                     >> 1U))));
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5____Vincrement1 
        = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__next_source_id;
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__next_source_id 
        = (0xffU & ((IData)(1U) + (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__next_source_id)));
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[1U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[1U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[2U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[2U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[3U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[3U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[4U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[4U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[5U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[5U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[6U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[6U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[7U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[7U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[8U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[8U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[9U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[9U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0xaU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xaU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0xbU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xbU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0xcU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xcU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0xdU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xdU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0xeU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xeU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0xfU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xfU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0x10U] 
        = (IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__address);
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0x11U] 
        = ((0xf0000000U & __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0x11U]) 
           | (((IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5____Vincrement1) 
               << 0x14U) | (IData)((__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__address 
                                    >> 0x20U))));
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__a_fifo.push_back(
                                                                         VL_CVT_W_A(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn, vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__a_fifo
                                                                                .atDefault()));
    VL_WRITEF("[%0t] BFM: Enqueued Acquire addr=0x%x param=0x%0x source=%0#\n",
              64,VL_TIME_UNITED_Q(1000),-9,52,__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__address,
              3,(IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__grow_param),
              8,(0xffU & (__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0x11U] 
                          >> 0x14U)));
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__acquire_count 
        = ((IData)(1U) + vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__acquire_count);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__unnamedblk3__DOT__i = 5U;
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__block_acquire = 1U;
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__grow_param = 0U;
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__address = 0x400060140ULL;
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0x11U] 
        = ((0xfffffffU & __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0x11U]) 
           | (0xf0000000U & (0x60000000U | ((IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__grow_param) 
                                            << 0x1fU))));
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0x12U] 
        = (0x1fU & ((0xffffffcU & (((IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__block_acquire)
                                     ? 6U : 7U) << 2U)) 
                    | (0xfffffffU & ((IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__grow_param) 
                                     >> 1U))));
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5____Vincrement1 
        = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__next_source_id;
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__next_source_id 
        = (0xffU & ((IData)(1U) + (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__next_source_id)));
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[1U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[1U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[2U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[2U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[3U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[3U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[4U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[4U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[5U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[5U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[6U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[6U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[7U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[7U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[8U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[8U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[9U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[9U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0xaU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xaU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0xbU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xbU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0xcU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xcU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0xdU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xdU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0xeU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xeU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0xfU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xfU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0x10U] 
        = (IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__address);
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0x11U] 
        = ((0xf0000000U & __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0x11U]) 
           | (((IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5____Vincrement1) 
               << 0x14U) | (IData)((__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__address 
                                    >> 0x20U))));
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__a_fifo.push_back(
                                                                         VL_CVT_W_A(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn, vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__a_fifo
                                                                                .atDefault()));
    VL_WRITEF("[%0t] BFM: Enqueued Acquire addr=0x%x param=0x%0x source=%0#\n",
              64,VL_TIME_UNITED_Q(1000),-9,52,__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__address,
              3,(IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__grow_param),
              8,(0xffU & (__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0x11U] 
                          >> 0x14U)));
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__acquire_count 
        = ((IData)(1U) + vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__acquire_count);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__unnamedblk3__DOT__i = 6U;
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__block_acquire = 1U;
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__grow_param = 0U;
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__address = 0x400060180ULL;
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0x11U] 
        = ((0xfffffffU & __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0x11U]) 
           | (0xf0000000U & (0x60000000U | ((IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__grow_param) 
                                            << 0x1fU))));
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0x12U] 
        = (0x1fU & ((0xffffffcU & (((IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__block_acquire)
                                     ? 6U : 7U) << 2U)) 
                    | (0xfffffffU & ((IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__grow_param) 
                                     >> 1U))));
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5____Vincrement1 
        = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__next_source_id;
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__next_source_id 
        = (0xffU & ((IData)(1U) + (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__next_source_id)));
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[1U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[1U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[2U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[2U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[3U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[3U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[4U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[4U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[5U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[5U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[6U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[6U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[7U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[7U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[8U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[8U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[9U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[9U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0xaU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xaU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0xbU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xbU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0xcU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xcU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0xdU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xdU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0xeU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xeU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0xfU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xfU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0x10U] 
        = (IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__address);
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0x11U] 
        = ((0xf0000000U & __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0x11U]) 
           | (((IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5____Vincrement1) 
               << 0x14U) | (IData)((__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__address 
                                    >> 0x20U))));
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__a_fifo.push_back(
                                                                         VL_CVT_W_A(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn, vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__a_fifo
                                                                                .atDefault()));
    VL_WRITEF("[%0t] BFM: Enqueued Acquire addr=0x%x param=0x%0x source=%0#\n",
              64,VL_TIME_UNITED_Q(1000),-9,52,__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__address,
              3,(IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__grow_param),
              8,(0xffU & (__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0x11U] 
                          >> 0x14U)));
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__acquire_count 
        = ((IData)(1U) + vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__acquire_count);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__unnamedblk3__DOT__i = 7U;
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__block_acquire = 1U;
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__grow_param = 0U;
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__address = 0x4000601c0ULL;
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0x11U] 
        = ((0xfffffffU & __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0x11U]) 
           | (0xf0000000U & (0x60000000U | ((IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__grow_param) 
                                            << 0x1fU))));
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0x12U] 
        = (0x1fU & ((0xffffffcU & (((IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__block_acquire)
                                     ? 6U : 7U) << 2U)) 
                    | (0xfffffffU & ((IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__grow_param) 
                                     >> 1U))));
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5____Vincrement1 
        = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__next_source_id;
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__next_source_id 
        = (0xffU & ((IData)(1U) + (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__next_source_id)));
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[1U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[1U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[2U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[2U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[3U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[3U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[4U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[4U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[5U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[5U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[6U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[6U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[7U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[7U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[8U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[8U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[9U] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[9U];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0xaU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xaU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0xbU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xbU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0xcU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xcU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0xdU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xdU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0xeU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xeU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0xfU] 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xfU];
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0x10U] 
        = (IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__address);
    __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0x11U] 
        = ((0xf0000000U & __Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0x11U]) 
           | (((IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5____Vincrement1) 
               << 0x14U) | (IData)((__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__address 
                                    >> 0x20U))));
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__a_fifo.push_back(
                                                                         VL_CVT_W_A(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn, vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__a_fifo
                                                                                .atDefault()));
    VL_WRITEF("[%0t] BFM: Enqueued Acquire addr=0x%x param=0x%0x source=%0#\n",
              64,VL_TIME_UNITED_Q(1000),-9,52,__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__address,
              3,(IData)(__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__grow_param),
              8,(0xffU & (__Vtask_tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__send_acquire__5__txn[0x11U] 
                          >> 0x14U)));
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__acquire_count 
        = ((IData)(1U) + vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__acquire_count);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__unnamedblk3__DOT__i = 8U;
    tb_rv64_cxl_bridge_with_bfm__DOT____Vrepeat5 = 0x1f4U;
    while (VL_LTS_III(32, 0U, tb_rv64_cxl_bridge_with_bfm__DOT____Vrepeat5)) {
        co_await vlSelf->__VtrigSched_hd313acee__0.trigger(0U, 
                                                           nullptr, 
                                                           "@(posedge tb_rv64_cxl_bridge_with_bfm.clk)", 
                                                           "tb_rv64_cxl_bridge_with_bfm.sv", 
                                                           494);
        vlSelf->__Vm_traceActivity[2U] = 1U;
        tb_rv64_cxl_bridge_with_bfm__DOT____Vrepeat5 
            = (tb_rv64_cxl_bridge_with_bfm__DOT____Vrepeat5 
               - (IData)(1U));
    }
    VL_WRITEF("\342\234\223 Test 6 PASSED: Multiple transactions handled\n");
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__test_passed 
        = ((IData)(1U) + vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__test_passed);
    tb_rv64_cxl_bridge_with_bfm__DOT____Vrepeat6 = 0xc8U;
    while (VL_LTS_III(32, 0U, tb_rv64_cxl_bridge_with_bfm__DOT____Vrepeat6)) {
        co_await vlSelf->__VtrigSched_hd313acee__0.trigger(0U, 
                                                           nullptr, 
                                                           "@(posedge tb_rv64_cxl_bridge_with_bfm.clk)", 
                                                           "tb_rv64_cxl_bridge_with_bfm.sv", 
                                                           502);
        vlSelf->__Vm_traceActivity[2U] = 1U;
        tb_rv64_cxl_bridge_with_bfm__DOT____Vrepeat6 
            = (tb_rv64_cxl_bridge_with_bfm__DOT____Vrepeat6 
               - (IData)(1U));
    }
    VL_WRITEF("\n=== TileLink BFM Statistics ===\n  Acquires sent: %0#\n  Gets sent:     %0#\n  Puts sent:     %0#\n  Grants rcvd:   %0#\n  Probes rcvd:   %0#\n  Pending queue: %0d\n===============================\n\n\n==================================================\nTest Summary\n==================================================\nTests Passed: %0d\nTests Failed: %0d\n",
              32,vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__acquire_count,
              32,vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__get_count,
              32,vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__put_count,
              32,vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__grant_count,
              32,vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__probe_count,
              32,vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__a_fifo.size(),
              32,vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__test_passed,
              32,vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__test_failed);
    if ((0U == vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__test_failed)) {
        VL_WRITEF("\n\342\234\223\342\234\223\342\234\223 ALL TESTS PASSED \342\234\223\342\234\223\342\234\223\n\n");
    } else {
        VL_WRITEF("\n\342\234\227\342\234\227\342\234\227 SOME TESTS FAILED \342\234\227\342\234\227\342\234\227\n\n");
    }
    VL_FINISH_MT("tb_rv64_cxl_bridge_with_bfm.sv", 521, "");
    vlSelf->__Vm_traceActivity[2U] = 1U;
}

VL_INLINE_OPT VlCoroutine Vtb_rv64_cxl_bridge_with_bfm___024root___eval_initial__TOP__Vtiming__3(Vtb_rv64_cxl_bridge_with_bfm___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_rv64_cxl_bridge_with_bfm__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_rv64_cxl_bridge_with_bfm___024root___eval_initial__TOP__Vtiming__3\n"); );
    // Body
    co_await vlSelf->__VdlySched.delay(0x12a05f200ULL, 
                                       nullptr, "tb_rv64_cxl_bridge_with_bfm.sv", 
                                       538);
    VL_WRITEF("[%0t] %%Error: tb_rv64_cxl_bridge_with_bfm.sv:539: Assertion failed in %Ntb_rv64_cxl_bridge_with_bfm: Simulation timeout!\n",
              64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name());
    VL_STOP_MT("tb_rv64_cxl_bridge_with_bfm.sv", 539, "");
    VL_FINISH_MT("tb_rv64_cxl_bridge_with_bfm.sv", 540, "");
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_rv64_cxl_bridge_with_bfm___024root___dump_triggers__act(Vtb_rv64_cxl_bridge_with_bfm___024root* vlSelf);
#endif  // VL_DEBUG

void Vtb_rv64_cxl_bridge_with_bfm___024root___eval_triggers__act(Vtb_rv64_cxl_bridge_with_bfm___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_rv64_cxl_bridge_with_bfm__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_rv64_cxl_bridge_with_bfm___024root___eval_triggers__act\n"); );
    // Body
    vlSelf->__VactTriggered.set(0U, ((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__clk) 
                                     & (~ (IData)(vlSelf->__Vtrigprevexpr___TOP__tb_rv64_cxl_bridge_with_bfm__DOT__clk__0))));
    vlSelf->__VactTriggered.set(1U, vlSelf->__VdlySched.awaitingCurrentTime());
    vlSelf->__VactTriggered.set(2U, ((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__rstn) 
                                     != (IData)(vlSelf->__Vtrigprevexpr___TOP__tb_rv64_cxl_bridge_with_bfm__DOT__rstn__0)));
    vlSelf->__VactTriggered.set(3U, ((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ar_pending) 
                                     & (~ (IData)(vlSelf->__Vtrigprevexpr___TOP__tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ar_pending__0))));
    vlSelf->__Vtrigprevexpr___TOP__tb_rv64_cxl_bridge_with_bfm__DOT__clk__0 
        = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__clk;
    vlSelf->__Vtrigprevexpr___TOP__tb_rv64_cxl_bridge_with_bfm__DOT__rstn__0 
        = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__rstn;
    vlSelf->__Vtrigprevexpr___TOP__tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ar_pending__0 
        = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ar_pending;
    if (VL_UNLIKELY((1U & (~ (IData)(vlSelf->__VactDidInit))))) {
        vlSelf->__VactDidInit = 1U;
        vlSelf->__VactTriggered.set(2U, 1U);
    }
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vtb_rv64_cxl_bridge_with_bfm___024root___dump_triggers__act(vlSelf);
    }
#endif
}

extern const VlUnpacked<CData/*0:0*/, 2> Vtb_rv64_cxl_bridge_with_bfm__ConstPool__TABLE_h9bf93f89_0;
extern const VlUnpacked<CData/*7:0*/, 2> Vtb_rv64_cxl_bridge_with_bfm__ConstPool__TABLE_hc6d542d7_0;
extern const VlUnpacked<CData/*2:0*/, 2> Vtb_rv64_cxl_bridge_with_bfm__ConstPool__TABLE_h694d6684_0;
extern const VlUnpacked<CData/*7:0*/, 2> Vtb_rv64_cxl_bridge_with_bfm__ConstPool__TABLE_hcb365a0a_0;
extern const VlUnpacked<QData/*51:0*/, 2> Vtb_rv64_cxl_bridge_with_bfm__ConstPool__TABLE_hbc649d0f_0;
extern const VlUnpacked<VlWide<16>/*511:0*/, 2> Vtb_rv64_cxl_bridge_with_bfm__ConstPool__TABLE_he9206754_0;

VL_INLINE_OPT void Vtb_rv64_cxl_bridge_with_bfm___024root___nba_sequent__TOP__0(Vtb_rv64_cxl_bridge_with_bfm___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_rv64_cxl_bridge_with_bfm__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_rv64_cxl_bridge_with_bfm___024root___nba_sequent__TOP__0\n"); );
    // Init
    CData/*0:0*/ __Vtableidx1;
    __Vtableidx1 = 0;
    CData/*0:0*/ __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__axi_rvalid;
    __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__axi_rvalid = 0;
    SData/*11:0*/ __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_awid;
    __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_awid = 0;
    QData/*51:0*/ __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_awaddr;
    __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_awaddr = 0;
    CData/*4:0*/ __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_awuser;
    __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_awuser = 0;
    CData/*0:0*/ __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__aw_received;
    __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__aw_received = 0;
    VlWide<16>/*511:0*/ __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata;
    VL_ZERO_W(512, __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata);
    CData/*0:0*/ __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__w_received;
    __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__w_received = 0;
    CData/*0:0*/ __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__axi_bvalid;
    __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__axi_bvalid = 0;
    CData/*1:0*/ __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__axi_bresp;
    __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__axi_bresp = 0;
    CData/*0:0*/ __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__axi_awready;
    __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__axi_awready = 0;
    CData/*0:0*/ __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__axi_wready;
    __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__axi_wready = 0;
    CData/*0:0*/ __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_valid;
    __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_valid = 0;
    CData/*0:0*/ __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__tl_e_valid;
    __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__tl_e_valid = 0;
    VlWide<16>/*511:0*/ __Vtemp_3;
    VlWide<16>/*511:0*/ __Vtemp_8;
    // Body
    __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__tl_e_valid 
        = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_e_valid;
    __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_valid 
        = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_valid;
    __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__axi_rvalid 
        = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rvalid;
    __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__axi_wready 
        = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_wready;
    __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__axi_awready 
        = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_awready;
    __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__axi_bresp 
        = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_bresp;
    __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__axi_bvalid 
        = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_bvalid;
    __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__w_received 
        = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__w_received;
    __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[0U] 
        = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[0U];
    __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[1U] 
        = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[1U];
    __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[2U] 
        = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[2U];
    __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[3U] 
        = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[3U];
    __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[4U] 
        = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[4U];
    __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[5U] 
        = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[5U];
    __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[6U] 
        = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[6U];
    __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[7U] 
        = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[7U];
    __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[8U] 
        = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[8U];
    __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[9U] 
        = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[9U];
    __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[0xaU] 
        = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[0xaU];
    __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[0xbU] 
        = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[0xbU];
    __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[0xcU] 
        = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[0xcU];
    __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[0xdU] 
        = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[0xdU];
    __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[0xeU] 
        = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[0xeU];
    __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[0xfU] 
        = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[0xfU];
    __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__aw_received 
        = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__aw_received;
    __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_awuser 
        = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__pending_awuser;
    __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_awaddr 
        = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__pending_awaddr;
    __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_awid 
        = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__pending_awid;
    if ((1U & (~ (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__rstn)))) {
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk3__DOT__i = 0x10U;
    }
    if (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__rstn) {
        if (VL_UNLIKELY(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_e_valid)) {
            VL_WRITEF("[%0t] BFM: Sent E-channel grant ack sink=%0#\n",
                      64,VL_TIME_UNITED_Q(1000),-9,
                      12,(IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_e_sink));
            __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__tl_e_valid = 0U;
        }
        if (((~ (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_e_valid)) 
             & VL_LTS_III(32, 0U, vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__pending_grant_acks.size()))) {
            __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__tl_e_valid = 1U;
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_e_sink 
                = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__pending_grant_acks.pop_front();
        }
    } else {
        __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__tl_e_valid = 0U;
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_e_sink = 0U;
    }
    if (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__rstn) {
        if (VL_UNLIKELY(((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_pending) 
                         & (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_d_ready)))) {
            if ((0x257fU >= ((IData)(2U) + (0x3fffU 
                                            & ((IData)(0x258U) 
                                               * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))) {
                __Vtemp_3[0U] = (((0U == (0x1fU & ((IData)(2U) 
                                                   + 
                                                   (0x3fffU 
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
                                    (((IData)(2U) + 
                                      (0x3fffU & ((IData)(0x258U) 
                                                  * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                     >> 5U)] >> (0x1fU 
                                                 & ((IData)(2U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x258U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
                __Vtemp_3[1U] = (((0U == (0x1fU & ((IData)(2U) 
                                                   + 
                                                   (0x3fffU 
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
                                    ((IData)(1U) + 
                                     (((IData)(2U) 
                                       + (0x3fffU & 
                                          ((IData)(0x258U) 
                                           * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                      >> 5U))] >> (0x1fU 
                                                   & ((IData)(2U) 
                                                      + 
                                                      (0x3fffU 
                                                       & ((IData)(0x258U) 
                                                          * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
                __Vtemp_3[2U] = (((0U == (0x1fU & ((IData)(2U) 
                                                   + 
                                                   (0x3fffU 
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
                                    ((IData)(2U) + 
                                     (((IData)(2U) 
                                       + (0x3fffU & 
                                          ((IData)(0x258U) 
                                           * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                      >> 5U))] >> (0x1fU 
                                                   & ((IData)(2U) 
                                                      + 
                                                      (0x3fffU 
                                                       & ((IData)(0x258U) 
                                                          * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
                __Vtemp_3[3U] = (((0U == (0x1fU & ((IData)(2U) 
                                                   + 
                                                   (0x3fffU 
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
                                    ((IData)(3U) + 
                                     (((IData)(2U) 
                                       + (0x3fffU & 
                                          ((IData)(0x258U) 
                                           * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                      >> 5U))] >> (0x1fU 
                                                   & ((IData)(2U) 
                                                      + 
                                                      (0x3fffU 
                                                       & ((IData)(0x258U) 
                                                          * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
                __Vtemp_3[4U] = (((0U == (0x1fU & ((IData)(2U) 
                                                   + 
                                                   (0x3fffU 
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
                                    ((IData)(4U) + 
                                     (((IData)(2U) 
                                       + (0x3fffU & 
                                          ((IData)(0x258U) 
                                           * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                      >> 5U))] >> (0x1fU 
                                                   & ((IData)(2U) 
                                                      + 
                                                      (0x3fffU 
                                                       & ((IData)(0x258U) 
                                                          * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
                __Vtemp_3[5U] = (((0U == (0x1fU & ((IData)(2U) 
                                                   + 
                                                   (0x3fffU 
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
                                    ((IData)(5U) + 
                                     (((IData)(2U) 
                                       + (0x3fffU & 
                                          ((IData)(0x258U) 
                                           * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                      >> 5U))] >> (0x1fU 
                                                   & ((IData)(2U) 
                                                      + 
                                                      (0x3fffU 
                                                       & ((IData)(0x258U) 
                                                          * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
                __Vtemp_3[6U] = (((0U == (0x1fU & ((IData)(2U) 
                                                   + 
                                                   (0x3fffU 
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
                                    ((IData)(6U) + 
                                     (((IData)(2U) 
                                       + (0x3fffU & 
                                          ((IData)(0x258U) 
                                           * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                      >> 5U))] >> (0x1fU 
                                                   & ((IData)(2U) 
                                                      + 
                                                      (0x3fffU 
                                                       & ((IData)(0x258U) 
                                                          * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
                __Vtemp_3[7U] = (((0U == (0x1fU & ((IData)(2U) 
                                                   + 
                                                   (0x3fffU 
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
                                    ((IData)(7U) + 
                                     (((IData)(2U) 
                                       + (0x3fffU & 
                                          ((IData)(0x258U) 
                                           * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                      >> 5U))] >> (0x1fU 
                                                   & ((IData)(2U) 
                                                      + 
                                                      (0x3fffU 
                                                       & ((IData)(0x258U) 
                                                          * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
                __Vtemp_3[8U] = (((0U == (0x1fU & ((IData)(2U) 
                                                   + 
                                                   (0x3fffU 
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
                                    ((IData)(8U) + 
                                     (((IData)(2U) 
                                       + (0x3fffU & 
                                          ((IData)(0x258U) 
                                           * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                      >> 5U))] >> (0x1fU 
                                                   & ((IData)(2U) 
                                                      + 
                                                      (0x3fffU 
                                                       & ((IData)(0x258U) 
                                                          * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
                __Vtemp_3[9U] = (((0U == (0x1fU & ((IData)(2U) 
                                                   + 
                                                   (0x3fffU 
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
                                    ((IData)(9U) + 
                                     (((IData)(2U) 
                                       + (0x3fffU & 
                                          ((IData)(0x258U) 
                                           * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                      >> 5U))] >> (0x1fU 
                                                   & ((IData)(2U) 
                                                      + 
                                                      (0x3fffU 
                                                       & ((IData)(0x258U) 
                                                          * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
                __Vtemp_3[0xaU] = (((0U == (0x1fU & 
                                            ((IData)(2U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                                     ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                             ((IData)(0xbU) 
                                              + (((IData)(2U) 
                                                  + 
                                                  (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                                 >> 5U))] 
                                             << ((IData)(0x20U) 
                                                 - 
                                                 (0x1fU 
                                                  & ((IData)(2U) 
                                                     + 
                                                     (0x3fffU 
                                                      & ((IData)(0x258U) 
                                                         * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                                   | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                      ((IData)(0xaU) 
                                       + (((IData)(2U) 
                                           + (0x3fffU 
                                              & ((IData)(0x258U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                          >> 5U))] 
                                      >> (0x1fU & ((IData)(2U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x258U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
                __Vtemp_3[0xbU] = (((0U == (0x1fU & 
                                            ((IData)(2U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                                     ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                             ((IData)(0xcU) 
                                              + (((IData)(2U) 
                                                  + 
                                                  (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                                 >> 5U))] 
                                             << ((IData)(0x20U) 
                                                 - 
                                                 (0x1fU 
                                                  & ((IData)(2U) 
                                                     + 
                                                     (0x3fffU 
                                                      & ((IData)(0x258U) 
                                                         * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                                   | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                      ((IData)(0xbU) 
                                       + (((IData)(2U) 
                                           + (0x3fffU 
                                              & ((IData)(0x258U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                          >> 5U))] 
                                      >> (0x1fU & ((IData)(2U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x258U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
                __Vtemp_3[0xcU] = (((0U == (0x1fU & 
                                            ((IData)(2U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                                     ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                             ((IData)(0xdU) 
                                              + (((IData)(2U) 
                                                  + 
                                                  (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                                 >> 5U))] 
                                             << ((IData)(0x20U) 
                                                 - 
                                                 (0x1fU 
                                                  & ((IData)(2U) 
                                                     + 
                                                     (0x3fffU 
                                                      & ((IData)(0x258U) 
                                                         * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                                   | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                      ((IData)(0xcU) 
                                       + (((IData)(2U) 
                                           + (0x3fffU 
                                              & ((IData)(0x258U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                          >> 5U))] 
                                      >> (0x1fU & ((IData)(2U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x258U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
                __Vtemp_3[0xdU] = (((0U == (0x1fU & 
                                            ((IData)(2U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                                     ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                             ((IData)(0xeU) 
                                              + (((IData)(2U) 
                                                  + 
                                                  (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                                 >> 5U))] 
                                             << ((IData)(0x20U) 
                                                 - 
                                                 (0x1fU 
                                                  & ((IData)(2U) 
                                                     + 
                                                     (0x3fffU 
                                                      & ((IData)(0x258U) 
                                                         * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                                   | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                      ((IData)(0xdU) 
                                       + (((IData)(2U) 
                                           + (0x3fffU 
                                              & ((IData)(0x258U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                          >> 5U))] 
                                      >> (0x1fU & ((IData)(2U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x258U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
                __Vtemp_3[0xeU] = (((0U == (0x1fU & 
                                            ((IData)(2U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                                     ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                             ((IData)(0xfU) 
                                              + (((IData)(2U) 
                                                  + 
                                                  (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                                 >> 5U))] 
                                             << ((IData)(0x20U) 
                                                 - 
                                                 (0x1fU 
                                                  & ((IData)(2U) 
                                                     + 
                                                     (0x3fffU 
                                                      & ((IData)(0x258U) 
                                                         * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                                   | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                      ((IData)(0xeU) 
                                       + (((IData)(2U) 
                                           + (0x3fffU 
                                              & ((IData)(0x258U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                          >> 5U))] 
                                      >> (0x1fU & ((IData)(2U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x258U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
                __Vtemp_3[0xfU] = (((0U == (0x1fU & 
                                            ((IData)(2U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                                     ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                             ((IData)(0x10U) 
                                              + (((IData)(2U) 
                                                  + 
                                                  (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                                 >> 5U))] 
                                             << ((IData)(0x20U) 
                                                 - 
                                                 (0x1fU 
                                                  & ((IData)(2U) 
                                                     + 
                                                     (0x3fffU 
                                                      & ((IData)(0x258U) 
                                                         * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                                   | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                      ((IData)(0xfU) 
                                       + (((IData)(2U) 
                                           + (0x3fffU 
                                              & ((IData)(0x258U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                          >> 5U))] 
                                      >> (0x1fU & ((IData)(2U) 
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
            VL_WRITEF("[%0t] BFM: Received D-channel opcode=0x%0x source=%0# sink=%0# data=0x%x denied=%0#\n",
                      64,VL_TIME_UNITED_Q(1000),-9,
                      3,(IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_d_opcode),
                      8,vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_d_source,
                      12,(IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_d_sink),
                      64,(((QData)((IData)(__Vtemp_3[1U])) 
                           << 0x20U) | (QData)((IData)(
                                                       __Vtemp_3[0U]))),
                      1,(IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_d_denied));
            if (((4U == (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_d_opcode)) 
                 | (5U == (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_d_opcode)))) {
                vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__pending_grant_acks.push_back(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_d_sink);
                vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__grant_count 
                    = ((IData)(1U) + vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__grant_count);
            }
            if (VL_UNLIKELY(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_d_denied)) {
                VL_WRITEF("[%0t] %%Error: tilelink_bfm.sv:257: Assertion failed in %Ntb_rv64_cxl_bridge_with_bfm.bfm: Transaction denied for source=%0#\n",
                          64,VL_TIME_UNITED_Q(1000),
                          -9,vlSymsp->name(),8,(IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_d_source));
                VL_STOP_MT("tilelink_bfm.sv", 257, "");
            }
            if (VL_UNLIKELY(((0x257fU >= ((IData)(1U) 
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
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))))) {
                VL_WRITEF("[%0t] %%Error: tilelink_bfm.sv:261: Assertion failed in %Ntb_rv64_cxl_bridge_with_bfm.bfm: Data corruption detected for source=%0#\n",
                          64,VL_TIME_UNITED_Q(1000),
                          -9,vlSymsp->name(),8,(IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_d_source));
                VL_STOP_MT("tilelink_bfm.sv", 261, "");
            }
        }
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_d_ready = 1U;
    } else {
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_d_ready = 0U;
    }
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_b_ready 
        = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__rstn;
    __Vtableidx1 = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__rstn;
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_c_valid 
        = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__TABLE_h9bf93f89_0
        [__Vtableidx1];
    if ((2U & Vtb_rv64_cxl_bridge_with_bfm__ConstPool__TABLE_hc6d542d7_0
         [__Vtableidx1])) {
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_c_opcode 
            = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__TABLE_h694d6684_0
            [__Vtableidx1];
    }
    if ((4U & Vtb_rv64_cxl_bridge_with_bfm__ConstPool__TABLE_hc6d542d7_0
         [__Vtableidx1])) {
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_c_param 
            = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__TABLE_h694d6684_0
            [__Vtableidx1];
    }
    if ((8U & Vtb_rv64_cxl_bridge_with_bfm__ConstPool__TABLE_hc6d542d7_0
         [__Vtableidx1])) {
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_c_size 
            = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__TABLE_h694d6684_0
            [__Vtableidx1];
    }
    if ((0x10U & Vtb_rv64_cxl_bridge_with_bfm__ConstPool__TABLE_hc6d542d7_0
         [__Vtableidx1])) {
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_c_source 
            = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__TABLE_hcb365a0a_0
            [__Vtableidx1];
    }
    if ((0x20U & Vtb_rv64_cxl_bridge_with_bfm__ConstPool__TABLE_hc6d542d7_0
         [__Vtableidx1])) {
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_c_address 
            = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__TABLE_hbc649d0f_0
            [__Vtableidx1];
    }
    if ((0x40U & Vtb_rv64_cxl_bridge_with_bfm__ConstPool__TABLE_hc6d542d7_0
         [__Vtableidx1])) {
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_c_data[0U] 
            = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__TABLE_he9206754_0
            [__Vtableidx1][0U];
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_c_data[1U] 
            = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__TABLE_he9206754_0
            [__Vtableidx1][1U];
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_c_data[2U] 
            = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__TABLE_he9206754_0
            [__Vtableidx1][2U];
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_c_data[3U] 
            = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__TABLE_he9206754_0
            [__Vtableidx1][3U];
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_c_data[4U] 
            = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__TABLE_he9206754_0
            [__Vtableidx1][4U];
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_c_data[5U] 
            = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__TABLE_he9206754_0
            [__Vtableidx1][5U];
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_c_data[6U] 
            = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__TABLE_he9206754_0
            [__Vtableidx1][6U];
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_c_data[7U] 
            = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__TABLE_he9206754_0
            [__Vtableidx1][7U];
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_c_data[8U] 
            = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__TABLE_he9206754_0
            [__Vtableidx1][8U];
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_c_data[9U] 
            = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__TABLE_he9206754_0
            [__Vtableidx1][9U];
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_c_data[0xaU] 
            = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__TABLE_he9206754_0
            [__Vtableidx1][0xaU];
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_c_data[0xbU] 
            = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__TABLE_he9206754_0
            [__Vtableidx1][0xbU];
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_c_data[0xcU] 
            = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__TABLE_he9206754_0
            [__Vtableidx1][0xcU];
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_c_data[0xdU] 
            = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__TABLE_he9206754_0
            [__Vtableidx1][0xdU];
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_c_data[0xeU] 
            = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__TABLE_he9206754_0
            [__Vtableidx1][0xeU];
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_c_data[0xfU] 
            = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__TABLE_he9206754_0
            [__Vtableidx1][0xfU];
    }
    if ((0x80U & Vtb_rv64_cxl_bridge_with_bfm__ConstPool__TABLE_hc6d542d7_0
         [__Vtableidx1])) {
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_c_corrupt 
            = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__TABLE_h9bf93f89_0
            [__Vtableidx1];
    }
    if (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__rstn) {
        if (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ch_a_fire) {
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__tracker_free 
                = ((~ ((IData)(1U) << (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id))) 
                   & (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__tracker_free));
        }
        if (((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_e_valid) 
             & (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__e_tracker_valid))) {
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__tracker_free 
                = ((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__tracker_free) 
                   | (0xffffU & ((IData)(1U) << (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__e_tracker_id))));
        }
        if (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_fire) {
            if ((1U & (~ (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__needs_grant_ack)))) {
                vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__tracker_free 
                    = ((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__tracker_free) 
                       | (0xffffU & ((IData)(1U) << (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))));
            }
        }
    } else {
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__tracker_free = 0xffffU;
    }
    if (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__rstn) {
        if (((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_pending) 
             & (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_awready))) {
            __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_awid 
                = ((0x257fU >= ((IData)(0x243U) + (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id)))))
                    ? (0xfffU & (((0U == (0x1fU & ((IData)(0x243U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x258U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id))))))
                                   ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                           (((IData)(0x24eU) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id)))) 
                                            >> 5U)] 
                                           << ((IData)(0x20U) 
                                               - (0x1fU 
                                                  & ((IData)(0x243U) 
                                                     + 
                                                     (0x3fffU 
                                                      & ((IData)(0x258U) 
                                                         * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id)))))))) 
                                 | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                    (((IData)(0x243U) 
                                      + (0x3fffU & 
                                         ((IData)(0x258U) 
                                          * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id)))) 
                                     >> 5U)] >> (0x1fU 
                                                 & ((IData)(0x243U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x258U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id))))))))
                    : 0U);
            __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_awaddr 
                = (0xfffffffffffffULL & (((0x257fU 
                                           >= ((IData)(0x20fU) 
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
                                               << (
                                                   (0U 
                                                    == 
                                                    (0x1fU 
                                                     & ((IData)(0x20fU) 
                                                        + 
                                                        (0x3fffU 
                                                         & ((IData)(0x258U) 
                                                            * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id))))))
                                                    ? 0x20U
                                                    : 
                                                   ((IData)(0x40U) 
                                                    - 
                                                    (0x1fU 
                                                     & ((IData)(0x20fU) 
                                                        + 
                                                        (0x3fffU 
                                                         & ((IData)(0x258U) 
                                                            * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id)))))))) 
                                              | (((0U 
                                                   == 
                                                   (0x1fU 
                                                    & ((IData)(0x20fU) 
                                                       + 
                                                       (0x3fffU 
                                                        & ((IData)(0x258U) 
                                                           * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id))))))
                                                   ? 0ULL
                                                   : 
                                                  ((QData)((IData)(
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
                                                    >> 
                                                    (0x1fU 
                                                     & ((IData)(0x20fU) 
                                                        + 
                                                        (0x3fffU 
                                                         & ((IData)(0x258U) 
                                                            * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id))))))))
                                           : 0ULL) 
                                         + vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__base_start_address));
            __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_awuser = 0U;
            __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__aw_received = 1U;
        }
        if (((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_pending) 
             & (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_wready))) {
            if ((0x257fU >= ((IData)(2U) + (0x3fffU 
                                            & ((IData)(0x258U) 
                                               * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))) {
                __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[0U] 
                    = (((0U == (0x1fU & ((IData)(2U) 
                                         + (0x3fffU 
                                            & ((IData)(0x258U) 
                                               * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                         ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                 ((IData)(1U) + (((IData)(2U) 
                                                  + 
                                                  (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                                 >> 5U))] 
                                 << ((IData)(0x20U) 
                                     - (0x1fU & ((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                       | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                          (((IData)(2U) + (0x3fffU 
                                           & ((IData)(0x258U) 
                                              * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                           >> 5U)] >> (0x1fU & ((IData)(2U) 
                                                + (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
                __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[1U] 
                    = (((0U == (0x1fU & ((IData)(2U) 
                                         + (0x3fffU 
                                            & ((IData)(0x258U) 
                                               * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                         ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                 ((IData)(2U) + (((IData)(2U) 
                                                  + 
                                                  (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                                 >> 5U))] 
                                 << ((IData)(0x20U) 
                                     - (0x1fU & ((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                       | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                          ((IData)(1U) + (((IData)(2U) 
                                           + (0x3fffU 
                                              & ((IData)(0x258U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                          >> 5U))] 
                          >> (0x1fU & ((IData)(2U) 
                                       + (0x3fffU & 
                                          ((IData)(0x258U) 
                                           * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
                __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[2U] 
                    = (((0U == (0x1fU & ((IData)(2U) 
                                         + (0x3fffU 
                                            & ((IData)(0x258U) 
                                               * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                         ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                 ((IData)(3U) + (((IData)(2U) 
                                                  + 
                                                  (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                                 >> 5U))] 
                                 << ((IData)(0x20U) 
                                     - (0x1fU & ((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                       | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                          ((IData)(2U) + (((IData)(2U) 
                                           + (0x3fffU 
                                              & ((IData)(0x258U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                          >> 5U))] 
                          >> (0x1fU & ((IData)(2U) 
                                       + (0x3fffU & 
                                          ((IData)(0x258U) 
                                           * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
                __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[3U] 
                    = (((0U == (0x1fU & ((IData)(2U) 
                                         + (0x3fffU 
                                            & ((IData)(0x258U) 
                                               * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                         ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                 ((IData)(4U) + (((IData)(2U) 
                                                  + 
                                                  (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                                 >> 5U))] 
                                 << ((IData)(0x20U) 
                                     - (0x1fU & ((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                       | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                          ((IData)(3U) + (((IData)(2U) 
                                           + (0x3fffU 
                                              & ((IData)(0x258U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                          >> 5U))] 
                          >> (0x1fU & ((IData)(2U) 
                                       + (0x3fffU & 
                                          ((IData)(0x258U) 
                                           * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
                __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[4U] 
                    = (((0U == (0x1fU & ((IData)(2U) 
                                         + (0x3fffU 
                                            & ((IData)(0x258U) 
                                               * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                         ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                 ((IData)(5U) + (((IData)(2U) 
                                                  + 
                                                  (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                                 >> 5U))] 
                                 << ((IData)(0x20U) 
                                     - (0x1fU & ((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                       | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                          ((IData)(4U) + (((IData)(2U) 
                                           + (0x3fffU 
                                              & ((IData)(0x258U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                          >> 5U))] 
                          >> (0x1fU & ((IData)(2U) 
                                       + (0x3fffU & 
                                          ((IData)(0x258U) 
                                           * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
                __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[5U] 
                    = (((0U == (0x1fU & ((IData)(2U) 
                                         + (0x3fffU 
                                            & ((IData)(0x258U) 
                                               * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                         ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                 ((IData)(6U) + (((IData)(2U) 
                                                  + 
                                                  (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                                 >> 5U))] 
                                 << ((IData)(0x20U) 
                                     - (0x1fU & ((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                       | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                          ((IData)(5U) + (((IData)(2U) 
                                           + (0x3fffU 
                                              & ((IData)(0x258U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                          >> 5U))] 
                          >> (0x1fU & ((IData)(2U) 
                                       + (0x3fffU & 
                                          ((IData)(0x258U) 
                                           * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
                __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[6U] 
                    = (((0U == (0x1fU & ((IData)(2U) 
                                         + (0x3fffU 
                                            & ((IData)(0x258U) 
                                               * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                         ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                 ((IData)(7U) + (((IData)(2U) 
                                                  + 
                                                  (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                                 >> 5U))] 
                                 << ((IData)(0x20U) 
                                     - (0x1fU & ((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                       | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                          ((IData)(6U) + (((IData)(2U) 
                                           + (0x3fffU 
                                              & ((IData)(0x258U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                          >> 5U))] 
                          >> (0x1fU & ((IData)(2U) 
                                       + (0x3fffU & 
                                          ((IData)(0x258U) 
                                           * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
                __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[7U] 
                    = (((0U == (0x1fU & ((IData)(2U) 
                                         + (0x3fffU 
                                            & ((IData)(0x258U) 
                                               * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                         ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                 ((IData)(8U) + (((IData)(2U) 
                                                  + 
                                                  (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                                 >> 5U))] 
                                 << ((IData)(0x20U) 
                                     - (0x1fU & ((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                       | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                          ((IData)(7U) + (((IData)(2U) 
                                           + (0x3fffU 
                                              & ((IData)(0x258U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                          >> 5U))] 
                          >> (0x1fU & ((IData)(2U) 
                                       + (0x3fffU & 
                                          ((IData)(0x258U) 
                                           * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
                __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[8U] 
                    = (((0U == (0x1fU & ((IData)(2U) 
                                         + (0x3fffU 
                                            & ((IData)(0x258U) 
                                               * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                         ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                 ((IData)(9U) + (((IData)(2U) 
                                                  + 
                                                  (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                                 >> 5U))] 
                                 << ((IData)(0x20U) 
                                     - (0x1fU & ((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                       | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                          ((IData)(8U) + (((IData)(2U) 
                                           + (0x3fffU 
                                              & ((IData)(0x258U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                          >> 5U))] 
                          >> (0x1fU & ((IData)(2U) 
                                       + (0x3fffU & 
                                          ((IData)(0x258U) 
                                           * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
                __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[9U] 
                    = (((0U == (0x1fU & ((IData)(2U) 
                                         + (0x3fffU 
                                            & ((IData)(0x258U) 
                                               * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                         ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                 ((IData)(0xaU) + (
                                                   ((IData)(2U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x258U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                                   >> 5U))] 
                                 << ((IData)(0x20U) 
                                     - (0x1fU & ((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                       | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                          ((IData)(9U) + (((IData)(2U) 
                                           + (0x3fffU 
                                              & ((IData)(0x258U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                          >> 5U))] 
                          >> (0x1fU & ((IData)(2U) 
                                       + (0x3fffU & 
                                          ((IData)(0x258U) 
                                           * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
                __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[0xaU] 
                    = (((0U == (0x1fU & ((IData)(2U) 
                                         + (0x3fffU 
                                            & ((IData)(0x258U) 
                                               * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                         ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                 ((IData)(0xbU) + (
                                                   ((IData)(2U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x258U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                                   >> 5U))] 
                                 << ((IData)(0x20U) 
                                     - (0x1fU & ((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                       | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                          ((IData)(0xaU) + (((IData)(2U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                            >> 5U))] 
                          >> (0x1fU & ((IData)(2U) 
                                       + (0x3fffU & 
                                          ((IData)(0x258U) 
                                           * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
                __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[0xbU] 
                    = (((0U == (0x1fU & ((IData)(2U) 
                                         + (0x3fffU 
                                            & ((IData)(0x258U) 
                                               * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                         ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                 ((IData)(0xcU) + (
                                                   ((IData)(2U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x258U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                                   >> 5U))] 
                                 << ((IData)(0x20U) 
                                     - (0x1fU & ((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                       | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                          ((IData)(0xbU) + (((IData)(2U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                            >> 5U))] 
                          >> (0x1fU & ((IData)(2U) 
                                       + (0x3fffU & 
                                          ((IData)(0x258U) 
                                           * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
                __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[0xcU] 
                    = (((0U == (0x1fU & ((IData)(2U) 
                                         + (0x3fffU 
                                            & ((IData)(0x258U) 
                                               * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                         ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                 ((IData)(0xdU) + (
                                                   ((IData)(2U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x258U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                                   >> 5U))] 
                                 << ((IData)(0x20U) 
                                     - (0x1fU & ((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                       | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                          ((IData)(0xcU) + (((IData)(2U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                            >> 5U))] 
                          >> (0x1fU & ((IData)(2U) 
                                       + (0x3fffU & 
                                          ((IData)(0x258U) 
                                           * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
                __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[0xdU] 
                    = (((0U == (0x1fU & ((IData)(2U) 
                                         + (0x3fffU 
                                            & ((IData)(0x258U) 
                                               * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                         ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                 ((IData)(0xeU) + (
                                                   ((IData)(2U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x258U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                                   >> 5U))] 
                                 << ((IData)(0x20U) 
                                     - (0x1fU & ((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                       | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                          ((IData)(0xdU) + (((IData)(2U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                            >> 5U))] 
                          >> (0x1fU & ((IData)(2U) 
                                       + (0x3fffU & 
                                          ((IData)(0x258U) 
                                           * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
                __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[0xeU] 
                    = (((0U == (0x1fU & ((IData)(2U) 
                                         + (0x3fffU 
                                            & ((IData)(0x258U) 
                                               * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                         ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                 ((IData)(0xfU) + (
                                                   ((IData)(2U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x258U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                                   >> 5U))] 
                                 << ((IData)(0x20U) 
                                     - (0x1fU & ((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                       | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                          ((IData)(0xeU) + (((IData)(2U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                            >> 5U))] 
                          >> (0x1fU & ((IData)(2U) 
                                       + (0x3fffU & 
                                          ((IData)(0x258U) 
                                           * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
                __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[0xfU] 
                    = (((0U == (0x1fU & ((IData)(2U) 
                                         + (0x3fffU 
                                            & ((IData)(0x258U) 
                                               * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                         ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                 ((IData)(0x10U) + 
                                  (((IData)(2U) + (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                   >> 5U))] << ((IData)(0x20U) 
                                                - (0x1fU 
                                                   & ((IData)(2U) 
                                                      + 
                                                      (0x3fffU 
                                                       & ((IData)(0x258U) 
                                                          * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                       | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                          ((IData)(0xfU) + (((IData)(2U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                            >> 5U))] 
                          >> (0x1fU & ((IData)(2U) 
                                       + (0x3fffU & 
                                          ((IData)(0x258U) 
                                           * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
            } else {
                __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[0U] 
                    = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0U];
                __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[1U] 
                    = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[1U];
                __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[2U] 
                    = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[2U];
                __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[3U] 
                    = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[3U];
                __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[4U] 
                    = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[4U];
                __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[5U] 
                    = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[5U];
                __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[6U] 
                    = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[6U];
                __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[7U] 
                    = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[7U];
                __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[8U] 
                    = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[8U];
                __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[9U] 
                    = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[9U];
                __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[0xaU] 
                    = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xaU];
                __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[0xbU] 
                    = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xbU];
                __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[0xcU] 
                    = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xcU];
                __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[0xdU] 
                    = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xdU];
                __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[0xeU] 
                    = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xeU];
                __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[0xfU] 
                    = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xfU];
            }
            __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__w_received = 1U;
        }
        if (VL_UNLIKELY((((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__aw_received) 
                          & (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__w_received)) 
                         & (~ (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_bvalid))))) {
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__unnamedblk2__DOT__cache_line 
                = (0x3fffffffffffULL & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__pending_awaddr 
                                        >> 6U));
            VL_WRITEF("[%0t] CXL Write: addr=0x%x id=%0# data=0x%x opcode=0x%0x\n",
                      64,VL_TIME_UNITED_Q(1000),-9,
                      52,vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__pending_awaddr,
                      12,(IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__pending_awid),
                      64,(((QData)((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[1U])) 
                           << 0x20U) | (QData)((IData)(
                                                       vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[0U]))),
                      5,(IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__pending_awuser));
            VL_ASSIGN_W(512,vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__host_memory
                        .at(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__unnamedblk2__DOT__cache_line), vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata);
            __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__axi_bvalid = 1U;
            __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__axi_bresp = 0U;
            __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__aw_received = 0U;
            __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__w_received = 0U;
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_bid 
                = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__pending_awid;
        } else if (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_bvalid) {
            __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__axi_bvalid = 0U;
        }
        __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__axi_awready = 1U;
        __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__axi_wready = 1U;
    } else {
        __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__aw_received = 0U;
        __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__w_received = 0U;
        __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__axi_awready = 0U;
        __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__axi_wready = 0U;
        __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__axi_bvalid = 0U;
    }
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__pending_awid 
        = __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_awid;
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__pending_awaddr 
        = __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_awaddr;
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__pending_awuser 
        = __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_awuser;
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__aw_received 
        = __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__aw_received;
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[0U] 
        = __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[0U];
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[1U] 
        = __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[1U];
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[2U] 
        = __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[2U];
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[3U] 
        = __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[3U];
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[4U] 
        = __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[4U];
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[5U] 
        = __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[5U];
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[6U] 
        = __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[6U];
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[7U] 
        = __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[7U];
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[8U] 
        = __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[8U];
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[9U] 
        = __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[9U];
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[0xaU] 
        = __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[0xaU];
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[0xbU] 
        = __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[0xbU];
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[0xcU] 
        = __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[0xcU];
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[0xdU] 
        = __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[0xdU];
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[0xeU] 
        = __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[0xeU];
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[0xfU] 
        = __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata[0xfU];
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__w_received 
        = __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__w_received;
    if (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__rstn) {
        if (((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_awready) 
             & (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_pending))) {
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h1b4b3850__0 = 4U;
            if ((0x257fU >= ((IData)(0x203U) + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id)))))) {
                VL_ASSIGNSEL_WI(9600,3,((IData)(0x203U) 
                                        + (0x3fffU 
                                           & ((IData)(0x258U) 
                                              * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id)))), vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers, vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h1b4b3850__0);
            }
        }
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_awready 
            = __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__axi_awready;
        if (((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_wready) 
             & (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_pending))) {
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h4366bbb7__0 = 5U;
            if ((0x257fU >= ((IData)(0x203U) + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))) {
                VL_ASSIGNSEL_WI(9600,3,((IData)(0x203U) 
                                        + (0x3fffU 
                                           & ((IData)(0x258U) 
                                              * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))), vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers, vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h4366bbb7__0);
            }
        }
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_wready 
            = __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__axi_wready;
        if (((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_e_valid) 
             & (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__e_tracker_valid))) {
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_hcc3024fb__0 = 0U;
            if ((0x257fU >= ((IData)(0x257U) + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__e_tracker_id)))))) {
                vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[(
                                                                              ((IData)(0x257U) 
                                                                               + 
                                                                               (0x3fffU 
                                                                                & ((IData)(0x258U) 
                                                                                * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__e_tracker_id)))) 
                                                                              >> 5U)] 
                    = (((~ ((IData)(1U) << (0x1fU & 
                                            ((IData)(0x257U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__e_tracker_id))))))) 
                        & vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                        (((IData)(0x257U) + (0x3fffU 
                                             & ((IData)(0x258U) 
                                                * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__e_tracker_id)))) 
                         >> 5U)]) | ((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_hcc3024fb__0) 
                                     << (0x1fU & ((IData)(0x257U) 
                                                  + 
                                                  (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__e_tracker_id)))))));
            }
        }
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_e_valid 
            = __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__tl_e_valid;
        if (((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_bvalid) 
             & (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__b_tracker_valid))) {
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h9839a551__0 
                = (0U != (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_bresp));
            if ((0x257fU >= (0x3fffU & ((IData)(0x258U) 
                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__b_tracker_id))))) {
                vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[(0x1ffU 
                                                                              & (((IData)(0x258U) 
                                                                                * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__b_tracker_id)) 
                                                                                >> 5U))] 
                    = (((~ ((IData)(1U) << (0x1fU & 
                                            ((IData)(0x258U) 
                                             * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__b_tracker_id))))) 
                        & vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                        (0x1ffU & (((IData)(0x258U) 
                                    * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__b_tracker_id)) 
                                   >> 5U))]) | ((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h9839a551__0) 
                                                << 
                                                (0x1fU 
                                                 & ((IData)(0x258U) 
                                                    * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__b_tracker_id)))));
            }
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_ha4ca1594__0 = 6U;
            if ((0x257fU >= ((IData)(0x203U) + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__b_tracker_id)))))) {
                VL_ASSIGNSEL_WI(9600,3,((IData)(0x203U) 
                                        + (0x3fffU 
                                           & ((IData)(0x258U) 
                                              * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__b_tracker_id)))), vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers, vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_ha4ca1594__0);
            }
        }
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_bresp 
            = __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__axi_bresp;
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_bvalid 
            = __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__axi_bvalid;
        if (((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_arready) 
             & (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ar_pending))) {
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_hb8bcfbd3__0 = 2U;
            if ((0x257fU >= ((IData)(0x203U) + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ar_tracker_id)))))) {
                VL_ASSIGNSEL_WI(9600,3,((IData)(0x203U) 
                                        + (0x3fffU 
                                           & ((IData)(0x258U) 
                                              * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ar_tracker_id)))), vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers, vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_hb8bcfbd3__0);
            }
        }
        if (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_fire) {
            if (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__needs_grant_ack) {
                vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h932cf12d__0 = 7U;
                if ((0x257fU >= ((IData)(0x203U) + 
                                 (0x3fffU & ((IData)(0x258U) 
                                             * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))) {
                    VL_ASSIGNSEL_WI(9600,3,((IData)(0x203U) 
                                            + (0x3fffU 
                                               & ((IData)(0x258U) 
                                                  * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))), vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers, vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h932cf12d__0);
                }
            } else {
                vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h619a35fd__0 = 0U;
                if ((0x257fU >= ((IData)(0x257U) + 
                                 (0x3fffU & ((IData)(0x258U) 
                                             * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))) {
                    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[(
                                                                                ((IData)(0x257U) 
                                                                                + 
                                                                                (0x3fffU 
                                                                                & ((IData)(0x258U) 
                                                                                * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                                                                >> 5U)] 
                        = (((~ ((IData)(1U) << (0x1fU 
                                                & ((IData)(0x257U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x258U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))) 
                            & vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                            (((IData)(0x257U) + (0x3fffU 
                                                 & ((IData)(0x258U) 
                                                    * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                             >> 5U)]) | ((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h619a35fd__0) 
                                         << (0x1fU 
                                             & ((IData)(0x257U) 
                                                + (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
                }
            }
        }
        if (((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rvalid) 
             & (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__tracker_lookup_valid))) {
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_hc33553fe__0[0U] 
                = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rdata[0U];
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_hc33553fe__0[1U] 
                = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rdata[1U];
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_hc33553fe__0[2U] 
                = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rdata[2U];
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_hc33553fe__0[3U] 
                = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rdata[3U];
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_hc33553fe__0[4U] 
                = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rdata[4U];
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_hc33553fe__0[5U] 
                = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rdata[5U];
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_hc33553fe__0[6U] 
                = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rdata[6U];
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_hc33553fe__0[7U] 
                = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rdata[7U];
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_hc33553fe__0[8U] 
                = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rdata[8U];
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_hc33553fe__0[9U] 
                = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rdata[9U];
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_hc33553fe__0[0xaU] 
                = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rdata[0xaU];
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_hc33553fe__0[0xbU] 
                = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rdata[0xbU];
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_hc33553fe__0[0xcU] 
                = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rdata[0xcU];
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_hc33553fe__0[0xdU] 
                = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rdata[0xdU];
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_hc33553fe__0[0xeU] 
                = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rdata[0xeU];
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_hc33553fe__0[0xfU] 
                = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rdata[0xfU];
            if ((0x257fU >= ((IData)(2U) + (0x3fffU 
                                            & ((IData)(0x258U) 
                                               * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__lookup_tracker_id)))))) {
                VL_ASSIGNSEL_WW(9600,512,((IData)(2U) 
                                          + (0x3fffU 
                                             & ((IData)(0x258U) 
                                                * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__lookup_tracker_id)))), vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers, vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_hc33553fe__0);
            }
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h840dfc11__0 
                = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_ruser;
            if ((0x257fU >= ((IData)(1U) + (0x3fffU 
                                            & ((IData)(0x258U) 
                                               * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__lookup_tracker_id)))))) {
                vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[(
                                                                              ((IData)(1U) 
                                                                               + 
                                                                               (0x3fffU 
                                                                                & ((IData)(0x258U) 
                                                                                * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__lookup_tracker_id)))) 
                                                                              >> 5U)] 
                    = (((~ ((IData)(1U) << (0x1fU & 
                                            ((IData)(1U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__lookup_tracker_id))))))) 
                        & vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                        (((IData)(1U) + (0x3fffU & 
                                         ((IData)(0x258U) 
                                          * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__lookup_tracker_id)))) 
                         >> 5U)]) | ((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h840dfc11__0) 
                                     << (0x1fU & ((IData)(1U) 
                                                  + 
                                                  (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__lookup_tracker_id)))))));
            }
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_hf5295e5c__0 
                = (0U != (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rresp));
            if ((0x257fU >= (0x3fffU & ((IData)(0x258U) 
                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__lookup_tracker_id))))) {
                vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[(0x1ffU 
                                                                              & (((IData)(0x258U) 
                                                                                * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__lookup_tracker_id)) 
                                                                                >> 5U))] 
                    = (((~ ((IData)(1U) << (0x1fU & 
                                            ((IData)(0x258U) 
                                             * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__lookup_tracker_id))))) 
                        & vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                        (0x1ffU & (((IData)(0x258U) 
                                    * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__lookup_tracker_id)) 
                                   >> 5U))]) | ((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_hf5295e5c__0) 
                                                << 
                                                (0x1fU 
                                                 & ((IData)(0x258U) 
                                                    * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__lookup_tracker_id)))));
            }
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h47dad727__0 = 6U;
            if ((0x257fU >= ((IData)(0x203U) + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__lookup_tracker_id)))))) {
                VL_ASSIGNSEL_WI(9600,3,((IData)(0x203U) 
                                        + (0x3fffU 
                                           & ((IData)(0x258U) 
                                              * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__lookup_tracker_id)))), vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers, vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h47dad727__0);
            }
        }
        if (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ch_a_fire) {
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_hdceb0024__0 = 1U;
            if ((0x257fU >= ((IData)(0x257U) + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id)))))) {
                vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[(
                                                                              ((IData)(0x257U) 
                                                                               + 
                                                                               (0x3fffU 
                                                                                & ((IData)(0x258U) 
                                                                                * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id)))) 
                                                                              >> 5U)] 
                    = (((~ ((IData)(1U) << (0x1fU & 
                                            ((IData)(0x257U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id))))))) 
                        & vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                        (((IData)(0x257U) + (0x3fffU 
                                             & ((IData)(0x258U) 
                                                * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id)))) 
                         >> 5U)]) | ((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_hdceb0024__0) 
                                     << (0x1fU & ((IData)(0x257U) 
                                                  + 
                                                  (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id)))))));
            }
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_hd0cefcdf__0 
                = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_source;
            if ((0x257fU >= ((IData)(0x24fU) + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id)))))) {
                VL_ASSIGNSEL_WI(9600,8,((IData)(0x24fU) 
                                        + (0x3fffU 
                                           & ((IData)(0x258U) 
                                              * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id)))), vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers, vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_hd0cefcdf__0);
            }
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h0e1312d9__0 
                = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id;
            if ((0x257fU >= ((IData)(0x243U) + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id)))))) {
                VL_ASSIGNSEL_WI(9600,12,((IData)(0x243U) 
                                         + (0x3fffU 
                                            & ((IData)(0x258U) 
                                               * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id)))), vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers, vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h0e1312d9__0);
            }
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_hd03aa783__0 
                = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_address;
            if ((0x257fU >= ((IData)(0x20fU) + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id)))))) {
                VL_ASSIGNSEL_WQ(9600,52,((IData)(0x20fU) 
                                         + (0x3fffU 
                                            & ((IData)(0x258U) 
                                               * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id)))), vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers, vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_hd03aa783__0);
            }
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h60c066c2__0 
                = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_size;
            if ((0x257fU >= ((IData)(0x20cU) + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id)))))) {
                VL_ASSIGNSEL_WI(9600,3,((IData)(0x20cU) 
                                        + (0x3fffU 
                                           & ((IData)(0x258U) 
                                              * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id)))), vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers, vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h60c066c2__0);
            }
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h6bd4f97b__0 
                = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_opcode;
            if ((0x257fU >= ((IData)(0x209U) + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id)))))) {
                VL_ASSIGNSEL_WI(9600,3,((IData)(0x209U) 
                                        + (0x3fffU 
                                           & ((IData)(0x258U) 
                                              * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id)))), vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers, vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h6bd4f97b__0);
            }
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h60c36431__0 
                = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_param;
            if ((0x257fU >= ((IData)(0x206U) + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id)))))) {
                VL_ASSIGNSEL_WI(9600,3,((IData)(0x206U) 
                                        + (0x3fffU 
                                           & ((IData)(0x258U) 
                                              * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id)))), vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers, vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h60c36431__0);
            }
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h81eadd43__0[0U] 
                = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_data[0U];
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h81eadd43__0[1U] 
                = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_data[1U];
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h81eadd43__0[2U] 
                = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_data[2U];
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h81eadd43__0[3U] 
                = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_data[3U];
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h81eadd43__0[4U] 
                = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_data[4U];
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h81eadd43__0[5U] 
                = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_data[5U];
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h81eadd43__0[6U] 
                = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_data[6U];
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h81eadd43__0[7U] 
                = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_data[7U];
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h81eadd43__0[8U] 
                = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_data[8U];
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h81eadd43__0[9U] 
                = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_data[9U];
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h81eadd43__0[0xaU] 
                = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_data[0xaU];
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h81eadd43__0[0xbU] 
                = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_data[0xbU];
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h81eadd43__0[0xcU] 
                = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_data[0xcU];
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h81eadd43__0[0xdU] 
                = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_data[0xdU];
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h81eadd43__0[0xeU] 
                = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_data[0xeU];
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h81eadd43__0[0xfU] 
                = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_data[0xfU];
            if ((0x257fU >= ((IData)(2U) + (0x3fffU 
                                            & ((IData)(0x258U) 
                                               * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id)))))) {
                VL_ASSIGNSEL_WW(9600,512,((IData)(2U) 
                                          + (0x3fffU 
                                             & ((IData)(0x258U) 
                                                * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id)))), vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers, vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h81eadd43__0);
            }
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_hd37dc76e__0 
                = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_corrupt;
            if ((0x257fU >= ((IData)(1U) + (0x3fffU 
                                            & ((IData)(0x258U) 
                                               * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id)))))) {
                vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[(
                                                                              ((IData)(1U) 
                                                                               + 
                                                                               (0x3fffU 
                                                                                & ((IData)(0x258U) 
                                                                                * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id)))) 
                                                                              >> 5U)] 
                    = (((~ ((IData)(1U) << (0x1fU & 
                                            ((IData)(1U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id))))))) 
                        & vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                        (((IData)(1U) + (0x3fffU & 
                                         ((IData)(0x258U) 
                                          * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id)))) 
                         >> 5U)]) | ((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_hd37dc76e__0) 
                                     << (0x1fU & ((IData)(1U) 
                                                  + 
                                                  (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id)))))));
            }
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h4fc5eff3__0 = 0U;
            if ((0x257fU >= (0x3fffU & ((IData)(0x258U) 
                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id))))) {
                vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[(0x1ffU 
                                                                              & (((IData)(0x258U) 
                                                                                * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id)) 
                                                                                >> 5U))] 
                    = (((~ ((IData)(1U) << (0x1fU & 
                                            ((IData)(0x258U) 
                                             * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id))))) 
                        & vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                        (0x1ffU & (((IData)(0x258U) 
                                    * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id)) 
                                   >> 5U))]) | ((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h4fc5eff3__0) 
                                                << 
                                                (0x1fU 
                                                 & ((IData)(0x258U) 
                                                    * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id)))));
            }
            if ((4U & (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_opcode))) {
                if ((2U & (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_opcode))) {
                    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_hd1f581de__0 = 1U;
                    if ((0x257fU >= ((IData)(0x202U) 
                                     + (0x3fffU & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id)))))) {
                        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[(
                                                                                ((IData)(0x202U) 
                                                                                + 
                                                                                (0x3fffU 
                                                                                & ((IData)(0x258U) 
                                                                                * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id)))) 
                                                                                >> 5U)] 
                            = (((~ ((IData)(1U) << 
                                    (0x1fU & ((IData)(0x202U) 
                                              + (0x3fffU 
                                                 & ((IData)(0x258U) 
                                                    * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id))))))) 
                                & vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                (((IData)(0x202U) + 
                                  (0x3fffU & ((IData)(0x258U) 
                                              * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id)))) 
                                 >> 5U)]) | ((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_hd1f581de__0) 
                                             << (0x1fU 
                                                 & ((IData)(0x202U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x258U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id)))))));
                    }
                    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h6b9f6206__0 = 1U;
                    if ((0x257fU >= ((IData)(0x203U) 
                                     + (0x3fffU & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id)))))) {
                        VL_ASSIGNSEL_WI(9600,3,((IData)(0x203U) 
                                                + (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id)))), vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers, vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h6b9f6206__0);
                    }
                } else if ((1U & (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_opcode))) {
                    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_hd1f581de__2 = 0U;
                    if ((0x257fU >= ((IData)(0x202U) 
                                     + (0x3fffU & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id)))))) {
                        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[(
                                                                                ((IData)(0x202U) 
                                                                                + 
                                                                                (0x3fffU 
                                                                                & ((IData)(0x258U) 
                                                                                * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id)))) 
                                                                                >> 5U)] 
                            = (((~ ((IData)(1U) << 
                                    (0x1fU & ((IData)(0x202U) 
                                              + (0x3fffU 
                                                 & ((IData)(0x258U) 
                                                    * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id))))))) 
                                & vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                (((IData)(0x202U) + 
                                  (0x3fffU & ((IData)(0x258U) 
                                              * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id)))) 
                                 >> 5U)]) | ((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_hd1f581de__2) 
                                             << (0x1fU 
                                                 & ((IData)(0x202U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x258U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id)))))));
                    }
                    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h6b9f6206__2 = 0U;
                    if ((0x257fU >= ((IData)(0x203U) 
                                     + (0x3fffU & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id)))))) {
                        VL_ASSIGNSEL_WI(9600,3,((IData)(0x203U) 
                                                + (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id)))), vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers, vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h6b9f6206__2);
                    }
                } else {
                    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_hd1f581de__0 = 1U;
                    if ((0x257fU >= ((IData)(0x202U) 
                                     + (0x3fffU & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id)))))) {
                        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[(
                                                                                ((IData)(0x202U) 
                                                                                + 
                                                                                (0x3fffU 
                                                                                & ((IData)(0x258U) 
                                                                                * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id)))) 
                                                                                >> 5U)] 
                            = (((~ ((IData)(1U) << 
                                    (0x1fU & ((IData)(0x202U) 
                                              + (0x3fffU 
                                                 & ((IData)(0x258U) 
                                                    * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id))))))) 
                                & vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                (((IData)(0x202U) + 
                                  (0x3fffU & ((IData)(0x258U) 
                                              * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id)))) 
                                 >> 5U)]) | ((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_hd1f581de__0) 
                                             << (0x1fU 
                                                 & ((IData)(0x202U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x258U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id)))))));
                    }
                    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h6b9f6206__0 = 1U;
                    if ((0x257fU >= ((IData)(0x203U) 
                                     + (0x3fffU & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id)))))) {
                        VL_ASSIGNSEL_WI(9600,3,((IData)(0x203U) 
                                                + (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id)))), vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers, vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h6b9f6206__0);
                    }
                }
            } else if ((2U & (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_opcode))) {
                vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_hd1f581de__2 = 0U;
                if ((0x257fU >= ((IData)(0x202U) + 
                                 (0x3fffU & ((IData)(0x258U) 
                                             * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id)))))) {
                    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[(
                                                                                ((IData)(0x202U) 
                                                                                + 
                                                                                (0x3fffU 
                                                                                & ((IData)(0x258U) 
                                                                                * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id)))) 
                                                                                >> 5U)] 
                        = (((~ ((IData)(1U) << (0x1fU 
                                                & ((IData)(0x202U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x258U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id))))))) 
                            & vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                            (((IData)(0x202U) + (0x3fffU 
                                                 & ((IData)(0x258U) 
                                                    * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id)))) 
                             >> 5U)]) | ((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_hd1f581de__2) 
                                         << (0x1fU 
                                             & ((IData)(0x202U) 
                                                + (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id)))))));
                }
                vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h6b9f6206__2 = 0U;
                if ((0x257fU >= ((IData)(0x203U) + 
                                 (0x3fffU & ((IData)(0x258U) 
                                             * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id)))))) {
                    VL_ASSIGNSEL_WI(9600,3,((IData)(0x203U) 
                                            + (0x3fffU 
                                               & ((IData)(0x258U) 
                                                  * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id)))), vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers, vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h6b9f6206__2);
                }
            } else {
                vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_hd1f581de__1 = 0U;
                if ((0x257fU >= ((IData)(0x202U) + 
                                 (0x3fffU & ((IData)(0x258U) 
                                             * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id)))))) {
                    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[(
                                                                                ((IData)(0x202U) 
                                                                                + 
                                                                                (0x3fffU 
                                                                                & ((IData)(0x258U) 
                                                                                * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id)))) 
                                                                                >> 5U)] 
                        = (((~ ((IData)(1U) << (0x1fU 
                                                & ((IData)(0x202U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x258U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id))))))) 
                            & vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                            (((IData)(0x202U) + (0x3fffU 
                                                 & ((IData)(0x258U) 
                                                    * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id)))) 
                             >> 5U)]) | ((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_hd1f581de__1) 
                                         << (0x1fU 
                                             & ((IData)(0x202U) 
                                                + (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id)))))));
                }
                vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h6b9f6206__1 = 3U;
                if ((0x257fU >= ((IData)(0x203U) + 
                                 (0x3fffU & ((IData)(0x258U) 
                                             * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id)))))) {
                    VL_ASSIGNSEL_WI(9600,3,((IData)(0x203U) 
                                            + (0x3fffU 
                                               & ((IData)(0x258U) 
                                                  * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id)))), vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers, vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h6b9f6206__1);
                }
            }
        }
    } else {
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_awready 
            = __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__axi_awready;
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_wready 
            = __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__axi_wready;
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_e_valid 
            = __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__tl_e_valid;
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_bresp 
            = __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__axi_bresp;
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_bvalid 
            = __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__axi_bvalid;
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x12U] 
            = (0xff7fffffU & vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x12U]);
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x25U] 
            = (0xffff7fffU & vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x25U]);
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x38U] 
            = (0xffffff7fU & vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x38U]);
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4aU] 
            = (0x7fffffffU & vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4aU]);
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5dU] 
            = (0xff7fffffU & vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5dU]);
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x70U] 
            = (0xffff7fffU & vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x70U]);
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x83U] 
            = (0xffffff7fU & vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x83U]);
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x95U] 
            = (0x7fffffffU & vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x95U]);
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa8U] 
            = (0xff7fffffU & vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa8U]);
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbbU] 
            = (0xffff7fffU & vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbbU]);
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xceU] 
            = (0xffffff7fU & vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xceU]);
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe0U] 
            = (0x7fffffffU & vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe0U]);
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf3U] 
            = (0xff7fffffU & vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf3U]);
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x106U] 
            = (0xffff7fffU & vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x106U]);
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x119U] 
            = (0xffffff7fU & vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x119U]);
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x12bU] 
            = (0x7fffffffU & vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x12bU]);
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
                goto __Vlabel1;
            }
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk1__DOT__i 
                = ((IData)(1U) + vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk1__DOT__i);
        }
        __Vlabel1: ;
    }
    if (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__rstn) {
        if (VL_UNLIKELY(((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ar_pending) 
                         & (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_arready)))) {
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__unnamedblk1__DOT__cache_line 
                = (0x3fffffffffffULL & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_araddr 
                                        >> 6U));
            VL_WRITEF("[%0t] CXL Read: addr=0x%x id=%0# opcode=0x%0x\n",
                      64,VL_TIME_UNITED_Q(1000),-9,
                      52,vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_araddr,
                      12,(IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_arid),
                      3,(7U & (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_aruser)));
            __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__axi_rvalid = 1U;
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rid 
                = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_arid;
            VL_ASSIGN_W(512,__Vtemp_8, vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__host_memory
                        .at(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__unnamedblk1__DOT__cache_line));
            if ((0U != vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__host_memory.exists(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__unnamedblk1__DOT__cache_line))) {
                vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rdata[0U] 
                    = __Vtemp_8[0U];
                vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rdata[1U] 
                    = __Vtemp_8[1U];
                vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rdata[2U] 
                    = __Vtemp_8[2U];
                vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rdata[3U] 
                    = __Vtemp_8[3U];
                vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rdata[4U] 
                    = __Vtemp_8[4U];
                vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rdata[5U] 
                    = __Vtemp_8[5U];
                vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rdata[6U] 
                    = __Vtemp_8[6U];
                vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rdata[7U] 
                    = __Vtemp_8[7U];
                vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rdata[8U] 
                    = __Vtemp_8[8U];
                vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rdata[9U] 
                    = __Vtemp_8[9U];
                vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rdata[0xaU] 
                    = __Vtemp_8[0xaU];
                vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rdata[0xbU] 
                    = __Vtemp_8[0xbU];
                vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rdata[0xcU] 
                    = __Vtemp_8[0xcU];
                vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rdata[0xdU] 
                    = __Vtemp_8[0xdU];
                vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rdata[0xeU] 
                    = __Vtemp_8[0xeU];
                vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rdata[0xfU] 
                    = __Vtemp_8[0xfU];
            } else {
                vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rdata[0U] 
                    = (IData)((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_araddr 
                               << 0xcU));
                vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rdata[1U] 
                    = (IData)(((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_araddr 
                                << 0xcU) >> 0x20U));
                vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rdata[2U] 
                    = (IData)((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_araddr 
                               << 0xcU));
                vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rdata[3U] 
                    = (IData)(((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_araddr 
                                << 0xcU) >> 0x20U));
                vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rdata[4U] 
                    = (IData)((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_araddr 
                               << 0xcU));
                vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rdata[5U] 
                    = (IData)(((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_araddr 
                                << 0xcU) >> 0x20U));
                vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rdata[6U] 
                    = (IData)((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_araddr 
                               << 0xcU));
                vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rdata[7U] 
                    = (IData)(((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_araddr 
                                << 0xcU) >> 0x20U));
                vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rdata[8U] 
                    = (IData)((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_araddr 
                               << 0xcU));
                vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rdata[9U] 
                    = (IData)(((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_araddr 
                                << 0xcU) >> 0x20U));
                vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rdata[0xaU] 
                    = (IData)((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_araddr 
                               << 0xcU));
                vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rdata[0xbU] 
                    = (IData)(((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_araddr 
                                << 0xcU) >> 0x20U));
                vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rdata[0xcU] 
                    = (IData)((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_araddr 
                               << 0xcU));
                vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rdata[0xdU] 
                    = (IData)(((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_araddr 
                                << 0xcU) >> 0x20U));
                vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rdata[0xeU] 
                    = (IData)((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_araddr 
                               << 0xcU));
                vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rdata[0xfU] 
                    = (IData)(((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_araddr 
                                << 0xcU) >> 0x20U));
            }
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rlast = 1U;
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rresp = 0U;
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_ruser = 0U;
        } else if (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rvalid) {
            __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__axi_rvalid = 0U;
        }
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_arready = 1U;
    } else {
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_arready = 0U;
        __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__axi_rvalid = 0U;
    }
    if (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__rstn) {
        if (((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_valid) 
             & (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_ready))) {
            __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_valid = 0U;
        }
        if (VL_UNLIKELY(((~ (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_valid)) 
                         & VL_LTS_III(32, 0U, vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__a_fifo.size())))) {
            VL_ASSIGN_W(581,vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn, vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__a_fifo.pop_front());
            __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_valid = 1U;
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_opcode 
                = (7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[0x12U] 
                         >> 2U));
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_mask = 0xffffffffffffffffULL;
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_corrupt = 0U;
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_param 
                = (7U & ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[0x12U] 
                          << 1U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[0x11U] 
                                    >> 0x1fU)));
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_size 
                = (7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[0x11U] 
                         >> 0x1cU));
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_source 
                = (0xffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[0x11U] 
                            >> 0x14U));
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_address 
                = (0xfffffffffffffULL & (((QData)((IData)(
                                                          vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[0x11U])) 
                                          << 0x20U) 
                                         | (QData)((IData)(
                                                           vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[0x10U]))));
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_data[0U] 
                = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[0U];
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_data[1U] 
                = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[1U];
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_data[2U] 
                = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[2U];
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_data[3U] 
                = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[3U];
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_data[4U] 
                = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[4U];
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_data[5U] 
                = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[5U];
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_data[6U] 
                = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[6U];
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_data[7U] 
                = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[7U];
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_data[8U] 
                = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[8U];
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_data[9U] 
                = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[9U];
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_data[0xaU] 
                = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[0xaU];
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_data[0xbU] 
                = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[0xbU];
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_data[0xcU] 
                = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[0xcU];
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_data[0xdU] 
                = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[0xdU];
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_data[0xeU] 
                = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[0xeU];
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_data[0xfU] 
                = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[0xfU];
            VL_WRITEF("[%0t] BFM: Sending A-channel opcode=0x%0x addr=0x%x source=%0#\n",
                      64,VL_TIME_UNITED_Q(1000),-9,
                      3,(7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[0x12U] 
                               >> 2U)),52,(0xfffffffffffffULL 
                                           & (((QData)((IData)(
                                                               vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[0x11U])) 
                                               << 0x20U) 
                                              | (QData)((IData)(
                                                                vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[0x10U])))),
                      8,(0xffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[0x11U] 
                                  >> 0x14U)));
        }
    } else {
        __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_valid = 0U;
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_opcode = 0U;
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_param = 0U;
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_size = 0U;
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_source = 0U;
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_address = 0ULL;
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_mask = 0ULL;
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_data[0U] 
            = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0U];
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_data[1U] 
            = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[1U];
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_data[2U] 
            = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[2U];
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_data[3U] 
            = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[3U];
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_data[4U] 
            = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[4U];
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_data[5U] 
            = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[5U];
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_data[6U] 
            = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[6U];
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_data[7U] 
            = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[7U];
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_data[8U] 
            = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[8U];
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_data[9U] 
            = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[9U];
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_data[0xaU] 
            = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_data[0xbU] 
            = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_data[0xcU] 
            = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_data[0xdU] 
            = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_data[0xeU] 
            = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_data[0xfU] 
            = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xfU];
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_corrupt = 0U;
    }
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
                goto __Vlabel2;
            }
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk5__DOT__i 
                = ((IData)(1U) + vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk5__DOT__i);
        }
        __Vlabel2: ;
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
                goto __Vlabel3;
            }
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk6__DOT__i 
                = ((IData)(1U) + vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk6__DOT__i);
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
                goto __Vlabel6;
            }
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk8__DOT__i 
                = ((IData)(1U) + vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk8__DOT__i);
        }
        __Vlabel6: ;
    }
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rvalid 
        = __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__axi_rvalid;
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
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_valid 
        = __Vdly__tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_valid;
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
                        goto __Vlabel8;
                    } else if ((1U == (IData)(vlSelf->__Vfunc_grant_param_from_acquire__8__acquire_param))) {
                        vlSelf->__Vfunc_grant_param_from_acquire__8__Vfuncout 
                            = ((IData)(vlSelf->__Vfunc_grant_param_from_acquire__8__grant_exclusive)
                                ? 0U : 1U);
                        goto __Vlabel8;
                    } else if ((2U == (IData)(vlSelf->__Vfunc_grant_param_from_acquire__8__acquire_param))) {
                        vlSelf->__Vfunc_grant_param_from_acquire__8__Vfuncout 
                            = ((IData)(vlSelf->__Vfunc_grant_param_from_acquire__8__grant_exclusive)
                                ? 0U : 1U);
                        goto __Vlabel8;
                    } else {
                        vlSelf->__Vfunc_grant_param_from_acquire__8__Vfuncout = 1U;
                        goto __Vlabel8;
                    }
                    __Vlabel8: ;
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
                        goto __Vlabel9;
                    } else if ((1U == (IData)(vlSelf->__Vfunc_grant_param_from_acquire__9__acquire_param))) {
                        vlSelf->__Vfunc_grant_param_from_acquire__9__Vfuncout 
                            = ((IData)(vlSelf->__Vfunc_grant_param_from_acquire__9__grant_exclusive)
                                ? 0U : 1U);
                        goto __Vlabel9;
                    } else if ((2U == (IData)(vlSelf->__Vfunc_grant_param_from_acquire__9__acquire_param))) {
                        vlSelf->__Vfunc_grant_param_from_acquire__9__Vfuncout 
                            = ((IData)(vlSelf->__Vfunc_grant_param_from_acquire__9__grant_exclusive)
                                ? 0U : 1U);
                        goto __Vlabel9;
                    } else {
                        vlSelf->__Vfunc_grant_param_from_acquire__9__Vfuncout = 1U;
                        goto __Vlabel9;
                    }
                    __Vlabel9: ;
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
                goto __Vlabel10;
            }
            vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk2__DOT__i 
                = ((IData)(1U) + vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk2__DOT__i);
        }
        __Vlabel10: ;
    }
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
                            goto __Vlabel11;
                        } else if ((1U == (IData)(vlSelf->__Vfunc_acquire_to_cxl_read_opcode__7__tl_param))) {
                            vlSelf->__Vfunc_acquire_to_cxl_read_opcode__7__Vfuncout = 1U;
                            goto __Vlabel11;
                        } else if ((2U == (IData)(vlSelf->__Vfunc_acquire_to_cxl_read_opcode__7__tl_param))) {
                            vlSelf->__Vfunc_acquire_to_cxl_read_opcode__7__Vfuncout = 4U;
                            goto __Vlabel11;
                        } else {
                            vlSelf->__Vfunc_acquire_to_cxl_read_opcode__7__Vfuncout = 2U;
                            goto __Vlabel11;
                        }
                        __Vlabel11: ;
                    }
                }(), (IData)(vlSelf->__Vfunc_acquire_to_cxl_read_opcode__7__Vfuncout))
                      : 2U));
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_ready 
        = ((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__tracker_alloc_valid) 
           & ((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__enable_coherence) 
              | ((4U == (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_opcode)) 
                 | (0U == (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_opcode)))));
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__needs_grant_ack 
        = ((4U == (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_d_opcode)) 
           | (5U == (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_d_opcode)));
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ch_a_fire 
        = ((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_valid) 
           & (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_ready));
}
