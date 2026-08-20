// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_cxltee_axi_admission_gate.h for the primary calling header

#include "Vtb_cxltee_axi_admission_gate__pch.h"
#include "Vtb_cxltee_axi_admission_gate__Syms.h"
#include "Vtb_cxltee_axi_admission_gate___024root.h"

VL_INLINE_OPT VlCoroutine Vtb_cxltee_axi_admission_gate___024root___eval_initial__TOP__Vtiming__0(Vtb_cxltee_axi_admission_gate___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_axi_admission_gate__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_axi_admission_gate___024root___eval_initial__TOP__Vtiming__0\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Init
    IData/*31:0*/ tb_cxltee_axi_admission_gate__DOT__s_wdata;
    tb_cxltee_axi_admission_gate__DOT__s_wdata = 0;
    CData/*0:0*/ __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_aw__0__permit;
    __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_aw__0__permit = 0;
    CData/*3:0*/ __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_aw__0__id;
    __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_aw__0__id = 0;
    CData/*3:0*/ __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_aw__0__len;
    __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_aw__0__len = 0;
    CData/*0:0*/ __Vtask_tb_cxltee_axi_admission_gate__DOT__check__1__condition;
    __Vtask_tb_cxltee_axi_admission_gate__DOT__check__1__condition = 0;
    std::string __Vtask_tb_cxltee_axi_admission_gate__DOT__check__1__name;
    IData/*31:0*/ __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_w__2__data;
    __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_w__2__data = 0;
    CData/*0:0*/ __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_w__2__last;
    __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_w__2__last = 0;
    IData/*31:0*/ __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_w__3__data;
    __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_w__3__data = 0;
    CData/*0:0*/ __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_w__3__last;
    __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_w__3__last = 0;
    CData/*0:0*/ __Vtask_tb_cxltee_axi_admission_gate__DOT__check__4__condition;
    __Vtask_tb_cxltee_axi_admission_gate__DOT__check__4__condition = 0;
    std::string __Vtask_tb_cxltee_axi_admission_gate__DOT__check__4__name;
    CData/*0:0*/ __Vtask_tb_cxltee_axi_admission_gate__DOT__check__5__condition;
    __Vtask_tb_cxltee_axi_admission_gate__DOT__check__5__condition = 0;
    std::string __Vtask_tb_cxltee_axi_admission_gate__DOT__check__5__name;
    CData/*0:0*/ __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_aw__6__permit;
    __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_aw__6__permit = 0;
    CData/*3:0*/ __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_aw__6__id;
    __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_aw__6__id = 0;
    CData/*3:0*/ __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_aw__6__len;
    __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_aw__6__len = 0;
    CData/*0:0*/ __Vtask_tb_cxltee_axi_admission_gate__DOT__check__7__condition;
    __Vtask_tb_cxltee_axi_admission_gate__DOT__check__7__condition = 0;
    std::string __Vtask_tb_cxltee_axi_admission_gate__DOT__check__7__name;
    IData/*31:0*/ __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_w__8__data;
    __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_w__8__data = 0;
    CData/*0:0*/ __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_w__8__last;
    __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_w__8__last = 0;
    CData/*0:0*/ __Vtask_tb_cxltee_axi_admission_gate__DOT__check__9__condition;
    __Vtask_tb_cxltee_axi_admission_gate__DOT__check__9__condition = 0;
    std::string __Vtask_tb_cxltee_axi_admission_gate__DOT__check__9__name;
    IData/*31:0*/ __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_w__10__data;
    __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_w__10__data = 0;
    CData/*0:0*/ __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_w__10__last;
    __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_w__10__last = 0;
    CData/*0:0*/ __Vtask_tb_cxltee_axi_admission_gate__DOT__check__11__condition;
    __Vtask_tb_cxltee_axi_admission_gate__DOT__check__11__condition = 0;
    std::string __Vtask_tb_cxltee_axi_admission_gate__DOT__check__11__name;
    CData/*0:0*/ __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_ar__12__permit;
    __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_ar__12__permit = 0;
    CData/*3:0*/ __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_ar__12__id;
    __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_ar__12__id = 0;
    CData/*3:0*/ __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_ar__12__len;
    __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_ar__12__len = 0;
    CData/*0:0*/ __Vtask_tb_cxltee_axi_admission_gate__DOT__check__13__condition;
    __Vtask_tb_cxltee_axi_admission_gate__DOT__check__13__condition = 0;
    std::string __Vtask_tb_cxltee_axi_admission_gate__DOT__check__13__name;
    CData/*0:0*/ __Vtask_tb_cxltee_axi_admission_gate__DOT__check__14__condition;
    __Vtask_tb_cxltee_axi_admission_gate__DOT__check__14__condition = 0;
    std::string __Vtask_tb_cxltee_axi_admission_gate__DOT__check__14__name;
    CData/*0:0*/ __Vtask_tb_cxltee_axi_admission_gate__DOT__check__15__condition;
    __Vtask_tb_cxltee_axi_admission_gate__DOT__check__15__condition = 0;
    std::string __Vtask_tb_cxltee_axi_admission_gate__DOT__check__15__name;
    CData/*0:0*/ __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_ar__16__permit;
    __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_ar__16__permit = 0;
    CData/*3:0*/ __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_ar__16__id;
    __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_ar__16__id = 0;
    CData/*3:0*/ __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_ar__16__len;
    __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_ar__16__len = 0;
    CData/*0:0*/ __Vtask_tb_cxltee_axi_admission_gate__DOT__check__17__condition;
    __Vtask_tb_cxltee_axi_admission_gate__DOT__check__17__condition = 0;
    std::string __Vtask_tb_cxltee_axi_admission_gate__DOT__check__17__name;
    CData/*0:0*/ __Vtask_tb_cxltee_axi_admission_gate__DOT__check__18__condition;
    __Vtask_tb_cxltee_axi_admission_gate__DOT__check__18__condition = 0;
    std::string __Vtask_tb_cxltee_axi_admission_gate__DOT__check__18__name;
    // Body
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__write_permit = 0U;
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__read_permit = 0U;
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_awvalid = 0U;
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_awid = 0U;
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_awlen = 0U;
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_wvalid = 0U;
    tb_cxltee_axi_admission_gate__DOT__s_wdata = 0U;
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_wlast = 0U;
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_bready = 1U;
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_arvalid = 0U;
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_arid = 0U;
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_arlen = 0U;
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_rready = 1U;
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__m_awready = 1U;
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__m_wready = 1U;
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__m_bvalid = 0U;
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__m_bid = 0U;
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__m_bresp = 0U;
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__m_arready = 1U;
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__m_rvalid = 0U;
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__m_rid = 0U;
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__m_rdata = 0U;
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__m_rresp = 0U;
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__m_rlast = 0U;
    co_await vlSelfRef.__VtrigSched_hffcd660d__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_axi_admission_gate.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 
                                                         145);
    co_await vlSelfRef.__VtrigSched_hffcd660d__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_axi_admission_gate.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 
                                                         145);
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__rst_n = 1U;
    __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_aw__0__len = 1U;
    __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_aw__0__id = 3U;
    __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_aw__0__permit = 0U;
    co_await vlSelfRef.__VtrigSched_hffcd660d__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_axi_admission_gate.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 
                                                         98);
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__write_permit 
        = __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_aw__0__permit;
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_awid 
        = __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_aw__0__id;
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_awlen 
        = __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_aw__0__len;
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_awvalid = 1U;
    co_await vlSelfRef.__VtrigSched_hffcd654e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_cxltee_axi_admission_gate.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 
                                                         103);
    while ((1U & (~ (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_awready)))) {
        co_await vlSelfRef.__VtrigSched_hffcd654e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_cxltee_axi_admission_gate.clk)", 
                                                             "hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 
                                                             103);
    }
    co_await vlSelfRef.__VtrigSched_hffcd660d__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_axi_admission_gate.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 
                                                         104);
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_awvalid = 0U;
    __Vtask_tb_cxltee_axi_admission_gate__DOT__check__1__name = 
        std::string{"denied AW is contained locally"};
    __Vtask_tb_cxltee_axi_admission_gate__DOT__check__1__condition 
        = ((IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__write_busy) 
           & (~ (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__m_awvalid)));
    if (VL_UNLIKELY((1U & (~ (IData)(__Vtask_tb_cxltee_axi_admission_gate__DOT__check__1__condition))))) {
        VL_WRITEF_NX("[%0t] %%Error: tb_cxltee_axi_admission_gate.sv:90: Assertion failed in %Ntb_cxltee_axi_admission_gate.check: FAIL: %@\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name(),
                     -1,&(__Vtask_tb_cxltee_axi_admission_gate__DOT__check__1__name));
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 90, "");
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cxltee_axi_admission_gate.sv:91: Assertion failed in %Ntb_cxltee_axi_admission_gate.check\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name());
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 91, "");
    }
    VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxltee_axi_admission_gate__DOT__check__1__name));
    __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_w__2__last = 0U;
    __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_w__2__data = 0x11111111U;
    tb_cxltee_axi_admission_gate__DOT__s_wdata = __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_w__2__data;
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_wlast 
        = __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_w__2__last;
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_wvalid = 1U;
    co_await vlSelfRef.__VtrigSched_hffcd654e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_cxltee_axi_admission_gate.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 
                                                         112);
    while ((1U & (~ (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_wready)))) {
        co_await vlSelfRef.__VtrigSched_hffcd654e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_cxltee_axi_admission_gate.clk)", 
                                                             "hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 
                                                             112);
    }
    co_await vlSelfRef.__VtrigSched_hffcd660d__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_axi_admission_gate.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 
                                                         113);
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_wvalid = 0U;
    __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_w__3__last = 1U;
    __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_w__3__data = 0x22222222U;
    tb_cxltee_axi_admission_gate__DOT__s_wdata = __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_w__3__data;
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_wlast 
        = __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_w__3__last;
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_wvalid = 1U;
    co_await vlSelfRef.__VtrigSched_hffcd654e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_cxltee_axi_admission_gate.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 
                                                         112);
    while ((1U & (~ (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_wready)))) {
        co_await vlSelfRef.__VtrigSched_hffcd654e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_cxltee_axi_admission_gate.clk)", 
                                                             "hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 
                                                             112);
    }
    co_await vlSelfRef.__VtrigSched_hffcd660d__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_axi_admission_gate.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 
                                                         113);
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_wvalid = 0U;
    co_await vlSelfRef.__VdlySched.delay(0x3e8ULL, 
                                         nullptr, "hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 
                                         152);
    __Vtask_tb_cxltee_axi_admission_gate__DOT__check__4__name = 
        std::string{"denied write drains and returns DECERR"};
    __Vtask_tb_cxltee_axi_admission_gate__DOT__check__4__condition 
        = (((IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_bvalid) 
            & (3U == (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_bid))) 
           & (3U == (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_bresp)));
    if (VL_UNLIKELY((1U & (~ (IData)(__Vtask_tb_cxltee_axi_admission_gate__DOT__check__4__condition))))) {
        VL_WRITEF_NX("[%0t] %%Error: tb_cxltee_axi_admission_gate.sv:90: Assertion failed in %Ntb_cxltee_axi_admission_gate.check: FAIL: %@\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name(),
                     -1,&(__Vtask_tb_cxltee_axi_admission_gate__DOT__check__4__name));
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 90, "");
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cxltee_axi_admission_gate.sv:91: Assertion failed in %Ntb_cxltee_axi_admission_gate.check\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name());
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 91, "");
    }
    VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxltee_axi_admission_gate__DOT__check__4__name));
    co_await vlSelfRef.__VtrigSched_hffcd660d__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_axi_admission_gate.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 
                                                         155);
    __Vtask_tb_cxltee_axi_admission_gate__DOT__check__5__name = 
        std::string{"denied write retires after response"};
    __Vtask_tb_cxltee_axi_admission_gate__DOT__check__5__condition 
        = (1U & (~ (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__write_busy)));
    if (VL_UNLIKELY((1U & (~ (IData)(__Vtask_tb_cxltee_axi_admission_gate__DOT__check__5__condition))))) {
        VL_WRITEF_NX("[%0t] %%Error: tb_cxltee_axi_admission_gate.sv:90: Assertion failed in %Ntb_cxltee_axi_admission_gate.check: FAIL: %@\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name(),
                     -1,&(__Vtask_tb_cxltee_axi_admission_gate__DOT__check__5__name));
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 90, "");
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cxltee_axi_admission_gate.sv:91: Assertion failed in %Ntb_cxltee_axi_admission_gate.check\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name());
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 91, "");
    }
    VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxltee_axi_admission_gate__DOT__check__5__name));
    __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_aw__6__len = 1U;
    __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_aw__6__id = 5U;
    __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_aw__6__permit = 1U;
    co_await vlSelfRef.__VtrigSched_hffcd660d__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_axi_admission_gate.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 
                                                         98);
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__write_permit 
        = __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_aw__6__permit;
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_awid 
        = __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_aw__6__id;
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_awlen 
        = __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_aw__6__len;
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_awvalid = 1U;
    co_await vlSelfRef.__VtrigSched_hffcd654e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_cxltee_axi_admission_gate.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 
                                                         103);
    while ((1U & (~ (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_awready)))) {
        co_await vlSelfRef.__VtrigSched_hffcd654e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_cxltee_axi_admission_gate.clk)", 
                                                             "hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 
                                                             103);
    }
    co_await vlSelfRef.__VtrigSched_hffcd660d__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_axi_admission_gate.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 
                                                         104);
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_awvalid = 0U;
    __Vtask_tb_cxltee_axi_admission_gate__DOT__check__7__name = 
        std::string{"permitted write is active"};
    __Vtask_tb_cxltee_axi_admission_gate__DOT__check__7__condition 
        = vlSelfRef.tb_cxltee_axi_admission_gate__DOT__write_busy;
    if (VL_UNLIKELY((1U & (~ (IData)(__Vtask_tb_cxltee_axi_admission_gate__DOT__check__7__condition))))) {
        VL_WRITEF_NX("[%0t] %%Error: tb_cxltee_axi_admission_gate.sv:90: Assertion failed in %Ntb_cxltee_axi_admission_gate.check: FAIL: %@\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name(),
                     -1,&(__Vtask_tb_cxltee_axi_admission_gate__DOT__check__7__name));
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 90, "");
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cxltee_axi_admission_gate.sv:91: Assertion failed in %Ntb_cxltee_axi_admission_gate.check\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name());
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 91, "");
    }
    VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxltee_axi_admission_gate__DOT__check__7__name));
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__write_permit = 0U;
    __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_w__8__last = 0U;
    __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_w__8__data = 0xaaaaaaaaU;
    tb_cxltee_axi_admission_gate__DOT__s_wdata = __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_w__8__data;
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_wlast 
        = __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_w__8__last;
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_wvalid = 1U;
    co_await vlSelfRef.__VtrigSched_hffcd654e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_cxltee_axi_admission_gate.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 
                                                         112);
    while ((1U & (~ (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_wready)))) {
        co_await vlSelfRef.__VtrigSched_hffcd654e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_cxltee_axi_admission_gate.clk)", 
                                                             "hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 
                                                             112);
    }
    co_await vlSelfRef.__VtrigSched_hffcd660d__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_axi_admission_gate.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 
                                                         113);
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_wvalid = 0U;
    __Vtask_tb_cxltee_axi_admission_gate__DOT__check__9__name = 
        std::string{"accepted write keeps its snapshotted admission"};
    __Vtask_tb_cxltee_axi_admission_gate__DOT__check__9__condition 
        = (0xaaaaaaaaU == tb_cxltee_axi_admission_gate__DOT__s_wdata);
    if (VL_UNLIKELY((1U & (~ (IData)(__Vtask_tb_cxltee_axi_admission_gate__DOT__check__9__condition))))) {
        VL_WRITEF_NX("[%0t] %%Error: tb_cxltee_axi_admission_gate.sv:90: Assertion failed in %Ntb_cxltee_axi_admission_gate.check: FAIL: %@\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name(),
                     -1,&(__Vtask_tb_cxltee_axi_admission_gate__DOT__check__9__name));
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 90, "");
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cxltee_axi_admission_gate.sv:91: Assertion failed in %Ntb_cxltee_axi_admission_gate.check\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name());
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 91, "");
    }
    VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxltee_axi_admission_gate__DOT__check__9__name));
    __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_w__10__last = 1U;
    __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_w__10__data = 0xbbbbbbbbU;
    tb_cxltee_axi_admission_gate__DOT__s_wdata = __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_w__10__data;
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_wlast 
        = __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_w__10__last;
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_wvalid = 1U;
    co_await vlSelfRef.__VtrigSched_hffcd654e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_cxltee_axi_admission_gate.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 
                                                         112);
    while ((1U & (~ (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_wready)))) {
        co_await vlSelfRef.__VtrigSched_hffcd654e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_cxltee_axi_admission_gate.clk)", 
                                                             "hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 
                                                             112);
    }
    co_await vlSelfRef.__VtrigSched_hffcd660d__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_axi_admission_gate.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 
                                                         113);
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_wvalid = 0U;
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__m_bid = 5U;
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__m_bresp = 0U;
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__m_bvalid = 1U;
    co_await vlSelfRef.__VdlySched.delay(0x3e8ULL, 
                                         nullptr, "hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 
                                         166);
    __Vtask_tb_cxltee_axi_admission_gate__DOT__check__11__name = 
        std::string{"permitted downstream response is forwarded"};
    __Vtask_tb_cxltee_axi_admission_gate__DOT__check__11__condition 
        = (((IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_bvalid) 
            & (0U == (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_bresp))) 
           & (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__m_bready));
    if (VL_UNLIKELY((1U & (~ (IData)(__Vtask_tb_cxltee_axi_admission_gate__DOT__check__11__condition))))) {
        VL_WRITEF_NX("[%0t] %%Error: tb_cxltee_axi_admission_gate.sv:90: Assertion failed in %Ntb_cxltee_axi_admission_gate.check: FAIL: %@\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name(),
                     -1,&(__Vtask_tb_cxltee_axi_admission_gate__DOT__check__11__name));
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 90, "");
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cxltee_axi_admission_gate.sv:91: Assertion failed in %Ntb_cxltee_axi_admission_gate.check\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name());
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 91, "");
    }
    VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxltee_axi_admission_gate__DOT__check__11__name));
    co_await vlSelfRef.__VtrigSched_hffcd660d__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_axi_admission_gate.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 
                                                         169);
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__m_bvalid = 0U;
    __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_ar__12__len = 2U;
    __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_ar__12__id = 7U;
    __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_ar__12__permit = 0U;
    co_await vlSelfRef.__VtrigSched_hffcd660d__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_axi_admission_gate.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 
                                                         119);
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__read_permit 
        = __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_ar__12__permit;
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_arid 
        = __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_ar__12__id;
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_arlen 
        = __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_ar__12__len;
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_arvalid = 1U;
    co_await vlSelfRef.__VtrigSched_hffcd654e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_cxltee_axi_admission_gate.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 
                                                         124);
    while ((1U & (~ (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_arready)))) {
        co_await vlSelfRef.__VtrigSched_hffcd654e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_cxltee_axi_admission_gate.clk)", 
                                                             "hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 
                                                             124);
    }
    co_await vlSelfRef.__VtrigSched_hffcd660d__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_axi_admission_gate.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 
                                                         125);
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_arvalid = 0U;
    __Vtask_tb_cxltee_axi_admission_gate__DOT__check__13__name = 
        std::string{"denied AR is contained locally"};
    __Vtask_tb_cxltee_axi_admission_gate__DOT__check__13__condition 
        = ((IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__read_busy) 
           & (~ (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__m_arvalid)));
    if (VL_UNLIKELY((1U & (~ (IData)(__Vtask_tb_cxltee_axi_admission_gate__DOT__check__13__condition))))) {
        VL_WRITEF_NX("[%0t] %%Error: tb_cxltee_axi_admission_gate.sv:90: Assertion failed in %Ntb_cxltee_axi_admission_gate.check: FAIL: %@\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name(),
                     -1,&(__Vtask_tb_cxltee_axi_admission_gate__DOT__check__13__name));
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 90, "");
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cxltee_axi_admission_gate.sv:91: Assertion failed in %Ntb_cxltee_axi_admission_gate.check\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name());
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 91, "");
    }
    VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxltee_axi_admission_gate__DOT__check__13__name));
    co_await vlSelfRef.__VdlySched.delay(0x3e8ULL, 
                                         nullptr, "hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 
                                         174);
    __Vtask_tb_cxltee_axi_admission_gate__DOT__check__14__name = 
        std::string{"denied read synthesizes exact DECERR burst"};
    __Vtask_tb_cxltee_axi_admission_gate__DOT__check__14__condition 
        = (((((IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_rvalid) 
              & (7U == (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_rid))) 
             & (0U == vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_rdata)) 
            & (3U == (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_rresp))) 
           & (~ (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_rlast)));
    if (VL_UNLIKELY((1U & (~ (IData)(__Vtask_tb_cxltee_axi_admission_gate__DOT__check__14__condition))))) {
        VL_WRITEF_NX("[%0t] %%Error: tb_cxltee_axi_admission_gate.sv:90: Assertion failed in %Ntb_cxltee_axi_admission_gate.check: FAIL: %@\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name(),
                     -1,&(__Vtask_tb_cxltee_axi_admission_gate__DOT__check__14__name));
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 90, "");
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cxltee_axi_admission_gate.sv:91: Assertion failed in %Ntb_cxltee_axi_admission_gate.check\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name());
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 91, "");
    }
    VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxltee_axi_admission_gate__DOT__check__14__name));
    co_await vlSelfRef.__VtrigSched_hffcd660d__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_axi_admission_gate.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 
                                                         178);
    co_await vlSelfRef.__VdlySched.delay(0x3e8ULL, 
                                         nullptr, "hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 
                                         174);
    __Vtask_tb_cxltee_axi_admission_gate__DOT__check__14__name = 
        std::string{"denied read synthesizes exact DECERR burst"};
    __Vtask_tb_cxltee_axi_admission_gate__DOT__check__14__condition 
        = (((((IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_rvalid) 
              & (7U == (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_rid))) 
             & (0U == vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_rdata)) 
            & (3U == (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_rresp))) 
           & (~ (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_rlast)));
    if (VL_UNLIKELY((1U & (~ (IData)(__Vtask_tb_cxltee_axi_admission_gate__DOT__check__14__condition))))) {
        VL_WRITEF_NX("[%0t] %%Error: tb_cxltee_axi_admission_gate.sv:90: Assertion failed in %Ntb_cxltee_axi_admission_gate.check: FAIL: %@\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name(),
                     -1,&(__Vtask_tb_cxltee_axi_admission_gate__DOT__check__14__name));
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 90, "");
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cxltee_axi_admission_gate.sv:91: Assertion failed in %Ntb_cxltee_axi_admission_gate.check\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name());
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 91, "");
    }
    VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxltee_axi_admission_gate__DOT__check__14__name));
    co_await vlSelfRef.__VtrigSched_hffcd660d__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_axi_admission_gate.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 
                                                         178);
    co_await vlSelfRef.__VdlySched.delay(0x3e8ULL, 
                                         nullptr, "hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 
                                         174);
    __Vtask_tb_cxltee_axi_admission_gate__DOT__check__14__name = 
        std::string{"denied read synthesizes exact DECERR burst"};
    __Vtask_tb_cxltee_axi_admission_gate__DOT__check__14__condition 
        = (((((IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_rvalid) 
              & (7U == (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_rid))) 
             & (0U == vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_rdata)) 
            & (3U == (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_rresp))) 
           & (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_rlast));
    if (VL_UNLIKELY((1U & (~ (IData)(__Vtask_tb_cxltee_axi_admission_gate__DOT__check__14__condition))))) {
        VL_WRITEF_NX("[%0t] %%Error: tb_cxltee_axi_admission_gate.sv:90: Assertion failed in %Ntb_cxltee_axi_admission_gate.check: FAIL: %@\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name(),
                     -1,&(__Vtask_tb_cxltee_axi_admission_gate__DOT__check__14__name));
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 90, "");
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cxltee_axi_admission_gate.sv:91: Assertion failed in %Ntb_cxltee_axi_admission_gate.check\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name());
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 91, "");
    }
    VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxltee_axi_admission_gate__DOT__check__14__name));
    co_await vlSelfRef.__VtrigSched_hffcd660d__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_axi_admission_gate.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 
                                                         178);
    __Vtask_tb_cxltee_axi_admission_gate__DOT__check__15__name = 
        std::string{"denied read retires after final beat"};
    __Vtask_tb_cxltee_axi_admission_gate__DOT__check__15__condition 
        = (1U & (~ (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__read_busy)));
    if (VL_UNLIKELY((1U & (~ (IData)(__Vtask_tb_cxltee_axi_admission_gate__DOT__check__15__condition))))) {
        VL_WRITEF_NX("[%0t] %%Error: tb_cxltee_axi_admission_gate.sv:90: Assertion failed in %Ntb_cxltee_axi_admission_gate.check: FAIL: %@\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name(),
                     -1,&(__Vtask_tb_cxltee_axi_admission_gate__DOT__check__15__name));
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 90, "");
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cxltee_axi_admission_gate.sv:91: Assertion failed in %Ntb_cxltee_axi_admission_gate.check\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name());
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 91, "");
    }
    VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxltee_axi_admission_gate__DOT__check__15__name));
    __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_ar__16__len = 0U;
    __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_ar__16__id = 9U;
    __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_ar__16__permit = 1U;
    co_await vlSelfRef.__VtrigSched_hffcd660d__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_axi_admission_gate.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 
                                                         119);
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__read_permit 
        = __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_ar__16__permit;
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_arid 
        = __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_ar__16__id;
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_arlen 
        = __Vtask_tb_cxltee_axi_admission_gate__DOT__issue_ar__16__len;
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_arvalid = 1U;
    co_await vlSelfRef.__VtrigSched_hffcd654e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_cxltee_axi_admission_gate.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 
                                                         124);
    while ((1U & (~ (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_arready)))) {
        co_await vlSelfRef.__VtrigSched_hffcd654e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_cxltee_axi_admission_gate.clk)", 
                                                             "hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 
                                                             124);
    }
    co_await vlSelfRef.__VtrigSched_hffcd660d__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_axi_admission_gate.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 
                                                         125);
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_arvalid = 0U;
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__read_permit = 0U;
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__m_rid = 9U;
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__m_rdata = 0xcafef00dU;
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__m_rresp = 0U;
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__m_rlast = 1U;
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__m_rvalid = 1U;
    co_await vlSelfRef.__VdlySched.delay(0x3e8ULL, 
                                         nullptr, "hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 
                                         186);
    __Vtask_tb_cxltee_axi_admission_gate__DOT__check__17__name = 
        std::string{"accepted read drains after live policy closes"};
    __Vtask_tb_cxltee_axi_admission_gate__DOT__check__17__condition 
        = ((((IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_rvalid) 
             & (0xcafef00dU == vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_rdata)) 
            & (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_rlast)) 
           & (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__m_rready));
    if (VL_UNLIKELY((1U & (~ (IData)(__Vtask_tb_cxltee_axi_admission_gate__DOT__check__17__condition))))) {
        VL_WRITEF_NX("[%0t] %%Error: tb_cxltee_axi_admission_gate.sv:90: Assertion failed in %Ntb_cxltee_axi_admission_gate.check: FAIL: %@\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name(),
                     -1,&(__Vtask_tb_cxltee_axi_admission_gate__DOT__check__17__name));
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 90, "");
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cxltee_axi_admission_gate.sv:91: Assertion failed in %Ntb_cxltee_axi_admission_gate.check\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name());
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 91, "");
    }
    VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxltee_axi_admission_gate__DOT__check__17__name));
    co_await vlSelfRef.__VtrigSched_hffcd660d__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_axi_admission_gate.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 
                                                         189);
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__m_rvalid = 0U;
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_wvalid = 1U;
    co_await vlSelfRef.__VdlySched.delay(0x3e8ULL, 
                                         nullptr, "hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 
                                         192);
    __Vtask_tb_cxltee_axi_admission_gate__DOT__check__18__name = 
        std::string{"write data cannot pass without AW"};
    __Vtask_tb_cxltee_axi_admission_gate__DOT__check__18__condition 
        = (1U & ((~ (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_wready)) 
                 & (~ (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__m_wvalid))));
    if (VL_UNLIKELY((1U & (~ (IData)(__Vtask_tb_cxltee_axi_admission_gate__DOT__check__18__condition))))) {
        VL_WRITEF_NX("[%0t] %%Error: tb_cxltee_axi_admission_gate.sv:90: Assertion failed in %Ntb_cxltee_axi_admission_gate.check: FAIL: %@\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name(),
                     -1,&(__Vtask_tb_cxltee_axi_admission_gate__DOT__check__18__name));
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 90, "");
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cxltee_axi_admission_gate.sv:91: Assertion failed in %Ntb_cxltee_axi_admission_gate.check\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name());
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 91, "");
    }
    VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxltee_axi_admission_gate__DOT__check__18__name));
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_wvalid = 0U;
    VL_WRITEF_NX("ALL cxltee_axi_admission_gate TESTS PASSED\n",0);
    VL_FINISH_MT("hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 197, "");
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_cxltee_axi_admission_gate___024root___dump_triggers__act(Vtb_cxltee_axi_admission_gate___024root* vlSelf);
#endif  // VL_DEBUG

void Vtb_cxltee_axi_admission_gate___024root___eval_triggers__act(Vtb_cxltee_axi_admission_gate___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_axi_admission_gate__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_axi_admission_gate___024root___eval_triggers__act\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__VactTriggered.set(0U, (((IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__clk) 
                                        & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_cxltee_axi_admission_gate__DOT__clk__0))) 
                                       | ((~ (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__rst_n)) 
                                          & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_cxltee_axi_admission_gate__DOT__rst_n__0))));
    vlSelfRef.__VactTriggered.set(1U, ((~ (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__clk)) 
                                       & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_cxltee_axi_admission_gate__DOT__clk__0)));
    vlSelfRef.__VactTriggered.set(2U, ((IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__clk) 
                                       & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_cxltee_axi_admission_gate__DOT__clk__0))));
    vlSelfRef.__VactTriggered.set(3U, vlSelfRef.__VdlySched.awaitingCurrentTime());
    vlSelfRef.__Vtrigprevexpr___TOP__tb_cxltee_axi_admission_gate__DOT__clk__0 
        = vlSelfRef.tb_cxltee_axi_admission_gate__DOT__clk;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_cxltee_axi_admission_gate__DOT__rst_n__0 
        = vlSelfRef.tb_cxltee_axi_admission_gate__DOT__rst_n;
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vtb_cxltee_axi_admission_gate___024root___dump_triggers__act(vlSelf);
    }
#endif
}
