// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_cxl_gpu_pull_window.h for the primary calling header

#include "Vtb_cxl_gpu_pull_window__pch.h"
#include "Vtb_cxl_gpu_pull_window___024root.h"

VlCoroutine Vtb_cxl_gpu_pull_window___024root___eval_initial__TOP__Vtiming__0(Vtb_cxl_gpu_pull_window___024root* vlSelf);
VlCoroutine Vtb_cxl_gpu_pull_window___024root___eval_initial__TOP__Vtiming__1(Vtb_cxl_gpu_pull_window___024root* vlSelf);
VlCoroutine Vtb_cxl_gpu_pull_window___024root___eval_initial__TOP__Vtiming__2(Vtb_cxl_gpu_pull_window___024root* vlSelf);

void Vtb_cxl_gpu_pull_window___024root___eval_initial(Vtb_cxl_gpu_pull_window___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxl_gpu_pull_window__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxl_gpu_pull_window___024root___eval_initial\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    Vtb_cxl_gpu_pull_window___024root___eval_initial__TOP__Vtiming__0(vlSelf);
    Vtb_cxl_gpu_pull_window___024root___eval_initial__TOP__Vtiming__1(vlSelf);
    Vtb_cxl_gpu_pull_window___024root___eval_initial__TOP__Vtiming__2(vlSelf);
    vlSelfRef.__Vtrigprevexpr___TOP__tb_cxl_gpu_pull_window__DOT__clk__0 
        = vlSelfRef.tb_cxl_gpu_pull_window__DOT__clk;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_cxl_gpu_pull_window__DOT__rst_n__0 
        = vlSelfRef.tb_cxl_gpu_pull_window__DOT__rst_n;
}

