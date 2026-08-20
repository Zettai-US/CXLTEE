// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_cxltee_cc_fabric_kdf.h for the primary calling header

#include "Vtb_cxltee_cc_fabric_kdf__pch.h"
#include "Vtb_cxltee_cc_fabric_kdf__Syms.h"
#include "Vtb_cxltee_cc_fabric_kdf___024root.h"

extern const VlWide<8>/*255:0*/ Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0;
extern const VlWide<8>/*255:0*/ Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h07725354_0;
extern const VlWide<8>/*255:0*/ Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h4a8d71c8_0;
extern const VlWide<8>/*255:0*/ Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h68d3e6b5_0;
extern const VlWide<8>/*255:0*/ Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h69fc937d_0;
extern const VlWide<8>/*255:0*/ Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h7ca40117_0;

VL_INLINE_OPT VlCoroutine Vtb_cxltee_cc_fabric_kdf___024root___eval_initial__TOP__Vtiming__0(Vtb_cxltee_cc_fabric_kdf___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_cc_fabric_kdf__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_cc_fabric_kdf___024root___eval_initial__TOP__Vtiming__0\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Init
    CData/*0:0*/ __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__0__condition;
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__0__condition = 0;
    std::string __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__0__name;
    CData/*0:0*/ __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__2__condition;
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__2__condition = 0;
    std::string __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__2__name;
    CData/*0:0*/ __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__3__condition;
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__3__condition = 0;
    std::string __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__3__name;
    CData/*0:0*/ __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__5__condition;
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__5__condition = 0;
    std::string __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__5__name;
    IData/*31:0*/ __Vtask_tb_cxltee_cc_fabric_kdf__DOT__wait_done__7__cycles;
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__wait_done__7__cycles = 0;
    CData/*0:0*/ __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__8__condition;
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__8__condition = 0;
    std::string __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__8__name;
    CData/*0:0*/ __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__9__condition;
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__9__condition = 0;
    std::string __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__9__name;
    VlWide<8>/*255:0*/ __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__11__expected_h2d;
    VL_ZERO_W(256, __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__11__expected_h2d);
    VlWide<8>/*255:0*/ __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__11__expected_d2h;
    VL_ZERO_W(256, __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__11__expected_d2h);
    IData/*31:0*/ __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__11__installs;
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__11__installs = 0;
    IData/*31:0*/ __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__11__cycles;
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__11__cycles = 0;
    CData/*0:0*/ __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__12__condition;
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__12__condition = 0;
    std::string __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__12__name;
    CData/*0:0*/ __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__13__condition;
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__13__condition = 0;
    std::string __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__13__name;
    CData/*0:0*/ __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__14__condition;
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__14__condition = 0;
    std::string __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__14__name;
    CData/*0:0*/ __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__15__condition;
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__15__condition = 0;
    std::string __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__15__name;
    CData/*0:0*/ __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__16__condition;
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__16__condition = 0;
    std::string __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__16__name;
    CData/*0:0*/ __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__17__condition;
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__17__condition = 0;
    std::string __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__17__name;
    VlWide<8>/*255:0*/ __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__19__expected_h2d;
    VL_ZERO_W(256, __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__19__expected_h2d);
    VlWide<8>/*255:0*/ __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__19__expected_d2h;
    VL_ZERO_W(256, __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__19__expected_d2h);
    IData/*31:0*/ __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__19__installs;
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__19__installs = 0;
    IData/*31:0*/ __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__19__cycles;
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__19__cycles = 0;
    CData/*0:0*/ __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__20__condition;
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__20__condition = 0;
    std::string __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__20__name;
    CData/*0:0*/ __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__21__condition;
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__21__condition = 0;
    std::string __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__21__name;
    CData/*0:0*/ __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__22__condition;
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__22__condition = 0;
    std::string __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__22__name;
    CData/*0:0*/ __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__23__condition;
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__23__condition = 0;
    std::string __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__23__name;
    CData/*0:0*/ __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__24__condition;
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__24__condition = 0;
    std::string __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__24__name;
    CData/*0:0*/ __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__25__condition;
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__25__condition = 0;
    std::string __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__25__name;
    CData/*0:0*/ __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__26__condition;
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__26__condition = 0;
    std::string __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__26__name;
    CData/*0:0*/ __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__28__condition;
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__28__condition = 0;
    std::string __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__28__name;
    // Body
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__seed_valid = 0U;
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__derive_valid = 0U;
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__operation_authorized = 0U;
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__clear_error = 0U;
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__security_zeroize = 0U;
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__export_master_key[0U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[0U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__export_master_key[1U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[1U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__export_master_key[2U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[2U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__export_master_key[3U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[3U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__export_master_key[4U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[4U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__export_master_key[5U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[5U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__export_master_key[6U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[6U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__export_master_key[7U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[7U];
    co_await vlSelfRef.__VtrigSched_h48cc3282__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_cc_fabric_kdf.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 
                                                         108);
    co_await vlSelfRef.__VtrigSched_h48cc3282__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_cc_fabric_kdf.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 
                                                         108);
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__rst_n = 1U;
    co_await vlSelfRef.__VdlySched.delay(0x3e8ULL, 
                                         nullptr, "hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 
                                         110);
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__0__name = 
        std::string{"reset contains no key schedule state"};
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__0__condition 
        = ((((~ (IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__seeded)) 
             & (~ (IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__busy))) 
            & (~ (IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__operation_error))) 
           & (0U == vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__generation));
    if (VL_UNLIKELY((1U & (~ (IData)(__Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__0__condition))))) {
        VL_WRITEF_NX("[%0t] %%Error: tb_cxltee_cc_fabric_kdf.sv:43: Assertion failed in %Ntb_cxltee_cc_fabric_kdf.check: FAIL: %@\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name(),
                     -1,&(__Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__0__name));
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 43, "");
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cxltee_cc_fabric_kdf.sv:44: Assertion failed in %Ntb_cxltee_cc_fabric_kdf.check\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name());
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 44, "");
    }
    VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__0__name));
    co_await vlSelfRef.__VtrigSched_h48cc3282__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_cc_fabric_kdf.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 
                                                         58);
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__derive_valid = 1U;
    co_await vlSelfRef.__VtrigSched_h48cc3282__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_cc_fabric_kdf.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 
                                                         60);
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__derive_valid = 0U;
    co_await vlSelfRef.__VdlySched.delay(0x3e8ULL, 
                                         nullptr, "hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 
                                         115);
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__2__name = 
        std::string{"derive before seed fails closed"};
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__2__condition 
        = ((IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__operation_error) 
           & (~ (IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__derive_accepted)));
    if (VL_UNLIKELY((1U & (~ (IData)(__Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__2__condition))))) {
        VL_WRITEF_NX("[%0t] %%Error: tb_cxltee_cc_fabric_kdf.sv:43: Assertion failed in %Ntb_cxltee_cc_fabric_kdf.check: FAIL: %@\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name(),
                     -1,&(__Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__2__name));
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 43, "");
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cxltee_cc_fabric_kdf.sv:44: Assertion failed in %Ntb_cxltee_cc_fabric_kdf.check\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name());
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 44, "");
    }
    VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__2__name));
    co_await vlSelfRef.__VtrigSched_h48cc3282__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_cc_fabric_kdf.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 
                                                         118);
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__clear_error = 1U;
    co_await vlSelfRef.__VtrigSched_h48cc3282__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_cc_fabric_kdf.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 
                                                         119);
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__clear_error = 0U;
    co_await vlSelfRef.__VdlySched.delay(0x3e8ULL, 
                                         nullptr, "hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 
                                         120);
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__3__name = 
        std::string{"software can clear a reported command error"};
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__3__condition 
        = (1U & (~ (IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__operation_error)));
    if (VL_UNLIKELY((1U & (~ (IData)(__Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__3__condition))))) {
        VL_WRITEF_NX("[%0t] %%Error: tb_cxltee_cc_fabric_kdf.sv:43: Assertion failed in %Ntb_cxltee_cc_fabric_kdf.check: FAIL: %@\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name(),
                     -1,&(__Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__3__name));
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 43, "");
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cxltee_cc_fabric_kdf.sv:44: Assertion failed in %Ntb_cxltee_cc_fabric_kdf.check\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name());
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 44, "");
    }
    VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__3__name));
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__export_master_key[0U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h07725354_0[0U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__export_master_key[1U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h07725354_0[1U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__export_master_key[2U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h07725354_0[2U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__export_master_key[3U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h07725354_0[3U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__export_master_key[4U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h07725354_0[4U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__export_master_key[5U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h07725354_0[5U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__export_master_key[6U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h07725354_0[6U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__export_master_key[7U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h07725354_0[7U];
    co_await vlSelfRef.__VtrigSched_h48cc3282__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_cc_fabric_kdf.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 
                                                         50);
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__seed_valid = 1U;
    co_await vlSelfRef.__VtrigSched_h48cc3282__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_cc_fabric_kdf.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 
                                                         52);
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__seed_valid = 0U;
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__export_master_key[0U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[0U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__export_master_key[1U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[1U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__export_master_key[2U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[2U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__export_master_key[3U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[3U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__export_master_key[4U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[4U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__export_master_key[5U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[5U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__export_master_key[6U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[6U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__export_master_key[7U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[7U];
    co_await vlSelfRef.__VdlySched.delay(0x3e8ULL, 
                                         nullptr, "hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 
                                         124);
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__5__name = 
        std::string{"unauthorized master-secret handoff is rejected"};
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__5__condition 
        = (((IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__operation_error) 
            & (~ (IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__seeded))) 
           & (~ (IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__seed_accepted)));
    if (VL_UNLIKELY((1U & (~ (IData)(__Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__5__condition))))) {
        VL_WRITEF_NX("[%0t] %%Error: tb_cxltee_cc_fabric_kdf.sv:43: Assertion failed in %Ntb_cxltee_cc_fabric_kdf.check: FAIL: %@\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name(),
                     -1,&(__Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__5__name));
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 43, "");
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cxltee_cc_fabric_kdf.sv:44: Assertion failed in %Ntb_cxltee_cc_fabric_kdf.check\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name());
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 44, "");
    }
    VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__5__name));
    co_await vlSelfRef.__VtrigSched_h48cc3282__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_cc_fabric_kdf.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 
                                                         127);
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__clear_error = 1U;
    co_await vlSelfRef.__VtrigSched_h48cc3282__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_cc_fabric_kdf.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 
                                                         128);
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__clear_error = 0U;
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__operation_authorized = 1U;
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__export_master_key[0U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h07725354_0[0U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__export_master_key[1U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h07725354_0[1U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__export_master_key[2U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h07725354_0[2U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__export_master_key[3U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h07725354_0[3U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__export_master_key[4U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h07725354_0[4U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__export_master_key[5U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h07725354_0[5U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__export_master_key[6U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h07725354_0[6U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__export_master_key[7U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h07725354_0[7U];
    co_await vlSelfRef.__VtrigSched_h48cc3282__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_cc_fabric_kdf.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 
                                                         50);
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__seed_valid = 1U;
    co_await vlSelfRef.__VtrigSched_h48cc3282__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_cc_fabric_kdf.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 
                                                         52);
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__seed_valid = 0U;
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__export_master_key[0U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[0U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__export_master_key[1U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[1U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__export_master_key[2U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[2U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__export_master_key[3U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[3U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__export_master_key[4U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[4U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__export_master_key[5U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[5U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__export_master_key[6U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[6U];
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__export_master_key[7U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[7U];
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__wait_done__7__cycles = 0U;
    while (((~ (IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__done)) 
            & VL_GTS_III(32, 0x7d0U, __Vtask_tb_cxltee_cc_fabric_kdf__DOT__wait_done__7__cycles))) {
        co_await vlSelfRef.__VtrigSched_h48cc3282__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_cxltee_cc_fabric_kdf.clk)", 
                                                             "hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 
                                                             67);
        __Vtask_tb_cxltee_cc_fabric_kdf__DOT__wait_done__7__cycles 
            = ((IData)(1U) + __Vtask_tb_cxltee_cc_fabric_kdf__DOT__wait_done__7__cycles);
    }
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__8__name = 
        std::string{"operation completes within a bounded latency"};
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__8__condition 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__done;
    if (VL_UNLIKELY((1U & (~ (IData)(__Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__8__condition))))) {
        VL_WRITEF_NX("[%0t] %%Error: tb_cxltee_cc_fabric_kdf.sv:43: Assertion failed in %Ntb_cxltee_cc_fabric_kdf.check: FAIL: %@\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name(),
                     -1,&(__Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__8__name));
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 43, "");
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cxltee_cc_fabric_kdf.sv:44: Assertion failed in %Ntb_cxltee_cc_fabric_kdf.check\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name());
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 44, "");
    }
    VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__8__name));
    co_await vlSelfRef.__VdlySched.delay(0x3e8ULL, 
                                         nullptr, "hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 
                                         134);
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__9__name = 
        std::string{"authorized seed derives seed_0 without exposing it"};
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__9__condition 
        = ((((IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__seeded) 
             & (IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__seed_accepted)) 
            & (0U == vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__generation)) 
           & (~ (IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__operation_error)));
    if (VL_UNLIKELY((1U & (~ (IData)(__Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__9__condition))))) {
        VL_WRITEF_NX("[%0t] %%Error: tb_cxltee_cc_fabric_kdf.sv:43: Assertion failed in %Ntb_cxltee_cc_fabric_kdf.check: FAIL: %@\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name(),
                     -1,&(__Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__9__name));
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 43, "");
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cxltee_cc_fabric_kdf.sv:44: Assertion failed in %Ntb_cxltee_cc_fabric_kdf.check\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name());
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 44, "");
    }
    VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__9__name));
    co_await vlSelfRef.__VtrigSched_h48cc3282__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_cc_fabric_kdf.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 
                                                         58);
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__derive_valid = 1U;
    co_await vlSelfRef.__VtrigSched_h48cc3282__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_cc_fabric_kdf.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 
                                                         60);
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__derive_valid = 0U;
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__11__expected_d2h[0U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h4a8d71c8_0[0U];
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__11__expected_d2h[1U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h4a8d71c8_0[1U];
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__11__expected_d2h[2U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h4a8d71c8_0[2U];
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__11__expected_d2h[3U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h4a8d71c8_0[3U];
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__11__expected_d2h[4U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h4a8d71c8_0[4U];
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__11__expected_d2h[5U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h4a8d71c8_0[5U];
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__11__expected_d2h[6U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h4a8d71c8_0[6U];
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__11__expected_d2h[7U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h4a8d71c8_0[7U];
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__11__expected_h2d[0U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h68d3e6b5_0[0U];
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__11__expected_h2d[1U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h68d3e6b5_0[1U];
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__11__expected_h2d[2U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h68d3e6b5_0[2U];
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__11__expected_h2d[3U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h68d3e6b5_0[3U];
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__11__expected_h2d[4U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h68d3e6b5_0[4U];
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__11__expected_h2d[5U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h68d3e6b5_0[5U];
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__11__expected_h2d[6U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h68d3e6b5_0[6U];
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__11__expected_h2d[7U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h68d3e6b5_0[7U];
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__11__installs = 0U;
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__11__cycles = 0U;
    while (((~ (IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__done)) 
            & VL_GTS_III(32, 0x7d0U, __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__11__cycles))) {
        co_await vlSelfRef.__VtrigSched_h48cc3282__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_cxltee_cc_fabric_kdf.clk)", 
                                                             "hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 
                                                             80);
        if (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_valid) {
            if (VL_UNLIKELY((0U == __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__11__installs))) {
                __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__12__name = 
                    std::string{"H2D key is exact and targets TX"};
                __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__12__condition 
                    = ((~ (IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_direction)) 
                       & (0U == ((((((((vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[0U] 
                                        ^ __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__11__expected_h2d[0U]) 
                                       | (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[1U] 
                                          ^ __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__11__expected_h2d[1U])) 
                                      | (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[2U] 
                                         ^ __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__11__expected_h2d[2U])) 
                                     | (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[3U] 
                                        ^ __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__11__expected_h2d[3U])) 
                                    | (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[4U] 
                                       ^ __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__11__expected_h2d[4U])) 
                                   | (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[5U] 
                                      ^ __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__11__expected_h2d[5U])) 
                                  | (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[6U] 
                                     ^ __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__11__expected_h2d[6U])) 
                                 | (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[7U] 
                                    ^ __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__11__expected_h2d[7U]))));
                if (VL_UNLIKELY((1U & (~ (IData)(__Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__12__condition))))) {
                    VL_WRITEF_NX("[%0t] %%Error: tb_cxltee_cc_fabric_kdf.sv:43: Assertion failed in %Ntb_cxltee_cc_fabric_kdf.check: FAIL: %@\n",0,
                                 64,VL_TIME_UNITED_Q(1000),
                                 -9,vlSymsp->name(),
                                 -1,&(__Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__12__name));
                    VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 43, "");
                    VL_WRITEF_NX("[%0t] %%Fatal: tb_cxltee_cc_fabric_kdf.sv:44: Assertion failed in %Ntb_cxltee_cc_fabric_kdf.check\n",0,
                                 64,VL_TIME_UNITED_Q(1000),
                                 -9,vlSymsp->name());
                    VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 44, "");
                }
                VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__12__name));
            } else if ((1U == __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__11__installs)) {
                __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__13__name = 
                    std::string{"D2H key is exact and targets RX"};
                __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__13__condition 
                    = ((IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_direction) 
                       & (0U == ((((((((vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[0U] 
                                        ^ __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__11__expected_d2h[0U]) 
                                       | (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[1U] 
                                          ^ __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__11__expected_d2h[1U])) 
                                      | (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[2U] 
                                         ^ __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__11__expected_d2h[2U])) 
                                     | (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[3U] 
                                        ^ __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__11__expected_d2h[3U])) 
                                    | (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[4U] 
                                       ^ __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__11__expected_d2h[4U])) 
                                   | (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[5U] 
                                      ^ __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__11__expected_d2h[5U])) 
                                  | (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[6U] 
                                     ^ __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__11__expected_d2h[6U])) 
                                 | (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[7U] 
                                    ^ __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__11__expected_d2h[7U]))));
                if (VL_UNLIKELY((1U & (~ (IData)(__Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__13__condition))))) {
                    VL_WRITEF_NX("[%0t] %%Error: tb_cxltee_cc_fabric_kdf.sv:43: Assertion failed in %Ntb_cxltee_cc_fabric_kdf.check: FAIL: %@\n",0,
                                 64,VL_TIME_UNITED_Q(1000),
                                 -9,vlSymsp->name(),
                                 -1,&(__Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__13__name));
                    VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 43, "");
                    VL_WRITEF_NX("[%0t] %%Fatal: tb_cxltee_cc_fabric_kdf.sv:44: Assertion failed in %Ntb_cxltee_cc_fabric_kdf.check\n",0,
                                 64,VL_TIME_UNITED_Q(1000),
                                 -9,vlSymsp->name());
                    VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 44, "");
                }
                VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__13__name));
            } else {
                __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__14__name = 
                    std::string{"only two keys are installed per generation"};
                __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__14__condition = 0U;
                if (VL_UNLIKELY((1U & (~ (IData)(__Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__14__condition))))) {
                    VL_WRITEF_NX("[%0t] %%Error: tb_cxltee_cc_fabric_kdf.sv:43: Assertion failed in %Ntb_cxltee_cc_fabric_kdf.check: FAIL: %@\n",0,
                                 64,VL_TIME_UNITED_Q(1000),
                                 -9,vlSymsp->name(),
                                 -1,&(__Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__14__name));
                    VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 43, "");
                    VL_WRITEF_NX("[%0t] %%Fatal: tb_cxltee_cc_fabric_kdf.sv:44: Assertion failed in %Ntb_cxltee_cc_fabric_kdf.check\n",0,
                                 64,VL_TIME_UNITED_Q(1000),
                                 -9,vlSymsp->name());
                    VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 44, "");
                }
                VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__14__name));
            }
            __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__11__installs 
                = ((IData)(1U) + __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__11__installs);
        }
        __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__11__cycles 
            = ((IData)(1U) + __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__11__cycles);
    }
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__15__name = 
        std::string{"derive completes within a bounded latency"};
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__15__condition 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__done;
    if (VL_UNLIKELY((1U & (~ (IData)(__Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__15__condition))))) {
        VL_WRITEF_NX("[%0t] %%Error: tb_cxltee_cc_fabric_kdf.sv:43: Assertion failed in %Ntb_cxltee_cc_fabric_kdf.check: FAIL: %@\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name(),
                     -1,&(__Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__15__name));
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 43, "");
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cxltee_cc_fabric_kdf.sv:44: Assertion failed in %Ntb_cxltee_cc_fabric_kdf.check\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name());
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 44, "");
    }
    VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__15__name));
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__16__name = 
        std::string{"derive installs exactly one directional key pair"};
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__16__condition 
        = (2U == __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__11__installs);
    if (VL_UNLIKELY((1U & (~ (IData)(__Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__16__condition))))) {
        VL_WRITEF_NX("[%0t] %%Error: tb_cxltee_cc_fabric_kdf.sv:43: Assertion failed in %Ntb_cxltee_cc_fabric_kdf.check: FAIL: %@\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name(),
                     -1,&(__Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__16__name));
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 43, "");
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cxltee_cc_fabric_kdf.sv:44: Assertion failed in %Ntb_cxltee_cc_fabric_kdf.check\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name());
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 44, "");
    }
    VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__16__name));
    co_await vlSelfRef.__VdlySched.delay(0x3e8ULL, 
                                         nullptr, "hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 
                                         141);
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__17__name = 
        std::string{"first exact key pair advances generation to one"};
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__17__condition 
        = (((IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__derive_accepted) 
            & (1U == vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__generation)) 
           & (~ (IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__operation_error)));
    if (VL_UNLIKELY((1U & (~ (IData)(__Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__17__condition))))) {
        VL_WRITEF_NX("[%0t] %%Error: tb_cxltee_cc_fabric_kdf.sv:43: Assertion failed in %Ntb_cxltee_cc_fabric_kdf.check: FAIL: %@\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name(),
                     -1,&(__Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__17__name));
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 43, "");
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cxltee_cc_fabric_kdf.sv:44: Assertion failed in %Ntb_cxltee_cc_fabric_kdf.check\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name());
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 44, "");
    }
    VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__17__name));
    co_await vlSelfRef.__VtrigSched_h48cc3282__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_cc_fabric_kdf.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 
                                                         58);
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__derive_valid = 1U;
    co_await vlSelfRef.__VtrigSched_h48cc3282__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_cc_fabric_kdf.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 
                                                         60);
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__derive_valid = 0U;
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__19__expected_d2h[0U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h69fc937d_0[0U];
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__19__expected_d2h[1U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h69fc937d_0[1U];
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__19__expected_d2h[2U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h69fc937d_0[2U];
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__19__expected_d2h[3U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h69fc937d_0[3U];
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__19__expected_d2h[4U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h69fc937d_0[4U];
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__19__expected_d2h[5U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h69fc937d_0[5U];
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__19__expected_d2h[6U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h69fc937d_0[6U];
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__19__expected_d2h[7U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h69fc937d_0[7U];
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__19__expected_h2d[0U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h7ca40117_0[0U];
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__19__expected_h2d[1U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h7ca40117_0[1U];
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__19__expected_h2d[2U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h7ca40117_0[2U];
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__19__expected_h2d[3U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h7ca40117_0[3U];
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__19__expected_h2d[4U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h7ca40117_0[4U];
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__19__expected_h2d[5U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h7ca40117_0[5U];
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__19__expected_h2d[6U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h7ca40117_0[6U];
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__19__expected_h2d[7U] 
        = Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h7ca40117_0[7U];
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__19__installs = 0U;
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__19__cycles = 0U;
    while (((~ (IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__done)) 
            & VL_GTS_III(32, 0x7d0U, __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__19__cycles))) {
        co_await vlSelfRef.__VtrigSched_h48cc3282__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_cxltee_cc_fabric_kdf.clk)", 
                                                             "hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 
                                                             80);
        if (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_valid) {
            if (VL_UNLIKELY((0U == __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__19__installs))) {
                __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__20__name = 
                    std::string{"H2D key is exact and targets TX"};
                __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__20__condition 
                    = ((~ (IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_direction)) 
                       & (0U == ((((((((vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[0U] 
                                        ^ __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__19__expected_h2d[0U]) 
                                       | (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[1U] 
                                          ^ __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__19__expected_h2d[1U])) 
                                      | (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[2U] 
                                         ^ __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__19__expected_h2d[2U])) 
                                     | (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[3U] 
                                        ^ __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__19__expected_h2d[3U])) 
                                    | (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[4U] 
                                       ^ __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__19__expected_h2d[4U])) 
                                   | (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[5U] 
                                      ^ __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__19__expected_h2d[5U])) 
                                  | (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[6U] 
                                     ^ __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__19__expected_h2d[6U])) 
                                 | (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[7U] 
                                    ^ __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__19__expected_h2d[7U]))));
                if (VL_UNLIKELY((1U & (~ (IData)(__Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__20__condition))))) {
                    VL_WRITEF_NX("[%0t] %%Error: tb_cxltee_cc_fabric_kdf.sv:43: Assertion failed in %Ntb_cxltee_cc_fabric_kdf.check: FAIL: %@\n",0,
                                 64,VL_TIME_UNITED_Q(1000),
                                 -9,vlSymsp->name(),
                                 -1,&(__Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__20__name));
                    VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 43, "");
                    VL_WRITEF_NX("[%0t] %%Fatal: tb_cxltee_cc_fabric_kdf.sv:44: Assertion failed in %Ntb_cxltee_cc_fabric_kdf.check\n",0,
                                 64,VL_TIME_UNITED_Q(1000),
                                 -9,vlSymsp->name());
                    VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 44, "");
                }
                VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__20__name));
            } else if ((1U == __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__19__installs)) {
                __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__21__name = 
                    std::string{"D2H key is exact and targets RX"};
                __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__21__condition 
                    = ((IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_direction) 
                       & (0U == ((((((((vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[0U] 
                                        ^ __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__19__expected_d2h[0U]) 
                                       | (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[1U] 
                                          ^ __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__19__expected_d2h[1U])) 
                                      | (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[2U] 
                                         ^ __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__19__expected_d2h[2U])) 
                                     | (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[3U] 
                                        ^ __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__19__expected_d2h[3U])) 
                                    | (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[4U] 
                                       ^ __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__19__expected_d2h[4U])) 
                                   | (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[5U] 
                                      ^ __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__19__expected_d2h[5U])) 
                                  | (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[6U] 
                                     ^ __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__19__expected_d2h[6U])) 
                                 | (vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[7U] 
                                    ^ __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__19__expected_d2h[7U]))));
                if (VL_UNLIKELY((1U & (~ (IData)(__Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__21__condition))))) {
                    VL_WRITEF_NX("[%0t] %%Error: tb_cxltee_cc_fabric_kdf.sv:43: Assertion failed in %Ntb_cxltee_cc_fabric_kdf.check: FAIL: %@\n",0,
                                 64,VL_TIME_UNITED_Q(1000),
                                 -9,vlSymsp->name(),
                                 -1,&(__Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__21__name));
                    VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 43, "");
                    VL_WRITEF_NX("[%0t] %%Fatal: tb_cxltee_cc_fabric_kdf.sv:44: Assertion failed in %Ntb_cxltee_cc_fabric_kdf.check\n",0,
                                 64,VL_TIME_UNITED_Q(1000),
                                 -9,vlSymsp->name());
                    VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 44, "");
                }
                VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__21__name));
            } else {
                __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__22__name = 
                    std::string{"only two keys are installed per generation"};
                __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__22__condition = 0U;
                if (VL_UNLIKELY((1U & (~ (IData)(__Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__22__condition))))) {
                    VL_WRITEF_NX("[%0t] %%Error: tb_cxltee_cc_fabric_kdf.sv:43: Assertion failed in %Ntb_cxltee_cc_fabric_kdf.check: FAIL: %@\n",0,
                                 64,VL_TIME_UNITED_Q(1000),
                                 -9,vlSymsp->name(),
                                 -1,&(__Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__22__name));
                    VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 43, "");
                    VL_WRITEF_NX("[%0t] %%Fatal: tb_cxltee_cc_fabric_kdf.sv:44: Assertion failed in %Ntb_cxltee_cc_fabric_kdf.check\n",0,
                                 64,VL_TIME_UNITED_Q(1000),
                                 -9,vlSymsp->name());
                    VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 44, "");
                }
                VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__22__name));
            }
            __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__19__installs 
                = ((IData)(1U) + __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__19__installs);
        }
        __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__19__cycles 
            = ((IData)(1U) + __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__19__cycles);
    }
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__23__name = 
        std::string{"derive completes within a bounded latency"};
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__23__condition 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__done;
    if (VL_UNLIKELY((1U & (~ (IData)(__Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__23__condition))))) {
        VL_WRITEF_NX("[%0t] %%Error: tb_cxltee_cc_fabric_kdf.sv:43: Assertion failed in %Ntb_cxltee_cc_fabric_kdf.check: FAIL: %@\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name(),
                     -1,&(__Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__23__name));
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 43, "");
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cxltee_cc_fabric_kdf.sv:44: Assertion failed in %Ntb_cxltee_cc_fabric_kdf.check\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name());
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 44, "");
    }
    VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__23__name));
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__24__name = 
        std::string{"derive installs exactly one directional key pair"};
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__24__condition 
        = (2U == __Vtask_tb_cxltee_cc_fabric_kdf__DOT__expect_pair__19__installs);
    if (VL_UNLIKELY((1U & (~ (IData)(__Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__24__condition))))) {
        VL_WRITEF_NX("[%0t] %%Error: tb_cxltee_cc_fabric_kdf.sv:43: Assertion failed in %Ntb_cxltee_cc_fabric_kdf.check: FAIL: %@\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name(),
                     -1,&(__Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__24__name));
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 43, "");
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cxltee_cc_fabric_kdf.sv:44: Assertion failed in %Ntb_cxltee_cc_fabric_kdf.check\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name());
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 44, "");
    }
    VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__24__name));
    co_await vlSelfRef.__VdlySched.delay(0x3e8ULL, 
                                         nullptr, "hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 
                                         147);
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__25__name = 
        std::string{"second exact key pair advances the forward ratchet"};
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__25__condition 
        = (((IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__derive_accepted) 
            & (2U == vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__generation)) 
           & (~ (IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__operation_error)));
    if (VL_UNLIKELY((1U & (~ (IData)(__Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__25__condition))))) {
        VL_WRITEF_NX("[%0t] %%Error: tb_cxltee_cc_fabric_kdf.sv:43: Assertion failed in %Ntb_cxltee_cc_fabric_kdf.check: FAIL: %@\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name(),
                     -1,&(__Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__25__name));
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 43, "");
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cxltee_cc_fabric_kdf.sv:44: Assertion failed in %Ntb_cxltee_cc_fabric_kdf.check\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name());
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 44, "");
    }
    VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__25__name));
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__security_zeroize = 1U;
    co_await vlSelfRef.__VtrigSched_h48cc3282__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_cc_fabric_kdf.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 
                                                         152);
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__security_zeroize = 0U;
    co_await vlSelfRef.__VdlySched.delay(0x3e8ULL, 
                                         nullptr, "hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 
                                         154);
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__26__name = 
        std::string{"security zeroize erases seed, generation, and key handoff"};
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__26__condition 
        = ((((~ (IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__seeded)) 
             & (~ (IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__busy))) 
            & (0U == vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__generation)) 
           & (0U == ((((((((Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[0U] 
                            ^ vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[0U]) 
                           | (Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[1U] 
                              ^ vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[1U])) 
                          | (Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[2U] 
                             ^ vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[2U])) 
                         | (Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[3U] 
                            ^ vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[3U])) 
                        | (Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[4U] 
                           ^ vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[4U])) 
                       | (Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[5U] 
                          ^ vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[5U])) 
                      | (Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[6U] 
                         ^ vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[6U])) 
                     | (Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[7U] 
                        ^ vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_data[7U]))));
    if (VL_UNLIKELY((1U & (~ (IData)(__Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__26__condition))))) {
        VL_WRITEF_NX("[%0t] %%Error: tb_cxltee_cc_fabric_kdf.sv:43: Assertion failed in %Ntb_cxltee_cc_fabric_kdf.check: FAIL: %@\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name(),
                     -1,&(__Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__26__name));
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 43, "");
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cxltee_cc_fabric_kdf.sv:44: Assertion failed in %Ntb_cxltee_cc_fabric_kdf.check\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name());
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 44, "");
    }
    VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__26__name));
    co_await vlSelfRef.__VtrigSched_h48cc3282__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_cc_fabric_kdf.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 
                                                         58);
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__derive_valid = 1U;
    co_await vlSelfRef.__VtrigSched_h48cc3282__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_cc_fabric_kdf.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 
                                                         60);
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__derive_valid = 0U;
    co_await vlSelfRef.__VdlySched.delay(0x3e8ULL, 
                                         nullptr, "hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 
                                         160);
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__28__name = 
        std::string{"no derived key is emitted after zeroize"};
    __Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__28__condition 
        = ((IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__operation_error) 
           & (~ (IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__key_install_valid)));
    if (VL_UNLIKELY((1U & (~ (IData)(__Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__28__condition))))) {
        VL_WRITEF_NX("[%0t] %%Error: tb_cxltee_cc_fabric_kdf.sv:43: Assertion failed in %Ntb_cxltee_cc_fabric_kdf.check: FAIL: %@\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name(),
                     -1,&(__Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__28__name));
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 43, "");
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cxltee_cc_fabric_kdf.sv:44: Assertion failed in %Ntb_cxltee_cc_fabric_kdf.check\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name());
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 44, "");
    }
    VL_WRITEF_NX("PASS: %@\nALL cxltee_cc_fabric_kdf TESTS PASSED\n",0,
                 -1,&(__Vtask_tb_cxltee_cc_fabric_kdf__DOT__check__28__name));
    VL_FINISH_MT("hardware_test_design/common/rv64/tb/tb_cxltee_cc_fabric_kdf.sv", 165, "");
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_cxltee_cc_fabric_kdf___024root___dump_triggers__act(Vtb_cxltee_cc_fabric_kdf___024root* vlSelf);
#endif  // VL_DEBUG

