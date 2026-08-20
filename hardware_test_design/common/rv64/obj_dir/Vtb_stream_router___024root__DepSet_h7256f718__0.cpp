// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_stream_router.h for the primary calling header

#include "Vtb_stream_router__pch.h"
#include "Vtb_stream_router___024root.h"

VlCoroutine Vtb_stream_router___024root___eval_initial__TOP__Vtiming__0(Vtb_stream_router___024root* vlSelf);
VlCoroutine Vtb_stream_router___024root___eval_initial__TOP__Vtiming__1(Vtb_stream_router___024root* vlSelf);
VlCoroutine Vtb_stream_router___024root___eval_initial__TOP__Vtiming__2(Vtb_stream_router___024root* vlSelf);

void Vtb_stream_router___024root___eval_initial(Vtb_stream_router___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_stream_router__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_stream_router___024root___eval_initial\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    Vtb_stream_router___024root___eval_initial__TOP__Vtiming__0(vlSelf);
    Vtb_stream_router___024root___eval_initial__TOP__Vtiming__1(vlSelf);
    Vtb_stream_router___024root___eval_initial__TOP__Vtiming__2(vlSelf);
    vlSelfRef.__Vtrigprevexpr___TOP__tb_stream_router__DOT__clk__0 
        = vlSelfRef.tb_stream_router__DOT__clk;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_stream_router__DOT__rst_n__0 
        = vlSelfRef.tb_stream_router__DOT__rst_n;
}

extern const VlWide<16>/*511:0*/ Vtb_stream_router__ConstPool__CONST_h93e1b771_0;