VL_INLINE_OPT VlCoroutine Vtb_cxl_gpu_pull_window___024root___eval_initial__TOP__Vtiming__0(Vtb_cxl_gpu_pull_window___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxl_gpu_pull_window__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxl_gpu_pull_window___024root___eval_initial__TOP__Vtiming__0\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Init
    QData/*63:0*/ tb_cxl_gpu_pull_window__DOT__unnamedblk1__DOT__rd0;
    tb_cxl_gpu_pull_window__DOT__unnamedblk1__DOT__rd0 = 0;
    QData/*63:0*/ tb_cxl_gpu_pull_window__DOT__unnamedblk1__DOT__rd1;
    tb_cxl_gpu_pull_window__DOT__unnamedblk1__DOT__rd1 = 0;
    QData/*63:0*/ tb_cxl_gpu_pull_window__DOT__unnamedblk2__DOT__rd0;
    tb_cxl_gpu_pull_window__DOT__unnamedblk2__DOT__rd0 = 0;
    QData/*63:0*/ tb_cxl_gpu_pull_window__DOT__unnamedblk2__DOT__rd1;
    tb_cxl_gpu_pull_window__DOT__unnamedblk2__DOT__rd1 = 0;
    QData/*63:0*/ tb_cxl_gpu_pull_window__DOT__unnamedblk3__DOT__rd0;
    tb_cxl_gpu_pull_window__DOT__unnamedblk3__DOT__rd0 = 0;
    IData/*21:0*/ __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__0__addr;
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__0__addr = 0;
    QData/*63:0*/ __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__0__data;
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__0__data = 0;
    IData/*31:0*/ __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__0__cycles;
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__0__cycles = 0;
    std::string __Vtask_tb_cxl_gpu_pull_window__DOT__check__1__name;
    CData/*0:0*/ __Vtask_tb_cxl_gpu_pull_window__DOT__check__1__cond;
    __Vtask_tb_cxl_gpu_pull_window__DOT__check__1__cond = 0;
    IData/*21:0*/ __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__2__addr;
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__2__addr = 0;
    QData/*63:0*/ __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__2__data;
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__2__data = 0;
    IData/*31:0*/ __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__2__cycles;
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__2__cycles = 0;
    std::string __Vtask_tb_cxl_gpu_pull_window__DOT__check__3__name;
    CData/*0:0*/ __Vtask_tb_cxl_gpu_pull_window__DOT__check__3__cond;
    __Vtask_tb_cxl_gpu_pull_window__DOT__check__3__cond = 0;
    IData/*21:0*/ __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__4__addr;
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__4__addr = 0;
    QData/*63:0*/ __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__4__data;
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__4__data = 0;
    IData/*31:0*/ __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__4__cycles;
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__4__cycles = 0;
    IData/*21:0*/ __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__5__addr;
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__5__addr = 0;
    QData/*63:0*/ __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__5__data;
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__5__data = 0;
    IData/*31:0*/ __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__5__cycles;
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__5__cycles = 0;
    std::string __Vtask_tb_cxl_gpu_pull_window__DOT__check__6__name;
    CData/*0:0*/ __Vtask_tb_cxl_gpu_pull_window__DOT__check__6__cond;
    __Vtask_tb_cxl_gpu_pull_window__DOT__check__6__cond = 0;
    std::string __Vtask_tb_cxl_gpu_pull_window__DOT__check__7__name;
    CData/*0:0*/ __Vtask_tb_cxl_gpu_pull_window__DOT__check__7__cond;
    __Vtask_tb_cxl_gpu_pull_window__DOT__check__7__cond = 0;
    IData/*21:0*/ __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_write64__8__addr;
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_write64__8__addr = 0;
    QData/*63:0*/ __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_write64__8__data;
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_write64__8__data = 0;
    QData/*63:0*/ __Vtask_tb_cxl_gpu_pull_window__DOT__push_stream__9__data;
    __Vtask_tb_cxl_gpu_pull_window__DOT__push_stream__9__data = 0;
    IData/*31:0*/ __Vtask_tb_cxl_gpu_pull_window__DOT__push_stream__9__cycles;
    __Vtask_tb_cxl_gpu_pull_window__DOT__push_stream__9__cycles = 0;
    QData/*63:0*/ __Vtask_tb_cxl_gpu_pull_window__DOT__push_stream__10__data;
    __Vtask_tb_cxl_gpu_pull_window__DOT__push_stream__10__data = 0;
    IData/*31:0*/ __Vtask_tb_cxl_gpu_pull_window__DOT__push_stream__10__cycles;
    __Vtask_tb_cxl_gpu_pull_window__DOT__push_stream__10__cycles = 0;
    IData/*21:0*/ __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__11__addr;
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__11__addr = 0;
    QData/*63:0*/ __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__11__data;
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__11__data = 0;
    IData/*31:0*/ __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__11__cycles;
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__11__cycles = 0;
    std::string __Vtask_tb_cxl_gpu_pull_window__DOT__check__12__name;
    CData/*0:0*/ __Vtask_tb_cxl_gpu_pull_window__DOT__check__12__cond;
    __Vtask_tb_cxl_gpu_pull_window__DOT__check__12__cond = 0;
    IData/*21:0*/ __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__13__addr;
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__13__addr = 0;
    QData/*63:0*/ __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__13__data;
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__13__data = 0;
    IData/*31:0*/ __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__13__cycles;
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__13__cycles = 0;
    IData/*21:0*/ __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__14__addr;
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__14__addr = 0;
    QData/*63:0*/ __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__14__data;
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__14__data = 0;
    IData/*31:0*/ __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__14__cycles;
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__14__cycles = 0;
    std::string __Vtask_tb_cxl_gpu_pull_window__DOT__check__15__name;
    CData/*0:0*/ __Vtask_tb_cxl_gpu_pull_window__DOT__check__15__cond;
    __Vtask_tb_cxl_gpu_pull_window__DOT__check__15__cond = 0;
    std::string __Vtask_tb_cxl_gpu_pull_window__DOT__check__16__name;
    CData/*0:0*/ __Vtask_tb_cxl_gpu_pull_window__DOT__check__16__cond;
    __Vtask_tb_cxl_gpu_pull_window__DOT__check__16__cond = 0;
    IData/*21:0*/ __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__17__addr;
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__17__addr = 0;
    QData/*63:0*/ __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__17__data;
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__17__data = 0;
    IData/*31:0*/ __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__17__cycles;
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__17__cycles = 0;
    std::string __Vtask_tb_cxl_gpu_pull_window__DOT__check__18__name;
    CData/*0:0*/ __Vtask_tb_cxl_gpu_pull_window__DOT__check__18__cond;
    __Vtask_tb_cxl_gpu_pull_window__DOT__check__18__cond = 0;
    IData/*21:0*/ __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__19__addr;
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__19__addr = 0;
    QData/*63:0*/ __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__19__data;
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__19__data = 0;
    IData/*31:0*/ __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__19__cycles;
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__19__cycles = 0;
    std::string __Vtask_tb_cxl_gpu_pull_window__DOT__check__20__name;
    CData/*0:0*/ __Vtask_tb_cxl_gpu_pull_window__DOT__check__20__cond;
    __Vtask_tb_cxl_gpu_pull_window__DOT__check__20__cond = 0;
    IData/*21:0*/ __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__21__addr;
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__21__addr = 0;
    QData/*63:0*/ __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__21__data;
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__21__data = 0;
    IData/*31:0*/ __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__21__cycles;
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__21__cycles = 0;
    std::string __Vtask_tb_cxl_gpu_pull_window__DOT__check__22__name;
    CData/*0:0*/ __Vtask_tb_cxl_gpu_pull_window__DOT__check__22__cond;
    __Vtask_tb_cxl_gpu_pull_window__DOT__check__22__cond = 0;
    IData/*21:0*/ __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_write64__23__addr;
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_write64__23__addr = 0;
    QData/*63:0*/ __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_write64__23__data;
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_write64__23__data = 0;
    IData/*21:0*/ __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__24__addr;
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__24__addr = 0;
    QData/*63:0*/ __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__24__data;
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__24__data = 0;
    IData/*31:0*/ __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__24__cycles;
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__24__cycles = 0;
    std::string __Vtask_tb_cxl_gpu_pull_window__DOT__check__25__name;
    CData/*0:0*/ __Vtask_tb_cxl_gpu_pull_window__DOT__check__25__cond;
    __Vtask_tb_cxl_gpu_pull_window__DOT__check__25__cond = 0;
    QData/*63:0*/ __Vtask_tb_cxl_gpu_pull_window__DOT__push_stream__26__data;
    __Vtask_tb_cxl_gpu_pull_window__DOT__push_stream__26__data = 0;
    IData/*31:0*/ __Vtask_tb_cxl_gpu_pull_window__DOT__push_stream__26__cycles;
    __Vtask_tb_cxl_gpu_pull_window__DOT__push_stream__26__cycles = 0;
    QData/*63:0*/ __Vtask_tb_cxl_gpu_pull_window__DOT__push_stream__27__data;
    __Vtask_tb_cxl_gpu_pull_window__DOT__push_stream__27__data = 0;
    IData/*31:0*/ __Vtask_tb_cxl_gpu_pull_window__DOT__push_stream__27__cycles;
    __Vtask_tb_cxl_gpu_pull_window__DOT__push_stream__27__cycles = 0;
    QData/*63:0*/ __Vtask_tb_cxl_gpu_pull_window__DOT__push_stream__28__data;
    __Vtask_tb_cxl_gpu_pull_window__DOT__push_stream__28__data = 0;
    IData/*31:0*/ __Vtask_tb_cxl_gpu_pull_window__DOT__push_stream__28__cycles;
    __Vtask_tb_cxl_gpu_pull_window__DOT__push_stream__28__cycles = 0;
    QData/*63:0*/ __Vtask_tb_cxl_gpu_pull_window__DOT__push_stream__29__data;
    __Vtask_tb_cxl_gpu_pull_window__DOT__push_stream__29__data = 0;
    IData/*31:0*/ __Vtask_tb_cxl_gpu_pull_window__DOT__push_stream__29__cycles;
    __Vtask_tb_cxl_gpu_pull_window__DOT__push_stream__29__cycles = 0;
    std::string __Vtask_tb_cxl_gpu_pull_window__DOT__check__30__name;
    CData/*0:0*/ __Vtask_tb_cxl_gpu_pull_window__DOT__check__30__cond;
    __Vtask_tb_cxl_gpu_pull_window__DOT__check__30__cond = 0;
    IData/*21:0*/ __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_write64__31__addr;
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_write64__31__addr = 0;
    QData/*63:0*/ __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_write64__31__data;
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_write64__31__data = 0;
    std::string __Vtask_tb_cxl_gpu_pull_window__DOT__check__32__name;
    CData/*0:0*/ __Vtask_tb_cxl_gpu_pull_window__DOT__check__32__cond;
    __Vtask_tb_cxl_gpu_pull_window__DOT__check__32__cond = 0;
    std::string __Vtask_tb_cxl_gpu_pull_window__DOT__check__33__name;
    CData/*0:0*/ __Vtask_tb_cxl_gpu_pull_window__DOT__check__33__cond;
    __Vtask_tb_cxl_gpu_pull_window__DOT__check__33__cond = 0;
    std::string __Vtask_tb_cxl_gpu_pull_window__DOT__check__34__name;
    CData/*0:0*/ __Vtask_tb_cxl_gpu_pull_window__DOT__check__34__cond;
    __Vtask_tb_cxl_gpu_pull_window__DOT__check__34__cond = 0;
    // Body
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_address = 0U;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_write = 0U;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_read = 0U;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_writedata = 0ULL;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_byteenable = 0xffU;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__stream_valid = 0U;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__stream_data = 0ULL;
    co_await vlSelfRef.__VtrigSched_hd9edaf94__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         154);
    co_await vlSelfRef.__VtrigSched_hd9edaf94__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         154);
    co_await vlSelfRef.__VtrigSched_hd9edaf94__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         154);
    co_await vlSelfRef.__VtrigSched_hd9edaf94__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         154);
    co_await vlSelfRef.__VtrigSched_hd9edaf94__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         154);
    co_await vlSelfRef.__VtrigSched_hd9edaf94__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         154);
    co_await vlSelfRef.__VtrigSched_hd9edaf94__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         154);
    co_await vlSelfRef.__VtrigSched_hd9edaf94__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         154);
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__rst_n = 1U;
    co_await vlSelfRef.__VtrigSched_hd9edaf94__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         156);
    co_await vlSelfRef.__VtrigSched_hd9edaf94__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         156);
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__0__addr = 0U;
    co_await vlSelfRef.__VtrigSched_hd9edaf53__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         69);
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_address 
        = __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__0__addr;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_read = 1U;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_write = 0U;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_writedata = 0ULL;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_byteenable = 0xffU;
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__0__cycles = 0U;
    co_await vlSelfRef.__VtrigSched_hd9edaf94__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         76);
    co_await vlSelfRef.__VtrigSched_hd9edaf53__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         86);
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_read = 0U;
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__0__cycles = 0U;
    co_await vlSelfRef.__VtrigSched_hd9edaf94__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         89);
    {
        while ((1U & (~ (IData)(vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_readdatavalid)))) {
            co_await vlSelfRef.__VtrigSched_hd9edaf94__0.trigger(0U, 
                                                                 nullptr, 
                                                                 "@(posedge tb_cxl_gpu_pull_window.clk)", 
                                                                 "tb/tb_cxl_gpu_pull_window.sv", 
                                                                 91);
            __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__0__cycles 
                = ((IData)(1U) + __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__0__cycles);
            if (VL_UNLIKELY(VL_LTS_III(32, 0x14U, __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__0__cycles))) {
                VL_WRITEF_NX("FAIL: readdatavalid timeout at 0x%0x\n",0,
                             22,__Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__0__addr);
                vlSelfRef.tb_cxl_gpu_pull_window__DOT__errors 
                    = ((IData)(1U) + vlSelfRef.tb_cxl_gpu_pull_window__DOT__errors);
                goto __Vlabel1;
            }
        }
        __Vlabel1: ;
    }
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__0__data 
        = vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_readdata;
    tb_cxl_gpu_pull_window__DOT__unnamedblk1__DOT__rd0 
        = __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__0__data;
    __Vtask_tb_cxl_gpu_pull_window__DOT__check__1__cond 
        = (4U == (IData)(tb_cxl_gpu_pull_window__DOT__unnamedblk1__DOT__rd0));
    __Vtask_tb_cxl_gpu_pull_window__DOT__check__1__name = 
        std::string{"reset credits equal FIFO_DEPTH"};
    if (__Vtask_tb_cxl_gpu_pull_window__DOT__check__1__cond) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxl_gpu_pull_window__DOT__check__1__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_cxl_gpu_pull_window__DOT__check__1__name));
        vlSelfRef.tb_cxl_gpu_pull_window__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_cxl_gpu_pull_window__DOT__errors);
    }
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__2__addr = 8U;
    co_await vlSelfRef.__VtrigSched_hd9edaf53__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         69);
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_address 
        = __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__2__addr;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_read = 1U;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_write = 0U;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_writedata = 0ULL;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_byteenable = 0xffU;
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__2__cycles = 0U;
    co_await vlSelfRef.__VtrigSched_hd9edaf94__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         76);
    co_await vlSelfRef.__VtrigSched_hd9edaf53__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         86);
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_read = 0U;
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__2__cycles = 0U;
    co_await vlSelfRef.__VtrigSched_hd9edaf94__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         89);
    {
        while ((1U & (~ (IData)(vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_readdatavalid)))) {
            co_await vlSelfRef.__VtrigSched_hd9edaf94__0.trigger(0U, 
                                                                 nullptr, 
                                                                 "@(posedge tb_cxl_gpu_pull_window.clk)", 
                                                                 "tb/tb_cxl_gpu_pull_window.sv", 
                                                                 91);
            __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__2__cycles 
                = ((IData)(1U) + __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__2__cycles);
            if (VL_UNLIKELY(VL_LTS_III(32, 0x14U, __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__2__cycles))) {
                VL_WRITEF_NX("FAIL: readdatavalid timeout at 0x%0x\n",0,
                             22,__Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__2__addr);
                vlSelfRef.tb_cxl_gpu_pull_window__DOT__errors 
                    = ((IData)(1U) + vlSelfRef.tb_cxl_gpu_pull_window__DOT__errors);
                goto __Vlabel2;
            }
        }
        __Vlabel2: ;
    }
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__2__data 
        = vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_readdata;
    tb_cxl_gpu_pull_window__DOT__unnamedblk1__DOT__rd0 
        = __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__2__data;
    __Vtask_tb_cxl_gpu_pull_window__DOT__check__3__cond 
        = (0U == (IData)(tb_cxl_gpu_pull_window__DOT__unnamedblk1__DOT__rd0));
    __Vtask_tb_cxl_gpu_pull_window__DOT__check__3__name = 
        std::string{"reset fill is zero"};
    if (__Vtask_tb_cxl_gpu_pull_window__DOT__check__3__cond) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxl_gpu_pull_window__DOT__check__3__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_cxl_gpu_pull_window__DOT__check__3__name));
        vlSelfRef.tb_cxl_gpu_pull_window__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_cxl_gpu_pull_window__DOT__errors);
    }
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__4__addr = 0x100U;
    co_await vlSelfRef.__VtrigSched_hd9edaf53__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         69);
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_address 
        = __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__4__addr;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_read = 1U;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_write = 0U;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_writedata = 0ULL;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_byteenable = 0xffU;
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__4__cycles = 0U;
    co_await vlSelfRef.__VtrigSched_hd9edaf94__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         76);
    co_await vlSelfRef.__VtrigSched_hd9edaf53__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         86);
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_read = 0U;
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__4__cycles = 0U;
    co_await vlSelfRef.__VtrigSched_hd9edaf94__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         89);
    {
        while ((1U & (~ (IData)(vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_readdatavalid)))) {
            co_await vlSelfRef.__VtrigSched_hd9edaf94__0.trigger(0U, 
                                                                 nullptr, 
                                                                 "@(posedge tb_cxl_gpu_pull_window.clk)", 
                                                                 "tb/tb_cxl_gpu_pull_window.sv", 
                                                                 91);
            __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__4__cycles 
                = ((IData)(1U) + __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__4__cycles);
            if (VL_UNLIKELY(VL_LTS_III(32, 0x14U, __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__4__cycles))) {
                VL_WRITEF_NX("FAIL: readdatavalid timeout at 0x%0x\n",0,
                             22,__Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__4__addr);
                vlSelfRef.tb_cxl_gpu_pull_window__DOT__errors 
                    = ((IData)(1U) + vlSelfRef.tb_cxl_gpu_pull_window__DOT__errors);
                goto __Vlabel3;
            }
        }
        __Vlabel3: ;
    }
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__4__data 
        = vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_readdata;
    tb_cxl_gpu_pull_window__DOT__unnamedblk1__DOT__rd0 
        = __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__4__data;
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__5__addr = 0x108U;
    co_await vlSelfRef.__VtrigSched_hd9edaf53__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         69);
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_address 
        = __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__5__addr;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_read = 1U;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_write = 0U;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_writedata = 0ULL;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_byteenable = 0xffU;
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__5__cycles = 0U;
    co_await vlSelfRef.__VtrigSched_hd9edaf94__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         76);
    co_await vlSelfRef.__VtrigSched_hd9edaf53__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         86);
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_read = 0U;
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__5__cycles = 0U;
    co_await vlSelfRef.__VtrigSched_hd9edaf94__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         89);
    {
        while ((1U & (~ (IData)(vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_readdatavalid)))) {
            co_await vlSelfRef.__VtrigSched_hd9edaf94__0.trigger(0U, 
                                                                 nullptr, 
                                                                 "@(posedge tb_cxl_gpu_pull_window.clk)", 
                                                                 "tb/tb_cxl_gpu_pull_window.sv", 
                                                                 91);
            __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__5__cycles 
                = ((IData)(1U) + __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__5__cycles);
            if (VL_UNLIKELY(VL_LTS_III(32, 0x14U, __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__5__cycles))) {
                VL_WRITEF_NX("FAIL: readdatavalid timeout at 0x%0x\n",0,
                             22,__Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__5__addr);
                vlSelfRef.tb_cxl_gpu_pull_window__DOT__errors 
                    = ((IData)(1U) + vlSelfRef.tb_cxl_gpu_pull_window__DOT__errors);
                goto __Vlabel4;
            }
        }
        __Vlabel4: ;
    }
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__5__data 
        = vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_readdata;
    tb_cxl_gpu_pull_window__DOT__unnamedblk1__DOT__rd1 
        = __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__5__data;
    __Vtask_tb_cxl_gpu_pull_window__DOT__check__6__cond 
        = (0xc0de780100000100ULL == tb_cxl_gpu_pull_window__DOT__unnamedblk1__DOT__rd0);
    __Vtask_tb_cxl_gpu_pull_window__DOT__check__6__name = 
        std::string{"pattern read at 0x100"};
    if (__Vtask_tb_cxl_gpu_pull_window__DOT__check__6__cond) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxl_gpu_pull_window__DOT__check__6__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_cxl_gpu_pull_window__DOT__check__6__name));
        vlSelfRef.tb_cxl_gpu_pull_window__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_cxl_gpu_pull_window__DOT__errors);
    }
    __Vtask_tb_cxl_gpu_pull_window__DOT__check__7__cond 
        = (0xc0de780100000108ULL == tb_cxl_gpu_pull_window__DOT__unnamedblk1__DOT__rd1);
    __Vtask_tb_cxl_gpu_pull_window__DOT__check__7__name = 
        std::string{"pattern read at 0x108"};
    if (__Vtask_tb_cxl_gpu_pull_window__DOT__check__7__cond) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxl_gpu_pull_window__DOT__check__7__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_cxl_gpu_pull_window__DOT__check__7__name));
        vlSelfRef.tb_cxl_gpu_pull_window__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_cxl_gpu_pull_window__DOT__errors);
    }
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_write64__8__data = 0ULL;
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_write64__8__addr = 0x10U;
    co_await vlSelfRef.__VtrigSched_hd9edaf53__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         104);
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_address 
        = __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_write64__8__addr;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_write = 1U;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_read = 0U;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_writedata 
        = __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_write64__8__data;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_byteenable = 0xffU;
    co_await vlSelfRef.__VtrigSched_hd9edaf94__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         111);
    co_await vlSelfRef.__VtrigSched_hd9edaf53__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         121);
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_write = 0U;
    __Vtask_tb_cxl_gpu_pull_window__DOT__push_stream__9__data = 0x1111222233334444ULL;
    co_await vlSelfRef.__VtrigSched_hd9edaf53__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         127);
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__stream_data 
        = __Vtask_tb_cxl_gpu_pull_window__DOT__push_stream__9__data;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__stream_valid = 1U;
    __Vtask_tb_cxl_gpu_pull_window__DOT__push_stream__9__cycles = 0U;
    co_await vlSelfRef.__VtrigSched_hd9edaf94__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         131);
    {
        while ((4U == (IData)(vlSelfRef.tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_count))) {
            co_await vlSelfRef.__VtrigSched_hd9edaf94__0.trigger(0U, 
                                                                 nullptr, 
                                                                 "@(posedge tb_cxl_gpu_pull_window.clk)", 
                                                                 "tb/tb_cxl_gpu_pull_window.sv", 
                                                                 133);
            __Vtask_tb_cxl_gpu_pull_window__DOT__push_stream__9__cycles 
                = ((IData)(1U) + __Vtask_tb_cxl_gpu_pull_window__DOT__push_stream__9__cycles);
            if (VL_UNLIKELY(VL_LTS_III(32, 0x14U, __Vtask_tb_cxl_gpu_pull_window__DOT__push_stream__9__cycles))) {
                VL_WRITEF_NX("FAIL: stream_ready timeout\n",0);
                vlSelfRef.tb_cxl_gpu_pull_window__DOT__errors 
                    = ((IData)(1U) + vlSelfRef.tb_cxl_gpu_pull_window__DOT__errors);
                goto __Vlabel5;
            }
        }
        __Vlabel5: ;
    }
    co_await vlSelfRef.__VtrigSched_hd9edaf53__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         141);
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__stream_valid = 0U;
    __Vtask_tb_cxl_gpu_pull_window__DOT__push_stream__10__data = 0xaaaabbbbccccddddULL;
    co_await vlSelfRef.__VtrigSched_hd9edaf53__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         127);
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__stream_data 
        = __Vtask_tb_cxl_gpu_pull_window__DOT__push_stream__10__data;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__stream_valid = 1U;
    __Vtask_tb_cxl_gpu_pull_window__DOT__push_stream__10__cycles = 0U;
    co_await vlSelfRef.__VtrigSched_hd9edaf94__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         131);
    {
        while ((4U == (IData)(vlSelfRef.tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_count))) {
            co_await vlSelfRef.__VtrigSched_hd9edaf94__0.trigger(0U, 
                                                                 nullptr, 
                                                                 "@(posedge tb_cxl_gpu_pull_window.clk)", 
                                                                 "tb/tb_cxl_gpu_pull_window.sv", 
                                                                 133);
            __Vtask_tb_cxl_gpu_pull_window__DOT__push_stream__10__cycles 
                = ((IData)(1U) + __Vtask_tb_cxl_gpu_pull_window__DOT__push_stream__10__cycles);
            if (VL_UNLIKELY(VL_LTS_III(32, 0x14U, __Vtask_tb_cxl_gpu_pull_window__DOT__push_stream__10__cycles))) {
                VL_WRITEF_NX("FAIL: stream_ready timeout\n",0);
                vlSelfRef.tb_cxl_gpu_pull_window__DOT__errors 
                    = ((IData)(1U) + vlSelfRef.tb_cxl_gpu_pull_window__DOT__errors);
                goto __Vlabel6;
            }
        }
        __Vlabel6: ;
    }
    co_await vlSelfRef.__VtrigSched_hd9edaf53__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         141);
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__stream_valid = 0U;
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__11__addr = 8U;
    co_await vlSelfRef.__VtrigSched_hd9edaf53__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         69);
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_address 
        = __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__11__addr;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_read = 1U;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_write = 0U;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_writedata = 0ULL;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_byteenable = 0xffU;
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__11__cycles = 0U;
    co_await vlSelfRef.__VtrigSched_hd9edaf94__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         76);
    co_await vlSelfRef.__VtrigSched_hd9edaf53__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         86);
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_read = 0U;
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__11__cycles = 0U;
    co_await vlSelfRef.__VtrigSched_hd9edaf94__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         89);
    {
        while ((1U & (~ (IData)(vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_readdatavalid)))) {
            co_await vlSelfRef.__VtrigSched_hd9edaf94__0.trigger(0U, 
                                                                 nullptr, 
                                                                 "@(posedge tb_cxl_gpu_pull_window.clk)", 
                                                                 "tb/tb_cxl_gpu_pull_window.sv", 
                                                                 91);
            __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__11__cycles 
                = ((IData)(1U) + __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__11__cycles);
            if (VL_UNLIKELY(VL_LTS_III(32, 0x14U, __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__11__cycles))) {
                VL_WRITEF_NX("FAIL: readdatavalid timeout at 0x%0x\n",0,
                             22,__Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__11__addr);
                vlSelfRef.tb_cxl_gpu_pull_window__DOT__errors 
                    = ((IData)(1U) + vlSelfRef.tb_cxl_gpu_pull_window__DOT__errors);
                goto __Vlabel7;
            }
        }
        __Vlabel7: ;
    }
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__11__data 
        = vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_readdata;
    tb_cxl_gpu_pull_window__DOT__unnamedblk2__DOT__rd0 
        = __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__11__data;
    __Vtask_tb_cxl_gpu_pull_window__DOT__check__12__cond 
        = (2U == (IData)(tb_cxl_gpu_pull_window__DOT__unnamedblk2__DOT__rd0));
    __Vtask_tb_cxl_gpu_pull_window__DOT__check__12__name = 
        std::string{"fill is two after two pushes"};
    if (__Vtask_tb_cxl_gpu_pull_window__DOT__check__12__cond) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxl_gpu_pull_window__DOT__check__12__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_cxl_gpu_pull_window__DOT__check__12__name));
        vlSelfRef.tb_cxl_gpu_pull_window__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_cxl_gpu_pull_window__DOT__errors);
    }
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__13__addr = 0x100U;
    co_await vlSelfRef.__VtrigSched_hd9edaf53__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         69);
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_address 
        = __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__13__addr;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_read = 1U;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_write = 0U;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_writedata = 0ULL;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_byteenable = 0xffU;
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__13__cycles = 0U;
    co_await vlSelfRef.__VtrigSched_hd9edaf94__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         76);
    co_await vlSelfRef.__VtrigSched_hd9edaf53__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         86);
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_read = 0U;
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__13__cycles = 0U;
    co_await vlSelfRef.__VtrigSched_hd9edaf94__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         89);
    {
        while ((1U & (~ (IData)(vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_readdatavalid)))) {
            co_await vlSelfRef.__VtrigSched_hd9edaf94__0.trigger(0U, 
                                                                 nullptr, 
                                                                 "@(posedge tb_cxl_gpu_pull_window.clk)", 
                                                                 "tb/tb_cxl_gpu_pull_window.sv", 
                                                                 91);
            __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__13__cycles 
                = ((IData)(1U) + __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__13__cycles);
            if (VL_UNLIKELY(VL_LTS_III(32, 0x14U, __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__13__cycles))) {
                VL_WRITEF_NX("FAIL: readdatavalid timeout at 0x%0x\n",0,
                             22,__Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__13__addr);
                vlSelfRef.tb_cxl_gpu_pull_window__DOT__errors 
                    = ((IData)(1U) + vlSelfRef.tb_cxl_gpu_pull_window__DOT__errors);
                goto __Vlabel8;
            }
        }
        __Vlabel8: ;
    }
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__13__data 
        = vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_readdata;
    tb_cxl_gpu_pull_window__DOT__unnamedblk2__DOT__rd0 
        = __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__13__data;
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__14__addr = 0x108U;
    co_await vlSelfRef.__VtrigSched_hd9edaf53__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         69);
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_address 
        = __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__14__addr;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_read = 1U;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_write = 0U;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_writedata = 0ULL;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_byteenable = 0xffU;
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__14__cycles = 0U;
    co_await vlSelfRef.__VtrigSched_hd9edaf94__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         76);
    co_await vlSelfRef.__VtrigSched_hd9edaf53__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         86);
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_read = 0U;
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__14__cycles = 0U;
    co_await vlSelfRef.__VtrigSched_hd9edaf94__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         89);
    {
        while ((1U & (~ (IData)(vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_readdatavalid)))) {
            co_await vlSelfRef.__VtrigSched_hd9edaf94__0.trigger(0U, 
                                                                 nullptr, 
                                                                 "@(posedge tb_cxl_gpu_pull_window.clk)", 
                                                                 "tb/tb_cxl_gpu_pull_window.sv", 
                                                                 91);
            __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__14__cycles 
                = ((IData)(1U) + __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__14__cycles);
            if (VL_UNLIKELY(VL_LTS_III(32, 0x14U, __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__14__cycles))) {
                VL_WRITEF_NX("FAIL: readdatavalid timeout at 0x%0x\n",0,
                             22,__Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__14__addr);
                vlSelfRef.tb_cxl_gpu_pull_window__DOT__errors 
                    = ((IData)(1U) + vlSelfRef.tb_cxl_gpu_pull_window__DOT__errors);
                goto __Vlabel9;
            }
        }
        __Vlabel9: ;
    }
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__14__data 
        = vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_readdata;
    tb_cxl_gpu_pull_window__DOT__unnamedblk2__DOT__rd1 
        = __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__14__data;
    __Vtask_tb_cxl_gpu_pull_window__DOT__check__15__cond 
        = (0x1111222233334444ULL == tb_cxl_gpu_pull_window__DOT__unnamedblk2__DOT__rd0);
    __Vtask_tb_cxl_gpu_pull_window__DOT__check__15__name = 
        std::string{"first FIFO pull"};
    if (__Vtask_tb_cxl_gpu_pull_window__DOT__check__15__cond) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxl_gpu_pull_window__DOT__check__15__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_cxl_gpu_pull_window__DOT__check__15__name));
        vlSelfRef.tb_cxl_gpu_pull_window__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_cxl_gpu_pull_window__DOT__errors);
    }
    __Vtask_tb_cxl_gpu_pull_window__DOT__check__16__cond 
        = (0xaaaabbbbccccddddULL == tb_cxl_gpu_pull_window__DOT__unnamedblk2__DOT__rd1);
    __Vtask_tb_cxl_gpu_pull_window__DOT__check__16__name = 
        std::string{"second FIFO pull"};
    if (__Vtask_tb_cxl_gpu_pull_window__DOT__check__16__cond) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxl_gpu_pull_window__DOT__check__16__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_cxl_gpu_pull_window__DOT__check__16__name));
        vlSelfRef.tb_cxl_gpu_pull_window__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_cxl_gpu_pull_window__DOT__errors);
    }
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__17__addr = 8U;
    co_await vlSelfRef.__VtrigSched_hd9edaf53__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         69);
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_address 
        = __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__17__addr;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_read = 1U;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_write = 0U;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_writedata = 0ULL;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_byteenable = 0xffU;
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__17__cycles = 0U;
    co_await vlSelfRef.__VtrigSched_hd9edaf94__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         76);
    co_await vlSelfRef.__VtrigSched_hd9edaf53__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         86);
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_read = 0U;
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__17__cycles = 0U;
    co_await vlSelfRef.__VtrigSched_hd9edaf94__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         89);
    {
        while ((1U & (~ (IData)(vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_readdatavalid)))) {
            co_await vlSelfRef.__VtrigSched_hd9edaf94__0.trigger(0U, 
                                                                 nullptr, 
                                                                 "@(posedge tb_cxl_gpu_pull_window.clk)", 
                                                                 "tb/tb_cxl_gpu_pull_window.sv", 
                                                                 91);
            __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__17__cycles 
                = ((IData)(1U) + __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__17__cycles);
            if (VL_UNLIKELY(VL_LTS_III(32, 0x14U, __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__17__cycles))) {
                VL_WRITEF_NX("FAIL: readdatavalid timeout at 0x%0x\n",0,
                             22,__Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__17__addr);
                vlSelfRef.tb_cxl_gpu_pull_window__DOT__errors 
                    = ((IData)(1U) + vlSelfRef.tb_cxl_gpu_pull_window__DOT__errors);
                goto __Vlabel10;
            }
        }
        __Vlabel10: ;
    }
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__17__data 
        = vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_readdata;
    tb_cxl_gpu_pull_window__DOT__unnamedblk2__DOT__rd0 
        = __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__17__data;
    __Vtask_tb_cxl_gpu_pull_window__DOT__check__18__cond 
        = (0U == (IData)(tb_cxl_gpu_pull_window__DOT__unnamedblk2__DOT__rd0));
    __Vtask_tb_cxl_gpu_pull_window__DOT__check__18__name = 
        std::string{"fill returns to zero"};
    if (__Vtask_tb_cxl_gpu_pull_window__DOT__check__18__cond) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxl_gpu_pull_window__DOT__check__18__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_cxl_gpu_pull_window__DOT__check__18__name));
        vlSelfRef.tb_cxl_gpu_pull_window__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_cxl_gpu_pull_window__DOT__errors);
    }
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__19__addr = 0x100U;
    co_await vlSelfRef.__VtrigSched_hd9edaf53__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         69);
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_address 
        = __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__19__addr;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_read = 1U;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_write = 0U;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_writedata = 0ULL;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_byteenable = 0xffU;
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__19__cycles = 0U;
    co_await vlSelfRef.__VtrigSched_hd9edaf94__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         76);
    co_await vlSelfRef.__VtrigSched_hd9edaf53__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         86);
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_read = 0U;
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__19__cycles = 0U;
    co_await vlSelfRef.__VtrigSched_hd9edaf94__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         89);
    {
        while ((1U & (~ (IData)(vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_readdatavalid)))) {
            co_await vlSelfRef.__VtrigSched_hd9edaf94__0.trigger(0U, 
                                                                 nullptr, 
                                                                 "@(posedge tb_cxl_gpu_pull_window.clk)", 
                                                                 "tb/tb_cxl_gpu_pull_window.sv", 
                                                                 91);
            __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__19__cycles 
                = ((IData)(1U) + __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__19__cycles);
            if (VL_UNLIKELY(VL_LTS_III(32, 0x14U, __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__19__cycles))) {
                VL_WRITEF_NX("FAIL: readdatavalid timeout at 0x%0x\n",0,
                             22,__Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__19__addr);
                vlSelfRef.tb_cxl_gpu_pull_window__DOT__errors 
                    = ((IData)(1U) + vlSelfRef.tb_cxl_gpu_pull_window__DOT__errors);
                goto __Vlabel11;
            }
        }
        __Vlabel11: ;
    }
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__19__data 
        = vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_readdata;
    tb_cxl_gpu_pull_window__DOT__unnamedblk3__DOT__rd0 
        = __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__19__data;
    __Vtask_tb_cxl_gpu_pull_window__DOT__check__20__cond 
        = (0ULL == tb_cxl_gpu_pull_window__DOT__unnamedblk3__DOT__rd0);
    __Vtask_tb_cxl_gpu_pull_window__DOT__check__20__name = 
        std::string{"empty FIFO read returns zero"};
    if (__Vtask_tb_cxl_gpu_pull_window__DOT__check__20__cond) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxl_gpu_pull_window__DOT__check__20__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_cxl_gpu_pull_window__DOT__check__20__name));
        vlSelfRef.tb_cxl_gpu_pull_window__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_cxl_gpu_pull_window__DOT__errors);
    }
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__21__addr = 0x18U;
    co_await vlSelfRef.__VtrigSched_hd9edaf53__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         69);
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_address 
        = __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__21__addr;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_read = 1U;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_write = 0U;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_writedata = 0ULL;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_byteenable = 0xffU;
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__21__cycles = 0U;
    co_await vlSelfRef.__VtrigSched_hd9edaf94__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         76);
    co_await vlSelfRef.__VtrigSched_hd9edaf53__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         86);
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_read = 0U;
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__21__cycles = 0U;
    co_await vlSelfRef.__VtrigSched_hd9edaf94__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         89);
    {
        while ((1U & (~ (IData)(vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_readdatavalid)))) {
            co_await vlSelfRef.__VtrigSched_hd9edaf94__0.trigger(0U, 
                                                                 nullptr, 
                                                                 "@(posedge tb_cxl_gpu_pull_window.clk)", 
                                                                 "tb/tb_cxl_gpu_pull_window.sv", 
                                                                 91);
            __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__21__cycles 
                = ((IData)(1U) + __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__21__cycles);
            if (VL_UNLIKELY(VL_LTS_III(32, 0x14U, __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__21__cycles))) {
                VL_WRITEF_NX("FAIL: readdatavalid timeout at 0x%0x\n",0,
                             22,__Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__21__addr);
                vlSelfRef.tb_cxl_gpu_pull_window__DOT__errors 
                    = ((IData)(1U) + vlSelfRef.tb_cxl_gpu_pull_window__DOT__errors);
                goto __Vlabel12;
            }
        }
        __Vlabel12: ;
    }
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__21__data 
        = vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_readdata;
    tb_cxl_gpu_pull_window__DOT__unnamedblk3__DOT__rd0 
        = __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__21__data;
    __Vtask_tb_cxl_gpu_pull_window__DOT__check__22__cond 
        = (1U & (IData)(tb_cxl_gpu_pull_window__DOT__unnamedblk3__DOT__rd0));
    __Vtask_tb_cxl_gpu_pull_window__DOT__check__22__name = 
        std::string{"empty FIFO read sets underrun"};
    if (__Vtask_tb_cxl_gpu_pull_window__DOT__check__22__cond) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxl_gpu_pull_window__DOT__check__22__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_cxl_gpu_pull_window__DOT__check__22__name));
        vlSelfRef.tb_cxl_gpu_pull_window__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_cxl_gpu_pull_window__DOT__errors);
    }
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_write64__23__data = 1ULL;
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_write64__23__addr = 0x18U;
    co_await vlSelfRef.__VtrigSched_hd9edaf53__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         104);
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_address 
        = __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_write64__23__addr;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_write = 1U;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_read = 0U;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_writedata 
        = __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_write64__23__data;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_byteenable = 0xffU;
    co_await vlSelfRef.__VtrigSched_hd9edaf94__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         111);
    co_await vlSelfRef.__VtrigSched_hd9edaf53__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         121);
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_write = 0U;
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__24__addr = 0x18U;
    co_await vlSelfRef.__VtrigSched_hd9edaf53__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         69);
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_address 
        = __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__24__addr;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_read = 1U;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_write = 0U;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_writedata = 0ULL;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_byteenable = 0xffU;
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__24__cycles = 0U;
    co_await vlSelfRef.__VtrigSched_hd9edaf94__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         76);
    co_await vlSelfRef.__VtrigSched_hd9edaf53__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         86);
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_read = 0U;
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__24__cycles = 0U;
    co_await vlSelfRef.__VtrigSched_hd9edaf94__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         89);
    {
        while ((1U & (~ (IData)(vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_readdatavalid)))) {
            co_await vlSelfRef.__VtrigSched_hd9edaf94__0.trigger(0U, 
                                                                 nullptr, 
                                                                 "@(posedge tb_cxl_gpu_pull_window.clk)", 
                                                                 "tb/tb_cxl_gpu_pull_window.sv", 
                                                                 91);
            __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__24__cycles 
                = ((IData)(1U) + __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__24__cycles);
            if (VL_UNLIKELY(VL_LTS_III(32, 0x14U, __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__24__cycles))) {
                VL_WRITEF_NX("FAIL: readdatavalid timeout at 0x%0x\n",0,
                             22,__Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__24__addr);
                vlSelfRef.tb_cxl_gpu_pull_window__DOT__errors 
                    = ((IData)(1U) + vlSelfRef.tb_cxl_gpu_pull_window__DOT__errors);
                goto __Vlabel13;
            }
        }
        __Vlabel13: ;
    }
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__24__data 
        = vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_readdata;
    tb_cxl_gpu_pull_window__DOT__unnamedblk3__DOT__rd0 
        = __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_read64__24__data;
    __Vtask_tb_cxl_gpu_pull_window__DOT__check__25__cond 
        = (1U & (~ (IData)(tb_cxl_gpu_pull_window__DOT__unnamedblk3__DOT__rd0)));
    __Vtask_tb_cxl_gpu_pull_window__DOT__check__25__name = 
        std::string{"write-1-clear clears underrun"};
    if (__Vtask_tb_cxl_gpu_pull_window__DOT__check__25__cond) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxl_gpu_pull_window__DOT__check__25__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_cxl_gpu_pull_window__DOT__check__25__name));
        vlSelfRef.tb_cxl_gpu_pull_window__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_cxl_gpu_pull_window__DOT__errors);
    }
    __Vtask_tb_cxl_gpu_pull_window__DOT__push_stream__26__data = 1ULL;
    co_await vlSelfRef.__VtrigSched_hd9edaf53__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         127);
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__stream_data 
        = __Vtask_tb_cxl_gpu_pull_window__DOT__push_stream__26__data;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__stream_valid = 1U;
    __Vtask_tb_cxl_gpu_pull_window__DOT__push_stream__26__cycles = 0U;
    co_await vlSelfRef.__VtrigSched_hd9edaf94__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         131);
    {
        while ((4U == (IData)(vlSelfRef.tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_count))) {
            co_await vlSelfRef.__VtrigSched_hd9edaf94__0.trigger(0U, 
                                                                 nullptr, 
                                                                 "@(posedge tb_cxl_gpu_pull_window.clk)", 
                                                                 "tb/tb_cxl_gpu_pull_window.sv", 
                                                                 133);
            __Vtask_tb_cxl_gpu_pull_window__DOT__push_stream__26__cycles 
                = ((IData)(1U) + __Vtask_tb_cxl_gpu_pull_window__DOT__push_stream__26__cycles);
            if (VL_UNLIKELY(VL_LTS_III(32, 0x14U, __Vtask_tb_cxl_gpu_pull_window__DOT__push_stream__26__cycles))) {
                VL_WRITEF_NX("FAIL: stream_ready timeout\n",0);
                vlSelfRef.tb_cxl_gpu_pull_window__DOT__errors 
                    = ((IData)(1U) + vlSelfRef.tb_cxl_gpu_pull_window__DOT__errors);
                goto __Vlabel14;
            }
        }
        __Vlabel14: ;
    }
    co_await vlSelfRef.__VtrigSched_hd9edaf53__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         141);
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__stream_valid = 0U;
    __Vtask_tb_cxl_gpu_pull_window__DOT__push_stream__27__data = 2ULL;
    co_await vlSelfRef.__VtrigSched_hd9edaf53__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         127);
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__stream_data 
        = __Vtask_tb_cxl_gpu_pull_window__DOT__push_stream__27__data;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__stream_valid = 1U;
    __Vtask_tb_cxl_gpu_pull_window__DOT__push_stream__27__cycles = 0U;
    co_await vlSelfRef.__VtrigSched_hd9edaf94__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         131);
    {
        while ((4U == (IData)(vlSelfRef.tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_count))) {
            co_await vlSelfRef.__VtrigSched_hd9edaf94__0.trigger(0U, 
                                                                 nullptr, 
                                                                 "@(posedge tb_cxl_gpu_pull_window.clk)", 
                                                                 "tb/tb_cxl_gpu_pull_window.sv", 
                                                                 133);
            __Vtask_tb_cxl_gpu_pull_window__DOT__push_stream__27__cycles 
                = ((IData)(1U) + __Vtask_tb_cxl_gpu_pull_window__DOT__push_stream__27__cycles);
            if (VL_UNLIKELY(VL_LTS_III(32, 0x14U, __Vtask_tb_cxl_gpu_pull_window__DOT__push_stream__27__cycles))) {
                VL_WRITEF_NX("FAIL: stream_ready timeout\n",0);
                vlSelfRef.tb_cxl_gpu_pull_window__DOT__errors 
                    = ((IData)(1U) + vlSelfRef.tb_cxl_gpu_pull_window__DOT__errors);
                goto __Vlabel15;
            }
        }
        __Vlabel15: ;
    }
    co_await vlSelfRef.__VtrigSched_hd9edaf53__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         141);
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__stream_valid = 0U;
    __Vtask_tb_cxl_gpu_pull_window__DOT__push_stream__28__data = 3ULL;
    co_await vlSelfRef.__VtrigSched_hd9edaf53__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         127);
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__stream_data 
        = __Vtask_tb_cxl_gpu_pull_window__DOT__push_stream__28__data;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__stream_valid = 1U;
    __Vtask_tb_cxl_gpu_pull_window__DOT__push_stream__28__cycles = 0U;
    co_await vlSelfRef.__VtrigSched_hd9edaf94__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         131);
    {
        while ((4U == (IData)(vlSelfRef.tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_count))) {
            co_await vlSelfRef.__VtrigSched_hd9edaf94__0.trigger(0U, 
                                                                 nullptr, 
                                                                 "@(posedge tb_cxl_gpu_pull_window.clk)", 
                                                                 "tb/tb_cxl_gpu_pull_window.sv", 
                                                                 133);
            __Vtask_tb_cxl_gpu_pull_window__DOT__push_stream__28__cycles 
                = ((IData)(1U) + __Vtask_tb_cxl_gpu_pull_window__DOT__push_stream__28__cycles);
            if (VL_UNLIKELY(VL_LTS_III(32, 0x14U, __Vtask_tb_cxl_gpu_pull_window__DOT__push_stream__28__cycles))) {
                VL_WRITEF_NX("FAIL: stream_ready timeout\n",0);
                vlSelfRef.tb_cxl_gpu_pull_window__DOT__errors 
                    = ((IData)(1U) + vlSelfRef.tb_cxl_gpu_pull_window__DOT__errors);
                goto __Vlabel16;
            }
        }
        __Vlabel16: ;
    }
    co_await vlSelfRef.__VtrigSched_hd9edaf53__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         141);
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__stream_valid = 0U;
    __Vtask_tb_cxl_gpu_pull_window__DOT__push_stream__29__data = 4ULL;
    co_await vlSelfRef.__VtrigSched_hd9edaf53__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         127);
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__stream_data 
        = __Vtask_tb_cxl_gpu_pull_window__DOT__push_stream__29__data;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__stream_valid = 1U;
    __Vtask_tb_cxl_gpu_pull_window__DOT__push_stream__29__cycles = 0U;
    co_await vlSelfRef.__VtrigSched_hd9edaf94__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         131);
    {
        while ((4U == (IData)(vlSelfRef.tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_count))) {
            co_await vlSelfRef.__VtrigSched_hd9edaf94__0.trigger(0U, 
                                                                 nullptr, 
                                                                 "@(posedge tb_cxl_gpu_pull_window.clk)", 
                                                                 "tb/tb_cxl_gpu_pull_window.sv", 
                                                                 133);
            __Vtask_tb_cxl_gpu_pull_window__DOT__push_stream__29__cycles 
                = ((IData)(1U) + __Vtask_tb_cxl_gpu_pull_window__DOT__push_stream__29__cycles);
            if (VL_UNLIKELY(VL_LTS_III(32, 0x14U, __Vtask_tb_cxl_gpu_pull_window__DOT__push_stream__29__cycles))) {
                VL_WRITEF_NX("FAIL: stream_ready timeout\n",0);
                vlSelfRef.tb_cxl_gpu_pull_window__DOT__errors 
                    = ((IData)(1U) + vlSelfRef.tb_cxl_gpu_pull_window__DOT__errors);
                goto __Vlabel17;
            }
        }
        __Vlabel17: ;
    }
    co_await vlSelfRef.__VtrigSched_hd9edaf53__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         141);
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__stream_valid = 0U;
    co_await vlSelfRef.__VtrigSched_hd9edaf94__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         206);
    __Vtask_tb_cxl_gpu_pull_window__DOT__check__30__cond 
        = (4U == (IData)(vlSelfRef.tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_count));
    __Vtask_tb_cxl_gpu_pull_window__DOT__check__30__name = 
        std::string{"stream_ready deasserts when full"};
    if (__Vtask_tb_cxl_gpu_pull_window__DOT__check__30__cond) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxl_gpu_pull_window__DOT__check__30__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_cxl_gpu_pull_window__DOT__check__30__name));
        vlSelfRef.tb_cxl_gpu_pull_window__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_cxl_gpu_pull_window__DOT__errors);
    }
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_write64__31__data = 1ULL;
    __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_write64__31__addr = 0x20U;
    co_await vlSelfRef.__VtrigSched_hd9edaf53__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         104);
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_address 
        = __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_write64__31__addr;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_write = 1U;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_read = 0U;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_writedata 
        = __Vtask_tb_cxl_gpu_pull_window__DOT__avmm_write64__31__data;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_byteenable = 0xffU;
    co_await vlSelfRef.__VtrigSched_hd9edaf94__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         111);
    co_await vlSelfRef.__VtrigSched_hd9edaf53__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         121);
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_write = 0U;
    co_await vlSelfRef.__VtrigSched_hd9edaf94__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_cxl_gpu_pull_window.clk)", 
                                                         "tb/tb_cxl_gpu_pull_window.sv", 
                                                         210);
    __Vtask_tb_cxl_gpu_pull_window__DOT__check__32__cond 
        = (4U != (IData)(vlSelfRef.tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_count));
    __Vtask_tb_cxl_gpu_pull_window__DOT__check__32__name = 
        std::string{"reset restores stream_ready"};
    if (__Vtask_tb_cxl_gpu_pull_window__DOT__check__32__cond) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxl_gpu_pull_window__DOT__check__32__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_cxl_gpu_pull_window__DOT__check__32__name));
        vlSelfRef.tb_cxl_gpu_pull_window__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_cxl_gpu_pull_window__DOT__errors);
    }
    __Vtask_tb_cxl_gpu_pull_window__DOT__check__33__cond 
        = (0U == (IData)(vlSelfRef.tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_count));
    __Vtask_tb_cxl_gpu_pull_window__DOT__check__33__name = 
        std::string{"reset clears fill"};
    if (__Vtask_tb_cxl_gpu_pull_window__DOT__check__33__cond) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxl_gpu_pull_window__DOT__check__33__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_cxl_gpu_pull_window__DOT__check__33__name));
        vlSelfRef.tb_cxl_gpu_pull_window__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_cxl_gpu_pull_window__DOT__errors);
    }
    __Vtask_tb_cxl_gpu_pull_window__DOT__check__34__cond 
        = (4U == ((IData)(4U) - (IData)(vlSelfRef.tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_count)));
    __Vtask_tb_cxl_gpu_pull_window__DOT__check__34__name = 
        std::string{"reset restores credits"};
    if (__Vtask_tb_cxl_gpu_pull_window__DOT__check__34__cond) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxl_gpu_pull_window__DOT__check__34__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_cxl_gpu_pull_window__DOT__check__34__name));
        vlSelfRef.tb_cxl_gpu_pull_window__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_cxl_gpu_pull_window__DOT__errors);
    }
    if ((0U == vlSelfRef.tb_cxl_gpu_pull_window__DOT__errors)) {
        VL_WRITEF_NX("ALL cxl_gpu_pull_window TESTS PASSED\n",0);
    } else {
        VL_WRITEF_NX("%0d cxl_gpu_pull_window TESTS FAILED\n",0,
                     32,vlSelfRef.tb_cxl_gpu_pull_window__DOT__errors);
    }
    VL_FINISH_MT("tb/tb_cxl_gpu_pull_window.sv", 220, "");
}