void Vtb_cxltee_cc_fabric_kdf___024root___eval_triggers__act(Vtb_cxltee_cc_fabric_kdf___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_cc_fabric_kdf__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_cc_fabric_kdf___024root___eval_triggers__act\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__VactTriggered.set(0U, (((IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__clk) 
                                        & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_cxltee_cc_fabric_kdf__DOT__clk__0))) 
                                       | ((~ (IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__rst_n)) 
                                          & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_cxltee_cc_fabric_kdf__DOT__rst_n__0))));
    vlSelfRef.__VactTriggered.set(1U, ((IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__clk) 
                                       & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_cxltee_cc_fabric_kdf__DOT__clk__0))));
    vlSelfRef.__VactTriggered.set(2U, vlSelfRef.__VdlySched.awaitingCurrentTime());
    vlSelfRef.__VactTriggered.set(3U, ((~ (IData)(vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__clk)) 
                                       & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_cxltee_cc_fabric_kdf__DOT__clk__0)));
    vlSelfRef.__Vtrigprevexpr___TOP__tb_cxltee_cc_fabric_kdf__DOT__clk__0 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__clk;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_cxltee_cc_fabric_kdf__DOT__rst_n__0 
        = vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__rst_n;
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vtb_cxltee_cc_fabric_kdf___024root___dump_triggers__act(vlSelf);
    }
