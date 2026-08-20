// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_cxltee_stage1_mmio.h for the primary calling header

#include "Vtb_cxltee_stage1_mmio__pch.h"
#include "Vtb_cxltee_stage1_mmio__Syms.h"
#include "Vtb_cxltee_stage1_mmio___024root.h"

extern const VlWide<8>/*255:0*/ Vtb_cxltee_stage1_mmio__ConstPool__CONST_h9e67c271_0;

VL_INLINE_OPT VlCoroutine Vtb_cxltee_stage1_mmio___024root___eval_initial__TOP__Vtiming__0(Vtb_cxltee_stage1_mmio___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_stage1_mmio__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_stage1_mmio___024root___eval_initial__TOP__Vtiming__0\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Init
    SData/*11:0*/ __Vtask_tb_cxltee_stage1_mmio__DOT__write32__0__a;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__0__a = 0;
    IData/*31:0*/ __Vtask_tb_cxltee_stage1_mmio__DOT__write32__0__d;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__0__d = 0;
    SData/*11:0*/ __Vtask_tb_cxltee_stage1_mmio__DOT__write32__1__a;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__1__a = 0;
    IData/*31:0*/ __Vtask_tb_cxltee_stage1_mmio__DOT__write32__1__d;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__1__d = 0;
    SData/*11:0*/ __Vtask_tb_cxltee_stage1_mmio__DOT__write32__2__a;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__2__a = 0;
    IData/*31:0*/ __Vtask_tb_cxltee_stage1_mmio__DOT__write32__2__d;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__2__d = 0;
    CData/*0:0*/ __Vtask_tb_cxltee_stage1_mmio__DOT__check__3__condition;
    __Vtask_tb_cxltee_stage1_mmio__DOT__check__3__condition = 0;
    std::string __Vtask_tb_cxltee_stage1_mmio__DOT__check__3__name;
    CData/*0:0*/ __Vtask_tb_cxltee_stage1_mmio__DOT__check__4__condition;
    __Vtask_tb_cxltee_stage1_mmio__DOT__check__4__condition = 0;
    std::string __Vtask_tb_cxltee_stage1_mmio__DOT__check__4__name;
    CData/*0:0*/ __Vtask_tb_cxltee_stage1_mmio__DOT__check__5__condition;
    __Vtask_tb_cxltee_stage1_mmio__DOT__check__5__condition = 0;
    std::string __Vtask_tb_cxltee_stage1_mmio__DOT__check__5__name;
    SData/*11:0*/ __Vtask_tb_cxltee_stage1_mmio__DOT__write32__6__a;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__6__a = 0;
    IData/*31:0*/ __Vtask_tb_cxltee_stage1_mmio__DOT__write32__6__d;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__6__d = 0;
    SData/*11:0*/ __Vtask_tb_cxltee_stage1_mmio__DOT__write32__7__a;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__7__a = 0;
    IData/*31:0*/ __Vtask_tb_cxltee_stage1_mmio__DOT__write32__7__d;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__7__d = 0;
    SData/*11:0*/ __Vtask_tb_cxltee_stage1_mmio__DOT__write32__8__a;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__8__a = 0;
    IData/*31:0*/ __Vtask_tb_cxltee_stage1_mmio__DOT__write32__8__d;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__8__d = 0;
    CData/*0:0*/ __Vtask_tb_cxltee_stage1_mmio__DOT__check__9__condition;
    __Vtask_tb_cxltee_stage1_mmio__DOT__check__9__condition = 0;
    std::string __Vtask_tb_cxltee_stage1_mmio__DOT__check__9__name;
    SData/*11:0*/ __Vtask_tb_cxltee_stage1_mmio__DOT__write32__10__a;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__10__a = 0;
    IData/*31:0*/ __Vtask_tb_cxltee_stage1_mmio__DOT__write32__10__d;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__10__d = 0;
    SData/*11:0*/ __Vtask_tb_cxltee_stage1_mmio__DOT__write32__11__a;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__11__a = 0;
    IData/*31:0*/ __Vtask_tb_cxltee_stage1_mmio__DOT__write32__11__d;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__11__d = 0;
    SData/*11:0*/ __Vtask_tb_cxltee_stage1_mmio__DOT__write32__12__a;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__12__a = 0;
    IData/*31:0*/ __Vtask_tb_cxltee_stage1_mmio__DOT__write32__12__d;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__12__d = 0;
    SData/*11:0*/ __Vtask_tb_cxltee_stage1_mmio__DOT__write32__13__a;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__13__a = 0;
    IData/*31:0*/ __Vtask_tb_cxltee_stage1_mmio__DOT__write32__13__d;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__13__d = 0;
    SData/*11:0*/ __Vtask_tb_cxltee_stage1_mmio__DOT__write32__14__a;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__14__a = 0;
    IData/*31:0*/ __Vtask_tb_cxltee_stage1_mmio__DOT__write32__14__d;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__14__d = 0;
    SData/*11:0*/ __Vtask_tb_cxltee_stage1_mmio__DOT__write32__15__a;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__15__a = 0;
    IData/*31:0*/ __Vtask_tb_cxltee_stage1_mmio__DOT__write32__15__d;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__15__d = 0;
    SData/*11:0*/ __Vtask_tb_cxltee_stage1_mmio__DOT__write32__16__a;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__16__a = 0;
    IData/*31:0*/ __Vtask_tb_cxltee_stage1_mmio__DOT__write32__16__d;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__16__d = 0;
    SData/*11:0*/ __Vtask_tb_cxltee_stage1_mmio__DOT__write32__17__a;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__17__a = 0;
    IData/*31:0*/ __Vtask_tb_cxltee_stage1_mmio__DOT__write32__17__d;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__17__d = 0;
    CData/*0:0*/ __Vtask_tb_cxltee_stage1_mmio__DOT__check__18__condition;
    __Vtask_tb_cxltee_stage1_mmio__DOT__check__18__condition = 0;
    std::string __Vtask_tb_cxltee_stage1_mmio__DOT__check__18__name;
    SData/*11:0*/ __Vtask_tb_cxltee_stage1_mmio__DOT__write32__19__a;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__19__a = 0;
    IData/*31:0*/ __Vtask_tb_cxltee_stage1_mmio__DOT__write32__19__d;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__19__d = 0;
    CData/*0:0*/ __Vtask_tb_cxltee_stage1_mmio__DOT__check__20__condition;
    __Vtask_tb_cxltee_stage1_mmio__DOT__check__20__condition = 0;
    std::string __Vtask_tb_cxltee_stage1_mmio__DOT__check__20__name;
    SData/*11:0*/ __Vtask_tb_cxltee_stage1_mmio__DOT__write32__21__a;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__21__a = 0;
    IData/*31:0*/ __Vtask_tb_cxltee_stage1_mmio__DOT__write32__21__d;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__21__d = 0;
    CData/*0:0*/ __Vtask_tb_cxltee_stage1_mmio__DOT__check__22__condition;
    __Vtask_tb_cxltee_stage1_mmio__DOT__check__22__condition = 0;
    std::string __Vtask_tb_cxltee_stage1_mmio__DOT__check__22__name;
    SData/*11:0*/ __Vtask_tb_cxltee_stage1_mmio__DOT__write32__23__a;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__23__a = 0;
    IData/*31:0*/ __Vtask_tb_cxltee_stage1_mmio__DOT__write32__23__d;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__23__d = 0;
    CData/*0:0*/ __Vtask_tb_cxltee_stage1_mmio__DOT__check__24__condition;
    __Vtask_tb_cxltee_stage1_mmio__DOT__check__24__condition = 0;
    std::string __Vtask_tb_cxltee_stage1_mmio__DOT__check__24__name;
    CData/*0:0*/ __Vtask_tb_cxltee_stage1_mmio__DOT__check__25__condition;
    __Vtask_tb_cxltee_stage1_mmio__DOT__check__25__condition = 0;
    std::string __Vtask_tb_cxltee_stage1_mmio__DOT__check__25__name;
    SData/*11:0*/ __Vtask_tb_cxltee_stage1_mmio__DOT__write32__26__a;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__26__a = 0;
    IData/*31:0*/ __Vtask_tb_cxltee_stage1_mmio__DOT__write32__26__d;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__26__d = 0;
    CData/*0:0*/ __Vtask_tb_cxltee_stage1_mmio__DOT__check__27__condition;
    __Vtask_tb_cxltee_stage1_mmio__DOT__check__27__condition = 0;
    std::string __Vtask_tb_cxltee_stage1_mmio__DOT__check__27__name;
    CData/*0:0*/ __Vtask_tb_cxltee_stage1_mmio__DOT__check__28__condition;
    __Vtask_tb_cxltee_stage1_mmio__DOT__check__28__condition = 0;
    std::string __Vtask_tb_cxltee_stage1_mmio__DOT__check__28__name;
    // Body
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 0U;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__rd_en = 0U;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__addr = 0U;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wdata = 0U;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         40);
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         40);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__rst_n = 1U;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__0__d = 0x1000U;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__0__a = 0x100U;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         34);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__addr = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__0__a;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wdata = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__0__d;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         35);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 0U;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__0__d = 0x1001U;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__0__a = 0x104U;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         34);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__addr = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__0__a;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wdata = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__0__d;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         35);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 0U;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__0__d = 0x1002U;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__0__a = 0x108U;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         34);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__addr = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__0__a;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wdata = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__0__d;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         35);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 0U;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__0__d = 0x1003U;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__0__a = 0x10cU;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         34);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__addr = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__0__a;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wdata = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__0__d;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         35);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 0U;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__0__d = 0x1004U;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__0__a = 0x110U;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         34);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__addr = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__0__a;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wdata = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__0__d;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         35);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 0U;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__0__d = 0x1005U;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__0__a = 0x114U;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         34);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__addr = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__0__a;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wdata = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__0__d;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         35);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 0U;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__0__d = 0x1006U;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__0__a = 0x118U;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         34);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__addr = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__0__a;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wdata = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__0__d;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         35);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 0U;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__0__d = 0x1007U;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__0__a = 0x11cU;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         34);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__addr = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__0__a;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wdata = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__0__d;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         35);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 0U;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__0__d = 0x1008U;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__0__a = 0x120U;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         34);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__addr = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__0__a;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wdata = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__0__d;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         35);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 0U;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__0__d = 0x1009U;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__0__a = 0x124U;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         34);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__addr = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__0__a;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wdata = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__0__d;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         35);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 0U;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__0__d = 0x100aU;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__0__a = 0x128U;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         34);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__addr = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__0__a;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wdata = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__0__d;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         35);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 0U;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__0__d = 0x100bU;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__0__a = 0x12cU;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         34);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__addr = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__0__a;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wdata = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__0__d;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         35);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 0U;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__1__d = 9U;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__1__a = 0x130U;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         34);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__addr = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__1__a;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wdata = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__1__d;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         35);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 0U;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__2__d = 7U;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__2__a = 0x134U;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         34);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__addr = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__2__a;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wdata = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__2__d;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         35);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 0U;
    co_await vlSelfRef.__VdlySched.delay(0x3e8ULL, 
                                         nullptr, "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                         46);
    __Vtask_tb_cxltee_stage1_mmio__DOT__check__3__name = 
        std::string{"evidence commit pulses are decoded"};
    __Vtask_tb_cxltee_stage1_mmio__DOT__check__3__condition 
        = (((IData)(vlSelfRef.tb_cxltee_stage1_mmio__DOT__measurement_commit) 
            & (IData)(vlSelfRef.tb_cxltee_stage1_mmio__DOT__debug_commit)) 
           & (IData)(vlSelfRef.tb_cxltee_stage1_mmio__DOT__debug_allow));
    if (VL_UNLIKELY((1U & (~ (IData)(__Vtask_tb_cxltee_stage1_mmio__DOT__check__3__condition))))) {
        VL_WRITEF_NX("[%0t] %%Error: tb_cxltee_stage1_mmio.sv:30: Assertion failed in %Ntb_cxltee_stage1_mmio.check: FAIL: %@\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name(),
                     -1,&(__Vtask_tb_cxltee_stage1_mmio__DOT__check__3__name));
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 30, "");
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cxltee_stage1_mmio.sv:30: Assertion failed in %Ntb_cxltee_stage1_mmio.check\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name());
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 30, "");
    }
    VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxltee_stage1_mmio__DOT__check__3__name));
    __Vtask_tb_cxltee_stage1_mmio__DOT__check__4__name = 
        std::string{"measurement staging preserves word order"};
    __Vtask_tb_cxltee_stage1_mmio__DOT__check__4__condition 
        = (((0x1000U == vlSelfRef.tb_cxltee_stage1_mmio__DOT__dut__DOT__measurement_words
             [0U]) & (0x100bU == vlSelfRef.tb_cxltee_stage1_mmio__DOT__dut__DOT__measurement_words
                      [0xbU])) & (9U == vlSelfRef.tb_cxltee_stage1_mmio__DOT__security_version));
    if (VL_UNLIKELY((1U & (~ (IData)(__Vtask_tb_cxltee_stage1_mmio__DOT__check__4__condition))))) {
        VL_WRITEF_NX("[%0t] %%Error: tb_cxltee_stage1_mmio.sv:30: Assertion failed in %Ntb_cxltee_stage1_mmio.check: FAIL: %@\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name(),
                     -1,&(__Vtask_tb_cxltee_stage1_mmio__DOT__check__4__name));
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 30, "");
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cxltee_stage1_mmio.sv:30: Assertion failed in %Ntb_cxltee_stage1_mmio.check\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name());
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 30, "");
    }
    VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxltee_stage1_mmio__DOT__check__4__name));
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         53);
    __Vtask_tb_cxltee_stage1_mmio__DOT__check__5__name = 
        std::string{"evidence commit pulses self-clear"};
    __Vtask_tb_cxltee_stage1_mmio__DOT__check__5__condition 
        = (1U & ((~ (IData)(vlSelfRef.tb_cxltee_stage1_mmio__DOT__measurement_commit)) 
                 & (~ (IData)(vlSelfRef.tb_cxltee_stage1_mmio__DOT__debug_commit))));
    if (VL_UNLIKELY((1U & (~ (IData)(__Vtask_tb_cxltee_stage1_mmio__DOT__check__5__condition))))) {
        VL_WRITEF_NX("[%0t] %%Error: tb_cxltee_stage1_mmio.sv:30: Assertion failed in %Ntb_cxltee_stage1_mmio.check: FAIL: %@\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name(),
                     -1,&(__Vtask_tb_cxltee_stage1_mmio__DOT__check__5__name));
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 30, "");
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cxltee_stage1_mmio.sv:30: Assertion failed in %Ntb_cxltee_stage1_mmio.check\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name());
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 30, "");
    }
    VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxltee_stage1_mmio__DOT__check__5__name));
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__6__d = 0x89abcdefU;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__6__a = 0x138U;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         34);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__addr = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__6__a;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wdata = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__6__d;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         35);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 0U;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__7__d = 0x1234567U;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__7__a = 0x13cU;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         34);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__addr = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__7__a;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wdata = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__7__d;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         35);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 0U;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__8__d = 3U;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__8__a = 0x140U;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         34);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__addr = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__8__a;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wdata = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__8__d;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         35);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 0U;
    co_await vlSelfRef.__VdlySched.delay(0x3e8ULL, 
                                         nullptr, "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                         60);
    __Vtask_tb_cxltee_stage1_mmio__DOT__check__9__name = 
        std::string{"attestation commit binds staged session ID"};
    __Vtask_tb_cxltee_stage1_mmio__DOT__check__9__condition 
        = (((IData)(vlSelfRef.tb_cxltee_stage1_mmio__DOT__attestation_commit) 
            & (IData)(vlSelfRef.tb_cxltee_stage1_mmio__DOT__attestation_allow)) 
           & (0x123456789abcdefULL == (((QData)((IData)(vlSelfRef.tb_cxltee_stage1_mmio__DOT__dut__DOT__attested_session_hi)) 
                                        << 0x20U) | (QData)((IData)(vlSelfRef.tb_cxltee_stage1_mmio__DOT__dut__DOT__attested_session_lo)))));
    if (VL_UNLIKELY((1U & (~ (IData)(__Vtask_tb_cxltee_stage1_mmio__DOT__check__9__condition))))) {
        VL_WRITEF_NX("[%0t] %%Error: tb_cxltee_stage1_mmio.sv:30: Assertion failed in %Ntb_cxltee_stage1_mmio.check: FAIL: %@\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name(),
                     -1,&(__Vtask_tb_cxltee_stage1_mmio__DOT__check__9__name));
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 30, "");
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cxltee_stage1_mmio.sv:30: Assertion failed in %Ntb_cxltee_stage1_mmio.check\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name());
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 30, "");
    }
    VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxltee_stage1_mmio__DOT__check__9__name));
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__10__d = 2U;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__10__a = 0x180U;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         34);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__addr = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__10__a;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wdata = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__10__d;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         35);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 0U;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__11__d = 1U;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__11__a = 0x184U;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         34);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__addr = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__11__a;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wdata = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__11__d;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         35);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 0U;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__12__d = 0x76543210U;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__12__a = 0x188U;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         34);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__addr = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__12__a;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wdata = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__12__d;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         35);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 0U;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__13__d = 0xfedcba98U;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__13__a = 0x18cU;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         34);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__addr = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__13__a;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wdata = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__13__d;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         35);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 0U;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__14__d = 0x89abcdefU;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__14__a = 0x190U;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         34);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__addr = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__14__a;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wdata = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__14__d;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         35);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 0U;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__15__d = 0x1234567U;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__15__a = 0x194U;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         34);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__addr = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__15__a;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wdata = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__15__d;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         35);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 0U;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__16__d = 3U;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__16__a = 0x198U;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         34);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__addr = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__16__a;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wdata = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__16__d;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         35);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 0U;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__17__d = 1U;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__17__a = 0x19cU;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         34);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__addr = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__17__a;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wdata = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__17__d;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         35);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 0U;
    co_await vlSelfRef.__VdlySched.delay(0x3e8ULL, 
                                         nullptr, "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                         73);
    __Vtask_tb_cxltee_stage1_mmio__DOT__check__18__name = 
        std::string{"IOPMP entry commit is atomic"};
    __Vtask_tb_cxltee_stage1_mmio__DOT__check__18__condition 
        = ((((((IData)(vlSelfRef.tb_cxltee_stage1_mmio__DOT__iopmp_cfg_write) 
               & (2U == (IData)(vlSelfRef.tb_cxltee_stage1_mmio__DOT__iopmp_cfg_index))) 
              & (IData)(vlSelfRef.tb_cxltee_stage1_mmio__DOT__iopmp_cfg_entry_enable)) 
             & (0xfedcba9876543210ULL == (((QData)((IData)(vlSelfRef.tb_cxltee_stage1_mmio__DOT__dut__DOT__iopmp_base_hi)) 
                                           << 0x20U) 
                                          | (QData)((IData)(vlSelfRef.tb_cxltee_stage1_mmio__DOT__dut__DOT__iopmp_base_lo))))) 
            & (0x123456789abcdefULL == (((QData)((IData)(vlSelfRef.tb_cxltee_stage1_mmio__DOT__dut__DOT__iopmp_limit_hi)) 
                                         << 0x20U) 
                                        | (QData)((IData)(vlSelfRef.tb_cxltee_stage1_mmio__DOT__dut__DOT__iopmp_limit_lo))))) 
           & (3U == (IData)(vlSelfRef.tb_cxltee_stage1_mmio__DOT__iopmp_cfg_source_mask)));
    if (VL_UNLIKELY((1U & (~ (IData)(__Vtask_tb_cxltee_stage1_mmio__DOT__check__18__condition))))) {
        VL_WRITEF_NX("[%0t] %%Error: tb_cxltee_stage1_mmio.sv:30: Assertion failed in %Ntb_cxltee_stage1_mmio.check: FAIL: %@\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name(),
                     -1,&(__Vtask_tb_cxltee_stage1_mmio__DOT__check__18__name));
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 30, "");
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cxltee_stage1_mmio.sv:30: Assertion failed in %Ntb_cxltee_stage1_mmio.check\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name());
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 30, "");
    }
    VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxltee_stage1_mmio__DOT__check__18__name));
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__19__d = 2U;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__19__a = 0x19cU;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         34);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__addr = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__19__a;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wdata = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__19__d;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         35);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 0U;
    co_await vlSelfRef.__VdlySched.delay(0x3e8ULL, 
                                         nullptr, "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                         81);
    __Vtask_tb_cxltee_stage1_mmio__DOT__check__20__name = 
        std::string{"IOPMP lock command is distinct"};
    __Vtask_tb_cxltee_stage1_mmio__DOT__check__20__condition 
        = vlSelfRef.tb_cxltee_stage1_mmio__DOT__iopmp_cfg_lock;
    if (VL_UNLIKELY((1U & (~ (IData)(__Vtask_tb_cxltee_stage1_mmio__DOT__check__20__condition))))) {
        VL_WRITEF_NX("[%0t] %%Error: tb_cxltee_stage1_mmio.sv:30: Assertion failed in %Ntb_cxltee_stage1_mmio.check: FAIL: %@\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name(),
                     -1,&(__Vtask_tb_cxltee_stage1_mmio__DOT__check__20__name));
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 30, "");
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cxltee_stage1_mmio.sv:30: Assertion failed in %Ntb_cxltee_stage1_mmio.check\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name());
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 30, "");
    }
    VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxltee_stage1_mmio__DOT__check__20__name));
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__21__d = 0xa5a50000U;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__21__a = 0x200U;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         34);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__addr = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__21__a;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wdata = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__21__d;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         35);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 0U;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__21__d = 0xa5a50001U;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__21__a = 0x204U;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         34);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__addr = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__21__a;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wdata = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__21__d;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         35);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 0U;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__21__d = 0xa5a50002U;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__21__a = 0x208U;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         34);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__addr = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__21__a;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wdata = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__21__d;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         35);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 0U;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__21__d = 0xa5a50003U;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__21__a = 0x20cU;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         34);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__addr = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__21__a;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wdata = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__21__d;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         35);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 0U;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__21__d = 0xa5a50004U;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__21__a = 0x210U;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         34);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__addr = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__21__a;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wdata = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__21__d;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         35);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 0U;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__21__d = 0xa5a50005U;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__21__a = 0x214U;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         34);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__addr = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__21__a;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wdata = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__21__d;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         35);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 0U;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__21__d = 0xa5a50006U;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__21__a = 0x218U;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         34);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__addr = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__21__a;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wdata = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__21__d;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         35);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 0U;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__21__d = 0xa5a50007U;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__21__a = 0x21cU;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         34);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__addr = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__21__a;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wdata = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__21__d;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         35);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 0U;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__addr = 0x200U;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__rd_en = 1U;
    co_await vlSelfRef.__VdlySched.delay(0x3e8ULL, 
                                         nullptr, "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                         85);
    __Vtask_tb_cxltee_stage1_mmio__DOT__check__22__name = 
        std::string{"key staging has no readback"};
    __Vtask_tb_cxltee_stage1_mmio__DOT__check__22__condition 
        = (0U == vlSelfRef.tb_cxltee_stage1_mmio__DOT__rdata);
    if (VL_UNLIKELY((1U & (~ (IData)(__Vtask_tb_cxltee_stage1_mmio__DOT__check__22__condition))))) {
        VL_WRITEF_NX("[%0t] %%Error: tb_cxltee_stage1_mmio.sv:30: Assertion failed in %Ntb_cxltee_stage1_mmio.check: FAIL: %@\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name(),
                     -1,&(__Vtask_tb_cxltee_stage1_mmio__DOT__check__22__name));
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 30, "");
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cxltee_stage1_mmio.sv:30: Assertion failed in %Ntb_cxltee_stage1_mmio.check\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name());
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 30, "");
    }
    VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxltee_stage1_mmio__DOT__check__22__name));
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__rd_en = 0U;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__23__d = 7U;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__23__a = 0x220U;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         34);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__addr = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__23__a;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wdata = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__23__d;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         35);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 0U;
    co_await vlSelfRef.__VdlySched.delay(0x3e8ULL, 
                                         nullptr, "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                         89);
    __Vtask_tb_cxltee_stage1_mmio__DOT__check__24__name = 
        std::string{"write-only key install emits the complete key once"};
    __Vtask_tb_cxltee_stage1_mmio__DOT__check__24__condition 
        = (((((IData)(vlSelfRef.tb_cxltee_stage1_mmio__DOT__key_install_valid) 
              & (IData)(vlSelfRef.tb_cxltee_stage1_mmio__DOT__key_install_direction)) 
             & (IData)(vlSelfRef.tb_cxltee_stage1_mmio__DOT__key_install_next)) 
            & (0xa5a50000U == vlSelfRef.tb_cxltee_stage1_mmio__DOT__key_install_data[0U])) 
           & (0xa5a50007U == vlSelfRef.tb_cxltee_stage1_mmio__DOT__key_install_data[7U]));
    if (VL_UNLIKELY((1U & (~ (IData)(__Vtask_tb_cxltee_stage1_mmio__DOT__check__24__condition))))) {
        VL_WRITEF_NX("[%0t] %%Error: tb_cxltee_stage1_mmio.sv:30: Assertion failed in %Ntb_cxltee_stage1_mmio.check: FAIL: %@\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name(),
                     -1,&(__Vtask_tb_cxltee_stage1_mmio__DOT__check__24__name));
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 30, "");
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cxltee_stage1_mmio.sv:30: Assertion failed in %Ntb_cxltee_stage1_mmio.check\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name());
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 30, "");
    }
    VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxltee_stage1_mmio__DOT__check__24__name));
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         94);
    __Vtask_tb_cxltee_stage1_mmio__DOT__check__25__name = 
        std::string{"key handoff staging is erased after install"};
    __Vtask_tb_cxltee_stage1_mmio__DOT__check__25__condition 
        = ((~ (IData)(vlSelfRef.tb_cxltee_stage1_mmio__DOT__key_install_valid)) 
           & (0U == ((((((((Vtb_cxltee_stage1_mmio__ConstPool__CONST_h9e67c271_0[0U] 
                            ^ vlSelfRef.tb_cxltee_stage1_mmio__DOT__key_install_data[0U]) 
                           | (Vtb_cxltee_stage1_mmio__ConstPool__CONST_h9e67c271_0[1U] 
                              ^ vlSelfRef.tb_cxltee_stage1_mmio__DOT__key_install_data[1U])) 
                          | (Vtb_cxltee_stage1_mmio__ConstPool__CONST_h9e67c271_0[2U] 
                             ^ vlSelfRef.tb_cxltee_stage1_mmio__DOT__key_install_data[2U])) 
                         | (Vtb_cxltee_stage1_mmio__ConstPool__CONST_h9e67c271_0[3U] 
                            ^ vlSelfRef.tb_cxltee_stage1_mmio__DOT__key_install_data[3U])) 
                        | (Vtb_cxltee_stage1_mmio__ConstPool__CONST_h9e67c271_0[4U] 
                           ^ vlSelfRef.tb_cxltee_stage1_mmio__DOT__key_install_data[4U])) 
                       | (Vtb_cxltee_stage1_mmio__ConstPool__CONST_h9e67c271_0[5U] 
                          ^ vlSelfRef.tb_cxltee_stage1_mmio__DOT__key_install_data[5U])) 
                      | (Vtb_cxltee_stage1_mmio__ConstPool__CONST_h9e67c271_0[6U] 
                         ^ vlSelfRef.tb_cxltee_stage1_mmio__DOT__key_install_data[6U])) 
                     | (Vtb_cxltee_stage1_mmio__ConstPool__CONST_h9e67c271_0[7U] 
                        ^ vlSelfRef.tb_cxltee_stage1_mmio__DOT__key_install_data[7U]))));
    if (VL_UNLIKELY((1U & (~ (IData)(__Vtask_tb_cxltee_stage1_mmio__DOT__check__25__condition))))) {
        VL_WRITEF_NX("[%0t] %%Error: tb_cxltee_stage1_mmio.sv:30: Assertion failed in %Ntb_cxltee_stage1_mmio.check: FAIL: %@\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name(),
                     -1,&(__Vtask_tb_cxltee_stage1_mmio__DOT__check__25__name));
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 30, "");
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cxltee_stage1_mmio.sv:30: Assertion failed in %Ntb_cxltee_stage1_mmio.check\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name());
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 30, "");
    }
    VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxltee_stage1_mmio__DOT__check__25__name));
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__26__d = 0x300U;
    __Vtask_tb_cxltee_stage1_mmio__DOT__write32__26__a = 0x220U;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         34);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__addr = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__26__a;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wdata = __Vtask_tb_cxltee_stage1_mmio__DOT__write32__26__d;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_he13b10ab__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_mmio.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                                         35);
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__wr_en = 0U;
    co_await vlSelfRef.__VdlySched.delay(0x3e8ULL, 
                                         nullptr, "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                         98);
    __Vtask_tb_cxltee_stage1_mmio__DOT__check__27__name = 
        std::string{"key rotation command carries direction only"};
    __Vtask_tb_cxltee_stage1_mmio__DOT__check__27__condition 
        = ((IData)(vlSelfRef.tb_cxltee_stage1_mmio__DOT__key_rotate_valid) 
           & (IData)(vlSelfRef.tb_cxltee_stage1_mmio__DOT__key_rotate_direction));
    if (VL_UNLIKELY((1U & (~ (IData)(__Vtask_tb_cxltee_stage1_mmio__DOT__check__27__condition))))) {
        VL_WRITEF_NX("[%0t] %%Error: tb_cxltee_stage1_mmio.sv:30: Assertion failed in %Ntb_cxltee_stage1_mmio.check: FAIL: %@\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name(),
                     -1,&(__Vtask_tb_cxltee_stage1_mmio__DOT__check__27__name));
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 30, "");
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cxltee_stage1_mmio.sv:30: Assertion failed in %Ntb_cxltee_stage1_mmio.check\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name());
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 30, "");
    }
    VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxltee_stage1_mmio__DOT__check__27__name));
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__addr = 0U;
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__rd_en = 1U;
    co_await vlSelfRef.__VdlySched.delay(0x3e8ULL, 
                                         nullptr, "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 
                                         102);
    __Vtask_tb_cxltee_stage1_mmio__DOT__check__28__name = 
        std::string{"status exposes policy bits without secrets"};
    __Vtask_tb_cxltee_stage1_mmio__DOT__check__28__condition 
        = (IData)((3U == (0x1fU & vlSelfRef.tb_cxltee_stage1_mmio__DOT__rdata)));
    if (VL_UNLIKELY((1U & (~ (IData)(__Vtask_tb_cxltee_stage1_mmio__DOT__check__28__condition))))) {
        VL_WRITEF_NX("[%0t] %%Error: tb_cxltee_stage1_mmio.sv:30: Assertion failed in %Ntb_cxltee_stage1_mmio.check: FAIL: %@\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name(),
                     -1,&(__Vtask_tb_cxltee_stage1_mmio__DOT__check__28__name));
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 30, "");
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cxltee_stage1_mmio.sv:30: Assertion failed in %Ntb_cxltee_stage1_mmio.check\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name());
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 30, "");
    }
    VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxltee_stage1_mmio__DOT__check__28__name));
    vlSelfRef.tb_cxltee_stage1_mmio__DOT__rd_en = 0U;
    VL_WRITEF_NX("ALL cxltee_stage1_mmio TESTS PASSED\n",0);
    VL_FINISH_MT("hardware_test_design/common/rv64/tb/tb_cxltee_stage1_mmio.sv", 108, "");
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_cxltee_stage1_mmio___024root___dump_triggers__act(Vtb_cxltee_stage1_mmio___024root* vlSelf);
#endif  // VL_DEBUG