VL_INLINE_OPT VlCoroutine Vtb_cxl_gpu_pull_window___024root___eval_initial__TOP__Vtiming__1(Vtb_cxl_gpu_pull_window___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxl_gpu_pull_window__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxl_gpu_pull_window___024root___eval_initial__TOP__Vtiming__1\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    co_await vlSelfRef.__VdlySched.delay(0xbebc200ULL, 
                                         nullptr, "tb/tb_cxl_gpu_pull_window.sv", 
                                         224);
    VL_WRITEF_NX("TIMEOUT\n",0);
    VL_FINISH_MT("tb/tb_cxl_gpu_pull_window.sv", 226, "");
}

VL_INLINE_OPT VlCoroutine Vtb_cxl_gpu_pull_window___024root___eval_initial__TOP__Vtiming__2(Vtb_cxl_gpu_pull_window___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxl_gpu_pull_window__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxl_gpu_pull_window___024root___eval_initial__TOP__Vtiming__2\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    while (1U) {
        co_await vlSelfRef.__VdlySched.delay(0x7d0ULL, 
                                             nullptr, 
                                             "tb/tb_cxl_gpu_pull_window.sv", 
                                             12);
        vlSelfRef.tb_cxl_gpu_pull_window__DOT__clk 
            = (1U & (~ (IData)(vlSelfRef.tb_cxl_gpu_pull_window__DOT__clk)));
    }
}