#endif
}

VL_INLINE_OPT void Vtb_cxltee_cc_fabric_kdf___024root___nba_sequent__TOP__0(Vtb_cxltee_cc_fabric_kdf___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_cc_fabric_kdf__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_cc_fabric_kdf___024root___nba_sequent__TOP__0\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if (vlSymsp->_vm_contextp__->assertOnGet(1, 1)) {
        if (VL_UNLIKELY((1U & (~ ((~ (IData)(vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__derive_accepted)) 
                                  | (0U != vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__generation)))))) {
            VL_WRITEF_NX("[%0t] %%Error: cxltee_cc_fabric_kdf.sv:241: Assertion failed in %Ntb_cxltee_cc_fabric_kdf.dut: 'assert' failed.\n",0,
                         64,VL_TIME_UNITED_Q(1000),
                         -9,vlSymsp->name());
            VL_STOP_MT("hardware_test_design/common/rv64/cxltee_cc_fabric_kdf.sv", 241, "");
        }
    }
    if (vlSymsp->_vm_contextp__->assertOnGet(1, 1)) {
        if (VL_UNLIKELY((1U & (~ ((~ (IData)(vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_start)) 
                                  | (IData)(vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_ready)))))) {
            VL_WRITEF_NX("[%0t] %%Error: cxltee_hmac_sha256_label.sv:220: Assertion failed in %Ntb_cxltee_cc_fabric_kdf.dut.u_hmac: 'assert' failed.\n",0,
                         64,VL_TIME_UNITED_Q(1000),
                         -9,vlSymsp->name());
            VL_STOP_MT("hardware_test_design/common/rv64/cxltee_hmac_sha256_label.sv", 220, "");
        }
    }
    if (vlSymsp->_vm_contextp__->assertOnGet(1, 1)) {
        if (VL_UNLIKELY((1U & (~ ((~ (IData)(vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_start)) 
                                  | (IData)(vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_ready)))))) {
            VL_WRITEF_NX("[%0t] %%Error: cxltee_sha256_compress.sv:172: Assertion failed in %Ntb_cxltee_cc_fabric_kdf.dut.u_hmac.u_compress: 'assert' failed.\n",0,
                         64,VL_TIME_UNITED_Q(1000),
                         -9,vlSymsp->name());
            VL_STOP_MT("hardware_test_design/common/rv64/cxltee_sha256_compress.sv", 172, "");
        }
    }
    if (vlSymsp->_vm_contextp__->assertOnGet(1, 1)) {
        if (VL_UNLIKELY((1U & (~ ((~ (IData)(vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT___Vpast_0_0)) 
                                  | ((0U == (((((((
                                                   (Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[0U] 
                                                    ^ 
                                                    vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[0U]) 
                                                   | (Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[1U] 
                                                      ^ 
                                                      vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[1U])) 
                                                  | (Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[2U] 
                                                     ^ 
                                                     vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[2U])) 
                                                 | (Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[3U] 
                                                    ^ 
                                                    vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[3U])) 
                                                | (Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[4U] 
                                                   ^ 
                                                   vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[4U])) 
                                               | (Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[5U] 
                                                  ^ 
                                                  vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[5U])) 
                                              | (Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[6U] 
                                                 ^ 
                                                 vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[6U])) 
                                             | (Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[7U] 
                                                ^ vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest[7U]))) 
                                     & (IData)(vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_ready))))))) {
            VL_WRITEF_NX("[%0t] %%Error: cxltee_hmac_sha256_label.sv:221: Assertion failed in %Ntb_cxltee_cc_fabric_kdf.dut.u_hmac: 'assert' failed.\n",0,
                         64,VL_TIME_UNITED_Q(1000),
                         -9,vlSymsp->name());
            VL_STOP_MT("hardware_test_design/common/rv64/cxltee_hmac_sha256_label.sv", 221, "");
        }
    }
    if (vlSymsp->_vm_contextp__->assertOnGet(1, 1)) {
        if (VL_UNLIKELY((1U & (~ ((~ (IData)(vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT___Vpast_0_0)) 
                                  | ((0U == (((((((
                                                   (Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[0U] 
                                                    ^ 
                                                    vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[0U]) 
                                                   | (Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[1U] 
                                                      ^ 
                                                      vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[1U])) 
                                                  | (Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[2U] 
                                                     ^ 
                                                     vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[2U])) 
                                                 | (Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[3U] 
                                                    ^ 
                                                    vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[3U])) 
                                                | (Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[4U] 
                                                   ^ 
                                                   vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[4U])) 
                                               | (Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[5U] 
                                                  ^ 
                                                  vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[5U])) 
                                              | (Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[6U] 
                                                 ^ 
                                                 vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[6U])) 
                                             | (Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[7U] 
                                                ^ vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out[7U]))) 
                                     & (IData)(vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_ready))))))) {
            VL_WRITEF_NX("[%0t] %%Error: cxltee_sha256_compress.sv:173: Assertion failed in %Ntb_cxltee_cc_fabric_kdf.dut.u_hmac.u_compress: 'assert' failed.\n",0,
                         64,VL_TIME_UNITED_Q(1000),
                         -9,vlSymsp->name());
            VL_STOP_MT("hardware_test_design/common/rv64/cxltee_sha256_compress.sv", 173, "");
        }
    }
    if (vlSymsp->_vm_contextp__->assertOnGet(1, 1)) {
        if (VL_UNLIKELY((1U & (~ ((~ (IData)(vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__key_install_valid)) 
                                  | (((IData)(vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__operation_authorized) 
                                      & (IData)(vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__seeded)) 
                                     & (IData)(vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__busy))))))) {
            VL_WRITEF_NX("[%0t] %%Error: cxltee_cc_fabric_kdf.sv:237: Assertion failed in %Ntb_cxltee_cc_fabric_kdf.dut: 'assert' failed.\n",0,
                         64,VL_TIME_UNITED_Q(1000),
                         -9,vlSymsp->name());
            VL_STOP_MT("hardware_test_design/common/rv64/cxltee_cc_fabric_kdf.sv", 237, "");
        }
    }
    if (vlSymsp->_vm_contextp__->assertOnGet(1, 1)) {
        if (VL_UNLIKELY((1U & (~ ((~ (IData)(vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT___Vpast_0_0)) 
                                  | (((~ (IData)(vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__seeded)) 
                                      & (0U == vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__generation)) 
                                     & (0U == (((((
                                                   (((Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[0U] 
                                                      ^ 
                                                      vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__key_install_data[0U]) 
                                                     | (Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[1U] 
                                                        ^ 
                                                        vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__key_install_data[1U])) 
                                                    | (Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[2U] 
                                                       ^ 
                                                       vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__key_install_data[2U])) 
                                                   | (Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[3U] 
                                                      ^ 
                                                      vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__key_install_data[3U])) 
                                                  | (Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[4U] 
                                                     ^ 
                                                     vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__key_install_data[4U])) 
                                                 | (Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[5U] 
                                                    ^ 
                                                    vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__key_install_data[5U])) 
                                                | (Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[6U] 
                                                   ^ 
                                                   vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__key_install_data[6U])) 
                                               | (Vtb_cxltee_cc_fabric_kdf__ConstPool__CONST_h9e67c271_0[7U] 
                                                  ^ 
                                                  vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__key_install_data[7U]))))))))) {
            VL_WRITEF_NX("[%0t] %%Error: cxltee_cc_fabric_kdf.sv:239: Assertion failed in %Ntb_cxltee_cc_fabric_kdf.dut: 'assert' failed.\n",0,
                         64,VL_TIME_UNITED_Q(1000),
                         -9,vlSymsp->name());
            VL_STOP_MT("hardware_test_design/common/rv64/cxltee_cc_fabric_kdf.sv", 239, "");
        }
    }
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT___Vpast_0_0 
        = vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__security_zeroize;
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT___Vpast_0_0 
        = vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__internal_zeroize;
    vlSelfRef.tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT___Vpast_0_0 
        = vlSelfRef.__Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__internal_zeroize;
}
