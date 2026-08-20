// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_cxltee_trust_control.h for the primary calling header

#include "Vtb_cxltee_trust_control__pch.h"
#include "Vtb_cxltee_trust_control__Syms.h"
#include "Vtb_cxltee_trust_control___024root.h"

VL_INLINE_OPT VlCoroutine Vtb_cxltee_trust_control___024root___eval_initial__TOP__Vtiming__0(Vtb_cxltee_trust_control___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_trust_control__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_trust_control___024root___eval_initial__TOP__Vtiming__0\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Init
    CData/*7:0*/ __Vtask_tb_cxltee_trust_control__DOT__boot_command__0__command;
    __Vtask_tb_cxltee_trust_control__DOT__boot_command__0__command = 0;
    CData/*7:0*/ __Vtask_tb_cxltee_trust_control__DOT__boot_command__1__command;
    __Vtask_tb_cxltee_trust_control__DOT__boot_command__1__command = 0;
    SData/*11:0*/ __Vtask_tb_cxltee_trust_control__DOT__trust_write__2__a;
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__2__a = 0;
    IData/*31:0*/ __Vtask_tb_cxltee_trust_control__DOT__trust_write__2__d;
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__2__d = 0;
    SData/*11:0*/ __Vtask_tb_cxltee_trust_control__DOT__trust_write__3__a;
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__3__a = 0;
    IData/*31:0*/ __Vtask_tb_cxltee_trust_control__DOT__trust_write__3__d;
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__3__d = 0;
    SData/*11:0*/ __Vtask_tb_cxltee_trust_control__DOT__trust_write__4__a;
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__4__a = 0;
    IData/*31:0*/ __Vtask_tb_cxltee_trust_control__DOT__trust_write__4__d;
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__4__d = 0;
    SData/*11:0*/ __Vtask_tb_cxltee_trust_control__DOT__trust_write__5__a;
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__5__a = 0;
    IData/*31:0*/ __Vtask_tb_cxltee_trust_control__DOT__trust_write__5__d;
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__5__d = 0;
    SData/*11:0*/ __Vtask_tb_cxltee_trust_control__DOT__trust_write__6__a;
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__6__a = 0;
    IData/*31:0*/ __Vtask_tb_cxltee_trust_control__DOT__trust_write__6__d;
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__6__d = 0;
    SData/*11:0*/ __Vtask_tb_cxltee_trust_control__DOT__trust_write__7__a;
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__7__a = 0;
    IData/*31:0*/ __Vtask_tb_cxltee_trust_control__DOT__trust_write__7__d;
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__7__d = 0;
    SData/*11:0*/ __Vtask_tb_cxltee_trust_control__DOT__trust_write__8__a;
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__8__a = 0;
    IData/*31:0*/ __Vtask_tb_cxltee_trust_control__DOT__trust_write__8__d;
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__8__d = 0;
    SData/*11:0*/ __Vtask_tb_cxltee_trust_control__DOT__trust_write__9__a;
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__9__a = 0;
    IData/*31:0*/ __Vtask_tb_cxltee_trust_control__DOT__trust_write__9__d;
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__9__d = 0;
    SData/*11:0*/ __Vtask_tb_cxltee_trust_control__DOT__trust_write__10__a;
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__10__a = 0;
    IData/*31:0*/ __Vtask_tb_cxltee_trust_control__DOT__trust_write__10__d;
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__10__d = 0;
    SData/*11:0*/ __Vtask_tb_cxltee_trust_control__DOT__trust_write__11__a;
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__11__a = 0;
    IData/*31:0*/ __Vtask_tb_cxltee_trust_control__DOT__trust_write__11__d;
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__11__d = 0;
    SData/*11:0*/ __Vtask_tb_cxltee_trust_control__DOT__trust_write__12__a;
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__12__a = 0;
    IData/*31:0*/ __Vtask_tb_cxltee_trust_control__DOT__trust_write__12__d;
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__12__d = 0;
    SData/*11:0*/ __Vtask_tb_cxltee_trust_control__DOT__trust_write__13__a;
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__13__a = 0;
    IData/*31:0*/ __Vtask_tb_cxltee_trust_control__DOT__trust_write__13__d;
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__13__d = 0;
    CData/*0:0*/ __Vtask_tb_cxltee_trust_control__DOT__check__14__condition;
    __Vtask_tb_cxltee_trust_control__DOT__check__14__condition = 0;
    std::string __Vtask_tb_cxltee_trust_control__DOT__check__14__name;
    CData/*7:0*/ __Vtask_tb_cxltee_trust_control__DOT__boot_command__15__command;
    __Vtask_tb_cxltee_trust_control__DOT__boot_command__15__command = 0;
    CData/*0:0*/ __Vtask_tb_cxltee_trust_control__DOT__check__16__condition;
    __Vtask_tb_cxltee_trust_control__DOT__check__16__condition = 0;
    std::string __Vtask_tb_cxltee_trust_control__DOT__check__16__name;
    CData/*0:0*/ __Vtask_tb_cxltee_trust_control__DOT__check__17__condition;
    __Vtask_tb_cxltee_trust_control__DOT__check__17__condition = 0;
    std::string __Vtask_tb_cxltee_trust_control__DOT__check__17__name;
    SData/*11:0*/ __Vtask_tb_cxltee_trust_control__DOT__trust_write__18__a;
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__18__a = 0;
    IData/*31:0*/ __Vtask_tb_cxltee_trust_control__DOT__trust_write__18__d;
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__18__d = 0;
    SData/*11:0*/ __Vtask_tb_cxltee_trust_control__DOT__trust_write__19__a;
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__19__a = 0;
    IData/*31:0*/ __Vtask_tb_cxltee_trust_control__DOT__trust_write__19__d;
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__19__d = 0;
    SData/*11:0*/ __Vtask_tb_cxltee_trust_control__DOT__trust_write__20__a;
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__20__a = 0;
    IData/*31:0*/ __Vtask_tb_cxltee_trust_control__DOT__trust_write__20__d;
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__20__d = 0;
    CData/*0:0*/ __Vtask_tb_cxltee_trust_control__DOT__check__21__condition;
    __Vtask_tb_cxltee_trust_control__DOT__check__21__condition = 0;
    std::string __Vtask_tb_cxltee_trust_control__DOT__check__21__name;
    CData/*0:0*/ __Vtask_tb_cxltee_trust_control__DOT__install_key__22__direction;
    __Vtask_tb_cxltee_trust_control__DOT__install_key__22__direction = 0;
    IData/*31:0*/ __Vtask_tb_cxltee_trust_control__DOT__install_key__22__seed;
    __Vtask_tb_cxltee_trust_control__DOT__install_key__22__seed = 0;
    SData/*11:0*/ __Vtask_tb_cxltee_trust_control__DOT__trust_write__23__a;
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__23__a = 0;
    IData/*31:0*/ __Vtask_tb_cxltee_trust_control__DOT__trust_write__23__d;
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__23__d = 0;
    SData/*11:0*/ __Vtask_tb_cxltee_trust_control__DOT__trust_write__24__a;
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__24__a = 0;
    IData/*31:0*/ __Vtask_tb_cxltee_trust_control__DOT__trust_write__24__d;
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__24__d = 0;
    CData/*0:0*/ __Vtask_tb_cxltee_trust_control__DOT__install_key__25__direction;
    __Vtask_tb_cxltee_trust_control__DOT__install_key__25__direction = 0;
    IData/*31:0*/ __Vtask_tb_cxltee_trust_control__DOT__install_key__25__seed;
    __Vtask_tb_cxltee_trust_control__DOT__install_key__25__seed = 0;
    SData/*11:0*/ __Vtask_tb_cxltee_trust_control__DOT__trust_write__26__a;
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__26__a = 0;
    IData/*31:0*/ __Vtask_tb_cxltee_trust_control__DOT__trust_write__26__d;
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__26__d = 0;
    SData/*11:0*/ __Vtask_tb_cxltee_trust_control__DOT__trust_write__27__a;
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__27__a = 0;
    IData/*31:0*/ __Vtask_tb_cxltee_trust_control__DOT__trust_write__27__d;
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__27__d = 0;
    CData/*0:0*/ __Vtask_tb_cxltee_trust_control__DOT__check__28__condition;
    __Vtask_tb_cxltee_trust_control__DOT__check__28__condition = 0;
    std::string __Vtask_tb_cxltee_trust_control__DOT__check__28__name;
    CData/*0:0*/ __Vtask_tb_cxltee_trust_control__DOT__check__29__condition;
    __Vtask_tb_cxltee_trust_control__DOT__check__29__condition = 0;
    std::string __Vtask_tb_cxltee_trust_control__DOT__check__29__name;
    CData/*0:0*/ __Vtask_tb_cxltee_trust_control__DOT__check__30__condition;
    __Vtask_tb_cxltee_trust_control__DOT__check__30__condition = 0;
    std::string __Vtask_tb_cxltee_trust_control__DOT__check__30__name;
    CData/*0:0*/ __Vtask_tb_cxltee_trust_control__DOT__check__31__condition;
    __Vtask_tb_cxltee_trust_control__DOT__check__31__condition = 0;
    std::string __Vtask_tb_cxltee_trust_control__DOT__check__31__name;
    CData/*0:0*/ __Vtask_tb_cxltee_trust_control__DOT__check__32__condition;
    __Vtask_tb_cxltee_trust_control__DOT__check__32__condition = 0;
    std::string __Vtask_tb_cxltee_trust_control__DOT__check__32__name;
    CData/*0:0*/ __Vtask_tb_cxltee_trust_control__DOT__check__33__condition;
    __Vtask_tb_cxltee_trust_control__DOT__check__33__condition = 0;
    std::string __Vtask_tb_cxltee_trust_control__DOT__check__33__name;
    CData/*0:0*/ __Vtask_tb_cxltee_trust_control__DOT__check__34__condition;
    __Vtask_tb_cxltee_trust_control__DOT__check__34__condition = 0;
    std::string __Vtask_tb_cxltee_trust_control__DOT__check__34__name;
    // Body
    vlSelfRef.tb_cxltee_trust_control__DOT__boot_wr_en = 0U;
    vlSelfRef.tb_cxltee_trust_control__DOT__boot_addr = 0U;
    vlSelfRef.tb_cxltee_trust_control__DOT__boot_wdata = 0U;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 0U;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr = 0U;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata = 0U;
    vlSelfRef.tb_cxltee_trust_control__DOT__current_session_id = 0x1122334455667788ULL;
    vlSelfRef.tb_cxltee_trust_control__DOT__session_ready = 0U;
    vlSelfRef.tb_cxltee_trust_control__DOT__session_revoke = 0U;
    vlSelfRef.tb_cxltee_trust_control__DOT__external_fatal_error = 0U;
    vlSelfRef.tb_cxltee_trust_control__DOT__crypto_direction = 0U;
    vlSelfRef.tb_cxltee_trust_control__DOT__req_valid = 0U;
    vlSelfRef.tb_cxltee_trust_control__DOT__req_source = 2U;
    vlSelfRef.tb_cxltee_trust_control__DOT__req_address = 0x1000ULL;
    vlSelfRef.tb_cxltee_trust_control__DOT__req_length_bytes = 0x40U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         63);
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         63);
    vlSelfRef.tb_cxltee_trust_control__DOT__rst_n = 1U;
    __Vtask_tb_cxltee_trust_control__DOT__boot_command__0__command = 1U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         40);
    vlSelfRef.tb_cxltee_trust_control__DOT__boot_addr = 0x84U;
    vlSelfRef.tb_cxltee_trust_control__DOT__boot_wdata 
        = __Vtask_tb_cxltee_trust_control__DOT__boot_command__0__command;
    vlSelfRef.tb_cxltee_trust_control__DOT__boot_wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         41);
    vlSelfRef.tb_cxltee_trust_control__DOT__boot_wr_en = 0U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         42);
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         42);
    __Vtask_tb_cxltee_trust_control__DOT__boot_command__1__command = 2U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         40);
    vlSelfRef.tb_cxltee_trust_control__DOT__boot_addr = 0x84U;
    vlSelfRef.tb_cxltee_trust_control__DOT__boot_wdata 
        = __Vtask_tb_cxltee_trust_control__DOT__boot_command__1__command;
    vlSelfRef.tb_cxltee_trust_control__DOT__boot_wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         41);
    vlSelfRef.tb_cxltee_trust_control__DOT__boot_wr_en = 0U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         42);
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         42);
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__2__d = 0x5000U;
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__2__a = 0x100U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         45);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__2__a;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__2__d;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         46);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 0U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__2__d = 0x5001U;
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__2__a = 0x104U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         45);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__2__a;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__2__d;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         46);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 0U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__2__d = 0x5002U;
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__2__a = 0x108U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         45);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__2__a;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__2__d;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         46);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 0U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__2__d = 0x5003U;
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__2__a = 0x10cU;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         45);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__2__a;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__2__d;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         46);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 0U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__2__d = 0x5004U;
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__2__a = 0x110U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         45);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__2__a;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__2__d;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         46);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 0U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__2__d = 0x5005U;
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__2__a = 0x114U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         45);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__2__a;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__2__d;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         46);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 0U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__2__d = 0x5006U;
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__2__a = 0x118U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         45);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__2__a;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__2__d;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         46);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 0U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__2__d = 0x5007U;
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__2__a = 0x11cU;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         45);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__2__a;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__2__d;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         46);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 0U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__2__d = 0x5008U;
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__2__a = 0x120U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         45);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__2__a;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__2__d;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         46);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 0U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__2__d = 0x5009U;
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__2__a = 0x124U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         45);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__2__a;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__2__d;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         46);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 0U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__2__d = 0x500aU;
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__2__a = 0x128U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         45);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__2__a;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__2__d;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         46);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 0U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__2__d = 0x500bU;
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__2__a = 0x12cU;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         45);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__2__a;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__2__d;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         46);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 0U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__3__d = 0xbU;
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__3__a = 0x130U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         45);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__3__a;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__3__d;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         46);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 0U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__4__d = 7U;
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__4__a = 0x134U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         45);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__4__a;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__4__d;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         46);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 0U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__5__d = 0U;
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__5__a = 0x180U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         45);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__5__a;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__5__d;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         46);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 0U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__6__d = 1U;
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__6__a = 0x184U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         45);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__6__a;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__6__d;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         46);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 0U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__7__d = 0x1000U;
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__7__a = 0x188U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         45);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__7__a;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__7__d;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         46);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 0U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__8__d = 0U;
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__8__a = 0x18cU;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         45);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__8__a;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__8__d;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         46);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 0U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__9__d = 0x1fffU;
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__9__a = 0x190U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         45);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__9__a;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__9__d;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         46);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 0U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__10__d = 0U;
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__10__a = 0x194U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         45);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__10__a;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__10__d;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         46);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 0U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__11__d = 4U;
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__11__a = 0x198U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         45);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__11__a;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__11__d;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         46);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 0U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__12__d = 1U;
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__12__a = 0x19cU;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         45);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__12__a;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__12__d;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         46);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 0U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__13__d = 2U;
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__13__a = 0x19cU;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         45);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__13__a;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__13__d;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         46);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 0U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    __Vtask_tb_cxltee_trust_control__DOT__check__14__name = 
        std::string{"Stage 1 locks a valid IOPMP policy"};
    __Vtask_tb_cxltee_trust_control__DOT__check__14__condition 
        = vlSelfRef.tb_cxltee_trust_control__DOT__iopmp_locked;
    if (VL_UNLIKELY((1U & (~ (IData)(__Vtask_tb_cxltee_trust_control__DOT__check__14__condition))))) {
        VL_WRITEF_NX("[%0t] %%Error: tb_cxltee_trust_control.sv:36: Assertion failed in %Ntb_cxltee_trust_control.check: FAIL: %@\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name(),
                     -1,&(__Vtask_tb_cxltee_trust_control__DOT__check__14__name));
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 36, "");
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cxltee_trust_control.sv:36: Assertion failed in %Ntb_cxltee_trust_control.check\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name());
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 36, "");
    }
    VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxltee_trust_control__DOT__check__14__name));
    __Vtask_tb_cxltee_trust_control__DOT__boot_command__15__command = 3U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         40);
    vlSelfRef.tb_cxltee_trust_control__DOT__boot_addr = 0x84U;
    vlSelfRef.tb_cxltee_trust_control__DOT__boot_wdata 
        = __Vtask_tb_cxltee_trust_control__DOT__boot_command__15__command;
    vlSelfRef.tb_cxltee_trust_control__DOT__boot_wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         41);
    vlSelfRef.tb_cxltee_trust_control__DOT__boot_wr_en = 0U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         42);
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         42);
    __Vtask_tb_cxltee_trust_control__DOT__check__16__name = 
        std::string{"verified boot reaches control-plane-only state"};
    __Vtask_tb_cxltee_trust_control__DOT__check__16__condition 
        = (((3U == (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__policy_state)) 
            & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__control_plane_enable)) 
           & (~ (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__bulk_data_enable)));
    if (VL_UNLIKELY((1U & (~ (IData)(__Vtask_tb_cxltee_trust_control__DOT__check__16__condition))))) {
        VL_WRITEF_NX("[%0t] %%Error: tb_cxltee_trust_control.sv:36: Assertion failed in %Ntb_cxltee_trust_control.check: FAIL: %@\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name(),
                     -1,&(__Vtask_tb_cxltee_trust_control__DOT__check__16__name));
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 36, "");
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cxltee_trust_control.sv:36: Assertion failed in %Ntb_cxltee_trust_control.check\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name());
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 36, "");
    }
    VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxltee_trust_control__DOT__check__16__name));
    __Vtask_tb_cxltee_trust_control__DOT__check__17__name = 
        std::string{"policy retains measured runtime identity"};
    __Vtask_tb_cxltee_trust_control__DOT__check__17__condition 
        = ((0x5000U == vlSelfRef.tb_cxltee_trust_control__DOT__runtime_measurement_digest[0U]) 
           & (0xbU == vlSelfRef.tb_cxltee_trust_control__DOT__runtime_security_version));
    if (VL_UNLIKELY((1U & (~ (IData)(__Vtask_tb_cxltee_trust_control__DOT__check__17__condition))))) {
        VL_WRITEF_NX("[%0t] %%Error: tb_cxltee_trust_control.sv:36: Assertion failed in %Ntb_cxltee_trust_control.check: FAIL: %@\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name(),
                     -1,&(__Vtask_tb_cxltee_trust_control__DOT__check__17__name));
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 36, "");
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cxltee_trust_control.sv:36: Assertion failed in %Ntb_cxltee_trust_control.check\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name());
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 36, "");
    }
    VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxltee_trust_control__DOT__check__17__name));
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__18__d = 0x55667788U;
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__18__a = 0x138U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         45);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__18__a;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__18__d;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         46);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 0U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__19__d = 0x11223344U;
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__19__a = 0x13cU;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         45);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__19__a;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__19__d;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         46);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 0U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__20__d = 3U;
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__20__a = 0x140U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         45);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__20__a;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__20__d;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         46);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 0U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    __Vtask_tb_cxltee_trust_control__DOT__check__21__name = 
        std::string{"GPU authorization is bound to active session"};
    __Vtask_tb_cxltee_trust_control__DOT__check__21__condition 
        = (vlSelfRef.tb_cxltee_trust_control__DOT__authorized_session_id 
           == vlSelfRef.tb_cxltee_trust_control__DOT__current_session_id);
    if (VL_UNLIKELY((1U & (~ (IData)(__Vtask_tb_cxltee_trust_control__DOT__check__21__condition))))) {
        VL_WRITEF_NX("[%0t] %%Error: tb_cxltee_trust_control.sv:36: Assertion failed in %Ntb_cxltee_trust_control.check: FAIL: %@\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name(),
                     -1,&(__Vtask_tb_cxltee_trust_control__DOT__check__21__name));
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 36, "");
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cxltee_trust_control.sv:36: Assertion failed in %Ntb_cxltee_trust_control.check\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name());
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 36, "");
    }
    VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxltee_trust_control__DOT__check__21__name));
    __Vtask_tb_cxltee_trust_control__DOT__install_key__22__seed = 0xa1000000U;
    __Vtask_tb_cxltee_trust_control__DOT__install_key__22__direction = 0U;
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__23__d 
        = __Vtask_tb_cxltee_trust_control__DOT__install_key__22__seed;
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__23__a = 0x200U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         45);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__23__a;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__23__d;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         46);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 0U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__23__d 
        = ((IData)(1U) + __Vtask_tb_cxltee_trust_control__DOT__install_key__22__seed);
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__23__a = 0x204U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         45);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__23__a;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__23__d;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         46);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 0U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__23__d 
        = ((IData)(2U) + __Vtask_tb_cxltee_trust_control__DOT__install_key__22__seed);
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__23__a = 0x208U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         45);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__23__a;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__23__d;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         46);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 0U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__23__d 
        = ((IData)(3U) + __Vtask_tb_cxltee_trust_control__DOT__install_key__22__seed);
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__23__a = 0x20cU;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         45);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__23__a;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__23__d;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         46);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 0U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__23__d 
        = ((IData)(4U) + __Vtask_tb_cxltee_trust_control__DOT__install_key__22__seed);
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__23__a = 0x210U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         45);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__23__a;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__23__d;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         46);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 0U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__23__d 
        = ((IData)(5U) + __Vtask_tb_cxltee_trust_control__DOT__install_key__22__seed);
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__23__a = 0x214U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         45);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__23__a;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__23__d;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         46);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 0U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__23__d 
        = ((IData)(6U) + __Vtask_tb_cxltee_trust_control__DOT__install_key__22__seed);
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__23__a = 0x218U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         45);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__23__a;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__23__d;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         46);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 0U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__23__d 
        = ((IData)(7U) + __Vtask_tb_cxltee_trust_control__DOT__install_key__22__seed);
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__23__a = 0x21cU;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         45);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__23__a;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__23__d;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         46);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 0U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__24__d 
        = (1U | ((IData)(__Vtask_tb_cxltee_trust_control__DOT__install_key__22__direction) 
                 << 1U));
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__24__a = 0x220U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         45);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__24__a;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__24__d;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         46);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 0U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    __Vtask_tb_cxltee_trust_control__DOT__install_key__25__seed = 0xb2000000U;
    __Vtask_tb_cxltee_trust_control__DOT__install_key__25__direction = 1U;
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__26__d 
        = __Vtask_tb_cxltee_trust_control__DOT__install_key__25__seed;
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__26__a = 0x200U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         45);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__26__a;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__26__d;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         46);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 0U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__26__d 
        = ((IData)(1U) + __Vtask_tb_cxltee_trust_control__DOT__install_key__25__seed);
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__26__a = 0x204U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         45);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__26__a;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__26__d;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         46);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 0U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__26__d 
        = ((IData)(2U) + __Vtask_tb_cxltee_trust_control__DOT__install_key__25__seed);
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__26__a = 0x208U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         45);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__26__a;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__26__d;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         46);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 0U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__26__d 
        = ((IData)(3U) + __Vtask_tb_cxltee_trust_control__DOT__install_key__25__seed);
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__26__a = 0x20cU;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         45);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__26__a;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__26__d;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         46);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 0U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__26__d 
        = ((IData)(4U) + __Vtask_tb_cxltee_trust_control__DOT__install_key__25__seed);
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__26__a = 0x210U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         45);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__26__a;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__26__d;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         46);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 0U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__26__d 
        = ((IData)(5U) + __Vtask_tb_cxltee_trust_control__DOT__install_key__25__seed);
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__26__a = 0x214U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         45);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__26__a;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__26__d;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         46);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 0U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__26__d 
        = ((IData)(6U) + __Vtask_tb_cxltee_trust_control__DOT__install_key__25__seed);
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__26__a = 0x218U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         45);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__26__a;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__26__d;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         46);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 0U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__26__d 
        = ((IData)(7U) + __Vtask_tb_cxltee_trust_control__DOT__install_key__25__seed);
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__26__a = 0x21cU;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         45);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__26__a;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__26__d;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         46);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 0U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__27__d 
        = (1U | ((IData)(__Vtask_tb_cxltee_trust_control__DOT__install_key__25__direction) 
                 << 1U));
    __Vtask_tb_cxltee_trust_control__DOT__trust_write__27__a = 0x220U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         45);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_addr 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__27__a;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wdata 
        = __Vtask_tb_cxltee_trust_control__DOT__trust_write__27__d;
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 1U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         46);
    vlSelfRef.tb_cxltee_trust_control__DOT__trust_wr_en = 0U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         47);
    vlSelfRef.tb_cxltee_trust_control__DOT__session_ready = 1U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         101);
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         101);
    __Vtask_tb_cxltee_trust_control__DOT__check__28__name = 
        std::string{"both keys and session readiness enter RUN"};
    __Vtask_tb_cxltee_trust_control__DOT__check__28__condition 
        = (((4U == (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__policy_state)) 
            & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__bulk_data_enable)) 
           & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__keys_ready));
    if (VL_UNLIKELY((1U & (~ (IData)(__Vtask_tb_cxltee_trust_control__DOT__check__28__condition))))) {
        VL_WRITEF_NX("[%0t] %%Error: tb_cxltee_trust_control.sv:36: Assertion failed in %Ntb_cxltee_trust_control.check: FAIL: %@\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name(),
                     -1,&(__Vtask_tb_cxltee_trust_control__DOT__check__28__name));
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 36, "");
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cxltee_trust_control.sv:36: Assertion failed in %Ntb_cxltee_trust_control.check\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name());
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 36, "");
    }
    VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxltee_trust_control__DOT__check__28__name));
    vlSelfRef.tb_cxltee_trust_control__DOT__req_valid = 1U;
    co_await vlSelfRef.__VdlySched.delay(0x3e8ULL, 
                                         nullptr, "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                         105);
    __Vtask_tb_cxltee_trust_control__DOT__check__29__name = 
        std::string{"RUN grants the configured source and range"};
    __Vtask_tb_cxltee_trust_control__DOT__check__29__condition 
        = ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__request_grant) 
           & (~ (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__request_deny)));
    if (VL_UNLIKELY((1U & (~ (IData)(__Vtask_tb_cxltee_trust_control__DOT__check__29__condition))))) {
        VL_WRITEF_NX("[%0t] %%Error: tb_cxltee_trust_control.sv:36: Assertion failed in %Ntb_cxltee_trust_control.check: FAIL: %@\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name(),
                     -1,&(__Vtask_tb_cxltee_trust_control__DOT__check__29__name));
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 36, "");
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cxltee_trust_control.sv:36: Assertion failed in %Ntb_cxltee_trust_control.check\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name());
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 36, "");
    }
    VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxltee_trust_control__DOT__check__29__name));
    vlSelfRef.tb_cxltee_trust_control__DOT__req_source = 3U;
    co_await vlSelfRef.__VdlySched.delay(0x3e8ULL, 
                                         nullptr, "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                         108);
    __Vtask_tb_cxltee_trust_control__DOT__check__30__name = 
        std::string{"wrong source remains denied in RUN"};
    __Vtask_tb_cxltee_trust_control__DOT__check__30__condition 
        = ((~ (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__request_grant)) 
           & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__request_deny));
    if (VL_UNLIKELY((1U & (~ (IData)(__Vtask_tb_cxltee_trust_control__DOT__check__30__condition))))) {
        VL_WRITEF_NX("[%0t] %%Error: tb_cxltee_trust_control.sv:36: Assertion failed in %Ntb_cxltee_trust_control.check: FAIL: %@\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name(),
                     -1,&(__Vtask_tb_cxltee_trust_control__DOT__check__30__name));
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 36, "");
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cxltee_trust_control.sv:36: Assertion failed in %Ntb_cxltee_trust_control.check\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name());
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 36, "");
    }
    VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxltee_trust_control__DOT__check__30__name));
    vlSelfRef.tb_cxltee_trust_control__DOT__req_source = 2U;
    vlSelfRef.tb_cxltee_trust_control__DOT__req_address = 0x1ff0ULL;
    vlSelfRef.tb_cxltee_trust_control__DOT__req_length_bytes = 0x20U;
    co_await vlSelfRef.__VdlySched.delay(0x3e8ULL, 
                                         nullptr, "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                         111);
    __Vtask_tb_cxltee_trust_control__DOT__check__31__name = 
        std::string{"cross-boundary request remains denied in RUN"};
    __Vtask_tb_cxltee_trust_control__DOT__check__31__condition 
        = ((~ (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__request_grant)) 
           & (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__request_deny));
    if (VL_UNLIKELY((1U & (~ (IData)(__Vtask_tb_cxltee_trust_control__DOT__check__31__condition))))) {
        VL_WRITEF_NX("[%0t] %%Error: tb_cxltee_trust_control.sv:36: Assertion failed in %Ntb_cxltee_trust_control.check: FAIL: %@\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name(),
                     -1,&(__Vtask_tb_cxltee_trust_control__DOT__check__31__name));
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 36, "");
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cxltee_trust_control.sv:36: Assertion failed in %Ntb_cxltee_trust_control.check\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name());
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 36, "");
    }
    VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxltee_trust_control__DOT__check__31__name));
    vlSelfRef.tb_cxltee_trust_control__DOT__req_valid = 0U;
    vlSelfRef.tb_cxltee_trust_control__DOT__crypto_direction = 0U;
    co_await vlSelfRef.__VdlySched.delay(0x3e8ULL, 
                                         nullptr, "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                         116);
    __Vtask_tb_cxltee_trust_control__DOT__check__32__name = 
        std::string{"TX key is visible only on dedicated crypto output"};
    __Vtask_tb_cxltee_trust_control__DOT__check__32__condition 
        = ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__active_key_valid) 
           & (0xa1000000U == vlSelfRef.tb_cxltee_trust_control__DOT__active_key_to_crypto[0U]));
    if (VL_UNLIKELY((1U & (~ (IData)(__Vtask_tb_cxltee_trust_control__DOT__check__32__condition))))) {
        VL_WRITEF_NX("[%0t] %%Error: tb_cxltee_trust_control.sv:36: Assertion failed in %Ntb_cxltee_trust_control.check: FAIL: %@\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name(),
                     -1,&(__Vtask_tb_cxltee_trust_control__DOT__check__32__name));
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 36, "");
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cxltee_trust_control.sv:36: Assertion failed in %Ntb_cxltee_trust_control.check\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name());
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 36, "");
    }
    VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxltee_trust_control__DOT__check__32__name));
    vlSelfRef.tb_cxltee_trust_control__DOT__crypto_direction = 1U;
    co_await vlSelfRef.__VdlySched.delay(0x3e8ULL, 
                                         nullptr, "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                         119);
    __Vtask_tb_cxltee_trust_control__DOT__check__33__name = 
        std::string{"RX key is direction-isolated on crypto output"};
    __Vtask_tb_cxltee_trust_control__DOT__check__33__condition 
        = ((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__active_key_valid) 
           & (0xb2000000U == vlSelfRef.tb_cxltee_trust_control__DOT__active_key_to_crypto[0U]));
    if (VL_UNLIKELY((1U & (~ (IData)(__Vtask_tb_cxltee_trust_control__DOT__check__33__condition))))) {
        VL_WRITEF_NX("[%0t] %%Error: tb_cxltee_trust_control.sv:36: Assertion failed in %Ntb_cxltee_trust_control.check: FAIL: %@\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name(),
                     -1,&(__Vtask_tb_cxltee_trust_control__DOT__check__33__name));
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 36, "");
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cxltee_trust_control.sv:36: Assertion failed in %Ntb_cxltee_trust_control.check\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name());
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 36, "");
    }
    VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxltee_trust_control__DOT__check__33__name));
    vlSelfRef.tb_cxltee_trust_control__DOT__session_revoke = 1U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         124);
    vlSelfRef.tb_cxltee_trust_control__DOT__session_revoke = 0U;
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         125);
    co_await vlSelfRef.__VtrigSched_h7605322c__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_trust_control.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 
                                                         125);
    __Vtask_tb_cxltee_trust_control__DOT__check__34__name = 
        std::string{"revoke removes admission, authorization, and keys"};
    __Vtask_tb_cxltee_trust_control__DOT__check__34__condition 
        = ((((~ (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__bulk_data_enable)) 
             & (~ (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__keys_ready))) 
            & (~ (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__active_key_valid))) 
           & (0ULL == vlSelfRef.tb_cxltee_trust_control__DOT__authorized_session_id));
    if (VL_UNLIKELY((1U & (~ (IData)(__Vtask_tb_cxltee_trust_control__DOT__check__34__condition))))) {
        VL_WRITEF_NX("[%0t] %%Error: tb_cxltee_trust_control.sv:36: Assertion failed in %Ntb_cxltee_trust_control.check: FAIL: %@\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name(),
                     -1,&(__Vtask_tb_cxltee_trust_control__DOT__check__34__name));
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 36, "");
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cxltee_trust_control.sv:36: Assertion failed in %Ntb_cxltee_trust_control.check\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name());
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 36, "");
    }
    VL_WRITEF_NX("PASS: %@\nALL cxltee_trust_control TESTS PASSED\n",0,
                 -1,&(__Vtask_tb_cxltee_trust_control__DOT__check__34__name));
    VL_FINISH_MT("hardware_test_design/common/rv64/tb/tb_cxltee_trust_control.sv", 131, "");
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_cxltee_trust_control___024root___dump_triggers__act(Vtb_cxltee_trust_control___024root* vlSelf);
#endif  // VL_DEBUG

void Vtb_cxltee_trust_control___024root___eval_triggers__act(Vtb_cxltee_trust_control___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_trust_control__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_trust_control___024root___eval_triggers__act\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__VactTriggered.set(0U, (((IData)(vlSelfRef.tb_cxltee_trust_control__DOT__clk) 
                                        & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_cxltee_trust_control__DOT__clk__0))) 
                                       | ((~ (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__rst_n)) 
                                          & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_cxltee_trust_control__DOT__rst_n__0))));
    vlSelfRef.__VactTriggered.set(1U, vlSelfRef.__VdlySched.awaitingCurrentTime());
    vlSelfRef.__VactTriggered.set(2U, ((~ (IData)(vlSelfRef.tb_cxltee_trust_control__DOT__clk)) 
                                       & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_cxltee_trust_control__DOT__clk__0)));
    vlSelfRef.__Vtrigprevexpr___TOP__tb_cxltee_trust_control__DOT__clk__0 
        = vlSelfRef.tb_cxltee_trust_control__DOT__clk;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_cxltee_trust_control__DOT__rst_n__0 
        = vlSelfRef.tb_cxltee_trust_control__DOT__rst_n;
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vtb_cxltee_trust_control___024root___dump_triggers__act(vlSelf);
    }
#endif
}