void Vtb_cxl_gpu_pull_window___024root___act_comb__TOP__0(Vtb_cxl_gpu_pull_window___024root* vlSelf);

void Vtb_cxl_gpu_pull_window___024root___eval_act(Vtb_cxl_gpu_pull_window___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxl_gpu_pull_window__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxl_gpu_pull_window___024root___eval_act\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((6ULL & vlSelfRef.__VactTriggered.word(0U))) {
        Vtb_cxl_gpu_pull_window___024root___act_comb__TOP__0(vlSelf);
    }
}

VL_INLINE_OPT void Vtb_cxl_gpu_pull_window___024root___act_comb__TOP__0(Vtb_cxl_gpu_pull_window___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxl_gpu_pull_window__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxl_gpu_pull_window___024root___act_comb__TOP__0\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__dut__DOT__stream_push 
        = ((4U != (IData)(vlSelfRef.tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_count)) 
           & (IData)(vlSelfRef.tb_cxl_gpu_pull_window__DOT__stream_valid));
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__dut__DOT__soft_reset 
        = ((IData)(vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_write) 
           & ((0x20U == vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_address) 
              & ((IData)(vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_byteenable) 
                 & (IData)(vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_writedata))));
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_pull 
        = ((IData)(vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_read) 
           & ((~ ((IData)(vlSelfRef.tb_cxl_gpu_pull_window__DOT__dut__DOT__pattern_mode) 
                  | (0U == (IData)(vlSelfRef.tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_count)))) 
              & (0x100U <= vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_address)));
}