void Vtb_cxltee_stage1_mmio___024root___eval_triggers__act(Vtb_cxltee_stage1_mmio___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_stage1_mmio__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_stage1_mmio___024root___eval_triggers__act\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__VactTriggered.set(0U, (((IData)(vlSelfRef.tb_cxltee_stage1_mmio__DOT__clk) 
                                        & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_cxltee_stage1_mmio__DOT__clk__0))) 
                                       | ((~ (IData)(vlSelfRef.tb_cxltee_stage1_mmio__DOT__rst_n)) 
                                          & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_cxltee_stage1_mmio__DOT__rst_n__0))));
    vlSelfRef.__VactTriggered.set(1U, vlSelfRef.__VdlySched.awaitingCurrentTime());
    vlSelfRef.__VactTriggered.set(2U, ((~ (IData)(vlSelfRef.tb_cxltee_stage1_mmio__DOT__clk)) 
                                       & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_cxltee_stage1_mmio__DOT__clk__0)));
    vlSelfRef.__Vtrigprevexpr___TOP__tb_cxltee_stage1_mmio__DOT__clk__0 
        = vlSelfRef.tb_cxltee_stage1_mmio__DOT__clk;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_cxltee_stage1_mmio__DOT__rst_n__0 
        = vlSelfRef.tb_cxltee_stage1_mmio__DOT__rst_n;
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vtb_cxltee_stage1_mmio___024root___dump_triggers__act(vlSelf);
    }
#endif
}