VL_INLINE_OPT VlCoroutine Vtb_stream_router___024root___eval_initial__TOP__Vtiming__0(Vtb_stream_router___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_stream_router__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_stream_router___024root___eval_initial__TOP__Vtiming__0\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Init
    IData/*31:0*/ tb_stream_router__DOT__test_num;
    tb_stream_router__DOT__test_num = 0;
    VlWide<16>/*511:0*/ tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din;
    VL_ZERO_W(512, tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din);
    VlWide<16>/*511:0*/ tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout;
    VL_ZERO_W(512, tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout);
    CData/*1:0*/ tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__resp;
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__resp = 0;
    VlWide<16>/*511:0*/ tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din;
    VL_ZERO_W(512, tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din);
    VlWide<16>/*511:0*/ tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout;
    VL_ZERO_W(512, tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout);
    CData/*1:0*/ tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__resp;
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__resp = 0;
    VlWide<16>/*511:0*/ tb_stream_router__DOT__unnamedblk7__DOT__dout;
    VL_ZERO_W(512, tb_stream_router__DOT__unnamedblk7__DOT__dout);
    CData/*1:0*/ tb_stream_router__DOT__unnamedblk7__DOT__resp;
    tb_stream_router__DOT__unnamedblk7__DOT__resp = 0;
    VlWide<16>/*511:0*/ __Vtask_tb_stream_router__DOT__write_beat__0__data;
    VL_ZERO_W(512, __Vtask_tb_stream_router__DOT__write_beat__0__data);
    IData/*31:0*/ __Vtask_tb_stream_router__DOT__write_beat__0__cnt;
    __Vtask_tb_stream_router__DOT__write_beat__0__cnt = 0;
    VlWide<16>/*511:0*/ __Vtask_tb_stream_router__DOT__read_beat__1__data;
    VL_ZERO_W(512, __Vtask_tb_stream_router__DOT__read_beat__1__data);
    CData/*1:0*/ __Vtask_tb_stream_router__DOT__read_beat__1__resp;
    __Vtask_tb_stream_router__DOT__read_beat__1__resp = 0;
    std::string __Vtask_tb_stream_router__DOT__check__2__name;
    CData/*0:0*/ __Vtask_tb_stream_router__DOT__check__2__cond;
    __Vtask_tb_stream_router__DOT__check__2__cond = 0;
    std::string __Vtask_tb_stream_router__DOT__check__3__name;
    CData/*0:0*/ __Vtask_tb_stream_router__DOT__check__3__cond;
    __Vtask_tb_stream_router__DOT__check__3__cond = 0;
    std::string __Vtask_tb_stream_router__DOT__check__4__name;
    CData/*0:0*/ __Vtask_tb_stream_router__DOT__check__4__cond;
    __Vtask_tb_stream_router__DOT__check__4__cond = 0;
    VlWide<16>/*511:0*/ __Vtask_tb_stream_router__DOT__write_beat__5__data;
    VL_ZERO_W(512, __Vtask_tb_stream_router__DOT__write_beat__5__data);
    IData/*31:0*/ __Vtask_tb_stream_router__DOT__write_beat__5__cnt;
    __Vtask_tb_stream_router__DOT__write_beat__5__cnt = 0;
    std::string __Vtask_tb_stream_router__DOT__check__6__name;
    CData/*0:0*/ __Vtask_tb_stream_router__DOT__check__6__cond;
    __Vtask_tb_stream_router__DOT__check__6__cond = 0;
    VlWide<16>/*511:0*/ __Vtask_tb_stream_router__DOT__read_beat__7__data;
    VL_ZERO_W(512, __Vtask_tb_stream_router__DOT__read_beat__7__data);
    CData/*1:0*/ __Vtask_tb_stream_router__DOT__read_beat__7__resp;
    __Vtask_tb_stream_router__DOT__read_beat__7__resp = 0;
    std::string __Vtask_tb_stream_router__DOT__check__8__name;
    CData/*0:0*/ __Vtask_tb_stream_router__DOT__check__8__cond;
    __Vtask_tb_stream_router__DOT__check__8__cond = 0;
    std::string __Vtask_tb_stream_router__DOT__check__9__name;
    CData/*0:0*/ __Vtask_tb_stream_router__DOT__check__9__cond;
    __Vtask_tb_stream_router__DOT__check__9__cond = 0;
    VlWide<16>/*511:0*/ __Vtask_tb_stream_router__DOT__read_beat__10__data;
    VL_ZERO_W(512, __Vtask_tb_stream_router__DOT__read_beat__10__data);
    CData/*1:0*/ __Vtask_tb_stream_router__DOT__read_beat__10__resp;
    __Vtask_tb_stream_router__DOT__read_beat__10__resp = 0;
    std::string __Vtask_tb_stream_router__DOT__check__11__name;
    CData/*0:0*/ __Vtask_tb_stream_router__DOT__check__11__cond;
    __Vtask_tb_stream_router__DOT__check__11__cond = 0;
    std::string __Vtask_tb_stream_router__DOT__check__12__name;
    CData/*0:0*/ __Vtask_tb_stream_router__DOT__check__12__cond;
    __Vtask_tb_stream_router__DOT__check__12__cond = 0;
    // Body
    vlSelfRef.tb_stream_router__DOT__wi_awvalid = 0U;
    vlSelfRef.tb_stream_router__DOT__wi_wvalid = 0U;
    vlSelfRef.tb_stream_router__DOT__wi_bready = 0U;
    vlSelfRef.tb_stream_router__DOT__rs_arvalid = 0U;
    vlSelfRef.tb_stream_router__DOT__rs_rready = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         233);
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         233);
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         233);
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         233);
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         233);
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         233);
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         233);
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         233);
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         233);
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         233);
    vlSelfRef.tb_stream_router__DOT__rst_n = 1U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         233);
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         233);
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         233);
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         233);
    VL_WRITEF_NX("==== T1: FIFO-only fast path ====\n[%0t] start of T1, rst_n=%0b clk=%0b\n",0,
                 64,VL_TIME_UNITED_Q(1000),-9,1,(IData)(vlSelfRef.tb_stream_router__DOT__rst_n),
                 1,vlSelfRef.tb_stream_router__DOT__clk);
    tb_stream_router__DOT__test_num = 1U;
    vlSelfRef.tb_stream_router__DOT__spill_writes = 0U;
    VL_WRITEF_NX("[%0t] T1 iter 0\n",0,64,VL_TIME_UNITED_Q(1000),
                 -9);
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[1U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[1U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[2U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[2U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[3U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[3U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[4U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[4U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[5U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[5U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[6U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[6U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[7U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[7U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[8U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[8U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[9U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[9U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xaU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xaU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xbU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xbU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xcU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xcU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xdU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xdU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xeU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xeU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xfU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xfU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0U] = 0xcafe0000U;
    __Vtask_tb_stream_router__DOT__write_beat__0__data[0U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[1U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[1U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[2U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[2U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[3U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[3U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[4U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[4U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[5U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[5U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[6U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[6U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[7U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[7U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[8U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[8U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[9U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[9U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[0xaU] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xaU];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[0xbU] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xbU];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[0xcU] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xcU];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[0xdU] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xdU];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[0xeU] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xeU];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[0xfU] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xfU];
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         197);
    vlSelfRef.tb_stream_router__DOT__wi_awvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__wi_wvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[0U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[1U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[1U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[2U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[2U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[3U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[3U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[4U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[4U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[5U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[5U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[6U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[6U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[7U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[7U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[8U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[8U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[9U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[9U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xaU] 
        = __Vtask_tb_stream_router__DOT__write_beat__0__data[0xaU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xbU] 
        = __Vtask_tb_stream_router__DOT__write_beat__0__data[0xbU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xcU] 
        = __Vtask_tb_stream_router__DOT__write_beat__0__data[0xcU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xdU] 
        = __Vtask_tb_stream_router__DOT__write_beat__0__data[0xdU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xeU] 
        = __Vtask_tb_stream_router__DOT__write_beat__0__data[0xeU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xfU] 
        = __Vtask_tb_stream_router__DOT__write_beat__0__data[0xfU];
    vlSelfRef.tb_stream_router__DOT__wi_bready = 1U;
    __Vtask_tb_stream_router__DOT__write_beat__0__cnt = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         200);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__wi_awready)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             202);
        __Vtask_tb_stream_router__DOT__write_beat__0__cnt 
            = ((IData)(1U) + __Vtask_tb_stream_router__DOT__write_beat__0__cnt);
        if (VL_UNLIKELY(VL_LTS_III(32, 0x64U, __Vtask_tb_stream_router__DOT__write_beat__0__cnt))) {
            VL_WRITEF_NX("[%0t] HANG: awvalid=%0b wvalid=%0b awready=%0b wready=%0b\n",0,
                         64,VL_TIME_UNITED_Q(1000),
                         -9,1,(IData)(vlSelfRef.tb_stream_router__DOT__wi_awvalid),
                         1,vlSelfRef.tb_stream_router__DOT__wi_wvalid,
                         1,(IData)(vlSelfRef.tb_stream_router__DOT__wi_awready),
                         1,vlSelfRef.tb_stream_router__DOT__wi_awready);
            VL_FINISH_MT("tb/tb_stream_router.sv", 207, "");
        }
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         210);
    vlSelfRef.tb_stream_router__DOT__wi_awvalid = 0U;
    vlSelfRef.tb_stream_router__DOT__wi_wvalid = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         211);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__b_pending)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             212);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         213);
    vlSelfRef.tb_stream_router__DOT__wi_bready = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         217);
    vlSelfRef.tb_stream_router__DOT__rs_arvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__rs_rready = 1U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         218);
    while (vlSelfRef.tb_stream_router__DOT__rs_rvalid) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             219);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         220);
    vlSelfRef.tb_stream_router__DOT__rs_arvalid = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         221);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__rs_rvalid)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             222);
    }
    __Vtask_tb_stream_router__DOT__read_beat__1__data[0U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[1U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[1U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[2U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[2U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[3U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[3U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[4U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[4U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[5U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[5U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[6U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[6U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[7U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[7U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[8U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[8U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[9U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[9U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[0xaU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xaU];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[0xbU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xbU];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[0xcU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xcU];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[0xdU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xdU];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[0xeU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xeU];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[0xfU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xfU];
    __Vtask_tb_stream_router__DOT__read_beat__1__resp 
        = vlSelfRef.tb_stream_router__DOT__rs_rresp;
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         224);
    vlSelfRef.tb_stream_router__DOT__rs_rready = 0U;
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[0U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[0U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[1U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[1U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[2U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[2U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[3U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[3U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[4U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[4U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[5U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[5U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[6U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[6U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[7U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[7U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[8U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[8U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[9U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[9U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[0xaU] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[0xaU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[0xbU] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[0xbU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[0xcU] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[0xcU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[0xdU] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[0xdU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[0xeU] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[0xeU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[0xfU] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[0xfU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__resp 
        = __Vtask_tb_stream_router__DOT__read_beat__1__resp;
    __Vtask_tb_stream_router__DOT__check__2__cond = 
        (0xcafe0000U == tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[0U]);
    __Vtask_tb_stream_router__DOT__check__2__name = 
        std::string{"FIFO beat 0 data match"};
    if (__Vtask_tb_stream_router__DOT__check__2__cond) {
        VL_WRITEF_NX("PASS test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__2__name));
    } else {
        VL_WRITEF_NX("FAIL test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__2__name));
        vlSelfRef.tb_stream_router__DOT__errors = ((IData)(1U) 
                                                   + vlSelfRef.tb_stream_router__DOT__errors);
    }
    __Vtask_tb_stream_router__DOT__check__3__cond = 
        (0U == (IData)(tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__resp));
    __Vtask_tb_stream_router__DOT__check__3__name = 
        std::string{"FIFO beat 0 OKAY"};
    if (__Vtask_tb_stream_router__DOT__check__3__cond) {
        VL_WRITEF_NX("PASS test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__3__name));
    } else {
        VL_WRITEF_NX("FAIL test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__3__name));
        vlSelfRef.tb_stream_router__DOT__errors = ((IData)(1U) 
                                                   + vlSelfRef.tb_stream_router__DOT__errors);
    }
    VL_WRITEF_NX("[%0t] T1 iter 1\n",0,64,VL_TIME_UNITED_Q(1000),
                 -9);
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[1U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[1U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[2U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[2U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[3U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[3U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[4U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[4U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[5U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[5U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[6U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[6U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[7U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[7U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[8U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[8U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[9U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[9U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xaU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xaU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xbU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xbU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xcU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xcU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xdU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xdU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xeU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xeU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xfU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xfU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0U] = 0xcafe0001U;
    __Vtask_tb_stream_router__DOT__write_beat__0__data[0U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[1U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[1U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[2U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[2U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[3U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[3U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[4U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[4U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[5U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[5U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[6U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[6U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[7U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[7U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[8U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[8U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[9U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[9U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[0xaU] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xaU];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[0xbU] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xbU];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[0xcU] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xcU];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[0xdU] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xdU];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[0xeU] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xeU];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[0xfU] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xfU];
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         197);
    vlSelfRef.tb_stream_router__DOT__wi_awvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__wi_wvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[0U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[1U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[1U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[2U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[2U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[3U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[3U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[4U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[4U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[5U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[5U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[6U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[6U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[7U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[7U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[8U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[8U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[9U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[9U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xaU] 
        = __Vtask_tb_stream_router__DOT__write_beat__0__data[0xaU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xbU] 
        = __Vtask_tb_stream_router__DOT__write_beat__0__data[0xbU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xcU] 
        = __Vtask_tb_stream_router__DOT__write_beat__0__data[0xcU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xdU] 
        = __Vtask_tb_stream_router__DOT__write_beat__0__data[0xdU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xeU] 
        = __Vtask_tb_stream_router__DOT__write_beat__0__data[0xeU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xfU] 
        = __Vtask_tb_stream_router__DOT__write_beat__0__data[0xfU];
    vlSelfRef.tb_stream_router__DOT__wi_bready = 1U;
    __Vtask_tb_stream_router__DOT__write_beat__0__cnt = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         200);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__wi_awready)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             202);
        __Vtask_tb_stream_router__DOT__write_beat__0__cnt 
            = ((IData)(1U) + __Vtask_tb_stream_router__DOT__write_beat__0__cnt);
        if (VL_UNLIKELY(VL_LTS_III(32, 0x64U, __Vtask_tb_stream_router__DOT__write_beat__0__cnt))) {
            VL_WRITEF_NX("[%0t] HANG: awvalid=%0b wvalid=%0b awready=%0b wready=%0b\n",0,
                         64,VL_TIME_UNITED_Q(1000),
                         -9,1,(IData)(vlSelfRef.tb_stream_router__DOT__wi_awvalid),
                         1,vlSelfRef.tb_stream_router__DOT__wi_wvalid,
                         1,(IData)(vlSelfRef.tb_stream_router__DOT__wi_awready),
                         1,vlSelfRef.tb_stream_router__DOT__wi_awready);
            VL_FINISH_MT("tb/tb_stream_router.sv", 207, "");
        }
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         210);
    vlSelfRef.tb_stream_router__DOT__wi_awvalid = 0U;
    vlSelfRef.tb_stream_router__DOT__wi_wvalid = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         211);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__b_pending)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             212);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         213);
    vlSelfRef.tb_stream_router__DOT__wi_bready = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         217);
    vlSelfRef.tb_stream_router__DOT__rs_arvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__rs_rready = 1U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         218);
    while (vlSelfRef.tb_stream_router__DOT__rs_rvalid) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             219);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         220);
    vlSelfRef.tb_stream_router__DOT__rs_arvalid = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         221);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__rs_rvalid)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             222);
    }
    __Vtask_tb_stream_router__DOT__read_beat__1__data[0U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[1U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[1U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[2U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[2U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[3U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[3U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[4U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[4U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[5U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[5U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[6U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[6U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[7U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[7U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[8U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[8U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[9U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[9U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[0xaU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xaU];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[0xbU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xbU];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[0xcU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xcU];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[0xdU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xdU];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[0xeU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xeU];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[0xfU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xfU];
    __Vtask_tb_stream_router__DOT__read_beat__1__resp 
        = vlSelfRef.tb_stream_router__DOT__rs_rresp;
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         224);
    vlSelfRef.tb_stream_router__DOT__rs_rready = 0U;
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[0U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[0U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[1U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[1U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[2U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[2U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[3U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[3U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[4U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[4U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[5U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[5U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[6U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[6U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[7U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[7U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[8U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[8U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[9U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[9U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[0xaU] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[0xaU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[0xbU] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[0xbU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[0xcU] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[0xcU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[0xdU] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[0xdU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[0xeU] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[0xeU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[0xfU] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[0xfU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__resp 
        = __Vtask_tb_stream_router__DOT__read_beat__1__resp;
    __Vtask_tb_stream_router__DOT__check__2__cond = 
        (0xcafe0001U == tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[0U]);
    __Vtask_tb_stream_router__DOT__check__2__name = 
        std::string{"FIFO beat 1 data match"};
    if (__Vtask_tb_stream_router__DOT__check__2__cond) {
        VL_WRITEF_NX("PASS test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__2__name));
    } else {
        VL_WRITEF_NX("FAIL test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__2__name));
        vlSelfRef.tb_stream_router__DOT__errors = ((IData)(1U) 
                                                   + vlSelfRef.tb_stream_router__DOT__errors);
    }
    __Vtask_tb_stream_router__DOT__check__3__cond = 
        (0U == (IData)(tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__resp));
    __Vtask_tb_stream_router__DOT__check__3__name = 
        std::string{"FIFO beat 1 OKAY"};
    if (__Vtask_tb_stream_router__DOT__check__3__cond) {
        VL_WRITEF_NX("PASS test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__3__name));
    } else {
        VL_WRITEF_NX("FAIL test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__3__name));
        vlSelfRef.tb_stream_router__DOT__errors = ((IData)(1U) 
                                                   + vlSelfRef.tb_stream_router__DOT__errors);
    }
    VL_WRITEF_NX("[%0t] T1 iter 2\n",0,64,VL_TIME_UNITED_Q(1000),
                 -9);
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[1U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[1U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[2U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[2U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[3U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[3U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[4U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[4U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[5U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[5U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[6U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[6U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[7U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[7U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[8U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[8U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[9U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[9U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xaU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xaU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xbU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xbU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xcU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xcU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xdU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xdU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xeU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xeU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xfU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xfU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0U] = 0xcafe0002U;
    __Vtask_tb_stream_router__DOT__write_beat__0__data[0U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[1U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[1U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[2U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[2U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[3U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[3U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[4U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[4U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[5U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[5U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[6U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[6U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[7U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[7U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[8U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[8U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[9U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[9U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[0xaU] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xaU];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[0xbU] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xbU];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[0xcU] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xcU];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[0xdU] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xdU];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[0xeU] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xeU];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[0xfU] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xfU];
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         197);
    vlSelfRef.tb_stream_router__DOT__wi_awvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__wi_wvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[0U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[1U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[1U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[2U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[2U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[3U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[3U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[4U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[4U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[5U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[5U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[6U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[6U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[7U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[7U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[8U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[8U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[9U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[9U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xaU] 
        = __Vtask_tb_stream_router__DOT__write_beat__0__data[0xaU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xbU] 
        = __Vtask_tb_stream_router__DOT__write_beat__0__data[0xbU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xcU] 
        = __Vtask_tb_stream_router__DOT__write_beat__0__data[0xcU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xdU] 
        = __Vtask_tb_stream_router__DOT__write_beat__0__data[0xdU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xeU] 
        = __Vtask_tb_stream_router__DOT__write_beat__0__data[0xeU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xfU] 
        = __Vtask_tb_stream_router__DOT__write_beat__0__data[0xfU];
    vlSelfRef.tb_stream_router__DOT__wi_bready = 1U;
    __Vtask_tb_stream_router__DOT__write_beat__0__cnt = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         200);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__wi_awready)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             202);
        __Vtask_tb_stream_router__DOT__write_beat__0__cnt 
            = ((IData)(1U) + __Vtask_tb_stream_router__DOT__write_beat__0__cnt);
        if (VL_UNLIKELY(VL_LTS_III(32, 0x64U, __Vtask_tb_stream_router__DOT__write_beat__0__cnt))) {
            VL_WRITEF_NX("[%0t] HANG: awvalid=%0b wvalid=%0b awready=%0b wready=%0b\n",0,
                         64,VL_TIME_UNITED_Q(1000),
                         -9,1,(IData)(vlSelfRef.tb_stream_router__DOT__wi_awvalid),
                         1,vlSelfRef.tb_stream_router__DOT__wi_wvalid,
                         1,(IData)(vlSelfRef.tb_stream_router__DOT__wi_awready),
                         1,vlSelfRef.tb_stream_router__DOT__wi_awready);
            VL_FINISH_MT("tb/tb_stream_router.sv", 207, "");
        }
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         210);
    vlSelfRef.tb_stream_router__DOT__wi_awvalid = 0U;
    vlSelfRef.tb_stream_router__DOT__wi_wvalid = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         211);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__b_pending)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             212);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         213);
    vlSelfRef.tb_stream_router__DOT__wi_bready = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         217);
    vlSelfRef.tb_stream_router__DOT__rs_arvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__rs_rready = 1U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         218);
    while (vlSelfRef.tb_stream_router__DOT__rs_rvalid) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             219);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         220);
    vlSelfRef.tb_stream_router__DOT__rs_arvalid = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         221);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__rs_rvalid)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             222);
    }
    __Vtask_tb_stream_router__DOT__read_beat__1__data[0U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[1U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[1U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[2U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[2U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[3U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[3U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[4U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[4U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[5U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[5U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[6U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[6U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[7U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[7U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[8U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[8U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[9U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[9U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[0xaU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xaU];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[0xbU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xbU];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[0xcU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xcU];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[0xdU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xdU];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[0xeU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xeU];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[0xfU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xfU];
    __Vtask_tb_stream_router__DOT__read_beat__1__resp 
        = vlSelfRef.tb_stream_router__DOT__rs_rresp;
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         224);
    vlSelfRef.tb_stream_router__DOT__rs_rready = 0U;
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[0U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[0U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[1U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[1U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[2U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[2U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[3U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[3U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[4U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[4U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[5U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[5U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[6U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[6U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[7U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[7U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[8U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[8U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[9U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[9U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[0xaU] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[0xaU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[0xbU] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[0xbU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[0xcU] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[0xcU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[0xdU] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[0xdU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[0xeU] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[0xeU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[0xfU] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[0xfU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__resp 
        = __Vtask_tb_stream_router__DOT__read_beat__1__resp;
    __Vtask_tb_stream_router__DOT__check__2__cond = 
        (0xcafe0002U == tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[0U]);
    __Vtask_tb_stream_router__DOT__check__2__name = 
        std::string{"FIFO beat 2 data match"};
    if (__Vtask_tb_stream_router__DOT__check__2__cond) {
        VL_WRITEF_NX("PASS test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__2__name));
    } else {
        VL_WRITEF_NX("FAIL test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__2__name));
        vlSelfRef.tb_stream_router__DOT__errors = ((IData)(1U) 
                                                   + vlSelfRef.tb_stream_router__DOT__errors);
    }
    __Vtask_tb_stream_router__DOT__check__3__cond = 
        (0U == (IData)(tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__resp));
    __Vtask_tb_stream_router__DOT__check__3__name = 
        std::string{"FIFO beat 2 OKAY"};
    if (__Vtask_tb_stream_router__DOT__check__3__cond) {
        VL_WRITEF_NX("PASS test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__3__name));
    } else {
        VL_WRITEF_NX("FAIL test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__3__name));
        vlSelfRef.tb_stream_router__DOT__errors = ((IData)(1U) 
                                                   + vlSelfRef.tb_stream_router__DOT__errors);
    }
    VL_WRITEF_NX("[%0t] T1 iter 3\n",0,64,VL_TIME_UNITED_Q(1000),
                 -9);
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[1U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[1U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[2U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[2U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[3U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[3U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[4U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[4U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[5U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[5U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[6U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[6U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[7U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[7U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[8U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[8U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[9U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[9U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xaU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xaU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xbU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xbU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xcU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xcU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xdU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xdU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xeU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xeU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xfU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xfU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0U] = 0xcafe0003U;
    __Vtask_tb_stream_router__DOT__write_beat__0__data[0U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[1U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[1U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[2U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[2U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[3U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[3U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[4U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[4U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[5U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[5U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[6U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[6U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[7U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[7U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[8U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[8U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[9U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[9U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[0xaU] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xaU];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[0xbU] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xbU];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[0xcU] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xcU];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[0xdU] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xdU];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[0xeU] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xeU];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[0xfU] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xfU];
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         197);
    vlSelfRef.tb_stream_router__DOT__wi_awvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__wi_wvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[0U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[1U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[1U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[2U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[2U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[3U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[3U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[4U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[4U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[5U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[5U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[6U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[6U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[7U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[7U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[8U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[8U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[9U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[9U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xaU] 
        = __Vtask_tb_stream_router__DOT__write_beat__0__data[0xaU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xbU] 
        = __Vtask_tb_stream_router__DOT__write_beat__0__data[0xbU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xcU] 
        = __Vtask_tb_stream_router__DOT__write_beat__0__data[0xcU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xdU] 
        = __Vtask_tb_stream_router__DOT__write_beat__0__data[0xdU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xeU] 
        = __Vtask_tb_stream_router__DOT__write_beat__0__data[0xeU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xfU] 
        = __Vtask_tb_stream_router__DOT__write_beat__0__data[0xfU];
    vlSelfRef.tb_stream_router__DOT__wi_bready = 1U;
    __Vtask_tb_stream_router__DOT__write_beat__0__cnt = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         200);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__wi_awready)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             202);
        __Vtask_tb_stream_router__DOT__write_beat__0__cnt 
            = ((IData)(1U) + __Vtask_tb_stream_router__DOT__write_beat__0__cnt);
        if (VL_UNLIKELY(VL_LTS_III(32, 0x64U, __Vtask_tb_stream_router__DOT__write_beat__0__cnt))) {
            VL_WRITEF_NX("[%0t] HANG: awvalid=%0b wvalid=%0b awready=%0b wready=%0b\n",0,
                         64,VL_TIME_UNITED_Q(1000),
                         -9,1,(IData)(vlSelfRef.tb_stream_router__DOT__wi_awvalid),
                         1,vlSelfRef.tb_stream_router__DOT__wi_wvalid,
                         1,(IData)(vlSelfRef.tb_stream_router__DOT__wi_awready),
                         1,vlSelfRef.tb_stream_router__DOT__wi_awready);
            VL_FINISH_MT("tb/tb_stream_router.sv", 207, "");
        }
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         210);
    vlSelfRef.tb_stream_router__DOT__wi_awvalid = 0U;
    vlSelfRef.tb_stream_router__DOT__wi_wvalid = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         211);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__b_pending)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             212);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         213);
    vlSelfRef.tb_stream_router__DOT__wi_bready = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         217);
    vlSelfRef.tb_stream_router__DOT__rs_arvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__rs_rready = 1U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         218);
    while (vlSelfRef.tb_stream_router__DOT__rs_rvalid) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             219);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         220);
    vlSelfRef.tb_stream_router__DOT__rs_arvalid = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         221);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__rs_rvalid)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             222);
    }
    __Vtask_tb_stream_router__DOT__read_beat__1__data[0U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[1U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[1U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[2U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[2U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[3U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[3U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[4U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[4U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[5U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[5U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[6U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[6U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[7U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[7U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[8U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[8U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[9U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[9U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[0xaU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xaU];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[0xbU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xbU];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[0xcU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xcU];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[0xdU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xdU];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[0xeU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xeU];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[0xfU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xfU];
    __Vtask_tb_stream_router__DOT__read_beat__1__resp 
        = vlSelfRef.tb_stream_router__DOT__rs_rresp;
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         224);
    vlSelfRef.tb_stream_router__DOT__rs_rready = 0U;
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[0U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[0U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[1U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[1U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[2U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[2U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[3U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[3U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[4U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[4U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[5U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[5U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[6U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[6U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[7U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[7U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[8U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[8U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[9U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[9U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[0xaU] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[0xaU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[0xbU] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[0xbU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[0xcU] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[0xcU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[0xdU] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[0xdU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[0xeU] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[0xeU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[0xfU] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[0xfU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__resp 
        = __Vtask_tb_stream_router__DOT__read_beat__1__resp;
    __Vtask_tb_stream_router__DOT__check__2__cond = 
        (0xcafe0003U == tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[0U]);
    __Vtask_tb_stream_router__DOT__check__2__name = 
        std::string{"FIFO beat 3 data match"};
    if (__Vtask_tb_stream_router__DOT__check__2__cond) {
        VL_WRITEF_NX("PASS test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__2__name));
    } else {
        VL_WRITEF_NX("FAIL test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__2__name));
        vlSelfRef.tb_stream_router__DOT__errors = ((IData)(1U) 
                                                   + vlSelfRef.tb_stream_router__DOT__errors);
    }
    __Vtask_tb_stream_router__DOT__check__3__cond = 
        (0U == (IData)(tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__resp));
    __Vtask_tb_stream_router__DOT__check__3__name = 
        std::string{"FIFO beat 3 OKAY"};
    if (__Vtask_tb_stream_router__DOT__check__3__cond) {
        VL_WRITEF_NX("PASS test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__3__name));
    } else {
        VL_WRITEF_NX("FAIL test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__3__name));
        vlSelfRef.tb_stream_router__DOT__errors = ((IData)(1U) 
                                                   + vlSelfRef.tb_stream_router__DOT__errors);
    }
    VL_WRITEF_NX("[%0t] T1 iter 4\n",0,64,VL_TIME_UNITED_Q(1000),
                 -9);
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[1U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[1U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[2U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[2U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[3U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[3U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[4U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[4U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[5U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[5U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[6U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[6U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[7U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[7U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[8U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[8U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[9U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[9U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xaU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xaU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xbU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xbU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xcU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xcU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xdU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xdU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xeU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xeU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xfU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xfU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0U] = 0xcafe0004U;
    __Vtask_tb_stream_router__DOT__write_beat__0__data[0U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[1U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[1U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[2U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[2U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[3U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[3U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[4U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[4U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[5U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[5U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[6U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[6U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[7U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[7U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[8U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[8U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[9U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[9U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[0xaU] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xaU];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[0xbU] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xbU];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[0xcU] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xcU];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[0xdU] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xdU];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[0xeU] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xeU];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[0xfU] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xfU];
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         197);
    vlSelfRef.tb_stream_router__DOT__wi_awvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__wi_wvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[0U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[1U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[1U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[2U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[2U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[3U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[3U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[4U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[4U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[5U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[5U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[6U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[6U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[7U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[7U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[8U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[8U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[9U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[9U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xaU] 
        = __Vtask_tb_stream_router__DOT__write_beat__0__data[0xaU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xbU] 
        = __Vtask_tb_stream_router__DOT__write_beat__0__data[0xbU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xcU] 
        = __Vtask_tb_stream_router__DOT__write_beat__0__data[0xcU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xdU] 
        = __Vtask_tb_stream_router__DOT__write_beat__0__data[0xdU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xeU] 
        = __Vtask_tb_stream_router__DOT__write_beat__0__data[0xeU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xfU] 
        = __Vtask_tb_stream_router__DOT__write_beat__0__data[0xfU];
    vlSelfRef.tb_stream_router__DOT__wi_bready = 1U;
    __Vtask_tb_stream_router__DOT__write_beat__0__cnt = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         200);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__wi_awready)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             202);
        __Vtask_tb_stream_router__DOT__write_beat__0__cnt 
            = ((IData)(1U) + __Vtask_tb_stream_router__DOT__write_beat__0__cnt);
        if (VL_UNLIKELY(VL_LTS_III(32, 0x64U, __Vtask_tb_stream_router__DOT__write_beat__0__cnt))) {
            VL_WRITEF_NX("[%0t] HANG: awvalid=%0b wvalid=%0b awready=%0b wready=%0b\n",0,
                         64,VL_TIME_UNITED_Q(1000),
                         -9,1,(IData)(vlSelfRef.tb_stream_router__DOT__wi_awvalid),
                         1,vlSelfRef.tb_stream_router__DOT__wi_wvalid,
                         1,(IData)(vlSelfRef.tb_stream_router__DOT__wi_awready),
                         1,vlSelfRef.tb_stream_router__DOT__wi_awready);
            VL_FINISH_MT("tb/tb_stream_router.sv", 207, "");
        }
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         210);
    vlSelfRef.tb_stream_router__DOT__wi_awvalid = 0U;
    vlSelfRef.tb_stream_router__DOT__wi_wvalid = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         211);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__b_pending)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             212);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         213);
    vlSelfRef.tb_stream_router__DOT__wi_bready = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         217);
    vlSelfRef.tb_stream_router__DOT__rs_arvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__rs_rready = 1U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         218);
    while (vlSelfRef.tb_stream_router__DOT__rs_rvalid) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             219);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         220);
    vlSelfRef.tb_stream_router__DOT__rs_arvalid = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         221);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__rs_rvalid)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             222);
    }
    __Vtask_tb_stream_router__DOT__read_beat__1__data[0U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[1U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[1U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[2U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[2U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[3U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[3U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[4U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[4U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[5U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[5U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[6U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[6U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[7U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[7U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[8U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[8U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[9U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[9U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[0xaU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xaU];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[0xbU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xbU];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[0xcU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xcU];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[0xdU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xdU];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[0xeU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xeU];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[0xfU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xfU];
    __Vtask_tb_stream_router__DOT__read_beat__1__resp 
        = vlSelfRef.tb_stream_router__DOT__rs_rresp;
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         224);
    vlSelfRef.tb_stream_router__DOT__rs_rready = 0U;
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[0U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[0U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[1U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[1U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[2U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[2U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[3U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[3U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[4U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[4U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[5U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[5U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[6U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[6U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[7U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[7U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[8U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[8U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[9U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[9U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[0xaU] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[0xaU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[0xbU] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[0xbU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[0xcU] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[0xcU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[0xdU] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[0xdU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[0xeU] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[0xeU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[0xfU] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[0xfU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__resp 
        = __Vtask_tb_stream_router__DOT__read_beat__1__resp;
    __Vtask_tb_stream_router__DOT__check__2__cond = 
        (0xcafe0004U == tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[0U]);
    __Vtask_tb_stream_router__DOT__check__2__name = 
        std::string{"FIFO beat 4 data match"};
    if (__Vtask_tb_stream_router__DOT__check__2__cond) {
        VL_WRITEF_NX("PASS test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__2__name));
    } else {
        VL_WRITEF_NX("FAIL test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__2__name));
        vlSelfRef.tb_stream_router__DOT__errors = ((IData)(1U) 
                                                   + vlSelfRef.tb_stream_router__DOT__errors);
    }
    __Vtask_tb_stream_router__DOT__check__3__cond = 
        (0U == (IData)(tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__resp));
    __Vtask_tb_stream_router__DOT__check__3__name = 
        std::string{"FIFO beat 4 OKAY"};
    if (__Vtask_tb_stream_router__DOT__check__3__cond) {
        VL_WRITEF_NX("PASS test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__3__name));
    } else {
        VL_WRITEF_NX("FAIL test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__3__name));
        vlSelfRef.tb_stream_router__DOT__errors = ((IData)(1U) 
                                                   + vlSelfRef.tb_stream_router__DOT__errors);
    }
    VL_WRITEF_NX("[%0t] T1 iter 5\n",0,64,VL_TIME_UNITED_Q(1000),
                 -9);
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[1U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[1U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[2U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[2U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[3U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[3U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[4U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[4U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[5U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[5U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[6U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[6U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[7U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[7U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[8U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[8U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[9U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[9U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xaU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xaU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xbU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xbU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xcU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xcU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xdU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xdU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xeU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xeU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xfU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xfU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0U] = 0xcafe0005U;
    __Vtask_tb_stream_router__DOT__write_beat__0__data[0U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[1U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[1U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[2U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[2U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[3U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[3U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[4U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[4U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[5U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[5U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[6U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[6U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[7U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[7U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[8U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[8U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[9U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[9U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[0xaU] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xaU];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[0xbU] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xbU];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[0xcU] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xcU];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[0xdU] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xdU];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[0xeU] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xeU];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[0xfU] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xfU];
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         197);
    vlSelfRef.tb_stream_router__DOT__wi_awvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__wi_wvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[0U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[1U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[1U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[2U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[2U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[3U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[3U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[4U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[4U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[5U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[5U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[6U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[6U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[7U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[7U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[8U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[8U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[9U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[9U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xaU] 
        = __Vtask_tb_stream_router__DOT__write_beat__0__data[0xaU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xbU] 
        = __Vtask_tb_stream_router__DOT__write_beat__0__data[0xbU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xcU] 
        = __Vtask_tb_stream_router__DOT__write_beat__0__data[0xcU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xdU] 
        = __Vtask_tb_stream_router__DOT__write_beat__0__data[0xdU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xeU] 
        = __Vtask_tb_stream_router__DOT__write_beat__0__data[0xeU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xfU] 
        = __Vtask_tb_stream_router__DOT__write_beat__0__data[0xfU];
    vlSelfRef.tb_stream_router__DOT__wi_bready = 1U;
    __Vtask_tb_stream_router__DOT__write_beat__0__cnt = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         200);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__wi_awready)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             202);
        __Vtask_tb_stream_router__DOT__write_beat__0__cnt 
            = ((IData)(1U) + __Vtask_tb_stream_router__DOT__write_beat__0__cnt);
        if (VL_UNLIKELY(VL_LTS_III(32, 0x64U, __Vtask_tb_stream_router__DOT__write_beat__0__cnt))) {
            VL_WRITEF_NX("[%0t] HANG: awvalid=%0b wvalid=%0b awready=%0b wready=%0b\n",0,
                         64,VL_TIME_UNITED_Q(1000),
                         -9,1,(IData)(vlSelfRef.tb_stream_router__DOT__wi_awvalid),
                         1,vlSelfRef.tb_stream_router__DOT__wi_wvalid,
                         1,(IData)(vlSelfRef.tb_stream_router__DOT__wi_awready),
                         1,vlSelfRef.tb_stream_router__DOT__wi_awready);
            VL_FINISH_MT("tb/tb_stream_router.sv", 207, "");
        }
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         210);
    vlSelfRef.tb_stream_router__DOT__wi_awvalid = 0U;
    vlSelfRef.tb_stream_router__DOT__wi_wvalid = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         211);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__b_pending)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             212);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         213);
    vlSelfRef.tb_stream_router__DOT__wi_bready = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         217);
    vlSelfRef.tb_stream_router__DOT__rs_arvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__rs_rready = 1U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         218);
    while (vlSelfRef.tb_stream_router__DOT__rs_rvalid) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             219);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         220);
    vlSelfRef.tb_stream_router__DOT__rs_arvalid = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         221);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__rs_rvalid)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             222);
    }
    __Vtask_tb_stream_router__DOT__read_beat__1__data[0U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[1U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[1U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[2U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[2U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[3U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[3U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[4U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[4U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[5U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[5U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[6U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[6U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[7U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[7U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[8U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[8U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[9U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[9U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[0xaU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xaU];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[0xbU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xbU];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[0xcU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xcU];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[0xdU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xdU];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[0xeU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xeU];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[0xfU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xfU];
    __Vtask_tb_stream_router__DOT__read_beat__1__resp 
        = vlSelfRef.tb_stream_router__DOT__rs_rresp;
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         224);
    vlSelfRef.tb_stream_router__DOT__rs_rready = 0U;
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[0U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[0U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[1U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[1U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[2U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[2U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[3U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[3U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[4U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[4U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[5U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[5U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[6U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[6U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[7U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[7U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[8U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[8U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[9U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[9U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[0xaU] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[0xaU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[0xbU] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[0xbU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[0xcU] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[0xcU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[0xdU] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[0xdU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[0xeU] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[0xeU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[0xfU] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[0xfU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__resp 
        = __Vtask_tb_stream_router__DOT__read_beat__1__resp;
    __Vtask_tb_stream_router__DOT__check__2__cond = 
        (0xcafe0005U == tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[0U]);
    __Vtask_tb_stream_router__DOT__check__2__name = 
        std::string{"FIFO beat 5 data match"};
    if (__Vtask_tb_stream_router__DOT__check__2__cond) {
        VL_WRITEF_NX("PASS test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__2__name));
    } else {
        VL_WRITEF_NX("FAIL test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__2__name));
        vlSelfRef.tb_stream_router__DOT__errors = ((IData)(1U) 
                                                   + vlSelfRef.tb_stream_router__DOT__errors);
    }
    __Vtask_tb_stream_router__DOT__check__3__cond = 
        (0U == (IData)(tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__resp));
    __Vtask_tb_stream_router__DOT__check__3__name = 
        std::string{"FIFO beat 5 OKAY"};
    if (__Vtask_tb_stream_router__DOT__check__3__cond) {
        VL_WRITEF_NX("PASS test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__3__name));
    } else {
        VL_WRITEF_NX("FAIL test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__3__name));
        vlSelfRef.tb_stream_router__DOT__errors = ((IData)(1U) 
                                                   + vlSelfRef.tb_stream_router__DOT__errors);
    }
    VL_WRITEF_NX("[%0t] T1 iter 6\n",0,64,VL_TIME_UNITED_Q(1000),
                 -9);
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[1U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[1U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[2U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[2U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[3U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[3U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[4U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[4U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[5U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[5U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[6U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[6U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[7U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[7U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[8U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[8U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[9U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[9U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xaU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xaU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xbU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xbU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xcU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xcU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xdU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xdU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xeU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xeU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xfU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xfU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0U] = 0xcafe0006U;
    __Vtask_tb_stream_router__DOT__write_beat__0__data[0U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[1U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[1U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[2U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[2U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[3U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[3U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[4U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[4U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[5U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[5U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[6U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[6U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[7U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[7U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[8U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[8U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[9U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[9U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[0xaU] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xaU];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[0xbU] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xbU];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[0xcU] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xcU];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[0xdU] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xdU];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[0xeU] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xeU];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[0xfU] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xfU];
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         197);
    vlSelfRef.tb_stream_router__DOT__wi_awvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__wi_wvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[0U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[1U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[1U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[2U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[2U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[3U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[3U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[4U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[4U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[5U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[5U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[6U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[6U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[7U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[7U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[8U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[8U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[9U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[9U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xaU] 
        = __Vtask_tb_stream_router__DOT__write_beat__0__data[0xaU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xbU] 
        = __Vtask_tb_stream_router__DOT__write_beat__0__data[0xbU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xcU] 
        = __Vtask_tb_stream_router__DOT__write_beat__0__data[0xcU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xdU] 
        = __Vtask_tb_stream_router__DOT__write_beat__0__data[0xdU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xeU] 
        = __Vtask_tb_stream_router__DOT__write_beat__0__data[0xeU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xfU] 
        = __Vtask_tb_stream_router__DOT__write_beat__0__data[0xfU];
    vlSelfRef.tb_stream_router__DOT__wi_bready = 1U;
    __Vtask_tb_stream_router__DOT__write_beat__0__cnt = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         200);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__wi_awready)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             202);
        __Vtask_tb_stream_router__DOT__write_beat__0__cnt 
            = ((IData)(1U) + __Vtask_tb_stream_router__DOT__write_beat__0__cnt);
        if (VL_UNLIKELY(VL_LTS_III(32, 0x64U, __Vtask_tb_stream_router__DOT__write_beat__0__cnt))) {
            VL_WRITEF_NX("[%0t] HANG: awvalid=%0b wvalid=%0b awready=%0b wready=%0b\n",0,
                         64,VL_TIME_UNITED_Q(1000),
                         -9,1,(IData)(vlSelfRef.tb_stream_router__DOT__wi_awvalid),
                         1,vlSelfRef.tb_stream_router__DOT__wi_wvalid,
                         1,(IData)(vlSelfRef.tb_stream_router__DOT__wi_awready),
                         1,vlSelfRef.tb_stream_router__DOT__wi_awready);
            VL_FINISH_MT("tb/tb_stream_router.sv", 207, "");
        }
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         210);
    vlSelfRef.tb_stream_router__DOT__wi_awvalid = 0U;
    vlSelfRef.tb_stream_router__DOT__wi_wvalid = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         211);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__b_pending)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             212);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         213);
    vlSelfRef.tb_stream_router__DOT__wi_bready = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         217);
    vlSelfRef.tb_stream_router__DOT__rs_arvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__rs_rready = 1U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         218);
    while (vlSelfRef.tb_stream_router__DOT__rs_rvalid) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             219);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         220);
    vlSelfRef.tb_stream_router__DOT__rs_arvalid = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         221);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__rs_rvalid)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             222);
    }
    __Vtask_tb_stream_router__DOT__read_beat__1__data[0U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[1U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[1U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[2U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[2U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[3U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[3U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[4U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[4U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[5U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[5U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[6U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[6U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[7U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[7U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[8U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[8U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[9U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[9U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[0xaU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xaU];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[0xbU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xbU];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[0xcU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xcU];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[0xdU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xdU];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[0xeU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xeU];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[0xfU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xfU];
    __Vtask_tb_stream_router__DOT__read_beat__1__resp 
        = vlSelfRef.tb_stream_router__DOT__rs_rresp;
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         224);
    vlSelfRef.tb_stream_router__DOT__rs_rready = 0U;
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[0U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[0U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[1U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[1U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[2U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[2U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[3U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[3U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[4U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[4U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[5U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[5U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[6U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[6U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[7U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[7U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[8U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[8U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[9U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[9U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[0xaU] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[0xaU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[0xbU] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[0xbU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[0xcU] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[0xcU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[0xdU] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[0xdU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[0xeU] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[0xeU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[0xfU] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[0xfU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__resp 
        = __Vtask_tb_stream_router__DOT__read_beat__1__resp;
    __Vtask_tb_stream_router__DOT__check__2__cond = 
        (0xcafe0006U == tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[0U]);
    __Vtask_tb_stream_router__DOT__check__2__name = 
        std::string{"FIFO beat 6 data match"};
    if (__Vtask_tb_stream_router__DOT__check__2__cond) {
        VL_WRITEF_NX("PASS test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__2__name));
    } else {
        VL_WRITEF_NX("FAIL test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__2__name));
        vlSelfRef.tb_stream_router__DOT__errors = ((IData)(1U) 
                                                   + vlSelfRef.tb_stream_router__DOT__errors);
    }
    __Vtask_tb_stream_router__DOT__check__3__cond = 
        (0U == (IData)(tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__resp));
    __Vtask_tb_stream_router__DOT__check__3__name = 
        std::string{"FIFO beat 6 OKAY"};
    if (__Vtask_tb_stream_router__DOT__check__3__cond) {
        VL_WRITEF_NX("PASS test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__3__name));
    } else {
        VL_WRITEF_NX("FAIL test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__3__name));
        vlSelfRef.tb_stream_router__DOT__errors = ((IData)(1U) 
                                                   + vlSelfRef.tb_stream_router__DOT__errors);
    }
    VL_WRITEF_NX("[%0t] T1 iter 7\n",0,64,VL_TIME_UNITED_Q(1000),
                 -9);
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[1U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[1U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[2U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[2U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[3U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[3U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[4U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[4U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[5U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[5U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[6U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[6U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[7U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[7U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[8U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[8U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[9U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[9U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xaU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xaU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xbU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xbU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xcU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xcU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xdU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xdU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xeU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xeU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xfU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xfU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0U] = 0xcafe0007U;
    __Vtask_tb_stream_router__DOT__write_beat__0__data[0U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[1U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[1U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[2U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[2U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[3U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[3U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[4U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[4U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[5U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[5U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[6U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[6U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[7U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[7U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[8U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[8U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[9U] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[9U];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[0xaU] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xaU];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[0xbU] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xbU];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[0xcU] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xcU];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[0xdU] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xdU];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[0xeU] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xeU];
    __Vtask_tb_stream_router__DOT__write_beat__0__data[0xfU] 
        = tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__din[0xfU];
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         197);
    vlSelfRef.tb_stream_router__DOT__wi_awvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__wi_wvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[0U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[1U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[1U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[2U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[2U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[3U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[3U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[4U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[4U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[5U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[5U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[6U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[6U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[7U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[7U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[8U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[8U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[9U] = 
        __Vtask_tb_stream_router__DOT__write_beat__0__data[9U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xaU] 
        = __Vtask_tb_stream_router__DOT__write_beat__0__data[0xaU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xbU] 
        = __Vtask_tb_stream_router__DOT__write_beat__0__data[0xbU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xcU] 
        = __Vtask_tb_stream_router__DOT__write_beat__0__data[0xcU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xdU] 
        = __Vtask_tb_stream_router__DOT__write_beat__0__data[0xdU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xeU] 
        = __Vtask_tb_stream_router__DOT__write_beat__0__data[0xeU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xfU] 
        = __Vtask_tb_stream_router__DOT__write_beat__0__data[0xfU];
    vlSelfRef.tb_stream_router__DOT__wi_bready = 1U;
    __Vtask_tb_stream_router__DOT__write_beat__0__cnt = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         200);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__wi_awready)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             202);
        __Vtask_tb_stream_router__DOT__write_beat__0__cnt 
            = ((IData)(1U) + __Vtask_tb_stream_router__DOT__write_beat__0__cnt);
        if (VL_UNLIKELY(VL_LTS_III(32, 0x64U, __Vtask_tb_stream_router__DOT__write_beat__0__cnt))) {
            VL_WRITEF_NX("[%0t] HANG: awvalid=%0b wvalid=%0b awready=%0b wready=%0b\n",0,
                         64,VL_TIME_UNITED_Q(1000),
                         -9,1,(IData)(vlSelfRef.tb_stream_router__DOT__wi_awvalid),
                         1,vlSelfRef.tb_stream_router__DOT__wi_wvalid,
                         1,(IData)(vlSelfRef.tb_stream_router__DOT__wi_awready),
                         1,vlSelfRef.tb_stream_router__DOT__wi_awready);
            VL_FINISH_MT("tb/tb_stream_router.sv", 207, "");
        }
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         210);
    vlSelfRef.tb_stream_router__DOT__wi_awvalid = 0U;
    vlSelfRef.tb_stream_router__DOT__wi_wvalid = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         211);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__b_pending)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             212);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         213);
    vlSelfRef.tb_stream_router__DOT__wi_bready = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         217);
    vlSelfRef.tb_stream_router__DOT__rs_arvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__rs_rready = 1U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         218);
    while (vlSelfRef.tb_stream_router__DOT__rs_rvalid) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             219);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         220);
    vlSelfRef.tb_stream_router__DOT__rs_arvalid = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         221);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__rs_rvalid)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             222);
    }
    __Vtask_tb_stream_router__DOT__read_beat__1__data[0U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[1U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[1U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[2U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[2U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[3U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[3U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[4U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[4U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[5U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[5U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[6U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[6U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[7U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[7U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[8U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[8U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[9U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[9U];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[0xaU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xaU];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[0xbU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xbU];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[0xcU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xcU];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[0xdU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xdU];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[0xeU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xeU];
    __Vtask_tb_stream_router__DOT__read_beat__1__data[0xfU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xfU];
    __Vtask_tb_stream_router__DOT__read_beat__1__resp 
        = vlSelfRef.tb_stream_router__DOT__rs_rresp;
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         224);
    vlSelfRef.tb_stream_router__DOT__rs_rready = 0U;
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[0U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[0U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[1U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[1U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[2U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[2U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[3U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[3U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[4U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[4U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[5U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[5U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[6U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[6U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[7U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[7U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[8U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[8U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[9U] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[9U];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[0xaU] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[0xaU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[0xbU] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[0xbU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[0xcU] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[0xcU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[0xdU] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[0xdU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[0xeU] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[0xeU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[0xfU] 
        = __Vtask_tb_stream_router__DOT__read_beat__1__data[0xfU];
    tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__resp 
        = __Vtask_tb_stream_router__DOT__read_beat__1__resp;
    __Vtask_tb_stream_router__DOT__check__2__cond = 
        (0xcafe0007U == tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__dout[0U]);
    __Vtask_tb_stream_router__DOT__check__2__name = 
        std::string{"FIFO beat 7 data match"};
    if (__Vtask_tb_stream_router__DOT__check__2__cond) {
        VL_WRITEF_NX("PASS test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__2__name));
    } else {
        VL_WRITEF_NX("FAIL test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__2__name));
        vlSelfRef.tb_stream_router__DOT__errors = ((IData)(1U) 
                                                   + vlSelfRef.tb_stream_router__DOT__errors);
    }
    __Vtask_tb_stream_router__DOT__check__3__cond = 
        (0U == (IData)(tb_stream_router__DOT__unnamedblk1__DOT__unnamedblk2__DOT__resp));
    __Vtask_tb_stream_router__DOT__check__3__name = 
        std::string{"FIFO beat 7 OKAY"};
    if (__Vtask_tb_stream_router__DOT__check__3__cond) {
        VL_WRITEF_NX("PASS test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__3__name));
    } else {
        VL_WRITEF_NX("FAIL test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__3__name));
        vlSelfRef.tb_stream_router__DOT__errors = ((IData)(1U) 
                                                   + vlSelfRef.tb_stream_router__DOT__errors);
    }
    __Vtask_tb_stream_router__DOT__check__4__cond = 
        (0U == vlSelfRef.tb_stream_router__DOT__spill_writes);
    __Vtask_tb_stream_router__DOT__check__4__name = 
        std::string{"T1 no spill"};
    if (__Vtask_tb_stream_router__DOT__check__4__cond) {
        VL_WRITEF_NX("PASS test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__4__name));
    } else {
        VL_WRITEF_NX("FAIL test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__4__name));
        vlSelfRef.tb_stream_router__DOT__errors = ((IData)(1U) 
                                                   + vlSelfRef.tb_stream_router__DOT__errors);
    }
    VL_WRITEF_NX("==== T2: spill trigger ====\n",0);
    tb_stream_router__DOT__test_num = 2U;
    vlSelfRef.tb_stream_router__DOT__spill_writes = 0U;
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[1U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[1U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[2U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[2U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[3U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[3U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[4U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[4U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[5U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[5U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[6U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[6U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[7U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[7U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[8U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[8U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[9U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[9U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xaU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xaU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xbU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xbU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xcU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xcU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xdU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xdU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xeU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xeU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xfU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xfU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0U] = 0xbeef0000U;
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[1U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[1U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[2U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[2U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[3U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[3U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[4U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[4U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[5U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[5U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[6U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[6U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[7U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[7U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[8U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[8U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[9U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[9U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xaU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xaU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xbU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xbU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xcU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xcU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xdU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xdU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xeU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xeU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xfU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xfU];
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         197);
    vlSelfRef.tb_stream_router__DOT__wi_awvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__wi_wvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[0U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[1U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[1U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[2U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[2U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[3U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[3U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[4U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[4U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[5U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[5U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[6U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[6U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[7U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[7U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[8U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[8U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[9U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[9U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xaU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xaU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xbU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xbU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xcU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xcU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xdU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xdU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xeU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xeU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xfU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xfU];
    vlSelfRef.tb_stream_router__DOT__wi_bready = 1U;
    __Vtask_tb_stream_router__DOT__write_beat__5__cnt = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         200);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__wi_awready)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             202);
        __Vtask_tb_stream_router__DOT__write_beat__5__cnt 
            = ((IData)(1U) + __Vtask_tb_stream_router__DOT__write_beat__5__cnt);
        if (VL_UNLIKELY(VL_LTS_III(32, 0x64U, __Vtask_tb_stream_router__DOT__write_beat__5__cnt))) {
            VL_WRITEF_NX("[%0t] HANG: awvalid=%0b wvalid=%0b awready=%0b wready=%0b\n",0,
                         64,VL_TIME_UNITED_Q(1000),
                         -9,1,(IData)(vlSelfRef.tb_stream_router__DOT__wi_awvalid),
                         1,vlSelfRef.tb_stream_router__DOT__wi_wvalid,
                         1,(IData)(vlSelfRef.tb_stream_router__DOT__wi_awready),
                         1,vlSelfRef.tb_stream_router__DOT__wi_awready);
            VL_FINISH_MT("tb/tb_stream_router.sv", 207, "");
        }
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         210);
    vlSelfRef.tb_stream_router__DOT__wi_awvalid = 0U;
    vlSelfRef.tb_stream_router__DOT__wi_wvalid = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         211);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__b_pending)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             212);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         213);
    vlSelfRef.tb_stream_router__DOT__wi_bready = 0U;
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[1U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[1U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[2U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[2U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[3U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[3U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[4U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[4U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[5U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[5U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[6U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[6U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[7U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[7U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[8U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[8U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[9U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[9U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xaU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xaU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xbU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xbU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xcU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xcU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xdU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xdU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xeU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xeU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xfU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xfU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0U] = 0xbeef0001U;
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[1U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[1U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[2U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[2U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[3U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[3U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[4U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[4U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[5U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[5U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[6U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[6U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[7U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[7U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[8U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[8U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[9U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[9U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xaU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xaU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xbU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xbU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xcU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xcU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xdU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xdU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xeU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xeU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xfU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xfU];
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         197);
    vlSelfRef.tb_stream_router__DOT__wi_awvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__wi_wvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[0U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[1U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[1U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[2U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[2U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[3U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[3U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[4U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[4U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[5U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[5U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[6U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[6U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[7U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[7U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[8U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[8U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[9U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[9U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xaU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xaU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xbU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xbU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xcU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xcU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xdU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xdU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xeU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xeU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xfU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xfU];
    vlSelfRef.tb_stream_router__DOT__wi_bready = 1U;
    __Vtask_tb_stream_router__DOT__write_beat__5__cnt = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         200);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__wi_awready)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             202);
        __Vtask_tb_stream_router__DOT__write_beat__5__cnt 
            = ((IData)(1U) + __Vtask_tb_stream_router__DOT__write_beat__5__cnt);
        if (VL_UNLIKELY(VL_LTS_III(32, 0x64U, __Vtask_tb_stream_router__DOT__write_beat__5__cnt))) {
            VL_WRITEF_NX("[%0t] HANG: awvalid=%0b wvalid=%0b awready=%0b wready=%0b\n",0,
                         64,VL_TIME_UNITED_Q(1000),
                         -9,1,(IData)(vlSelfRef.tb_stream_router__DOT__wi_awvalid),
                         1,vlSelfRef.tb_stream_router__DOT__wi_wvalid,
                         1,(IData)(vlSelfRef.tb_stream_router__DOT__wi_awready),
                         1,vlSelfRef.tb_stream_router__DOT__wi_awready);
            VL_FINISH_MT("tb/tb_stream_router.sv", 207, "");
        }
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         210);
    vlSelfRef.tb_stream_router__DOT__wi_awvalid = 0U;
    vlSelfRef.tb_stream_router__DOT__wi_wvalid = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         211);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__b_pending)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             212);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         213);
    vlSelfRef.tb_stream_router__DOT__wi_bready = 0U;
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[1U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[1U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[2U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[2U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[3U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[3U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[4U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[4U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[5U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[5U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[6U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[6U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[7U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[7U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[8U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[8U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[9U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[9U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xaU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xaU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xbU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xbU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xcU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xcU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xdU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xdU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xeU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xeU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xfU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xfU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0U] = 0xbeef0002U;
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[1U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[1U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[2U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[2U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[3U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[3U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[4U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[4U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[5U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[5U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[6U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[6U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[7U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[7U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[8U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[8U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[9U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[9U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xaU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xaU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xbU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xbU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xcU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xcU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xdU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xdU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xeU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xeU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xfU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xfU];
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         197);
    vlSelfRef.tb_stream_router__DOT__wi_awvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__wi_wvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[0U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[1U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[1U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[2U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[2U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[3U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[3U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[4U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[4U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[5U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[5U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[6U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[6U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[7U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[7U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[8U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[8U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[9U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[9U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xaU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xaU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xbU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xbU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xcU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xcU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xdU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xdU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xeU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xeU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xfU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xfU];
    vlSelfRef.tb_stream_router__DOT__wi_bready = 1U;
    __Vtask_tb_stream_router__DOT__write_beat__5__cnt = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         200);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__wi_awready)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             202);
        __Vtask_tb_stream_router__DOT__write_beat__5__cnt 
            = ((IData)(1U) + __Vtask_tb_stream_router__DOT__write_beat__5__cnt);
        if (VL_UNLIKELY(VL_LTS_III(32, 0x64U, __Vtask_tb_stream_router__DOT__write_beat__5__cnt))) {
            VL_WRITEF_NX("[%0t] HANG: awvalid=%0b wvalid=%0b awready=%0b wready=%0b\n",0,
                         64,VL_TIME_UNITED_Q(1000),
                         -9,1,(IData)(vlSelfRef.tb_stream_router__DOT__wi_awvalid),
                         1,vlSelfRef.tb_stream_router__DOT__wi_wvalid,
                         1,(IData)(vlSelfRef.tb_stream_router__DOT__wi_awready),
                         1,vlSelfRef.tb_stream_router__DOT__wi_awready);
            VL_FINISH_MT("tb/tb_stream_router.sv", 207, "");
        }
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         210);
    vlSelfRef.tb_stream_router__DOT__wi_awvalid = 0U;
    vlSelfRef.tb_stream_router__DOT__wi_wvalid = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         211);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__b_pending)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             212);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         213);
    vlSelfRef.tb_stream_router__DOT__wi_bready = 0U;
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[1U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[1U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[2U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[2U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[3U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[3U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[4U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[4U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[5U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[5U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[6U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[6U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[7U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[7U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[8U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[8U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[9U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[9U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xaU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xaU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xbU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xbU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xcU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xcU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xdU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xdU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xeU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xeU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xfU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xfU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0U] = 0xbeef0003U;
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[1U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[1U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[2U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[2U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[3U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[3U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[4U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[4U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[5U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[5U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[6U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[6U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[7U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[7U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[8U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[8U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[9U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[9U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xaU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xaU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xbU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xbU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xcU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xcU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xdU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xdU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xeU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xeU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xfU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xfU];
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         197);
    vlSelfRef.tb_stream_router__DOT__wi_awvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__wi_wvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[0U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[1U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[1U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[2U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[2U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[3U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[3U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[4U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[4U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[5U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[5U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[6U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[6U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[7U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[7U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[8U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[8U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[9U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[9U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xaU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xaU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xbU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xbU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xcU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xcU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xdU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xdU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xeU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xeU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xfU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xfU];
    vlSelfRef.tb_stream_router__DOT__wi_bready = 1U;
    __Vtask_tb_stream_router__DOT__write_beat__5__cnt = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         200);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__wi_awready)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             202);
        __Vtask_tb_stream_router__DOT__write_beat__5__cnt 
            = ((IData)(1U) + __Vtask_tb_stream_router__DOT__write_beat__5__cnt);
        if (VL_UNLIKELY(VL_LTS_III(32, 0x64U, __Vtask_tb_stream_router__DOT__write_beat__5__cnt))) {
            VL_WRITEF_NX("[%0t] HANG: awvalid=%0b wvalid=%0b awready=%0b wready=%0b\n",0,
                         64,VL_TIME_UNITED_Q(1000),
                         -9,1,(IData)(vlSelfRef.tb_stream_router__DOT__wi_awvalid),
                         1,vlSelfRef.tb_stream_router__DOT__wi_wvalid,
                         1,(IData)(vlSelfRef.tb_stream_router__DOT__wi_awready),
                         1,vlSelfRef.tb_stream_router__DOT__wi_awready);
            VL_FINISH_MT("tb/tb_stream_router.sv", 207, "");
        }
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         210);
    vlSelfRef.tb_stream_router__DOT__wi_awvalid = 0U;
    vlSelfRef.tb_stream_router__DOT__wi_wvalid = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         211);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__b_pending)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             212);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         213);
    vlSelfRef.tb_stream_router__DOT__wi_bready = 0U;
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[1U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[1U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[2U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[2U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[3U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[3U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[4U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[4U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[5U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[5U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[6U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[6U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[7U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[7U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[8U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[8U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[9U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[9U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xaU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xaU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xbU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xbU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xcU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xcU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xdU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xdU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xeU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xeU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xfU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xfU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0U] = 0xbeef0004U;
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[1U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[1U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[2U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[2U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[3U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[3U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[4U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[4U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[5U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[5U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[6U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[6U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[7U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[7U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[8U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[8U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[9U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[9U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xaU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xaU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xbU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xbU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xcU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xcU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xdU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xdU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xeU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xeU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xfU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xfU];
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         197);
    vlSelfRef.tb_stream_router__DOT__wi_awvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__wi_wvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[0U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[1U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[1U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[2U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[2U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[3U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[3U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[4U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[4U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[5U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[5U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[6U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[6U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[7U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[7U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[8U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[8U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[9U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[9U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xaU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xaU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xbU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xbU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xcU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xcU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xdU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xdU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xeU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xeU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xfU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xfU];
    vlSelfRef.tb_stream_router__DOT__wi_bready = 1U;
    __Vtask_tb_stream_router__DOT__write_beat__5__cnt = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         200);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__wi_awready)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             202);
        __Vtask_tb_stream_router__DOT__write_beat__5__cnt 
            = ((IData)(1U) + __Vtask_tb_stream_router__DOT__write_beat__5__cnt);
        if (VL_UNLIKELY(VL_LTS_III(32, 0x64U, __Vtask_tb_stream_router__DOT__write_beat__5__cnt))) {
            VL_WRITEF_NX("[%0t] HANG: awvalid=%0b wvalid=%0b awready=%0b wready=%0b\n",0,
                         64,VL_TIME_UNITED_Q(1000),
                         -9,1,(IData)(vlSelfRef.tb_stream_router__DOT__wi_awvalid),
                         1,vlSelfRef.tb_stream_router__DOT__wi_wvalid,
                         1,(IData)(vlSelfRef.tb_stream_router__DOT__wi_awready),
                         1,vlSelfRef.tb_stream_router__DOT__wi_awready);
            VL_FINISH_MT("tb/tb_stream_router.sv", 207, "");
        }
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         210);
    vlSelfRef.tb_stream_router__DOT__wi_awvalid = 0U;
    vlSelfRef.tb_stream_router__DOT__wi_wvalid = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         211);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__b_pending)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             212);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         213);
    vlSelfRef.tb_stream_router__DOT__wi_bready = 0U;
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[1U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[1U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[2U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[2U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[3U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[3U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[4U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[4U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[5U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[5U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[6U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[6U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[7U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[7U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[8U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[8U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[9U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[9U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xaU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xaU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xbU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xbU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xcU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xcU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xdU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xdU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xeU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xeU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xfU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xfU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0U] = 0xbeef0005U;
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[1U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[1U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[2U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[2U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[3U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[3U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[4U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[4U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[5U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[5U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[6U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[6U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[7U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[7U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[8U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[8U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[9U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[9U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xaU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xaU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xbU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xbU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xcU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xcU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xdU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xdU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xeU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xeU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xfU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xfU];
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         197);
    vlSelfRef.tb_stream_router__DOT__wi_awvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__wi_wvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[0U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[1U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[1U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[2U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[2U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[3U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[3U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[4U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[4U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[5U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[5U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[6U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[6U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[7U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[7U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[8U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[8U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[9U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[9U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xaU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xaU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xbU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xbU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xcU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xcU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xdU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xdU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xeU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xeU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xfU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xfU];
    vlSelfRef.tb_stream_router__DOT__wi_bready = 1U;
    __Vtask_tb_stream_router__DOT__write_beat__5__cnt = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         200);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__wi_awready)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             202);
        __Vtask_tb_stream_router__DOT__write_beat__5__cnt 
            = ((IData)(1U) + __Vtask_tb_stream_router__DOT__write_beat__5__cnt);
        if (VL_UNLIKELY(VL_LTS_III(32, 0x64U, __Vtask_tb_stream_router__DOT__write_beat__5__cnt))) {
            VL_WRITEF_NX("[%0t] HANG: awvalid=%0b wvalid=%0b awready=%0b wready=%0b\n",0,
                         64,VL_TIME_UNITED_Q(1000),
                         -9,1,(IData)(vlSelfRef.tb_stream_router__DOT__wi_awvalid),
                         1,vlSelfRef.tb_stream_router__DOT__wi_wvalid,
                         1,(IData)(vlSelfRef.tb_stream_router__DOT__wi_awready),
                         1,vlSelfRef.tb_stream_router__DOT__wi_awready);
            VL_FINISH_MT("tb/tb_stream_router.sv", 207, "");
        }
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         210);
    vlSelfRef.tb_stream_router__DOT__wi_awvalid = 0U;
    vlSelfRef.tb_stream_router__DOT__wi_wvalid = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         211);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__b_pending)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             212);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         213);
    vlSelfRef.tb_stream_router__DOT__wi_bready = 0U;
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[1U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[1U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[2U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[2U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[3U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[3U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[4U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[4U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[5U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[5U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[6U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[6U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[7U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[7U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[8U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[8U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[9U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[9U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xaU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xaU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xbU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xbU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xcU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xcU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xdU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xdU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xeU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xeU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xfU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xfU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0U] = 0xbeef0006U;
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[1U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[1U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[2U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[2U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[3U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[3U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[4U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[4U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[5U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[5U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[6U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[6U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[7U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[7U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[8U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[8U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[9U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[9U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xaU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xaU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xbU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xbU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xcU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xcU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xdU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xdU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xeU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xeU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xfU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xfU];
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         197);
    vlSelfRef.tb_stream_router__DOT__wi_awvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__wi_wvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[0U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[1U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[1U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[2U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[2U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[3U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[3U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[4U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[4U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[5U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[5U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[6U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[6U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[7U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[7U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[8U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[8U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[9U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[9U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xaU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xaU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xbU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xbU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xcU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xcU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xdU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xdU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xeU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xeU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xfU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xfU];
    vlSelfRef.tb_stream_router__DOT__wi_bready = 1U;
    __Vtask_tb_stream_router__DOT__write_beat__5__cnt = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         200);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__wi_awready)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             202);
        __Vtask_tb_stream_router__DOT__write_beat__5__cnt 
            = ((IData)(1U) + __Vtask_tb_stream_router__DOT__write_beat__5__cnt);
        if (VL_UNLIKELY(VL_LTS_III(32, 0x64U, __Vtask_tb_stream_router__DOT__write_beat__5__cnt))) {
            VL_WRITEF_NX("[%0t] HANG: awvalid=%0b wvalid=%0b awready=%0b wready=%0b\n",0,
                         64,VL_TIME_UNITED_Q(1000),
                         -9,1,(IData)(vlSelfRef.tb_stream_router__DOT__wi_awvalid),
                         1,vlSelfRef.tb_stream_router__DOT__wi_wvalid,
                         1,(IData)(vlSelfRef.tb_stream_router__DOT__wi_awready),
                         1,vlSelfRef.tb_stream_router__DOT__wi_awready);
            VL_FINISH_MT("tb/tb_stream_router.sv", 207, "");
        }
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         210);
    vlSelfRef.tb_stream_router__DOT__wi_awvalid = 0U;
    vlSelfRef.tb_stream_router__DOT__wi_wvalid = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         211);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__b_pending)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             212);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         213);
    vlSelfRef.tb_stream_router__DOT__wi_bready = 0U;
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[1U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[1U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[2U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[2U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[3U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[3U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[4U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[4U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[5U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[5U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[6U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[6U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[7U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[7U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[8U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[8U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[9U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[9U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xaU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xaU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xbU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xbU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xcU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xcU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xdU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xdU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xeU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xeU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xfU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xfU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0U] = 0xbeef0007U;
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[1U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[1U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[2U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[2U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[3U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[3U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[4U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[4U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[5U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[5U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[6U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[6U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[7U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[7U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[8U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[8U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[9U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[9U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xaU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xaU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xbU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xbU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xcU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xcU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xdU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xdU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xeU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xeU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xfU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xfU];
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         197);
    vlSelfRef.tb_stream_router__DOT__wi_awvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__wi_wvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[0U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[1U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[1U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[2U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[2U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[3U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[3U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[4U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[4U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[5U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[5U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[6U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[6U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[7U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[7U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[8U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[8U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[9U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[9U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xaU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xaU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xbU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xbU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xcU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xcU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xdU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xdU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xeU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xeU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xfU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xfU];
    vlSelfRef.tb_stream_router__DOT__wi_bready = 1U;
    __Vtask_tb_stream_router__DOT__write_beat__5__cnt = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         200);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__wi_awready)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             202);
        __Vtask_tb_stream_router__DOT__write_beat__5__cnt 
            = ((IData)(1U) + __Vtask_tb_stream_router__DOT__write_beat__5__cnt);
        if (VL_UNLIKELY(VL_LTS_III(32, 0x64U, __Vtask_tb_stream_router__DOT__write_beat__5__cnt))) {
            VL_WRITEF_NX("[%0t] HANG: awvalid=%0b wvalid=%0b awready=%0b wready=%0b\n",0,
                         64,VL_TIME_UNITED_Q(1000),
                         -9,1,(IData)(vlSelfRef.tb_stream_router__DOT__wi_awvalid),
                         1,vlSelfRef.tb_stream_router__DOT__wi_wvalid,
                         1,(IData)(vlSelfRef.tb_stream_router__DOT__wi_awready),
                         1,vlSelfRef.tb_stream_router__DOT__wi_awready);
            VL_FINISH_MT("tb/tb_stream_router.sv", 207, "");
        }
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         210);
    vlSelfRef.tb_stream_router__DOT__wi_awvalid = 0U;
    vlSelfRef.tb_stream_router__DOT__wi_wvalid = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         211);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__b_pending)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             212);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         213);
    vlSelfRef.tb_stream_router__DOT__wi_bready = 0U;
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[1U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[1U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[2U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[2U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[3U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[3U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[4U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[4U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[5U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[5U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[6U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[6U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[7U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[7U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[8U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[8U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[9U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[9U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xaU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xaU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xbU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xbU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xcU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xcU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xdU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xdU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xeU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xeU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xfU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xfU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0U] = 0xbeef0008U;
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[1U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[1U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[2U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[2U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[3U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[3U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[4U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[4U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[5U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[5U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[6U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[6U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[7U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[7U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[8U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[8U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[9U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[9U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xaU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xaU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xbU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xbU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xcU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xcU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xdU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xdU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xeU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xeU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xfU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xfU];
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         197);
    vlSelfRef.tb_stream_router__DOT__wi_awvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__wi_wvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[0U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[1U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[1U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[2U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[2U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[3U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[3U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[4U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[4U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[5U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[5U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[6U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[6U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[7U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[7U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[8U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[8U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[9U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[9U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xaU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xaU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xbU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xbU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xcU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xcU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xdU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xdU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xeU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xeU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xfU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xfU];
    vlSelfRef.tb_stream_router__DOT__wi_bready = 1U;
    __Vtask_tb_stream_router__DOT__write_beat__5__cnt = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         200);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__wi_awready)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             202);
        __Vtask_tb_stream_router__DOT__write_beat__5__cnt 
            = ((IData)(1U) + __Vtask_tb_stream_router__DOT__write_beat__5__cnt);
        if (VL_UNLIKELY(VL_LTS_III(32, 0x64U, __Vtask_tb_stream_router__DOT__write_beat__5__cnt))) {
            VL_WRITEF_NX("[%0t] HANG: awvalid=%0b wvalid=%0b awready=%0b wready=%0b\n",0,
                         64,VL_TIME_UNITED_Q(1000),
                         -9,1,(IData)(vlSelfRef.tb_stream_router__DOT__wi_awvalid),
                         1,vlSelfRef.tb_stream_router__DOT__wi_wvalid,
                         1,(IData)(vlSelfRef.tb_stream_router__DOT__wi_awready),
                         1,vlSelfRef.tb_stream_router__DOT__wi_awready);
            VL_FINISH_MT("tb/tb_stream_router.sv", 207, "");
        }
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         210);
    vlSelfRef.tb_stream_router__DOT__wi_awvalid = 0U;
    vlSelfRef.tb_stream_router__DOT__wi_wvalid = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         211);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__b_pending)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             212);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         213);
    vlSelfRef.tb_stream_router__DOT__wi_bready = 0U;
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[1U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[1U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[2U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[2U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[3U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[3U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[4U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[4U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[5U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[5U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[6U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[6U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[7U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[7U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[8U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[8U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[9U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[9U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xaU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xaU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xbU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xbU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xcU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xcU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xdU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xdU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xeU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xeU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xfU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xfU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0U] = 0xbeef0009U;
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[1U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[1U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[2U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[2U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[3U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[3U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[4U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[4U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[5U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[5U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[6U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[6U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[7U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[7U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[8U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[8U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[9U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[9U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xaU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xaU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xbU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xbU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xcU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xcU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xdU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xdU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xeU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xeU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xfU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xfU];
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         197);
    vlSelfRef.tb_stream_router__DOT__wi_awvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__wi_wvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[0U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[1U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[1U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[2U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[2U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[3U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[3U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[4U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[4U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[5U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[5U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[6U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[6U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[7U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[7U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[8U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[8U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[9U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[9U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xaU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xaU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xbU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xbU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xcU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xcU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xdU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xdU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xeU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xeU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xfU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xfU];
    vlSelfRef.tb_stream_router__DOT__wi_bready = 1U;
    __Vtask_tb_stream_router__DOT__write_beat__5__cnt = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         200);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__wi_awready)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             202);
        __Vtask_tb_stream_router__DOT__write_beat__5__cnt 
            = ((IData)(1U) + __Vtask_tb_stream_router__DOT__write_beat__5__cnt);
        if (VL_UNLIKELY(VL_LTS_III(32, 0x64U, __Vtask_tb_stream_router__DOT__write_beat__5__cnt))) {
            VL_WRITEF_NX("[%0t] HANG: awvalid=%0b wvalid=%0b awready=%0b wready=%0b\n",0,
                         64,VL_TIME_UNITED_Q(1000),
                         -9,1,(IData)(vlSelfRef.tb_stream_router__DOT__wi_awvalid),
                         1,vlSelfRef.tb_stream_router__DOT__wi_wvalid,
                         1,(IData)(vlSelfRef.tb_stream_router__DOT__wi_awready),
                         1,vlSelfRef.tb_stream_router__DOT__wi_awready);
            VL_FINISH_MT("tb/tb_stream_router.sv", 207, "");
        }
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         210);
    vlSelfRef.tb_stream_router__DOT__wi_awvalid = 0U;
    vlSelfRef.tb_stream_router__DOT__wi_wvalid = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         211);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__b_pending)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             212);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         213);
    vlSelfRef.tb_stream_router__DOT__wi_bready = 0U;
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[1U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[1U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[2U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[2U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[3U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[3U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[4U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[4U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[5U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[5U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[6U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[6U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[7U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[7U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[8U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[8U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[9U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[9U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xaU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xaU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xbU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xbU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xcU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xcU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xdU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xdU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xeU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xeU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xfU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xfU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0U] = 0xbeef000aU;
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[1U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[1U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[2U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[2U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[3U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[3U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[4U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[4U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[5U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[5U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[6U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[6U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[7U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[7U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[8U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[8U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[9U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[9U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xaU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xaU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xbU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xbU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xcU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xcU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xdU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xdU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xeU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xeU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xfU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xfU];
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         197);
    vlSelfRef.tb_stream_router__DOT__wi_awvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__wi_wvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[0U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[1U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[1U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[2U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[2U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[3U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[3U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[4U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[4U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[5U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[5U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[6U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[6U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[7U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[7U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[8U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[8U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[9U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[9U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xaU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xaU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xbU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xbU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xcU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xcU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xdU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xdU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xeU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xeU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xfU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xfU];
    vlSelfRef.tb_stream_router__DOT__wi_bready = 1U;
    __Vtask_tb_stream_router__DOT__write_beat__5__cnt = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         200);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__wi_awready)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             202);
        __Vtask_tb_stream_router__DOT__write_beat__5__cnt 
            = ((IData)(1U) + __Vtask_tb_stream_router__DOT__write_beat__5__cnt);
        if (VL_UNLIKELY(VL_LTS_III(32, 0x64U, __Vtask_tb_stream_router__DOT__write_beat__5__cnt))) {
            VL_WRITEF_NX("[%0t] HANG: awvalid=%0b wvalid=%0b awready=%0b wready=%0b\n",0,
                         64,VL_TIME_UNITED_Q(1000),
                         -9,1,(IData)(vlSelfRef.tb_stream_router__DOT__wi_awvalid),
                         1,vlSelfRef.tb_stream_router__DOT__wi_wvalid,
                         1,(IData)(vlSelfRef.tb_stream_router__DOT__wi_awready),
                         1,vlSelfRef.tb_stream_router__DOT__wi_awready);
            VL_FINISH_MT("tb/tb_stream_router.sv", 207, "");
        }
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         210);
    vlSelfRef.tb_stream_router__DOT__wi_awvalid = 0U;
    vlSelfRef.tb_stream_router__DOT__wi_wvalid = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         211);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__b_pending)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             212);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         213);
    vlSelfRef.tb_stream_router__DOT__wi_bready = 0U;
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[1U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[1U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[2U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[2U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[3U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[3U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[4U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[4U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[5U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[5U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[6U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[6U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[7U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[7U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[8U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[8U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[9U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[9U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xaU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xaU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xbU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xbU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xcU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xcU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xdU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xdU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xeU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xeU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xfU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xfU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0U] = 0xbeef000bU;
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[1U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[1U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[2U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[2U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[3U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[3U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[4U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[4U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[5U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[5U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[6U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[6U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[7U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[7U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[8U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[8U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[9U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[9U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xaU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xaU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xbU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xbU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xcU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xcU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xdU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xdU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xeU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xeU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xfU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xfU];
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         197);
    vlSelfRef.tb_stream_router__DOT__wi_awvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__wi_wvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[0U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[1U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[1U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[2U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[2U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[3U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[3U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[4U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[4U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[5U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[5U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[6U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[6U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[7U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[7U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[8U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[8U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[9U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[9U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xaU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xaU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xbU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xbU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xcU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xcU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xdU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xdU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xeU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xeU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xfU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xfU];
    vlSelfRef.tb_stream_router__DOT__wi_bready = 1U;
    __Vtask_tb_stream_router__DOT__write_beat__5__cnt = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         200);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__wi_awready)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             202);
        __Vtask_tb_stream_router__DOT__write_beat__5__cnt 
            = ((IData)(1U) + __Vtask_tb_stream_router__DOT__write_beat__5__cnt);
        if (VL_UNLIKELY(VL_LTS_III(32, 0x64U, __Vtask_tb_stream_router__DOT__write_beat__5__cnt))) {
            VL_WRITEF_NX("[%0t] HANG: awvalid=%0b wvalid=%0b awready=%0b wready=%0b\n",0,
                         64,VL_TIME_UNITED_Q(1000),
                         -9,1,(IData)(vlSelfRef.tb_stream_router__DOT__wi_awvalid),
                         1,vlSelfRef.tb_stream_router__DOT__wi_wvalid,
                         1,(IData)(vlSelfRef.tb_stream_router__DOT__wi_awready),
                         1,vlSelfRef.tb_stream_router__DOT__wi_awready);
            VL_FINISH_MT("tb/tb_stream_router.sv", 207, "");
        }
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         210);
    vlSelfRef.tb_stream_router__DOT__wi_awvalid = 0U;
    vlSelfRef.tb_stream_router__DOT__wi_wvalid = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         211);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__b_pending)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             212);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         213);
    vlSelfRef.tb_stream_router__DOT__wi_bready = 0U;
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[1U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[1U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[2U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[2U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[3U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[3U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[4U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[4U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[5U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[5U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[6U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[6U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[7U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[7U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[8U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[8U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[9U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[9U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xaU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xaU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xbU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xbU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xcU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xcU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xdU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xdU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xeU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xeU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xfU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xfU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0U] = 0xbeef000cU;
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[1U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[1U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[2U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[2U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[3U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[3U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[4U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[4U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[5U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[5U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[6U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[6U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[7U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[7U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[8U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[8U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[9U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[9U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xaU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xaU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xbU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xbU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xcU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xcU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xdU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xdU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xeU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xeU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xfU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xfU];
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         197);
    vlSelfRef.tb_stream_router__DOT__wi_awvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__wi_wvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[0U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[1U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[1U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[2U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[2U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[3U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[3U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[4U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[4U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[5U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[5U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[6U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[6U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[7U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[7U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[8U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[8U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[9U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[9U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xaU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xaU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xbU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xbU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xcU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xcU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xdU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xdU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xeU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xeU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xfU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xfU];
    vlSelfRef.tb_stream_router__DOT__wi_bready = 1U;
    __Vtask_tb_stream_router__DOT__write_beat__5__cnt = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         200);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__wi_awready)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             202);
        __Vtask_tb_stream_router__DOT__write_beat__5__cnt 
            = ((IData)(1U) + __Vtask_tb_stream_router__DOT__write_beat__5__cnt);
        if (VL_UNLIKELY(VL_LTS_III(32, 0x64U, __Vtask_tb_stream_router__DOT__write_beat__5__cnt))) {
            VL_WRITEF_NX("[%0t] HANG: awvalid=%0b wvalid=%0b awready=%0b wready=%0b\n",0,
                         64,VL_TIME_UNITED_Q(1000),
                         -9,1,(IData)(vlSelfRef.tb_stream_router__DOT__wi_awvalid),
                         1,vlSelfRef.tb_stream_router__DOT__wi_wvalid,
                         1,(IData)(vlSelfRef.tb_stream_router__DOT__wi_awready),
                         1,vlSelfRef.tb_stream_router__DOT__wi_awready);
            VL_FINISH_MT("tb/tb_stream_router.sv", 207, "");
        }
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         210);
    vlSelfRef.tb_stream_router__DOT__wi_awvalid = 0U;
    vlSelfRef.tb_stream_router__DOT__wi_wvalid = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         211);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__b_pending)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             212);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         213);
    vlSelfRef.tb_stream_router__DOT__wi_bready = 0U;
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[1U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[1U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[2U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[2U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[3U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[3U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[4U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[4U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[5U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[5U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[6U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[6U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[7U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[7U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[8U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[8U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[9U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[9U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xaU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xaU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xbU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xbU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xcU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xcU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xdU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xdU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xeU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xeU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xfU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xfU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0U] = 0xbeef000dU;
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[1U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[1U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[2U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[2U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[3U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[3U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[4U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[4U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[5U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[5U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[6U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[6U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[7U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[7U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[8U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[8U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[9U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[9U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xaU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xaU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xbU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xbU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xcU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xcU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xdU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xdU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xeU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xeU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xfU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xfU];
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         197);
    vlSelfRef.tb_stream_router__DOT__wi_awvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__wi_wvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[0U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[1U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[1U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[2U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[2U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[3U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[3U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[4U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[4U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[5U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[5U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[6U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[6U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[7U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[7U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[8U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[8U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[9U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[9U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xaU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xaU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xbU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xbU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xcU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xcU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xdU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xdU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xeU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xeU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xfU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xfU];
    vlSelfRef.tb_stream_router__DOT__wi_bready = 1U;
    __Vtask_tb_stream_router__DOT__write_beat__5__cnt = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         200);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__wi_awready)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             202);
        __Vtask_tb_stream_router__DOT__write_beat__5__cnt 
            = ((IData)(1U) + __Vtask_tb_stream_router__DOT__write_beat__5__cnt);
        if (VL_UNLIKELY(VL_LTS_III(32, 0x64U, __Vtask_tb_stream_router__DOT__write_beat__5__cnt))) {
            VL_WRITEF_NX("[%0t] HANG: awvalid=%0b wvalid=%0b awready=%0b wready=%0b\n",0,
                         64,VL_TIME_UNITED_Q(1000),
                         -9,1,(IData)(vlSelfRef.tb_stream_router__DOT__wi_awvalid),
                         1,vlSelfRef.tb_stream_router__DOT__wi_wvalid,
                         1,(IData)(vlSelfRef.tb_stream_router__DOT__wi_awready),
                         1,vlSelfRef.tb_stream_router__DOT__wi_awready);
            VL_FINISH_MT("tb/tb_stream_router.sv", 207, "");
        }
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         210);
    vlSelfRef.tb_stream_router__DOT__wi_awvalid = 0U;
    vlSelfRef.tb_stream_router__DOT__wi_wvalid = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         211);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__b_pending)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             212);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         213);
    vlSelfRef.tb_stream_router__DOT__wi_bready = 0U;
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[1U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[1U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[2U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[2U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[3U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[3U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[4U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[4U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[5U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[5U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[6U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[6U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[7U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[7U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[8U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[8U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[9U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[9U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xaU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xaU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xbU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xbU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xcU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xcU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xdU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xdU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xeU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xeU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xfU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xfU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0U] = 0xbeef000eU;
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[1U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[1U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[2U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[2U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[3U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[3U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[4U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[4U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[5U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[5U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[6U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[6U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[7U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[7U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[8U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[8U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[9U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[9U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xaU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xaU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xbU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xbU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xcU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xcU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xdU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xdU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xeU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xeU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xfU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xfU];
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         197);
    vlSelfRef.tb_stream_router__DOT__wi_awvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__wi_wvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[0U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[1U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[1U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[2U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[2U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[3U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[3U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[4U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[4U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[5U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[5U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[6U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[6U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[7U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[7U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[8U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[8U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[9U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[9U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xaU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xaU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xbU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xbU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xcU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xcU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xdU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xdU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xeU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xeU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xfU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xfU];
    vlSelfRef.tb_stream_router__DOT__wi_bready = 1U;
    __Vtask_tb_stream_router__DOT__write_beat__5__cnt = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         200);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__wi_awready)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             202);
        __Vtask_tb_stream_router__DOT__write_beat__5__cnt 
            = ((IData)(1U) + __Vtask_tb_stream_router__DOT__write_beat__5__cnt);
        if (VL_UNLIKELY(VL_LTS_III(32, 0x64U, __Vtask_tb_stream_router__DOT__write_beat__5__cnt))) {
            VL_WRITEF_NX("[%0t] HANG: awvalid=%0b wvalid=%0b awready=%0b wready=%0b\n",0,
                         64,VL_TIME_UNITED_Q(1000),
                         -9,1,(IData)(vlSelfRef.tb_stream_router__DOT__wi_awvalid),
                         1,vlSelfRef.tb_stream_router__DOT__wi_wvalid,
                         1,(IData)(vlSelfRef.tb_stream_router__DOT__wi_awready),
                         1,vlSelfRef.tb_stream_router__DOT__wi_awready);
            VL_FINISH_MT("tb/tb_stream_router.sv", 207, "");
        }
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         210);
    vlSelfRef.tb_stream_router__DOT__wi_awvalid = 0U;
    vlSelfRef.tb_stream_router__DOT__wi_wvalid = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         211);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__b_pending)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             212);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         213);
    vlSelfRef.tb_stream_router__DOT__wi_bready = 0U;
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[1U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[1U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[2U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[2U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[3U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[3U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[4U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[4U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[5U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[5U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[6U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[6U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[7U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[7U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[8U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[8U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[9U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[9U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xaU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xaU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xbU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xbU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xcU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xcU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xdU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xdU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xeU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xeU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xfU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xfU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0U] = 0xbeef000fU;
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[1U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[1U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[2U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[2U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[3U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[3U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[4U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[4U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[5U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[5U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[6U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[6U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[7U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[7U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[8U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[8U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[9U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[9U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xaU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xaU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xbU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xbU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xcU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xcU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xdU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xdU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xeU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xeU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xfU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xfU];
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         197);
    vlSelfRef.tb_stream_router__DOT__wi_awvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__wi_wvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[0U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[1U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[1U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[2U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[2U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[3U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[3U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[4U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[4U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[5U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[5U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[6U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[6U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[7U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[7U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[8U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[8U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[9U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[9U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xaU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xaU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xbU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xbU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xcU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xcU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xdU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xdU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xeU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xeU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xfU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xfU];
    vlSelfRef.tb_stream_router__DOT__wi_bready = 1U;
    __Vtask_tb_stream_router__DOT__write_beat__5__cnt = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         200);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__wi_awready)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             202);
        __Vtask_tb_stream_router__DOT__write_beat__5__cnt 
            = ((IData)(1U) + __Vtask_tb_stream_router__DOT__write_beat__5__cnt);
        if (VL_UNLIKELY(VL_LTS_III(32, 0x64U, __Vtask_tb_stream_router__DOT__write_beat__5__cnt))) {
            VL_WRITEF_NX("[%0t] HANG: awvalid=%0b wvalid=%0b awready=%0b wready=%0b\n",0,
                         64,VL_TIME_UNITED_Q(1000),
                         -9,1,(IData)(vlSelfRef.tb_stream_router__DOT__wi_awvalid),
                         1,vlSelfRef.tb_stream_router__DOT__wi_wvalid,
                         1,(IData)(vlSelfRef.tb_stream_router__DOT__wi_awready),
                         1,vlSelfRef.tb_stream_router__DOT__wi_awready);
            VL_FINISH_MT("tb/tb_stream_router.sv", 207, "");
        }
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         210);
    vlSelfRef.tb_stream_router__DOT__wi_awvalid = 0U;
    vlSelfRef.tb_stream_router__DOT__wi_wvalid = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         211);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__b_pending)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             212);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         213);
    vlSelfRef.tb_stream_router__DOT__wi_bready = 0U;
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[1U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[1U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[2U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[2U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[3U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[3U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[4U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[4U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[5U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[5U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[6U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[6U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[7U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[7U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[8U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[8U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[9U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[9U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xaU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xaU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xbU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xbU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xcU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xcU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xdU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xdU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xeU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xeU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xfU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xfU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0U] = 0xbeef0010U;
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[1U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[1U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[2U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[2U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[3U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[3U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[4U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[4U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[5U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[5U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[6U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[6U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[7U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[7U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[8U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[8U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[9U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[9U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xaU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xaU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xbU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xbU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xcU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xcU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xdU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xdU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xeU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xeU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xfU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xfU];
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         197);
    vlSelfRef.tb_stream_router__DOT__wi_awvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__wi_wvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[0U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[1U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[1U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[2U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[2U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[3U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[3U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[4U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[4U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[5U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[5U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[6U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[6U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[7U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[7U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[8U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[8U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[9U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[9U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xaU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xaU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xbU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xbU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xcU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xcU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xdU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xdU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xeU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xeU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xfU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xfU];
    vlSelfRef.tb_stream_router__DOT__wi_bready = 1U;
    __Vtask_tb_stream_router__DOT__write_beat__5__cnt = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         200);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__wi_awready)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             202);
        __Vtask_tb_stream_router__DOT__write_beat__5__cnt 
            = ((IData)(1U) + __Vtask_tb_stream_router__DOT__write_beat__5__cnt);
        if (VL_UNLIKELY(VL_LTS_III(32, 0x64U, __Vtask_tb_stream_router__DOT__write_beat__5__cnt))) {
            VL_WRITEF_NX("[%0t] HANG: awvalid=%0b wvalid=%0b awready=%0b wready=%0b\n",0,
                         64,VL_TIME_UNITED_Q(1000),
                         -9,1,(IData)(vlSelfRef.tb_stream_router__DOT__wi_awvalid),
                         1,vlSelfRef.tb_stream_router__DOT__wi_wvalid,
                         1,(IData)(vlSelfRef.tb_stream_router__DOT__wi_awready),
                         1,vlSelfRef.tb_stream_router__DOT__wi_awready);
            VL_FINISH_MT("tb/tb_stream_router.sv", 207, "");
        }
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         210);
    vlSelfRef.tb_stream_router__DOT__wi_awvalid = 0U;
    vlSelfRef.tb_stream_router__DOT__wi_wvalid = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         211);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__b_pending)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             212);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         213);
    vlSelfRef.tb_stream_router__DOT__wi_bready = 0U;
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[1U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[1U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[2U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[2U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[3U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[3U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[4U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[4U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[5U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[5U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[6U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[6U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[7U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[7U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[8U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[8U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[9U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[9U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xaU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xaU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xbU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xbU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xcU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xcU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xdU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xdU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xeU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xeU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xfU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xfU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0U] = 0xbeef0011U;
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[1U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[1U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[2U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[2U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[3U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[3U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[4U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[4U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[5U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[5U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[6U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[6U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[7U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[7U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[8U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[8U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[9U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[9U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xaU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xaU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xbU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xbU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xcU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xcU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xdU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xdU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xeU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xeU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xfU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xfU];
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         197);
    vlSelfRef.tb_stream_router__DOT__wi_awvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__wi_wvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[0U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[1U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[1U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[2U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[2U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[3U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[3U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[4U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[4U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[5U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[5U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[6U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[6U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[7U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[7U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[8U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[8U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[9U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[9U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xaU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xaU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xbU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xbU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xcU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xcU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xdU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xdU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xeU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xeU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xfU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xfU];
    vlSelfRef.tb_stream_router__DOT__wi_bready = 1U;
    __Vtask_tb_stream_router__DOT__write_beat__5__cnt = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         200);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__wi_awready)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             202);
        __Vtask_tb_stream_router__DOT__write_beat__5__cnt 
            = ((IData)(1U) + __Vtask_tb_stream_router__DOT__write_beat__5__cnt);
        if (VL_UNLIKELY(VL_LTS_III(32, 0x64U, __Vtask_tb_stream_router__DOT__write_beat__5__cnt))) {
            VL_WRITEF_NX("[%0t] HANG: awvalid=%0b wvalid=%0b awready=%0b wready=%0b\n",0,
                         64,VL_TIME_UNITED_Q(1000),
                         -9,1,(IData)(vlSelfRef.tb_stream_router__DOT__wi_awvalid),
                         1,vlSelfRef.tb_stream_router__DOT__wi_wvalid,
                         1,(IData)(vlSelfRef.tb_stream_router__DOT__wi_awready),
                         1,vlSelfRef.tb_stream_router__DOT__wi_awready);
            VL_FINISH_MT("tb/tb_stream_router.sv", 207, "");
        }
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         210);
    vlSelfRef.tb_stream_router__DOT__wi_awvalid = 0U;
    vlSelfRef.tb_stream_router__DOT__wi_wvalid = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         211);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__b_pending)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             212);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         213);
    vlSelfRef.tb_stream_router__DOT__wi_bready = 0U;
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[1U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[1U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[2U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[2U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[3U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[3U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[4U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[4U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[5U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[5U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[6U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[6U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[7U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[7U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[8U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[8U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[9U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[9U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xaU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xaU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xbU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xbU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xcU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xcU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xdU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xdU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xeU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xeU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xfU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xfU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0U] = 0xbeef0012U;
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[1U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[1U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[2U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[2U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[3U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[3U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[4U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[4U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[5U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[5U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[6U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[6U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[7U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[7U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[8U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[8U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[9U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[9U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xaU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xaU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xbU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xbU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xcU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xcU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xdU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xdU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xeU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xeU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xfU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xfU];
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         197);
    vlSelfRef.tb_stream_router__DOT__wi_awvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__wi_wvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[0U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[1U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[1U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[2U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[2U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[3U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[3U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[4U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[4U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[5U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[5U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[6U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[6U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[7U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[7U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[8U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[8U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[9U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[9U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xaU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xaU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xbU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xbU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xcU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xcU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xdU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xdU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xeU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xeU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xfU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xfU];
    vlSelfRef.tb_stream_router__DOT__wi_bready = 1U;
    __Vtask_tb_stream_router__DOT__write_beat__5__cnt = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         200);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__wi_awready)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             202);
        __Vtask_tb_stream_router__DOT__write_beat__5__cnt 
            = ((IData)(1U) + __Vtask_tb_stream_router__DOT__write_beat__5__cnt);
        if (VL_UNLIKELY(VL_LTS_III(32, 0x64U, __Vtask_tb_stream_router__DOT__write_beat__5__cnt))) {
            VL_WRITEF_NX("[%0t] HANG: awvalid=%0b wvalid=%0b awready=%0b wready=%0b\n",0,
                         64,VL_TIME_UNITED_Q(1000),
                         -9,1,(IData)(vlSelfRef.tb_stream_router__DOT__wi_awvalid),
                         1,vlSelfRef.tb_stream_router__DOT__wi_wvalid,
                         1,(IData)(vlSelfRef.tb_stream_router__DOT__wi_awready),
                         1,vlSelfRef.tb_stream_router__DOT__wi_awready);
            VL_FINISH_MT("tb/tb_stream_router.sv", 207, "");
        }
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         210);
    vlSelfRef.tb_stream_router__DOT__wi_awvalid = 0U;
    vlSelfRef.tb_stream_router__DOT__wi_wvalid = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         211);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__b_pending)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             212);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         213);
    vlSelfRef.tb_stream_router__DOT__wi_bready = 0U;
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[1U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[1U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[2U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[2U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[3U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[3U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[4U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[4U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[5U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[5U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[6U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[6U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[7U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[7U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[8U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[8U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[9U] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[9U];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xaU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xaU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xbU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xbU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xcU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xcU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xdU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xdU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xeU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xeU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xfU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xfU];
    tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0U] = 0xbeef0013U;
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[1U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[1U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[2U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[2U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[3U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[3U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[4U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[4U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[5U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[5U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[6U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[6U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[7U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[7U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[8U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[8U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[9U] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[9U];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xaU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xaU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xbU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xbU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xcU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xcU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xdU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xdU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xeU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xeU];
    __Vtask_tb_stream_router__DOT__write_beat__5__data[0xfU] 
        = tb_stream_router__DOT__unnamedblk3__DOT__unnamedblk4__DOT__din[0xfU];
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         197);
    vlSelfRef.tb_stream_router__DOT__wi_awvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__wi_wvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[0U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[1U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[1U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[2U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[2U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[3U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[3U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[4U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[4U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[5U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[5U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[6U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[6U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[7U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[7U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[8U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[8U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[9U] = 
        __Vtask_tb_stream_router__DOT__write_beat__5__data[9U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xaU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xaU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xbU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xbU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xcU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xcU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xdU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xdU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xeU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xeU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xfU] 
        = __Vtask_tb_stream_router__DOT__write_beat__5__data[0xfU];
    vlSelfRef.tb_stream_router__DOT__wi_bready = 1U;
    __Vtask_tb_stream_router__DOT__write_beat__5__cnt = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         200);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__wi_awready)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             202);
        __Vtask_tb_stream_router__DOT__write_beat__5__cnt 
            = ((IData)(1U) + __Vtask_tb_stream_router__DOT__write_beat__5__cnt);
        if (VL_UNLIKELY(VL_LTS_III(32, 0x64U, __Vtask_tb_stream_router__DOT__write_beat__5__cnt))) {
            VL_WRITEF_NX("[%0t] HANG: awvalid=%0b wvalid=%0b awready=%0b wready=%0b\n",0,
                         64,VL_TIME_UNITED_Q(1000),
                         -9,1,(IData)(vlSelfRef.tb_stream_router__DOT__wi_awvalid),
                         1,vlSelfRef.tb_stream_router__DOT__wi_wvalid,
                         1,(IData)(vlSelfRef.tb_stream_router__DOT__wi_awready),
                         1,vlSelfRef.tb_stream_router__DOT__wi_awready);
            VL_FINISH_MT("tb/tb_stream_router.sv", 207, "");
        }
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         210);
    vlSelfRef.tb_stream_router__DOT__wi_awvalid = 0U;
    vlSelfRef.tb_stream_router__DOT__wi_wvalid = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         211);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__b_pending)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             212);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         213);
    vlSelfRef.tb_stream_router__DOT__wi_bready = 0U;
    __Vtask_tb_stream_router__DOT__check__6__cond = 
        VL_LTES_III(32, 4U, vlSelfRef.tb_stream_router__DOT__spill_writes);
    __Vtask_tb_stream_router__DOT__check__6__name = 
        std::string{"T2 spill_writes >= 4"};
    if (__Vtask_tb_stream_router__DOT__check__6__cond) {
        VL_WRITEF_NX("PASS test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__6__name));
    } else {
        VL_WRITEF_NX("FAIL test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__6__name));
        vlSelfRef.tb_stream_router__DOT__errors = ((IData)(1U) 
                                                   + vlSelfRef.tb_stream_router__DOT__errors);
    }
    VL_WRITEF_NX("    spill_writes = %0d\n==== T3: drain (read all 20 beats back) ====\n",0,
                 32,vlSelfRef.tb_stream_router__DOT__spill_writes);
    tb_stream_router__DOT__test_num = 3U;
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         217);
    vlSelfRef.tb_stream_router__DOT__rs_arvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__rs_rready = 1U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         218);
    while (vlSelfRef.tb_stream_router__DOT__rs_rvalid) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             219);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         220);
    vlSelfRef.tb_stream_router__DOT__rs_arvalid = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         221);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__rs_rvalid)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             222);
    }
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[1U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[1U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[2U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[2U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[3U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[3U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[4U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[4U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[5U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[5U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[6U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[6U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[7U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[7U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[8U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[8U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[9U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[9U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xaU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xaU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xbU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xbU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xcU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xcU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xdU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xdU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xeU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xeU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xfU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xfU];
    __Vtask_tb_stream_router__DOT__read_beat__7__resp 
        = vlSelfRef.tb_stream_router__DOT__rs_rresp;
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         224);
    vlSelfRef.tb_stream_router__DOT__rs_rready = 0U;
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[1U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[1U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[2U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[2U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[3U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[3U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[4U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[4U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[5U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[5U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[6U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[6U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[7U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[7U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[8U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[8U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[9U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[9U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xaU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xaU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xbU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xbU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xcU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xcU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xdU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xdU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xeU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xeU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xfU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xfU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__resp 
        = __Vtask_tb_stream_router__DOT__read_beat__7__resp;
    __Vtask_tb_stream_router__DOT__check__8__cond = 
        (0U == (IData)(tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__resp));
    __Vtask_tb_stream_router__DOT__check__8__name = 
        std::string{"drain beat 0 resp"};
    if (__Vtask_tb_stream_router__DOT__check__8__cond) {
        VL_WRITEF_NX("PASS test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__8__name));
    } else {
        VL_WRITEF_NX("FAIL test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__8__name));
        vlSelfRef.tb_stream_router__DOT__errors = ((IData)(1U) 
                                                   + vlSelfRef.tb_stream_router__DOT__errors);
    }
    __Vtask_tb_stream_router__DOT__check__9__cond = 
        (0xbeef0000U == tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0U]);
    __Vtask_tb_stream_router__DOT__check__9__name = 
        std::string{"drain beat 0 data"};
    if (__Vtask_tb_stream_router__DOT__check__9__cond) {
        VL_WRITEF_NX("PASS test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__9__name));
    } else {
        VL_WRITEF_NX("FAIL test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__9__name));
        vlSelfRef.tb_stream_router__DOT__errors = ((IData)(1U) 
                                                   + vlSelfRef.tb_stream_router__DOT__errors);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         217);
    vlSelfRef.tb_stream_router__DOT__rs_arvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__rs_rready = 1U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         218);
    while (vlSelfRef.tb_stream_router__DOT__rs_rvalid) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             219);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         220);
    vlSelfRef.tb_stream_router__DOT__rs_arvalid = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         221);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__rs_rvalid)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             222);
    }
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[1U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[1U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[2U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[2U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[3U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[3U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[4U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[4U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[5U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[5U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[6U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[6U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[7U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[7U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[8U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[8U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[9U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[9U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xaU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xaU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xbU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xbU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xcU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xcU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xdU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xdU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xeU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xeU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xfU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xfU];
    __Vtask_tb_stream_router__DOT__read_beat__7__resp 
        = vlSelfRef.tb_stream_router__DOT__rs_rresp;
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         224);
    vlSelfRef.tb_stream_router__DOT__rs_rready = 0U;
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[1U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[1U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[2U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[2U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[3U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[3U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[4U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[4U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[5U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[5U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[6U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[6U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[7U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[7U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[8U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[8U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[9U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[9U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xaU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xaU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xbU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xbU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xcU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xcU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xdU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xdU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xeU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xeU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xfU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xfU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__resp 
        = __Vtask_tb_stream_router__DOT__read_beat__7__resp;
    __Vtask_tb_stream_router__DOT__check__8__cond = 
        (0U == (IData)(tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__resp));
    __Vtask_tb_stream_router__DOT__check__8__name = 
        std::string{"drain beat 1 resp"};
    if (__Vtask_tb_stream_router__DOT__check__8__cond) {
        VL_WRITEF_NX("PASS test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__8__name));
    } else {
        VL_WRITEF_NX("FAIL test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__8__name));
        vlSelfRef.tb_stream_router__DOT__errors = ((IData)(1U) 
                                                   + vlSelfRef.tb_stream_router__DOT__errors);
    }
    __Vtask_tb_stream_router__DOT__check__9__cond = 
        (0xbeef0001U == tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0U]);
    __Vtask_tb_stream_router__DOT__check__9__name = 
        std::string{"drain beat 1 data"};
    if (__Vtask_tb_stream_router__DOT__check__9__cond) {
        VL_WRITEF_NX("PASS test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__9__name));
    } else {
        VL_WRITEF_NX("FAIL test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__9__name));
        vlSelfRef.tb_stream_router__DOT__errors = ((IData)(1U) 
                                                   + vlSelfRef.tb_stream_router__DOT__errors);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         217);
    vlSelfRef.tb_stream_router__DOT__rs_arvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__rs_rready = 1U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         218);
    while (vlSelfRef.tb_stream_router__DOT__rs_rvalid) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             219);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         220);
    vlSelfRef.tb_stream_router__DOT__rs_arvalid = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         221);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__rs_rvalid)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             222);
    }
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[1U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[1U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[2U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[2U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[3U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[3U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[4U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[4U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[5U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[5U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[6U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[6U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[7U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[7U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[8U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[8U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[9U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[9U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xaU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xaU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xbU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xbU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xcU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xcU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xdU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xdU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xeU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xeU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xfU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xfU];
    __Vtask_tb_stream_router__DOT__read_beat__7__resp 
        = vlSelfRef.tb_stream_router__DOT__rs_rresp;
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         224);
    vlSelfRef.tb_stream_router__DOT__rs_rready = 0U;
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[1U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[1U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[2U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[2U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[3U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[3U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[4U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[4U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[5U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[5U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[6U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[6U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[7U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[7U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[8U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[8U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[9U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[9U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xaU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xaU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xbU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xbU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xcU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xcU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xdU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xdU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xeU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xeU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xfU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xfU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__resp 
        = __Vtask_tb_stream_router__DOT__read_beat__7__resp;
    __Vtask_tb_stream_router__DOT__check__8__cond = 
        (0U == (IData)(tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__resp));
    __Vtask_tb_stream_router__DOT__check__8__name = 
        std::string{"drain beat 2 resp"};
    if (__Vtask_tb_stream_router__DOT__check__8__cond) {
        VL_WRITEF_NX("PASS test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__8__name));
    } else {
        VL_WRITEF_NX("FAIL test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__8__name));
        vlSelfRef.tb_stream_router__DOT__errors = ((IData)(1U) 
                                                   + vlSelfRef.tb_stream_router__DOT__errors);
    }
    __Vtask_tb_stream_router__DOT__check__9__cond = 
        (0xbeef0002U == tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0U]);
    __Vtask_tb_stream_router__DOT__check__9__name = 
        std::string{"drain beat 2 data"};
    if (__Vtask_tb_stream_router__DOT__check__9__cond) {
        VL_WRITEF_NX("PASS test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__9__name));
    } else {
        VL_WRITEF_NX("FAIL test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__9__name));
        vlSelfRef.tb_stream_router__DOT__errors = ((IData)(1U) 
                                                   + vlSelfRef.tb_stream_router__DOT__errors);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         217);
    vlSelfRef.tb_stream_router__DOT__rs_arvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__rs_rready = 1U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         218);
    while (vlSelfRef.tb_stream_router__DOT__rs_rvalid) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             219);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         220);
    vlSelfRef.tb_stream_router__DOT__rs_arvalid = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         221);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__rs_rvalid)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             222);
    }
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[1U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[1U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[2U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[2U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[3U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[3U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[4U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[4U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[5U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[5U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[6U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[6U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[7U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[7U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[8U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[8U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[9U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[9U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xaU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xaU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xbU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xbU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xcU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xcU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xdU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xdU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xeU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xeU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xfU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xfU];
    __Vtask_tb_stream_router__DOT__read_beat__7__resp 
        = vlSelfRef.tb_stream_router__DOT__rs_rresp;
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         224);
    vlSelfRef.tb_stream_router__DOT__rs_rready = 0U;
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[1U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[1U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[2U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[2U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[3U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[3U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[4U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[4U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[5U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[5U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[6U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[6U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[7U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[7U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[8U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[8U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[9U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[9U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xaU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xaU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xbU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xbU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xcU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xcU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xdU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xdU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xeU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xeU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xfU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xfU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__resp 
        = __Vtask_tb_stream_router__DOT__read_beat__7__resp;
    __Vtask_tb_stream_router__DOT__check__8__cond = 
        (0U == (IData)(tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__resp));
    __Vtask_tb_stream_router__DOT__check__8__name = 
        std::string{"drain beat 3 resp"};
    if (__Vtask_tb_stream_router__DOT__check__8__cond) {
        VL_WRITEF_NX("PASS test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__8__name));
    } else {
        VL_WRITEF_NX("FAIL test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__8__name));
        vlSelfRef.tb_stream_router__DOT__errors = ((IData)(1U) 
                                                   + vlSelfRef.tb_stream_router__DOT__errors);
    }
    __Vtask_tb_stream_router__DOT__check__9__cond = 
        (0xbeef0003U == tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0U]);
    __Vtask_tb_stream_router__DOT__check__9__name = 
        std::string{"drain beat 3 data"};
    if (__Vtask_tb_stream_router__DOT__check__9__cond) {
        VL_WRITEF_NX("PASS test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__9__name));
    } else {
        VL_WRITEF_NX("FAIL test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__9__name));
        vlSelfRef.tb_stream_router__DOT__errors = ((IData)(1U) 
                                                   + vlSelfRef.tb_stream_router__DOT__errors);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         217);
    vlSelfRef.tb_stream_router__DOT__rs_arvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__rs_rready = 1U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         218);
    while (vlSelfRef.tb_stream_router__DOT__rs_rvalid) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             219);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         220);
    vlSelfRef.tb_stream_router__DOT__rs_arvalid = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         221);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__rs_rvalid)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             222);
    }
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[1U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[1U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[2U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[2U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[3U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[3U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[4U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[4U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[5U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[5U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[6U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[6U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[7U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[7U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[8U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[8U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[9U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[9U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xaU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xaU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xbU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xbU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xcU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xcU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xdU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xdU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xeU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xeU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xfU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xfU];
    __Vtask_tb_stream_router__DOT__read_beat__7__resp 
        = vlSelfRef.tb_stream_router__DOT__rs_rresp;
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         224);
    vlSelfRef.tb_stream_router__DOT__rs_rready = 0U;
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[1U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[1U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[2U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[2U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[3U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[3U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[4U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[4U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[5U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[5U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[6U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[6U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[7U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[7U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[8U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[8U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[9U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[9U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xaU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xaU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xbU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xbU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xcU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xcU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xdU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xdU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xeU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xeU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xfU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xfU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__resp 
        = __Vtask_tb_stream_router__DOT__read_beat__7__resp;
    __Vtask_tb_stream_router__DOT__check__8__cond = 
        (0U == (IData)(tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__resp));
    __Vtask_tb_stream_router__DOT__check__8__name = 
        std::string{"drain beat 4 resp"};
    if (__Vtask_tb_stream_router__DOT__check__8__cond) {
        VL_WRITEF_NX("PASS test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__8__name));
    } else {
        VL_WRITEF_NX("FAIL test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__8__name));
        vlSelfRef.tb_stream_router__DOT__errors = ((IData)(1U) 
                                                   + vlSelfRef.tb_stream_router__DOT__errors);
    }
    __Vtask_tb_stream_router__DOT__check__9__cond = 
        (0xbeef0004U == tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0U]);
    __Vtask_tb_stream_router__DOT__check__9__name = 
        std::string{"drain beat 4 data"};
    if (__Vtask_tb_stream_router__DOT__check__9__cond) {
        VL_WRITEF_NX("PASS test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__9__name));
    } else {
        VL_WRITEF_NX("FAIL test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__9__name));
        vlSelfRef.tb_stream_router__DOT__errors = ((IData)(1U) 
                                                   + vlSelfRef.tb_stream_router__DOT__errors);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         217);
    vlSelfRef.tb_stream_router__DOT__rs_arvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__rs_rready = 1U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         218);
    while (vlSelfRef.tb_stream_router__DOT__rs_rvalid) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             219);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         220);
    vlSelfRef.tb_stream_router__DOT__rs_arvalid = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         221);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__rs_rvalid)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             222);
    }
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[1U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[1U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[2U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[2U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[3U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[3U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[4U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[4U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[5U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[5U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[6U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[6U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[7U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[7U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[8U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[8U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[9U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[9U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xaU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xaU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xbU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xbU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xcU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xcU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xdU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xdU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xeU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xeU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xfU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xfU];
    __Vtask_tb_stream_router__DOT__read_beat__7__resp 
        = vlSelfRef.tb_stream_router__DOT__rs_rresp;
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         224);
    vlSelfRef.tb_stream_router__DOT__rs_rready = 0U;
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[1U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[1U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[2U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[2U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[3U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[3U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[4U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[4U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[5U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[5U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[6U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[6U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[7U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[7U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[8U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[8U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[9U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[9U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xaU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xaU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xbU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xbU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xcU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xcU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xdU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xdU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xeU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xeU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xfU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xfU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__resp 
        = __Vtask_tb_stream_router__DOT__read_beat__7__resp;
    __Vtask_tb_stream_router__DOT__check__8__cond = 
        (0U == (IData)(tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__resp));
    __Vtask_tb_stream_router__DOT__check__8__name = 
        std::string{"drain beat 5 resp"};
    if (__Vtask_tb_stream_router__DOT__check__8__cond) {
        VL_WRITEF_NX("PASS test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__8__name));
    } else {
        VL_WRITEF_NX("FAIL test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__8__name));
        vlSelfRef.tb_stream_router__DOT__errors = ((IData)(1U) 
                                                   + vlSelfRef.tb_stream_router__DOT__errors);
    }
    __Vtask_tb_stream_router__DOT__check__9__cond = 
        (0xbeef0005U == tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0U]);
    __Vtask_tb_stream_router__DOT__check__9__name = 
        std::string{"drain beat 5 data"};
    if (__Vtask_tb_stream_router__DOT__check__9__cond) {
        VL_WRITEF_NX("PASS test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__9__name));
    } else {
        VL_WRITEF_NX("FAIL test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__9__name));
        vlSelfRef.tb_stream_router__DOT__errors = ((IData)(1U) 
                                                   + vlSelfRef.tb_stream_router__DOT__errors);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         217);
    vlSelfRef.tb_stream_router__DOT__rs_arvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__rs_rready = 1U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         218);
    while (vlSelfRef.tb_stream_router__DOT__rs_rvalid) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             219);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         220);
    vlSelfRef.tb_stream_router__DOT__rs_arvalid = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         221);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__rs_rvalid)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             222);
    }
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[1U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[1U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[2U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[2U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[3U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[3U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[4U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[4U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[5U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[5U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[6U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[6U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[7U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[7U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[8U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[8U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[9U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[9U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xaU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xaU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xbU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xbU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xcU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xcU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xdU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xdU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xeU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xeU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xfU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xfU];
    __Vtask_tb_stream_router__DOT__read_beat__7__resp 
        = vlSelfRef.tb_stream_router__DOT__rs_rresp;
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         224);
    vlSelfRef.tb_stream_router__DOT__rs_rready = 0U;
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[1U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[1U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[2U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[2U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[3U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[3U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[4U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[4U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[5U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[5U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[6U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[6U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[7U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[7U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[8U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[8U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[9U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[9U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xaU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xaU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xbU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xbU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xcU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xcU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xdU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xdU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xeU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xeU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xfU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xfU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__resp 
        = __Vtask_tb_stream_router__DOT__read_beat__7__resp;
    __Vtask_tb_stream_router__DOT__check__8__cond = 
        (0U == (IData)(tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__resp));
    __Vtask_tb_stream_router__DOT__check__8__name = 
        std::string{"drain beat 6 resp"};
    if (__Vtask_tb_stream_router__DOT__check__8__cond) {
        VL_WRITEF_NX("PASS test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__8__name));
    } else {
        VL_WRITEF_NX("FAIL test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__8__name));
        vlSelfRef.tb_stream_router__DOT__errors = ((IData)(1U) 
                                                   + vlSelfRef.tb_stream_router__DOT__errors);
    }
    __Vtask_tb_stream_router__DOT__check__9__cond = 
        (0xbeef0006U == tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0U]);
    __Vtask_tb_stream_router__DOT__check__9__name = 
        std::string{"drain beat 6 data"};
    if (__Vtask_tb_stream_router__DOT__check__9__cond) {
        VL_WRITEF_NX("PASS test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__9__name));
    } else {
        VL_WRITEF_NX("FAIL test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__9__name));
        vlSelfRef.tb_stream_router__DOT__errors = ((IData)(1U) 
                                                   + vlSelfRef.tb_stream_router__DOT__errors);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         217);
    vlSelfRef.tb_stream_router__DOT__rs_arvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__rs_rready = 1U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         218);
    while (vlSelfRef.tb_stream_router__DOT__rs_rvalid) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             219);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         220);
    vlSelfRef.tb_stream_router__DOT__rs_arvalid = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         221);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__rs_rvalid)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             222);
    }
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[1U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[1U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[2U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[2U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[3U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[3U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[4U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[4U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[5U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[5U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[6U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[6U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[7U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[7U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[8U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[8U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[9U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[9U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xaU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xaU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xbU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xbU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xcU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xcU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xdU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xdU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xeU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xeU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xfU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xfU];
    __Vtask_tb_stream_router__DOT__read_beat__7__resp 
        = vlSelfRef.tb_stream_router__DOT__rs_rresp;
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         224);
    vlSelfRef.tb_stream_router__DOT__rs_rready = 0U;
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[1U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[1U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[2U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[2U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[3U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[3U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[4U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[4U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[5U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[5U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[6U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[6U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[7U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[7U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[8U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[8U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[9U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[9U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xaU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xaU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xbU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xbU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xcU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xcU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xdU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xdU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xeU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xeU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xfU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xfU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__resp 
        = __Vtask_tb_stream_router__DOT__read_beat__7__resp;
    __Vtask_tb_stream_router__DOT__check__8__cond = 
        (0U == (IData)(tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__resp));
    __Vtask_tb_stream_router__DOT__check__8__name = 
        std::string{"drain beat 7 resp"};
    if (__Vtask_tb_stream_router__DOT__check__8__cond) {
        VL_WRITEF_NX("PASS test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__8__name));
    } else {
        VL_WRITEF_NX("FAIL test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__8__name));
        vlSelfRef.tb_stream_router__DOT__errors = ((IData)(1U) 
                                                   + vlSelfRef.tb_stream_router__DOT__errors);
    }
    __Vtask_tb_stream_router__DOT__check__9__cond = 
        (0xbeef0007U == tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0U]);
    __Vtask_tb_stream_router__DOT__check__9__name = 
        std::string{"drain beat 7 data"};
    if (__Vtask_tb_stream_router__DOT__check__9__cond) {
        VL_WRITEF_NX("PASS test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__9__name));
    } else {
        VL_WRITEF_NX("FAIL test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__9__name));
        vlSelfRef.tb_stream_router__DOT__errors = ((IData)(1U) 
                                                   + vlSelfRef.tb_stream_router__DOT__errors);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         217);
    vlSelfRef.tb_stream_router__DOT__rs_arvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__rs_rready = 1U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         218);
    while (vlSelfRef.tb_stream_router__DOT__rs_rvalid) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             219);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         220);
    vlSelfRef.tb_stream_router__DOT__rs_arvalid = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         221);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__rs_rvalid)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             222);
    }
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[1U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[1U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[2U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[2U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[3U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[3U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[4U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[4U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[5U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[5U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[6U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[6U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[7U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[7U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[8U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[8U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[9U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[9U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xaU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xaU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xbU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xbU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xcU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xcU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xdU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xdU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xeU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xeU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xfU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xfU];
    __Vtask_tb_stream_router__DOT__read_beat__7__resp 
        = vlSelfRef.tb_stream_router__DOT__rs_rresp;
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         224);
    vlSelfRef.tb_stream_router__DOT__rs_rready = 0U;
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[1U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[1U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[2U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[2U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[3U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[3U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[4U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[4U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[5U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[5U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[6U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[6U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[7U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[7U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[8U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[8U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[9U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[9U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xaU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xaU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xbU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xbU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xcU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xcU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xdU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xdU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xeU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xeU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xfU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xfU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__resp 
        = __Vtask_tb_stream_router__DOT__read_beat__7__resp;
    __Vtask_tb_stream_router__DOT__check__8__cond = 
        (0U == (IData)(tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__resp));
    __Vtask_tb_stream_router__DOT__check__8__name = 
        std::string{"drain beat 8 resp"};
    if (__Vtask_tb_stream_router__DOT__check__8__cond) {
        VL_WRITEF_NX("PASS test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__8__name));
    } else {
        VL_WRITEF_NX("FAIL test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__8__name));
        vlSelfRef.tb_stream_router__DOT__errors = ((IData)(1U) 
                                                   + vlSelfRef.tb_stream_router__DOT__errors);
    }
    __Vtask_tb_stream_router__DOT__check__9__cond = 
        (0xbeef0008U == tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0U]);
    __Vtask_tb_stream_router__DOT__check__9__name = 
        std::string{"drain beat 8 data"};
    if (__Vtask_tb_stream_router__DOT__check__9__cond) {
        VL_WRITEF_NX("PASS test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__9__name));
    } else {
        VL_WRITEF_NX("FAIL test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__9__name));
        vlSelfRef.tb_stream_router__DOT__errors = ((IData)(1U) 
                                                   + vlSelfRef.tb_stream_router__DOT__errors);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         217);
    vlSelfRef.tb_stream_router__DOT__rs_arvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__rs_rready = 1U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         218);
    while (vlSelfRef.tb_stream_router__DOT__rs_rvalid) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             219);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         220);
    vlSelfRef.tb_stream_router__DOT__rs_arvalid = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         221);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__rs_rvalid)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             222);
    }
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[1U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[1U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[2U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[2U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[3U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[3U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[4U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[4U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[5U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[5U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[6U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[6U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[7U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[7U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[8U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[8U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[9U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[9U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xaU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xaU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xbU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xbU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xcU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xcU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xdU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xdU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xeU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xeU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xfU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xfU];
    __Vtask_tb_stream_router__DOT__read_beat__7__resp 
        = vlSelfRef.tb_stream_router__DOT__rs_rresp;
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         224);
    vlSelfRef.tb_stream_router__DOT__rs_rready = 0U;
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[1U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[1U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[2U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[2U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[3U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[3U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[4U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[4U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[5U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[5U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[6U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[6U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[7U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[7U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[8U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[8U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[9U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[9U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xaU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xaU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xbU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xbU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xcU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xcU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xdU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xdU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xeU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xeU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xfU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xfU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__resp 
        = __Vtask_tb_stream_router__DOT__read_beat__7__resp;
    __Vtask_tb_stream_router__DOT__check__8__cond = 
        (0U == (IData)(tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__resp));
    __Vtask_tb_stream_router__DOT__check__8__name = 
        std::string{"drain beat 9 resp"};
    if (__Vtask_tb_stream_router__DOT__check__8__cond) {
        VL_WRITEF_NX("PASS test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__8__name));
    } else {
        VL_WRITEF_NX("FAIL test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__8__name));
        vlSelfRef.tb_stream_router__DOT__errors = ((IData)(1U) 
                                                   + vlSelfRef.tb_stream_router__DOT__errors);
    }
    __Vtask_tb_stream_router__DOT__check__9__cond = 
        (0xbeef0009U == tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0U]);
    __Vtask_tb_stream_router__DOT__check__9__name = 
        std::string{"drain beat 9 data"};
    if (__Vtask_tb_stream_router__DOT__check__9__cond) {
        VL_WRITEF_NX("PASS test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__9__name));
    } else {
        VL_WRITEF_NX("FAIL test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__9__name));
        vlSelfRef.tb_stream_router__DOT__errors = ((IData)(1U) 
                                                   + vlSelfRef.tb_stream_router__DOT__errors);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         217);
    vlSelfRef.tb_stream_router__DOT__rs_arvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__rs_rready = 1U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         218);
    while (vlSelfRef.tb_stream_router__DOT__rs_rvalid) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             219);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         220);
    vlSelfRef.tb_stream_router__DOT__rs_arvalid = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         221);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__rs_rvalid)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             222);
    }
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[1U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[1U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[2U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[2U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[3U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[3U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[4U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[4U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[5U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[5U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[6U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[6U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[7U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[7U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[8U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[8U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[9U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[9U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xaU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xaU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xbU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xbU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xcU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xcU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xdU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xdU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xeU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xeU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xfU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xfU];
    __Vtask_tb_stream_router__DOT__read_beat__7__resp 
        = vlSelfRef.tb_stream_router__DOT__rs_rresp;
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         224);
    vlSelfRef.tb_stream_router__DOT__rs_rready = 0U;
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[1U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[1U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[2U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[2U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[3U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[3U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[4U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[4U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[5U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[5U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[6U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[6U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[7U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[7U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[8U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[8U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[9U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[9U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xaU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xaU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xbU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xbU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xcU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xcU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xdU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xdU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xeU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xeU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xfU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xfU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__resp 
        = __Vtask_tb_stream_router__DOT__read_beat__7__resp;
    __Vtask_tb_stream_router__DOT__check__8__cond = 
        (0U == (IData)(tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__resp));
    __Vtask_tb_stream_router__DOT__check__8__name = 
        std::string{"drain beat 10 resp"};
    if (__Vtask_tb_stream_router__DOT__check__8__cond) {
        VL_WRITEF_NX("PASS test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__8__name));
    } else {
        VL_WRITEF_NX("FAIL test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__8__name));
        vlSelfRef.tb_stream_router__DOT__errors = ((IData)(1U) 
                                                   + vlSelfRef.tb_stream_router__DOT__errors);
    }
    __Vtask_tb_stream_router__DOT__check__9__cond = 
        (0xbeef000aU == tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0U]);
    __Vtask_tb_stream_router__DOT__check__9__name = 
        std::string{"drain beat 10 data"};
    if (__Vtask_tb_stream_router__DOT__check__9__cond) {
        VL_WRITEF_NX("PASS test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__9__name));
    } else {
        VL_WRITEF_NX("FAIL test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__9__name));
        vlSelfRef.tb_stream_router__DOT__errors = ((IData)(1U) 
                                                   + vlSelfRef.tb_stream_router__DOT__errors);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         217);
    vlSelfRef.tb_stream_router__DOT__rs_arvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__rs_rready = 1U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         218);
    while (vlSelfRef.tb_stream_router__DOT__rs_rvalid) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             219);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         220);
    vlSelfRef.tb_stream_router__DOT__rs_arvalid = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         221);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__rs_rvalid)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             222);
    }
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[1U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[1U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[2U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[2U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[3U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[3U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[4U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[4U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[5U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[5U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[6U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[6U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[7U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[7U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[8U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[8U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[9U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[9U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xaU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xaU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xbU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xbU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xcU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xcU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xdU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xdU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xeU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xeU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xfU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xfU];
    __Vtask_tb_stream_router__DOT__read_beat__7__resp 
        = vlSelfRef.tb_stream_router__DOT__rs_rresp;
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         224);
    vlSelfRef.tb_stream_router__DOT__rs_rready = 0U;
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[1U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[1U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[2U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[2U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[3U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[3U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[4U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[4U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[5U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[5U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[6U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[6U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[7U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[7U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[8U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[8U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[9U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[9U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xaU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xaU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xbU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xbU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xcU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xcU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xdU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xdU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xeU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xeU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xfU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xfU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__resp 
        = __Vtask_tb_stream_router__DOT__read_beat__7__resp;
    __Vtask_tb_stream_router__DOT__check__8__cond = 
        (0U == (IData)(tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__resp));
    __Vtask_tb_stream_router__DOT__check__8__name = 
        std::string{"drain beat 11 resp"};
    if (__Vtask_tb_stream_router__DOT__check__8__cond) {
        VL_WRITEF_NX("PASS test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__8__name));
    } else {
        VL_WRITEF_NX("FAIL test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__8__name));
        vlSelfRef.tb_stream_router__DOT__errors = ((IData)(1U) 
                                                   + vlSelfRef.tb_stream_router__DOT__errors);
    }
    __Vtask_tb_stream_router__DOT__check__9__cond = 
        (0xbeef000bU == tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0U]);
    __Vtask_tb_stream_router__DOT__check__9__name = 
        std::string{"drain beat 11 data"};
    if (__Vtask_tb_stream_router__DOT__check__9__cond) {
        VL_WRITEF_NX("PASS test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__9__name));
    } else {
        VL_WRITEF_NX("FAIL test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__9__name));
        vlSelfRef.tb_stream_router__DOT__errors = ((IData)(1U) 
                                                   + vlSelfRef.tb_stream_router__DOT__errors);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         217);
    vlSelfRef.tb_stream_router__DOT__rs_arvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__rs_rready = 1U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         218);
    while (vlSelfRef.tb_stream_router__DOT__rs_rvalid) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             219);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         220);
    vlSelfRef.tb_stream_router__DOT__rs_arvalid = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         221);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__rs_rvalid)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             222);
    }
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[1U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[1U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[2U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[2U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[3U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[3U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[4U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[4U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[5U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[5U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[6U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[6U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[7U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[7U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[8U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[8U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[9U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[9U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xaU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xaU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xbU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xbU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xcU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xcU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xdU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xdU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xeU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xeU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xfU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xfU];
    __Vtask_tb_stream_router__DOT__read_beat__7__resp 
        = vlSelfRef.tb_stream_router__DOT__rs_rresp;
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         224);
    vlSelfRef.tb_stream_router__DOT__rs_rready = 0U;
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[1U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[1U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[2U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[2U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[3U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[3U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[4U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[4U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[5U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[5U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[6U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[6U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[7U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[7U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[8U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[8U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[9U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[9U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xaU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xaU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xbU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xbU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xcU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xcU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xdU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xdU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xeU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xeU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xfU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xfU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__resp 
        = __Vtask_tb_stream_router__DOT__read_beat__7__resp;
    __Vtask_tb_stream_router__DOT__check__8__cond = 
        (0U == (IData)(tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__resp));
    __Vtask_tb_stream_router__DOT__check__8__name = 
        std::string{"drain beat 12 resp"};
    if (__Vtask_tb_stream_router__DOT__check__8__cond) {
        VL_WRITEF_NX("PASS test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__8__name));
    } else {
        VL_WRITEF_NX("FAIL test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__8__name));
        vlSelfRef.tb_stream_router__DOT__errors = ((IData)(1U) 
                                                   + vlSelfRef.tb_stream_router__DOT__errors);
    }
    __Vtask_tb_stream_router__DOT__check__9__cond = 
        (0xbeef000cU == tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0U]);
    __Vtask_tb_stream_router__DOT__check__9__name = 
        std::string{"drain beat 12 data"};
    if (__Vtask_tb_stream_router__DOT__check__9__cond) {
        VL_WRITEF_NX("PASS test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__9__name));
    } else {
        VL_WRITEF_NX("FAIL test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__9__name));
        vlSelfRef.tb_stream_router__DOT__errors = ((IData)(1U) 
                                                   + vlSelfRef.tb_stream_router__DOT__errors);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         217);
    vlSelfRef.tb_stream_router__DOT__rs_arvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__rs_rready = 1U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         218);
    while (vlSelfRef.tb_stream_router__DOT__rs_rvalid) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             219);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         220);
    vlSelfRef.tb_stream_router__DOT__rs_arvalid = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         221);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__rs_rvalid)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             222);
    }
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[1U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[1U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[2U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[2U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[3U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[3U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[4U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[4U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[5U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[5U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[6U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[6U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[7U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[7U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[8U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[8U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[9U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[9U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xaU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xaU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xbU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xbU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xcU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xcU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xdU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xdU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xeU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xeU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xfU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xfU];
    __Vtask_tb_stream_router__DOT__read_beat__7__resp 
        = vlSelfRef.tb_stream_router__DOT__rs_rresp;
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         224);
    vlSelfRef.tb_stream_router__DOT__rs_rready = 0U;
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[1U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[1U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[2U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[2U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[3U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[3U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[4U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[4U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[5U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[5U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[6U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[6U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[7U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[7U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[8U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[8U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[9U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[9U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xaU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xaU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xbU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xbU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xcU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xcU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xdU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xdU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xeU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xeU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xfU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xfU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__resp 
        = __Vtask_tb_stream_router__DOT__read_beat__7__resp;
    __Vtask_tb_stream_router__DOT__check__8__cond = 
        (0U == (IData)(tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__resp));
    __Vtask_tb_stream_router__DOT__check__8__name = 
        std::string{"drain beat 13 resp"};
    if (__Vtask_tb_stream_router__DOT__check__8__cond) {
        VL_WRITEF_NX("PASS test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__8__name));
    } else {
        VL_WRITEF_NX("FAIL test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__8__name));
        vlSelfRef.tb_stream_router__DOT__errors = ((IData)(1U) 
                                                   + vlSelfRef.tb_stream_router__DOT__errors);
    }
    __Vtask_tb_stream_router__DOT__check__9__cond = 
        (0xbeef000dU == tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0U]);
    __Vtask_tb_stream_router__DOT__check__9__name = 
        std::string{"drain beat 13 data"};
    if (__Vtask_tb_stream_router__DOT__check__9__cond) {
        VL_WRITEF_NX("PASS test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__9__name));
    } else {
        VL_WRITEF_NX("FAIL test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__9__name));
        vlSelfRef.tb_stream_router__DOT__errors = ((IData)(1U) 
                                                   + vlSelfRef.tb_stream_router__DOT__errors);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         217);
    vlSelfRef.tb_stream_router__DOT__rs_arvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__rs_rready = 1U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         218);
    while (vlSelfRef.tb_stream_router__DOT__rs_rvalid) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             219);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         220);
    vlSelfRef.tb_stream_router__DOT__rs_arvalid = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         221);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__rs_rvalid)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             222);
    }
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[1U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[1U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[2U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[2U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[3U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[3U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[4U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[4U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[5U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[5U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[6U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[6U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[7U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[7U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[8U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[8U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[9U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[9U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xaU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xaU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xbU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xbU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xcU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xcU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xdU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xdU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xeU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xeU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xfU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xfU];
    __Vtask_tb_stream_router__DOT__read_beat__7__resp 
        = vlSelfRef.tb_stream_router__DOT__rs_rresp;
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         224);
    vlSelfRef.tb_stream_router__DOT__rs_rready = 0U;
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[1U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[1U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[2U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[2U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[3U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[3U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[4U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[4U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[5U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[5U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[6U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[6U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[7U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[7U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[8U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[8U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[9U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[9U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xaU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xaU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xbU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xbU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xcU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xcU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xdU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xdU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xeU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xeU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xfU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xfU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__resp 
        = __Vtask_tb_stream_router__DOT__read_beat__7__resp;
    __Vtask_tb_stream_router__DOT__check__8__cond = 
        (0U == (IData)(tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__resp));
    __Vtask_tb_stream_router__DOT__check__8__name = 
        std::string{"drain beat 14 resp"};
    if (__Vtask_tb_stream_router__DOT__check__8__cond) {
        VL_WRITEF_NX("PASS test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__8__name));
    } else {
        VL_WRITEF_NX("FAIL test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__8__name));
        vlSelfRef.tb_stream_router__DOT__errors = ((IData)(1U) 
                                                   + vlSelfRef.tb_stream_router__DOT__errors);
    }
    __Vtask_tb_stream_router__DOT__check__9__cond = 
        (0xbeef000eU == tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0U]);
    __Vtask_tb_stream_router__DOT__check__9__name = 
        std::string{"drain beat 14 data"};
    if (__Vtask_tb_stream_router__DOT__check__9__cond) {
        VL_WRITEF_NX("PASS test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__9__name));
    } else {
        VL_WRITEF_NX("FAIL test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__9__name));
        vlSelfRef.tb_stream_router__DOT__errors = ((IData)(1U) 
                                                   + vlSelfRef.tb_stream_router__DOT__errors);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         217);
    vlSelfRef.tb_stream_router__DOT__rs_arvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__rs_rready = 1U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         218);
    while (vlSelfRef.tb_stream_router__DOT__rs_rvalid) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             219);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         220);
    vlSelfRef.tb_stream_router__DOT__rs_arvalid = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         221);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__rs_rvalid)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             222);
    }
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[1U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[1U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[2U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[2U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[3U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[3U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[4U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[4U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[5U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[5U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[6U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[6U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[7U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[7U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[8U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[8U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[9U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[9U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xaU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xaU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xbU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xbU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xcU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xcU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xdU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xdU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xeU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xeU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xfU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xfU];
    __Vtask_tb_stream_router__DOT__read_beat__7__resp 
        = vlSelfRef.tb_stream_router__DOT__rs_rresp;
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         224);
    vlSelfRef.tb_stream_router__DOT__rs_rready = 0U;
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[1U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[1U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[2U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[2U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[3U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[3U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[4U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[4U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[5U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[5U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[6U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[6U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[7U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[7U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[8U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[8U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[9U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[9U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xaU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xaU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xbU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xbU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xcU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xcU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xdU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xdU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xeU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xeU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xfU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xfU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__resp 
        = __Vtask_tb_stream_router__DOT__read_beat__7__resp;
    __Vtask_tb_stream_router__DOT__check__8__cond = 
        (0U == (IData)(tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__resp));
    __Vtask_tb_stream_router__DOT__check__8__name = 
        std::string{"drain beat 15 resp"};
    if (__Vtask_tb_stream_router__DOT__check__8__cond) {
        VL_WRITEF_NX("PASS test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__8__name));
    } else {
        VL_WRITEF_NX("FAIL test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__8__name));
        vlSelfRef.tb_stream_router__DOT__errors = ((IData)(1U) 
                                                   + vlSelfRef.tb_stream_router__DOT__errors);
    }
    __Vtask_tb_stream_router__DOT__check__9__cond = 
        (0xbeef000fU == tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0U]);
    __Vtask_tb_stream_router__DOT__check__9__name = 
        std::string{"drain beat 15 data"};
    if (__Vtask_tb_stream_router__DOT__check__9__cond) {
        VL_WRITEF_NX("PASS test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__9__name));
    } else {
        VL_WRITEF_NX("FAIL test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__9__name));
        vlSelfRef.tb_stream_router__DOT__errors = ((IData)(1U) 
                                                   + vlSelfRef.tb_stream_router__DOT__errors);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         217);
    vlSelfRef.tb_stream_router__DOT__rs_arvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__rs_rready = 1U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         218);
    while (vlSelfRef.tb_stream_router__DOT__rs_rvalid) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             219);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         220);
    vlSelfRef.tb_stream_router__DOT__rs_arvalid = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         221);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__rs_rvalid)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             222);
    }
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[1U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[1U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[2U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[2U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[3U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[3U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[4U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[4U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[5U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[5U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[6U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[6U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[7U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[7U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[8U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[8U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[9U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[9U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xaU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xaU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xbU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xbU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xcU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xcU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xdU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xdU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xeU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xeU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xfU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xfU];
    __Vtask_tb_stream_router__DOT__read_beat__7__resp 
        = vlSelfRef.tb_stream_router__DOT__rs_rresp;
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         224);
    vlSelfRef.tb_stream_router__DOT__rs_rready = 0U;
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[1U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[1U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[2U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[2U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[3U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[3U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[4U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[4U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[5U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[5U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[6U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[6U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[7U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[7U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[8U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[8U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[9U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[9U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xaU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xaU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xbU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xbU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xcU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xcU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xdU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xdU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xeU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xeU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xfU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xfU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__resp 
        = __Vtask_tb_stream_router__DOT__read_beat__7__resp;
    __Vtask_tb_stream_router__DOT__check__8__cond = 
        (0U == (IData)(tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__resp));
    __Vtask_tb_stream_router__DOT__check__8__name = 
        std::string{"drain beat 16 resp"};
    if (__Vtask_tb_stream_router__DOT__check__8__cond) {
        VL_WRITEF_NX("PASS test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__8__name));
    } else {
        VL_WRITEF_NX("FAIL test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__8__name));
        vlSelfRef.tb_stream_router__DOT__errors = ((IData)(1U) 
                                                   + vlSelfRef.tb_stream_router__DOT__errors);
    }
    __Vtask_tb_stream_router__DOT__check__9__cond = 
        (0xbeef0010U == tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0U]);
    __Vtask_tb_stream_router__DOT__check__9__name = 
        std::string{"drain beat 16 data"};
    if (__Vtask_tb_stream_router__DOT__check__9__cond) {
        VL_WRITEF_NX("PASS test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__9__name));
    } else {
        VL_WRITEF_NX("FAIL test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__9__name));
        vlSelfRef.tb_stream_router__DOT__errors = ((IData)(1U) 
                                                   + vlSelfRef.tb_stream_router__DOT__errors);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         217);
    vlSelfRef.tb_stream_router__DOT__rs_arvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__rs_rready = 1U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         218);
    while (vlSelfRef.tb_stream_router__DOT__rs_rvalid) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             219);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         220);
    vlSelfRef.tb_stream_router__DOT__rs_arvalid = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         221);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__rs_rvalid)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             222);
    }
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[1U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[1U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[2U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[2U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[3U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[3U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[4U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[4U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[5U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[5U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[6U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[6U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[7U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[7U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[8U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[8U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[9U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[9U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xaU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xaU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xbU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xbU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xcU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xcU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xdU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xdU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xeU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xeU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xfU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xfU];
    __Vtask_tb_stream_router__DOT__read_beat__7__resp 
        = vlSelfRef.tb_stream_router__DOT__rs_rresp;
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         224);
    vlSelfRef.tb_stream_router__DOT__rs_rready = 0U;
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[1U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[1U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[2U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[2U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[3U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[3U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[4U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[4U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[5U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[5U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[6U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[6U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[7U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[7U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[8U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[8U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[9U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[9U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xaU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xaU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xbU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xbU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xcU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xcU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xdU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xdU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xeU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xeU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xfU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xfU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__resp 
        = __Vtask_tb_stream_router__DOT__read_beat__7__resp;
    __Vtask_tb_stream_router__DOT__check__8__cond = 
        (0U == (IData)(tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__resp));
    __Vtask_tb_stream_router__DOT__check__8__name = 
        std::string{"drain beat 17 resp"};
    if (__Vtask_tb_stream_router__DOT__check__8__cond) {
        VL_WRITEF_NX("PASS test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__8__name));
    } else {
        VL_WRITEF_NX("FAIL test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__8__name));
        vlSelfRef.tb_stream_router__DOT__errors = ((IData)(1U) 
                                                   + vlSelfRef.tb_stream_router__DOT__errors);
    }
    __Vtask_tb_stream_router__DOT__check__9__cond = 
        (0xbeef0011U == tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0U]);
    __Vtask_tb_stream_router__DOT__check__9__name = 
        std::string{"drain beat 17 data"};
    if (__Vtask_tb_stream_router__DOT__check__9__cond) {
        VL_WRITEF_NX("PASS test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__9__name));
    } else {
        VL_WRITEF_NX("FAIL test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__9__name));
        vlSelfRef.tb_stream_router__DOT__errors = ((IData)(1U) 
                                                   + vlSelfRef.tb_stream_router__DOT__errors);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         217);
    vlSelfRef.tb_stream_router__DOT__rs_arvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__rs_rready = 1U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         218);
    while (vlSelfRef.tb_stream_router__DOT__rs_rvalid) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             219);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         220);
    vlSelfRef.tb_stream_router__DOT__rs_arvalid = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         221);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__rs_rvalid)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             222);
    }
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[1U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[1U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[2U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[2U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[3U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[3U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[4U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[4U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[5U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[5U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[6U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[6U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[7U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[7U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[8U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[8U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[9U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[9U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xaU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xaU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xbU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xbU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xcU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xcU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xdU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xdU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xeU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xeU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xfU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xfU];
    __Vtask_tb_stream_router__DOT__read_beat__7__resp 
        = vlSelfRef.tb_stream_router__DOT__rs_rresp;
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         224);
    vlSelfRef.tb_stream_router__DOT__rs_rready = 0U;
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[1U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[1U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[2U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[2U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[3U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[3U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[4U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[4U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[5U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[5U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[6U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[6U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[7U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[7U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[8U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[8U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[9U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[9U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xaU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xaU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xbU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xbU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xcU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xcU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xdU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xdU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xeU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xeU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xfU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xfU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__resp 
        = __Vtask_tb_stream_router__DOT__read_beat__7__resp;
    __Vtask_tb_stream_router__DOT__check__8__cond = 
        (0U == (IData)(tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__resp));
    __Vtask_tb_stream_router__DOT__check__8__name = 
        std::string{"drain beat 18 resp"};
    if (__Vtask_tb_stream_router__DOT__check__8__cond) {
        VL_WRITEF_NX("PASS test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__8__name));
    } else {
        VL_WRITEF_NX("FAIL test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__8__name));
        vlSelfRef.tb_stream_router__DOT__errors = ((IData)(1U) 
                                                   + vlSelfRef.tb_stream_router__DOT__errors);
    }
    __Vtask_tb_stream_router__DOT__check__9__cond = 
        (0xbeef0012U == tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0U]);
    __Vtask_tb_stream_router__DOT__check__9__name = 
        std::string{"drain beat 18 data"};
    if (__Vtask_tb_stream_router__DOT__check__9__cond) {
        VL_WRITEF_NX("PASS test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__9__name));
    } else {
        VL_WRITEF_NX("FAIL test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__9__name));
        vlSelfRef.tb_stream_router__DOT__errors = ((IData)(1U) 
                                                   + vlSelfRef.tb_stream_router__DOT__errors);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         217);
    vlSelfRef.tb_stream_router__DOT__rs_arvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__rs_rready = 1U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         218);
    while (vlSelfRef.tb_stream_router__DOT__rs_rvalid) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             219);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         220);
    vlSelfRef.tb_stream_router__DOT__rs_arvalid = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         221);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__rs_rvalid)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             222);
    }
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[1U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[1U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[2U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[2U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[3U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[3U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[4U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[4U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[5U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[5U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[6U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[6U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[7U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[7U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[8U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[8U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[9U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[9U];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xaU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xaU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xbU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xbU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xcU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xcU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xdU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xdU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xeU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xeU];
    __Vtask_tb_stream_router__DOT__read_beat__7__data[0xfU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xfU];
    __Vtask_tb_stream_router__DOT__read_beat__7__resp 
        = vlSelfRef.tb_stream_router__DOT__rs_rresp;
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         224);
    vlSelfRef.tb_stream_router__DOT__rs_rready = 0U;
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[1U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[1U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[2U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[2U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[3U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[3U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[4U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[4U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[5U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[5U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[6U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[6U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[7U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[7U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[8U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[8U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[9U] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[9U];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xaU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xaU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xbU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xbU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xcU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xcU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xdU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xdU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xeU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xeU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0xfU] 
        = __Vtask_tb_stream_router__DOT__read_beat__7__data[0xfU];
    tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__resp 
        = __Vtask_tb_stream_router__DOT__read_beat__7__resp;
    __Vtask_tb_stream_router__DOT__check__8__cond = 
        (0U == (IData)(tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__resp));
    __Vtask_tb_stream_router__DOT__check__8__name = 
        std::string{"drain beat 19 resp"};
    if (__Vtask_tb_stream_router__DOT__check__8__cond) {
        VL_WRITEF_NX("PASS test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__8__name));
    } else {
        VL_WRITEF_NX("FAIL test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__8__name));
        vlSelfRef.tb_stream_router__DOT__errors = ((IData)(1U) 
                                                   + vlSelfRef.tb_stream_router__DOT__errors);
    }
    __Vtask_tb_stream_router__DOT__check__9__cond = 
        (0xbeef0013U == tb_stream_router__DOT__unnamedblk5__DOT__unnamedblk6__DOT__dout[0U]);
    __Vtask_tb_stream_router__DOT__check__9__name = 
        std::string{"drain beat 19 data"};
    if (__Vtask_tb_stream_router__DOT__check__9__cond) {
        VL_WRITEF_NX("PASS test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__9__name));
    } else {
        VL_WRITEF_NX("FAIL test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__9__name));
        vlSelfRef.tb_stream_router__DOT__errors = ((IData)(1U) 
                                                   + vlSelfRef.tb_stream_router__DOT__errors);
    }
    VL_WRITEF_NX("==== T4: underrun ====\n",0);
    tb_stream_router__DOT__test_num = 4U;
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         217);
    vlSelfRef.tb_stream_router__DOT__rs_arvalid = 1U;
    vlSelfRef.tb_stream_router__DOT__rs_rready = 1U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         218);
    while (vlSelfRef.tb_stream_router__DOT__rs_rvalid) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             219);
    }
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         220);
    vlSelfRef.tb_stream_router__DOT__rs_arvalid = 0U;
    co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         221);
    while ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__rs_rvalid)))) {
        co_await vlSelfRef.__VtrigSched_h1761c52e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_stream_router.clk)", 
                                                             "tb/tb_stream_router.sv", 
                                                             222);
    }
    __Vtask_tb_stream_router__DOT__read_beat__10__data[0U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0U];
    __Vtask_tb_stream_router__DOT__read_beat__10__data[1U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[1U];
    __Vtask_tb_stream_router__DOT__read_beat__10__data[2U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[2U];
    __Vtask_tb_stream_router__DOT__read_beat__10__data[3U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[3U];
    __Vtask_tb_stream_router__DOT__read_beat__10__data[4U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[4U];
    __Vtask_tb_stream_router__DOT__read_beat__10__data[5U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[5U];
    __Vtask_tb_stream_router__DOT__read_beat__10__data[6U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[6U];
    __Vtask_tb_stream_router__DOT__read_beat__10__data[7U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[7U];
    __Vtask_tb_stream_router__DOT__read_beat__10__data[8U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[8U];
    __Vtask_tb_stream_router__DOT__read_beat__10__data[9U] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[9U];
    __Vtask_tb_stream_router__DOT__read_beat__10__data[0xaU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xaU];
    __Vtask_tb_stream_router__DOT__read_beat__10__data[0xbU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xbU];
    __Vtask_tb_stream_router__DOT__read_beat__10__data[0xcU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xcU];
    __Vtask_tb_stream_router__DOT__read_beat__10__data[0xdU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xdU];
    __Vtask_tb_stream_router__DOT__read_beat__10__data[0xeU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xeU];
    __Vtask_tb_stream_router__DOT__read_beat__10__data[0xfU] 
        = vlSelfRef.tb_stream_router__DOT__rs_rdata[0xfU];
    __Vtask_tb_stream_router__DOT__read_beat__10__resp 
        = vlSelfRef.tb_stream_router__DOT__rs_rresp;
    co_await vlSelfRef.__VtrigSched_h1761c4ed__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_stream_router.clk)", 
                                                         "tb/tb_stream_router.sv", 
                                                         224);
    vlSelfRef.tb_stream_router__DOT__rs_rready = 0U;
    tb_stream_router__DOT__unnamedblk7__DOT__dout[0U] 
        = __Vtask_tb_stream_router__DOT__read_beat__10__data[0U];
    tb_stream_router__DOT__unnamedblk7__DOT__dout[1U] 
        = __Vtask_tb_stream_router__DOT__read_beat__10__data[1U];
    tb_stream_router__DOT__unnamedblk7__DOT__dout[2U] 
        = __Vtask_tb_stream_router__DOT__read_beat__10__data[2U];
    tb_stream_router__DOT__unnamedblk7__DOT__dout[3U] 
        = __Vtask_tb_stream_router__DOT__read_beat__10__data[3U];
    tb_stream_router__DOT__unnamedblk7__DOT__dout[4U] 
        = __Vtask_tb_stream_router__DOT__read_beat__10__data[4U];
    tb_stream_router__DOT__unnamedblk7__DOT__dout[5U] 
        = __Vtask_tb_stream_router__DOT__read_beat__10__data[5U];
    tb_stream_router__DOT__unnamedblk7__DOT__dout[6U] 
        = __Vtask_tb_stream_router__DOT__read_beat__10__data[6U];
    tb_stream_router__DOT__unnamedblk7__DOT__dout[7U] 
        = __Vtask_tb_stream_router__DOT__read_beat__10__data[7U];
    tb_stream_router__DOT__unnamedblk7__DOT__dout[8U] 
        = __Vtask_tb_stream_router__DOT__read_beat__10__data[8U];
    tb_stream_router__DOT__unnamedblk7__DOT__dout[9U] 
        = __Vtask_tb_stream_router__DOT__read_beat__10__data[9U];
    tb_stream_router__DOT__unnamedblk7__DOT__dout[0xaU] 
        = __Vtask_tb_stream_router__DOT__read_beat__10__data[0xaU];
    tb_stream_router__DOT__unnamedblk7__DOT__dout[0xbU] 
        = __Vtask_tb_stream_router__DOT__read_beat__10__data[0xbU];
    tb_stream_router__DOT__unnamedblk7__DOT__dout[0xcU] 
        = __Vtask_tb_stream_router__DOT__read_beat__10__data[0xcU];
    tb_stream_router__DOT__unnamedblk7__DOT__dout[0xdU] 
        = __Vtask_tb_stream_router__DOT__read_beat__10__data[0xdU];
    tb_stream_router__DOT__unnamedblk7__DOT__dout[0xeU] 
        = __Vtask_tb_stream_router__DOT__read_beat__10__data[0xeU];
    tb_stream_router__DOT__unnamedblk7__DOT__dout[0xfU] 
        = __Vtask_tb_stream_router__DOT__read_beat__10__data[0xfU];
    tb_stream_router__DOT__unnamedblk7__DOT__resp = __Vtask_tb_stream_router__DOT__read_beat__10__resp;
    __Vtask_tb_stream_router__DOT__check__11__cond 
        = (2U == (IData)(tb_stream_router__DOT__unnamedblk7__DOT__resp));
    __Vtask_tb_stream_router__DOT__check__11__name = 
        std::string{"underrun resp=SLVERR"};
    if (__Vtask_tb_stream_router__DOT__check__11__cond) {
        VL_WRITEF_NX("PASS test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__11__name));
    } else {
        VL_WRITEF_NX("FAIL test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__11__name));
        vlSelfRef.tb_stream_router__DOT__errors = ((IData)(1U) 
                                                   + vlSelfRef.tb_stream_router__DOT__errors);
    }
    __Vtask_tb_stream_router__DOT__check__12__cond 
        = (0U == ((((((((((((((((Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0U] 
                                 ^ tb_stream_router__DOT__unnamedblk7__DOT__dout[0U]) 
                                | (Vtb_stream_router__ConstPool__CONST_h93e1b771_0[1U] 
                                   ^ tb_stream_router__DOT__unnamedblk7__DOT__dout[1U])) 
                               | (Vtb_stream_router__ConstPool__CONST_h93e1b771_0[2U] 
                                  ^ tb_stream_router__DOT__unnamedblk7__DOT__dout[2U])) 
                              | (Vtb_stream_router__ConstPool__CONST_h93e1b771_0[3U] 
                                 ^ tb_stream_router__DOT__unnamedblk7__DOT__dout[3U])) 
                             | (Vtb_stream_router__ConstPool__CONST_h93e1b771_0[4U] 
                                ^ tb_stream_router__DOT__unnamedblk7__DOT__dout[4U])) 
                            | (Vtb_stream_router__ConstPool__CONST_h93e1b771_0[5U] 
                               ^ tb_stream_router__DOT__unnamedblk7__DOT__dout[5U])) 
                           | (Vtb_stream_router__ConstPool__CONST_h93e1b771_0[6U] 
                              ^ tb_stream_router__DOT__unnamedblk7__DOT__dout[6U])) 
                          | (Vtb_stream_router__ConstPool__CONST_h93e1b771_0[7U] 
                             ^ tb_stream_router__DOT__unnamedblk7__DOT__dout[7U])) 
                         | (Vtb_stream_router__ConstPool__CONST_h93e1b771_0[8U] 
                            ^ tb_stream_router__DOT__unnamedblk7__DOT__dout[8U])) 
                        | (Vtb_stream_router__ConstPool__CONST_h93e1b771_0[9U] 
                           ^ tb_stream_router__DOT__unnamedblk7__DOT__dout[9U])) 
                       | (Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xaU] 
                          ^ tb_stream_router__DOT__unnamedblk7__DOT__dout[0xaU])) 
                      | (Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xbU] 
                         ^ tb_stream_router__DOT__unnamedblk7__DOT__dout[0xbU])) 
                     | (Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xcU] 
                        ^ tb_stream_router__DOT__unnamedblk7__DOT__dout[0xcU])) 
                    | (Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xdU] 
                       ^ tb_stream_router__DOT__unnamedblk7__DOT__dout[0xdU])) 
                   | (Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xeU] 
                      ^ tb_stream_router__DOT__unnamedblk7__DOT__dout[0xeU])) 
                  | (Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xfU] 
                     ^ tb_stream_router__DOT__unnamedblk7__DOT__dout[0xfU])));
    __Vtask_tb_stream_router__DOT__check__12__name = 
        std::string{"underrun data zero"};
    if (__Vtask_tb_stream_router__DOT__check__12__cond) {
        VL_WRITEF_NX("PASS test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__12__name));
    } else {
        VL_WRITEF_NX("FAIL test %0d: %@\n",0,32,tb_stream_router__DOT__test_num,
                     -1,&(__Vtask_tb_stream_router__DOT__check__12__name));
        vlSelfRef.tb_stream_router__DOT__errors = ((IData)(1U) 
                                                   + vlSelfRef.tb_stream_router__DOT__errors);
    }
    if ((0U == vlSelfRef.tb_stream_router__DOT__errors)) {
        VL_WRITEF_NX("\n*** ALL TESTS PASSED ***\n",0);
    } else {
        VL_WRITEF_NX("\n*** %0d FAILURES ***\n",0,32,
                     vlSelfRef.tb_stream_router__DOT__errors);
    }
    VL_FINISH_MT("tb/tb_stream_router.sv", 283, "");
}