void Vtb_cxl_gpu_pull_window___024root___nba_sequent__TOP__0(Vtb_cxl_gpu_pull_window___024root* vlSelf);
void Vtb_cxl_gpu_pull_window___024root___nba_comb__TOP__0(Vtb_cxl_gpu_pull_window___024root* vlSelf);
void Vtb_cxl_gpu_pull_window___024root___nba_comb__TOP__1(Vtb_cxl_gpu_pull_window___024root* vlSelf);

void Vtb_cxl_gpu_pull_window___024root___eval_nba(Vtb_cxl_gpu_pull_window___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxl_gpu_pull_window__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxl_gpu_pull_window___024root___eval_nba\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        Vtb_cxl_gpu_pull_window___024root___nba_sequent__TOP__0(vlSelf);
    }
    if ((6ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        Vtb_cxl_gpu_pull_window___024root___nba_comb__TOP__0(vlSelf);
    }
    if ((7ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        Vtb_cxl_gpu_pull_window___024root___nba_comb__TOP__1(vlSelf);
    }
}

VL_INLINE_OPT void Vtb_cxl_gpu_pull_window___024root___nba_sequent__TOP__0(Vtb_cxl_gpu_pull_window___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxl_gpu_pull_window__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxl_gpu_pull_window___024root___nba_sequent__TOP__0\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Init
    QData/*63:0*/ __Vfunc_tb_cxl_gpu_pull_window__DOT__dut__DOT__pattern_data__35__Vfuncout;
    __Vfunc_tb_cxl_gpu_pull_window__DOT__dut__DOT__pattern_data__35__Vfuncout = 0;
    IData/*21:0*/ __Vfunc_tb_cxl_gpu_pull_window__DOT__dut__DOT__pattern_data__35__addr;
    __Vfunc_tb_cxl_gpu_pull_window__DOT__dut__DOT__pattern_data__35__addr = 0;
    QData/*63:0*/ __Vfunc_tb_cxl_gpu_pull_window__DOT__dut__DOT__status_read__36__Vfuncout;
    __Vfunc_tb_cxl_gpu_pull_window__DOT__dut__DOT__status_read__36__Vfuncout = 0;
    IData/*21:0*/ __Vfunc_tb_cxl_gpu_pull_window__DOT__dut__DOT__status_read__36__addr;
    __Vfunc_tb_cxl_gpu_pull_window__DOT__dut__DOT__status_read__36__addr = 0;
    CData/*1:0*/ __Vfunc_tb_cxl_gpu_pull_window__DOT__dut__DOT__ptr_inc__37__Vfuncout;
    __Vfunc_tb_cxl_gpu_pull_window__DOT__dut__DOT__ptr_inc__37__Vfuncout = 0;
    CData/*1:0*/ __Vfunc_tb_cxl_gpu_pull_window__DOT__dut__DOT__ptr_inc__37__ptr;
    __Vfunc_tb_cxl_gpu_pull_window__DOT__dut__DOT__ptr_inc__37__ptr = 0;
    CData/*1:0*/ __Vfunc_tb_cxl_gpu_pull_window__DOT__dut__DOT__ptr_inc__38__Vfuncout;
    __Vfunc_tb_cxl_gpu_pull_window__DOT__dut__DOT__ptr_inc__38__Vfuncout = 0;
    CData/*1:0*/ __Vfunc_tb_cxl_gpu_pull_window__DOT__dut__DOT__ptr_inc__38__ptr;
    __Vfunc_tb_cxl_gpu_pull_window__DOT__dut__DOT__ptr_inc__38__ptr = 0;
    CData/*7:0*/ __Vdly__tb_cxl_gpu_pull_window__DOT__error_status;
    __Vdly__tb_cxl_gpu_pull_window__DOT__error_status = 0;
    CData/*1:0*/ __Vdly__tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_wptr;
    __Vdly__tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_wptr = 0;
    CData/*1:0*/ __Vdly__tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_rptr;
    __Vdly__tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_rptr = 0;
    CData/*2:0*/ __Vdly__tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_count;
    __Vdly__tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_count = 0;
    QData/*63:0*/ __VdlyVal__tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_mem__v0;
    __VdlyVal__tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_mem__v0 = 0;
    CData/*1:0*/ __VdlyDim0__tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_mem__v0;
    __VdlyDim0__tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_mem__v0 = 0;
    CData/*0:0*/ __VdlySet__tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_mem__v0;
    __VdlySet__tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_mem__v0 = 0;
    // Body
    __Vdly__tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_rptr 
        = vlSelfRef.tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_rptr;
    __Vdly__tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_wptr 
        = vlSelfRef.tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_wptr;
    __Vdly__tb_cxl_gpu_pull_window__DOT__error_status 
        = vlSelfRef.tb_cxl_gpu_pull_window__DOT__error_status;
    __VdlySet__tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_mem__v0 = 0U;
    __Vdly__tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_count 
        = vlSelfRef.tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_count;
    if (vlSelfRef.tb_cxl_gpu_pull_window__DOT__rst_n) {
        if (vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_read) {
            vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_readdatavalid = 1U;
            if ((0x100U <= vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_address)) {
                if (vlSelfRef.tb_cxl_gpu_pull_window__DOT__dut__DOT__pattern_mode) {
                    __Vfunc_tb_cxl_gpu_pull_window__DOT__dut__DOT__pattern_data__35__addr 
                        = vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_address;
                    __Vfunc_tb_cxl_gpu_pull_window__DOT__dut__DOT__pattern_data__35__Vfuncout 
                        = (0xc0de780100000000ULL ^ (QData)((IData)(__Vfunc_tb_cxl_gpu_pull_window__DOT__dut__DOT__pattern_data__35__addr)));
                    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_readdata 
                        = __Vfunc_tb_cxl_gpu_pull_window__DOT__dut__DOT__pattern_data__35__Vfuncout;
                } else if (vlSelfRef.tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_empty) {
                    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_readdata = 0ULL;
                    __Vdly__tb_cxl_gpu_pull_window__DOT__error_status 
                        = (1U | (IData)(__Vdly__tb_cxl_gpu_pull_window__DOT__error_status));
                } else {
                    vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_readdata 
                        = vlSelfRef.tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_mem
                        [vlSelfRef.tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_rptr];
                }
            } else {
                __Vfunc_tb_cxl_gpu_pull_window__DOT__dut__DOT__status_read__36__addr 
                    = vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_address;
                {
                    if ((0U == __Vfunc_tb_cxl_gpu_pull_window__DOT__dut__DOT__status_read__36__addr)) {
                        __Vfunc_tb_cxl_gpu_pull_window__DOT__dut__DOT__status_read__36__Vfuncout 
                            = (QData)((IData)(vlSelfRef.tb_cxl_gpu_pull_window__DOT__fifo_credits));
                        goto __Vlabel18;
                    }
                    if ((8U == __Vfunc_tb_cxl_gpu_pull_window__DOT__dut__DOT__status_read__36__addr)) {
                        __Vfunc_tb_cxl_gpu_pull_window__DOT__dut__DOT__status_read__36__Vfuncout 
                            = (QData)((IData)(vlSelfRef.tb_cxl_gpu_pull_window__DOT__fifo_fill));
                        goto __Vlabel18;
                    }
                    if ((0x10U == __Vfunc_tb_cxl_gpu_pull_window__DOT__dut__DOT__status_read__36__addr)) {
                        __Vfunc_tb_cxl_gpu_pull_window__DOT__dut__DOT__status_read__36__Vfuncout 
                            = (QData)((IData)(vlSelfRef.tb_cxl_gpu_pull_window__DOT__dut__DOT__pattern_mode));
                        goto __Vlabel18;
                    }
                    if ((0x18U == __Vfunc_tb_cxl_gpu_pull_window__DOT__dut__DOT__status_read__36__addr)) {
                        __Vfunc_tb_cxl_gpu_pull_window__DOT__dut__DOT__status_read__36__Vfuncout 
                            = (QData)((IData)(vlSelfRef.tb_cxl_gpu_pull_window__DOT__error_status));
                        goto __Vlabel18;
                    }
                    if ((0x20U == __Vfunc_tb_cxl_gpu_pull_window__DOT__dut__DOT__status_read__36__addr)) {
                        __Vfunc_tb_cxl_gpu_pull_window__DOT__dut__DOT__status_read__36__Vfuncout = 0ULL;
                        goto __Vlabel18;
                    }
                    __Vfunc_tb_cxl_gpu_pull_window__DOT__dut__DOT__status_read__36__Vfuncout = 0ULL;
                    __Vlabel18: ;
                }
                vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_readdata 
                    = __Vfunc_tb_cxl_gpu_pull_window__DOT__dut__DOT__status_read__36__Vfuncout;
            }
        } else {
            vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_readdatavalid = 0U;
        }
        if (vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_write) {
            if (((0x10U == vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_address) 
                 & (IData)(vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_byteenable))) {
                vlSelfRef.tb_cxl_gpu_pull_window__DOT__dut__DOT__pattern_mode 
                    = (1U & (IData)(vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_writedata));
            }
            if ((0x18U == vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_address)) {
                __Vdly__tb_cxl_gpu_pull_window__DOT__error_status 
                    = ((IData)(vlSelfRef.tb_cxl_gpu_pull_window__DOT__error_status) 
                       & (~ (IData)(vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_writedata)));
            }
            if (vlSelfRef.tb_cxl_gpu_pull_window__DOT__dut__DOT__soft_reset) {
                __Vdly__tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_wptr = 0U;
                __Vdly__tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_rptr = 0U;
                __Vdly__tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_count = 0U;
                __Vdly__tb_cxl_gpu_pull_window__DOT__error_status = 0U;
            }
        }
        if ((1U & (~ (IData)(vlSelfRef.tb_cxl_gpu_pull_window__DOT__dut__DOT__soft_reset)))) {
            if (vlSelfRef.tb_cxl_gpu_pull_window__DOT__dut__DOT__stream_push) {
                __VdlyVal__tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_mem__v0 
                    = vlSelfRef.tb_cxl_gpu_pull_window__DOT__stream_data;
                __VdlyDim0__tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_mem__v0 
                    = vlSelfRef.tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_wptr;
                __VdlySet__tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_mem__v0 = 1U;
                __Vfunc_tb_cxl_gpu_pull_window__DOT__dut__DOT__ptr_inc__37__ptr 
                    = vlSelfRef.tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_wptr;
                {
                    if ((3U == (IData)(__Vfunc_tb_cxl_gpu_pull_window__DOT__dut__DOT__ptr_inc__37__ptr))) {
                        __Vfunc_tb_cxl_gpu_pull_window__DOT__dut__DOT__ptr_inc__37__Vfuncout = 0U;
                        goto __Vlabel19;
                    }
                    __Vfunc_tb_cxl_gpu_pull_window__DOT__dut__DOT__ptr_inc__37__Vfuncout 
                        = (3U & ((IData)(1U) + (IData)(__Vfunc_tb_cxl_gpu_pull_window__DOT__dut__DOT__ptr_inc__37__ptr)));
                    __Vlabel19: ;
                }
                __Vdly__tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_wptr 
                    = __Vfunc_tb_cxl_gpu_pull_window__DOT__dut__DOT__ptr_inc__37__Vfuncout;
            }
            if (vlSelfRef.tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_pull) {
                __Vfunc_tb_cxl_gpu_pull_window__DOT__dut__DOT__ptr_inc__38__ptr 
                    = vlSelfRef.tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_rptr;
                {
                    if ((3U == (IData)(__Vfunc_tb_cxl_gpu_pull_window__DOT__dut__DOT__ptr_inc__38__ptr))) {
                        __Vfunc_tb_cxl_gpu_pull_window__DOT__dut__DOT__ptr_inc__38__Vfuncout = 0U;
                        goto __Vlabel20;
                    }
                    __Vfunc_tb_cxl_gpu_pull_window__DOT__dut__DOT__ptr_inc__38__Vfuncout 
                        = (3U & ((IData)(1U) + (IData)(__Vfunc_tb_cxl_gpu_pull_window__DOT__dut__DOT__ptr_inc__38__ptr)));
                    __Vlabel20: ;
                }
                __Vdly__tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_rptr 
                    = __Vfunc_tb_cxl_gpu_pull_window__DOT__dut__DOT__ptr_inc__38__Vfuncout;
            }
            __Vdly__tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_count 
                = (7U & ((2U == (((IData)(vlSelfRef.tb_cxl_gpu_pull_window__DOT__dut__DOT__stream_push) 
                                  << 1U) | (IData)(vlSelfRef.tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_pull)))
                          ? ((IData)(1U) + (IData)(vlSelfRef.tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_count))
                          : ((1U == (((IData)(vlSelfRef.tb_cxl_gpu_pull_window__DOT__dut__DOT__stream_push) 
                                      << 1U) | (IData)(vlSelfRef.tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_pull)))
                              ? ((IData)(vlSelfRef.tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_count) 
                                 - (IData)(1U)) : (IData)(vlSelfRef.tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_count))));
        }
    } else {
        __Vdly__tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_wptr = 0U;
        __Vdly__tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_rptr = 0U;
        __Vdly__tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_count = 0U;
        vlSelfRef.tb_cxl_gpu_pull_window__DOT__dut__DOT__pattern_mode = 1U;
        __Vdly__tb_cxl_gpu_pull_window__DOT__error_status = 0U;
        vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_readdata = 0ULL;
        vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_readdatavalid = 0U;
    }
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__error_status 
        = __Vdly__tb_cxl_gpu_pull_window__DOT__error_status;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_wptr 
        = __Vdly__tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_wptr;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_rptr 
        = __Vdly__tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_rptr;
    if (__VdlySet__tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_mem__v0) {
        vlSelfRef.tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_mem[__VdlyDim0__tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_mem__v0] 
            = __VdlyVal__tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_mem__v0;
    }
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_count 
        = __Vdly__tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_count;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__fifo_fill 
        = vlSelfRef.tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_count;
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__fifo_credits 
        = ((IData)(4U) - (IData)(vlSelfRef.tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_count));
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_empty 
        = (0U == (IData)(vlSelfRef.tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_count));
}

VL_INLINE_OPT void Vtb_cxl_gpu_pull_window___024root___nba_comb__TOP__0(Vtb_cxl_gpu_pull_window___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxl_gpu_pull_window__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxl_gpu_pull_window___024root___nba_comb__TOP__0\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__dut__DOT__soft_reset 
        = ((IData)(vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_write) 
           & ((0x20U == vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_address) 
              & ((IData)(vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_byteenable) 
                 & (IData)(vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_writedata))));
}

VL_INLINE_OPT void Vtb_cxl_gpu_pull_window___024root___nba_comb__TOP__1(Vtb_cxl_gpu_pull_window___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxl_gpu_pull_window__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxl_gpu_pull_window___024root___nba_comb__TOP__1\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__dut__DOT__stream_push 
        = ((4U != (IData)(vlSelfRef.tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_count)) 
           & (IData)(vlSelfRef.tb_cxl_gpu_pull_window__DOT__stream_valid));
    vlSelfRef.tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_pull 
        = ((IData)(vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_read) 
           & ((~ ((IData)(vlSelfRef.tb_cxl_gpu_pull_window__DOT__dut__DOT__pattern_mode) 
                  | (0U == (IData)(vlSelfRef.tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_count)))) 
              & (0x100U <= vlSelfRef.tb_cxl_gpu_pull_window__DOT__avmm_address)));
}

void Vtb_cxl_gpu_pull_window___024root___timing_resume(Vtb_cxl_gpu_pull_window___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxl_gpu_pull_window__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxl_gpu_pull_window___024root___timing_resume\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((2ULL & vlSelfRef.__VactTriggered.word(0U))) {
        vlSelfRef.__VtrigSched_hd9edaf94__0.resume(
                                                   "@(posedge tb_cxl_gpu_pull_window.clk)");
    }
    if ((4ULL & vlSelfRef.__VactTriggered.word(0U))) {
        vlSelfRef.__VtrigSched_hd9edaf53__0.resume(
                                                   "@(negedge tb_cxl_gpu_pull_window.clk)");
    }
    if ((8ULL & vlSelfRef.__VactTriggered.word(0U))) {
        vlSelfRef.__VdlySched.resume();
    }
}

void Vtb_cxl_gpu_pull_window___024root___timing_commit(Vtb_cxl_gpu_pull_window___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxl_gpu_pull_window__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxl_gpu_pull_window___024root___timing_commit\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((! (2ULL & vlSelfRef.__VactTriggered.word(0U)))) {
        vlSelfRef.__VtrigSched_hd9edaf94__0.commit(
                                                   "@(posedge tb_cxl_gpu_pull_window.clk)");
    }
    if ((! (4ULL & vlSelfRef.__VactTriggered.word(0U)))) {
        vlSelfRef.__VtrigSched_hd9edaf53__0.commit(
                                                   "@(negedge tb_cxl_gpu_pull_window.clk)");
    }
}

void Vtb_cxl_gpu_pull_window___024root___eval_triggers__act(Vtb_cxl_gpu_pull_window___024root* vlSelf);

bool Vtb_cxl_gpu_pull_window___024root___eval_phase__act(Vtb_cxl_gpu_pull_window___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxl_gpu_pull_window__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxl_gpu_pull_window___024root___eval_phase__act\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Init
    VlTriggerVec<4> __VpreTriggered;
    CData/*0:0*/ __VactExecute;
    // Body
    Vtb_cxl_gpu_pull_window___024root___eval_triggers__act(vlSelf);
    Vtb_cxl_gpu_pull_window___024root___timing_commit(vlSelf);
    __VactExecute = vlSelfRef.__VactTriggered.any();
    if (__VactExecute) {
        __VpreTriggered.andNot(vlSelfRef.__VactTriggered, vlSelfRef.__VnbaTriggered);
        vlSelfRef.__VnbaTriggered.thisOr(vlSelfRef.__VactTriggered);
        Vtb_cxl_gpu_pull_window___024root___timing_resume(vlSelf);
        Vtb_cxl_gpu_pull_window___024root___eval_act(vlSelf);
    }
    return (__VactExecute);
}

bool Vtb_cxl_gpu_pull_window___024root___eval_phase__nba(Vtb_cxl_gpu_pull_window___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxl_gpu_pull_window__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxl_gpu_pull_window___024root___eval_phase__nba\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Init
    CData/*0:0*/ __VnbaExecute;
    // Body
    __VnbaExecute = vlSelfRef.__VnbaTriggered.any();
    if (__VnbaExecute) {
        Vtb_cxl_gpu_pull_window___024root___eval_nba(vlSelf);
        vlSelfRef.__VnbaTriggered.clear();
    }
    return (__VnbaExecute);
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_cxl_gpu_pull_window___024root___dump_triggers__nba(Vtb_cxl_gpu_pull_window___024root* vlSelf);
#endif  // VL_DEBUG
#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_cxl_gpu_pull_window___024root___dump_triggers__act(Vtb_cxl_gpu_pull_window___024root* vlSelf);
#endif  // VL_DEBUG

void Vtb_cxl_gpu_pull_window___024root___eval(Vtb_cxl_gpu_pull_window___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxl_gpu_pull_window__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxl_gpu_pull_window___024root___eval\n"); );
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
            Vtb_cxl_gpu_pull_window___024root___dump_triggers__nba(vlSelf);
#endif
            VL_FATAL_MT("tb/tb_cxl_gpu_pull_window.sv", 6, "", "NBA region did not converge.");
        }
        __VnbaIterCount = ((IData)(1U) + __VnbaIterCount);
        __VnbaContinue = 0U;
        vlSelfRef.__VactIterCount = 0U;
        vlSelfRef.__VactContinue = 1U;
        while (vlSelfRef.__VactContinue) {
            if (VL_UNLIKELY((0x64U < vlSelfRef.__VactIterCount))) {
#ifdef VL_DEBUG
                Vtb_cxl_gpu_pull_window___024root___dump_triggers__act(vlSelf);
#endif
                VL_FATAL_MT("tb/tb_cxl_gpu_pull_window.sv", 6, "", "Active region did not converge.");
            }
            vlSelfRef.__VactIterCount = ((IData)(1U) 
                                         + vlSelfRef.__VactIterCount);
            vlSelfRef.__VactContinue = 0U;
            if (Vtb_cxl_gpu_pull_window___024root___eval_phase__act(vlSelf)) {
                vlSelfRef.__VactContinue = 1U;
            }
        }
        if (Vtb_cxl_gpu_pull_window___024root___eval_phase__nba(vlSelf)) {
            __VnbaContinue = 1U;
        }
    }
}

#ifdef VL_DEBUG
void Vtb_cxl_gpu_pull_window___024root___eval_debug_assertions(Vtb_cxl_gpu_pull_window___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxl_gpu_pull_window__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxl_gpu_pull_window___024root___eval_debug_assertions\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
}
#endif  // VL_DEBUG
