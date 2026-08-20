// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_cxltee_stage1_evidence.h for the primary calling header

#include "Vtb_cxltee_stage1_evidence__pch.h"
#include "Vtb_cxltee_stage1_evidence__Syms.h"
#include "Vtb_cxltee_stage1_evidence___024root.h"

extern const VlWide<12>/*383:0*/ Vtb_cxltee_stage1_evidence__ConstPool__CONST_h41474c24_0;
extern const VlWide<12>/*383:0*/ Vtb_cxltee_stage1_evidence__ConstPool__CONST_h997e551f_0;

VL_INLINE_OPT VlCoroutine Vtb_cxltee_stage1_evidence___024root___eval_initial__TOP__Vtiming__0(Vtb_cxltee_stage1_evidence___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_stage1_evidence__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_stage1_evidence___024root___eval_initial__TOP__Vtiming__0\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Init
    CData/*0:0*/ __Vtask_tb_cxltee_stage1_evidence__DOT__check__0__condition;
    __Vtask_tb_cxltee_stage1_evidence__DOT__check__0__condition = 0;
    std::string __Vtask_tb_cxltee_stage1_evidence__DOT__check__0__name;
    CData/*0:0*/ __Vtask_tb_cxltee_stage1_evidence__DOT__check__2__condition;
    __Vtask_tb_cxltee_stage1_evidence__DOT__check__2__condition = 0;
    std::string __Vtask_tb_cxltee_stage1_evidence__DOT__check__2__name;
    CData/*0:0*/ __Vtask_tb_cxltee_stage1_evidence__DOT__pulse_debug__3__allow;
    __Vtask_tb_cxltee_stage1_evidence__DOT__pulse_debug__3__allow = 0;
    CData/*0:0*/ __Vtask_tb_cxltee_stage1_evidence__DOT__check__4__condition;
    __Vtask_tb_cxltee_stage1_evidence__DOT__check__4__condition = 0;
    std::string __Vtask_tb_cxltee_stage1_evidence__DOT__check__4__name;
    CData/*0:0*/ __Vtask_tb_cxltee_stage1_evidence__DOT__pulse_attestation__5__allow;
    __Vtask_tb_cxltee_stage1_evidence__DOT__pulse_attestation__5__allow = 0;
    QData/*63:0*/ __Vtask_tb_cxltee_stage1_evidence__DOT__pulse_attestation__5__reported_session;
    __Vtask_tb_cxltee_stage1_evidence__DOT__pulse_attestation__5__reported_session = 0;
    CData/*0:0*/ __Vtask_tb_cxltee_stage1_evidence__DOT__check__6__condition;
    __Vtask_tb_cxltee_stage1_evidence__DOT__check__6__condition = 0;
    std::string __Vtask_tb_cxltee_stage1_evidence__DOT__check__6__name;
    CData/*0:0*/ __Vtask_tb_cxltee_stage1_evidence__DOT__check__7__condition;
    __Vtask_tb_cxltee_stage1_evidence__DOT__check__7__condition = 0;
    std::string __Vtask_tb_cxltee_stage1_evidence__DOT__check__7__name;
    CData/*0:0*/ __Vtask_tb_cxltee_stage1_evidence__DOT__check__8__condition;
    __Vtask_tb_cxltee_stage1_evidence__DOT__check__8__condition = 0;
    std::string __Vtask_tb_cxltee_stage1_evidence__DOT__check__8__name;
    CData/*0:0*/ __Vtask_tb_cxltee_stage1_evidence__DOT__check__9__condition;
    __Vtask_tb_cxltee_stage1_evidence__DOT__check__9__condition = 0;
    std::string __Vtask_tb_cxltee_stage1_evidence__DOT__check__9__name;
    CData/*0:0*/ __Vtask_tb_cxltee_stage1_evidence__DOT__check__11__condition;
    __Vtask_tb_cxltee_stage1_evidence__DOT__check__11__condition = 0;
    std::string __Vtask_tb_cxltee_stage1_evidence__DOT__check__11__name;
    CData/*0:0*/ __Vtask_tb_cxltee_stage1_evidence__DOT__check__13__condition;
    __Vtask_tb_cxltee_stage1_evidence__DOT__check__13__condition = 0;
    std::string __Vtask_tb_cxltee_stage1_evidence__DOT__check__13__name;
    CData/*0:0*/ __Vtask_tb_cxltee_stage1_evidence__DOT__pulse_attestation__14__allow;
    __Vtask_tb_cxltee_stage1_evidence__DOT__pulse_attestation__14__allow = 0;
    QData/*63:0*/ __Vtask_tb_cxltee_stage1_evidence__DOT__pulse_attestation__14__reported_session;
    __Vtask_tb_cxltee_stage1_evidence__DOT__pulse_attestation__14__reported_session = 0;
    CData/*0:0*/ __Vtask_tb_cxltee_stage1_evidence__DOT__check__15__condition;
    __Vtask_tb_cxltee_stage1_evidence__DOT__check__15__condition = 0;
    std::string __Vtask_tb_cxltee_stage1_evidence__DOT__check__15__name;
    CData/*0:0*/ __Vtask_tb_cxltee_stage1_evidence__DOT__pulse_attestation__16__allow;
    __Vtask_tb_cxltee_stage1_evidence__DOT__pulse_attestation__16__allow = 0;
    QData/*63:0*/ __Vtask_tb_cxltee_stage1_evidence__DOT__pulse_attestation__16__reported_session;
    __Vtask_tb_cxltee_stage1_evidence__DOT__pulse_attestation__16__reported_session = 0;
    CData/*0:0*/ __Vtask_tb_cxltee_stage1_evidence__DOT__check__17__condition;
    __Vtask_tb_cxltee_stage1_evidence__DOT__check__17__condition = 0;
    std::string __Vtask_tb_cxltee_stage1_evidence__DOT__check__17__name;
    // Body
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__policy_state = 0U;
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__measurement_commit = 0U;
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__measurement_digest_in[0U] 
        = Vtb_cxltee_stage1_evidence__ConstPool__CONST_h41474c24_0[0U];
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__measurement_digest_in[1U] 
        = Vtb_cxltee_stage1_evidence__ConstPool__CONST_h41474c24_0[1U];
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__measurement_digest_in[2U] 
        = Vtb_cxltee_stage1_evidence__ConstPool__CONST_h41474c24_0[2U];
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__measurement_digest_in[3U] 
        = Vtb_cxltee_stage1_evidence__ConstPool__CONST_h41474c24_0[3U];
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__measurement_digest_in[4U] 
        = Vtb_cxltee_stage1_evidence__ConstPool__CONST_h41474c24_0[4U];
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__measurement_digest_in[5U] 
        = Vtb_cxltee_stage1_evidence__ConstPool__CONST_h41474c24_0[5U];
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__measurement_digest_in[6U] 
        = Vtb_cxltee_stage1_evidence__ConstPool__CONST_h41474c24_0[6U];
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__measurement_digest_in[7U] 
        = Vtb_cxltee_stage1_evidence__ConstPool__CONST_h41474c24_0[7U];
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__measurement_digest_in[8U] 
        = Vtb_cxltee_stage1_evidence__ConstPool__CONST_h41474c24_0[8U];
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__measurement_digest_in[9U] 
        = Vtb_cxltee_stage1_evidence__ConstPool__CONST_h41474c24_0[9U];
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__measurement_digest_in[0xaU] 
        = Vtb_cxltee_stage1_evidence__ConstPool__CONST_h41474c24_0[0xaU];
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__measurement_digest_in[0xbU] 
        = Vtb_cxltee_stage1_evidence__ConstPool__CONST_h41474c24_0[0xbU];
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__security_version_in = 7U;
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__debug_commit = 0U;
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__debug_allow = 0U;
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__attestation_commit = 0U;
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__attestation_allow = 0U;
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__attested_session_id = 0ULL;
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__current_session_id = 0x55aaULL;
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__session_revoke = 0U;
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__security_zeroize = 0U;
    co_await vlSelfRef.__VtrigSched_h49ca900a__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_evidence.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_evidence.sv", 
                                                         76);
    co_await vlSelfRef.__VtrigSched_h49ca900a__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_evidence.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_evidence.sv", 
                                                         76);
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__rst_n = 1U;
    co_await vlSelfRef.__VdlySched.delay(0x3e8ULL, 
                                         nullptr, "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_evidence.sv", 
                                         78);
    __Vtask_tb_cxltee_stage1_evidence__DOT__check__0__name = 
        std::string{"reset denies all evidence"};
    __Vtask_tb_cxltee_stage1_evidence__DOT__check__0__condition 
        = (1U & ((((~ (IData)(vlSelfRef.tb_cxltee_stage1_evidence__DOT__runtime_measurement_valid)) 
                   & (~ (IData)(vlSelfRef.tb_cxltee_stage1_evidence__DOT__debug_policy_ok))) 
                  & (~ (IData)(vlSelfRef.tb_cxltee_stage1_evidence__DOT__attestation_authorized))) 
                 & (~ (IData)(vlSelfRef.tb_cxltee_stage1_evidence__DOT__evidence_error))));
    if (VL_UNLIKELY((1U & (~ (IData)(__Vtask_tb_cxltee_stage1_evidence__DOT__check__0__condition))))) {
        VL_WRITEF_NX("[%0t] %%Error: tb_cxltee_stage1_evidence.sv:37: Assertion failed in %Ntb_cxltee_stage1_evidence.check: FAIL: %@\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name(),
                     -1,&(__Vtask_tb_cxltee_stage1_evidence__DOT__check__0__name));
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_stage1_evidence.sv", 37, "");
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cxltee_stage1_evidence.sv:38: Assertion failed in %Ntb_cxltee_stage1_evidence.check\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name());
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_stage1_evidence.sv", 38, "");
    }
    VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxltee_stage1_evidence__DOT__check__0__name));
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__policy_state = 2U;
    co_await vlSelfRef.__VtrigSched_h49ca900a__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_evidence.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_evidence.sv", 
                                                         44);
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__measurement_commit = 1U;
    co_await vlSelfRef.__VtrigSched_h49ca900a__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_evidence.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_evidence.sv", 
                                                         45);
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__measurement_commit = 0U;
    co_await vlSelfRef.__VdlySched.delay(0x3e8ULL, 
                                         nullptr, "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_evidence.sv", 
                                         85);
    __Vtask_tb_cxltee_stage1_evidence__DOT__check__2__name = 
        std::string{"runtime measurement latches exactly in verify state"};
    __Vtask_tb_cxltee_stage1_evidence__DOT__check__2__condition 
        = (((IData)(vlSelfRef.tb_cxltee_stage1_evidence__DOT__runtime_measurement_valid) 
            & (0U == ((((((((((((Vtb_cxltee_stage1_evidence__ConstPool__CONST_h41474c24_0[0U] 
                                 ^ vlSelfRef.tb_cxltee_stage1_evidence__DOT__runtime_measurement_digest[0U]) 
                                | (Vtb_cxltee_stage1_evidence__ConstPool__CONST_h41474c24_0[1U] 
                                   ^ vlSelfRef.tb_cxltee_stage1_evidence__DOT__runtime_measurement_digest[1U])) 
                               | (Vtb_cxltee_stage1_evidence__ConstPool__CONST_h41474c24_0[2U] 
                                  ^ vlSelfRef.tb_cxltee_stage1_evidence__DOT__runtime_measurement_digest[2U])) 
                              | (Vtb_cxltee_stage1_evidence__ConstPool__CONST_h41474c24_0[3U] 
                                 ^ vlSelfRef.tb_cxltee_stage1_evidence__DOT__runtime_measurement_digest[3U])) 
                             | (Vtb_cxltee_stage1_evidence__ConstPool__CONST_h41474c24_0[4U] 
                                ^ vlSelfRef.tb_cxltee_stage1_evidence__DOT__runtime_measurement_digest[4U])) 
                            | (Vtb_cxltee_stage1_evidence__ConstPool__CONST_h41474c24_0[5U] 
                               ^ vlSelfRef.tb_cxltee_stage1_evidence__DOT__runtime_measurement_digest[5U])) 
                           | (Vtb_cxltee_stage1_evidence__ConstPool__CONST_h41474c24_0[6U] 
                              ^ vlSelfRef.tb_cxltee_stage1_evidence__DOT__runtime_measurement_digest[6U])) 
                          | (Vtb_cxltee_stage1_evidence__ConstPool__CONST_h41474c24_0[7U] 
                             ^ vlSelfRef.tb_cxltee_stage1_evidence__DOT__runtime_measurement_digest[7U])) 
                         | (Vtb_cxltee_stage1_evidence__ConstPool__CONST_h41474c24_0[8U] 
                            ^ vlSelfRef.tb_cxltee_stage1_evidence__DOT__runtime_measurement_digest[8U])) 
                        | (Vtb_cxltee_stage1_evidence__ConstPool__CONST_h41474c24_0[9U] 
                           ^ vlSelfRef.tb_cxltee_stage1_evidence__DOT__runtime_measurement_digest[9U])) 
                       | (Vtb_cxltee_stage1_evidence__ConstPool__CONST_h41474c24_0[0xaU] 
                          ^ vlSelfRef.tb_cxltee_stage1_evidence__DOT__runtime_measurement_digest[0xaU])) 
                      | (Vtb_cxltee_stage1_evidence__ConstPool__CONST_h41474c24_0[0xbU] 
                         ^ vlSelfRef.tb_cxltee_stage1_evidence__DOT__runtime_measurement_digest[0xbU])))) 
           & (7U == vlSelfRef.tb_cxltee_stage1_evidence__DOT__runtime_security_version));
    if (VL_UNLIKELY((1U & (~ (IData)(__Vtask_tb_cxltee_stage1_evidence__DOT__check__2__condition))))) {
        VL_WRITEF_NX("[%0t] %%Error: tb_cxltee_stage1_evidence.sv:37: Assertion failed in %Ntb_cxltee_stage1_evidence.check: FAIL: %@\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name(),
                     -1,&(__Vtask_tb_cxltee_stage1_evidence__DOT__check__2__name));
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_stage1_evidence.sv", 37, "");
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cxltee_stage1_evidence.sv:38: Assertion failed in %Ntb_cxltee_stage1_evidence.check\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name());
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_stage1_evidence.sv", 38, "");
    }
    VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxltee_stage1_evidence__DOT__check__2__name));
    __Vtask_tb_cxltee_stage1_evidence__DOT__pulse_debug__3__allow = 1U;
    co_await vlSelfRef.__VtrigSched_h49ca900a__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_evidence.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_evidence.sv", 
                                                         49);
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__debug_allow 
        = __Vtask_tb_cxltee_stage1_evidence__DOT__pulse_debug__3__allow;
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__debug_commit = 1U;
    co_await vlSelfRef.__VtrigSched_h49ca900a__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_evidence.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_evidence.sv", 
                                                         50);
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__debug_commit = 0U;
    co_await vlSelfRef.__VdlySched.delay(0x3e8ULL, 
                                         nullptr, "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_evidence.sv", 
                                         91);
    __Vtask_tb_cxltee_stage1_evidence__DOT__check__4__name = 
        std::string{"approved debug lifecycle latches once"};
    __Vtask_tb_cxltee_stage1_evidence__DOT__check__4__condition 
        = ((IData)(vlSelfRef.tb_cxltee_stage1_evidence__DOT__debug_policy_ok) 
           & (~ (IData)(vlSelfRef.tb_cxltee_stage1_evidence__DOT__evidence_error)));
    if (VL_UNLIKELY((1U & (~ (IData)(__Vtask_tb_cxltee_stage1_evidence__DOT__check__4__condition))))) {
        VL_WRITEF_NX("[%0t] %%Error: tb_cxltee_stage1_evidence.sv:37: Assertion failed in %Ntb_cxltee_stage1_evidence.check: FAIL: %@\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name(),
                     -1,&(__Vtask_tb_cxltee_stage1_evidence__DOT__check__4__name));
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_stage1_evidence.sv", 37, "");
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cxltee_stage1_evidence.sv:38: Assertion failed in %Ntb_cxltee_stage1_evidence.check\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name());
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_stage1_evidence.sv", 38, "");
    }
    VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxltee_stage1_evidence__DOT__check__4__name));
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__policy_state = 3U;
    __Vtask_tb_cxltee_stage1_evidence__DOT__pulse_attestation__5__reported_session = 0x55aaULL;
    __Vtask_tb_cxltee_stage1_evidence__DOT__pulse_attestation__5__allow = 1U;
    co_await vlSelfRef.__VtrigSched_h49ca900a__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_evidence.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_evidence.sv", 
                                                         55);
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__attestation_allow 
        = __Vtask_tb_cxltee_stage1_evidence__DOT__pulse_attestation__5__allow;
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__attested_session_id 
        = __Vtask_tb_cxltee_stage1_evidence__DOT__pulse_attestation__5__reported_session;
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__attestation_commit = 1U;
    co_await vlSelfRef.__VtrigSched_h49ca900a__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_evidence.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_evidence.sv", 
                                                         59);
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__attestation_commit = 0U;
    co_await vlSelfRef.__VdlySched.delay(0x3e8ULL, 
                                         nullptr, "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_evidence.sv", 
                                         97);
    __Vtask_tb_cxltee_stage1_evidence__DOT__check__6__name = 
        std::string{"attestation authorization binds current session"};
    __Vtask_tb_cxltee_stage1_evidence__DOT__check__6__condition 
        = ((IData)(vlSelfRef.tb_cxltee_stage1_evidence__DOT__attestation_authorized) 
           & (0x55aaULL == vlSelfRef.tb_cxltee_stage1_evidence__DOT__authorized_session_id));
    if (VL_UNLIKELY((1U & (~ (IData)(__Vtask_tb_cxltee_stage1_evidence__DOT__check__6__condition))))) {
        VL_WRITEF_NX("[%0t] %%Error: tb_cxltee_stage1_evidence.sv:37: Assertion failed in %Ntb_cxltee_stage1_evidence.check: FAIL: %@\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name(),
                     -1,&(__Vtask_tb_cxltee_stage1_evidence__DOT__check__6__name));
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_stage1_evidence.sv", 37, "");
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cxltee_stage1_evidence.sv:38: Assertion failed in %Ntb_cxltee_stage1_evidence.check\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name());
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_stage1_evidence.sv", 38, "");
    }
    VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxltee_stage1_evidence__DOT__check__6__name));
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__policy_state = 4U;
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__session_revoke = 1U;
    co_await vlSelfRef.__VtrigSched_h49ca900a__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_evidence.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_evidence.sv", 
                                                         102);
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__session_revoke = 0U;
    co_await vlSelfRef.__VdlySched.delay(0x3e8ULL, 
                                         nullptr, "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_evidence.sv", 
                                         103);
    __Vtask_tb_cxltee_stage1_evidence__DOT__check__7__name = 
        std::string{"session revoke clears only session evidence"};
    __Vtask_tb_cxltee_stage1_evidence__DOT__check__7__condition 
        = ((~ (IData)(vlSelfRef.tb_cxltee_stage1_evidence__DOT__attestation_authorized)) 
           & (0ULL == vlSelfRef.tb_cxltee_stage1_evidence__DOT__authorized_session_id));
    if (VL_UNLIKELY((1U & (~ (IData)(__Vtask_tb_cxltee_stage1_evidence__DOT__check__7__condition))))) {
        VL_WRITEF_NX("[%0t] %%Error: tb_cxltee_stage1_evidence.sv:37: Assertion failed in %Ntb_cxltee_stage1_evidence.check: FAIL: %@\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name(),
                     -1,&(__Vtask_tb_cxltee_stage1_evidence__DOT__check__7__name));
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_stage1_evidence.sv", 37, "");
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cxltee_stage1_evidence.sv:38: Assertion failed in %Ntb_cxltee_stage1_evidence.check\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name());
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_stage1_evidence.sv", 38, "");
    }
    VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxltee_stage1_evidence__DOT__check__7__name));
    __Vtask_tb_cxltee_stage1_evidence__DOT__check__8__name = 
        std::string{"session revoke preserves immutable boot evidence"};
    __Vtask_tb_cxltee_stage1_evidence__DOT__check__8__condition 
        = ((IData)(vlSelfRef.tb_cxltee_stage1_evidence__DOT__runtime_measurement_valid) 
           & (IData)(vlSelfRef.tb_cxltee_stage1_evidence__DOT__debug_policy_ok));
    if (VL_UNLIKELY((1U & (~ (IData)(__Vtask_tb_cxltee_stage1_evidence__DOT__check__8__condition))))) {
        VL_WRITEF_NX("[%0t] %%Error: tb_cxltee_stage1_evidence.sv:37: Assertion failed in %Ntb_cxltee_stage1_evidence.check: FAIL: %@\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name(),
                     -1,&(__Vtask_tb_cxltee_stage1_evidence__DOT__check__8__name));
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_stage1_evidence.sv", 37, "");
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cxltee_stage1_evidence.sv:38: Assertion failed in %Ntb_cxltee_stage1_evidence.check\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name());
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_stage1_evidence.sv", 38, "");
    }
    VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxltee_stage1_evidence__DOT__check__8__name));
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__security_zeroize = 1U;
    co_await vlSelfRef.__VtrigSched_h49ca900a__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_evidence.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_evidence.sv", 
                                                         110);
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__security_zeroize = 0U;
    __Vtask_tb_cxltee_stage1_evidence__DOT__check__9__name = 
        std::string{"security zeroize keeps session authorization cleared"};
    __Vtask_tb_cxltee_stage1_evidence__DOT__check__9__condition 
        = (1U & (~ (IData)(vlSelfRef.tb_cxltee_stage1_evidence__DOT__attestation_authorized)));
    if (VL_UNLIKELY((1U & (~ (IData)(__Vtask_tb_cxltee_stage1_evidence__DOT__check__9__condition))))) {
        VL_WRITEF_NX("[%0t] %%Error: tb_cxltee_stage1_evidence.sv:37: Assertion failed in %Ntb_cxltee_stage1_evidence.check: FAIL: %@\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name(),
                     -1,&(__Vtask_tb_cxltee_stage1_evidence__DOT__check__9__name));
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_stage1_evidence.sv", 37, "");
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cxltee_stage1_evidence.sv:38: Assertion failed in %Ntb_cxltee_stage1_evidence.check\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name());
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_stage1_evidence.sv", 38, "");
    }
    VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxltee_stage1_evidence__DOT__check__9__name));
    co_await vlSelfRef.__VtrigSched_h49ca900a__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_evidence.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_evidence.sv", 
                                                         114);
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__rst_n = 0U;
    co_await vlSelfRef.__VtrigSched_h49ca900a__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_evidence.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_evidence.sv", 
                                                         115);
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__rst_n = 1U;
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__policy_state = 0U;
    co_await vlSelfRef.__VtrigSched_h49ca900a__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_evidence.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_evidence.sv", 
                                                         44);
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__measurement_commit = 1U;
    co_await vlSelfRef.__VtrigSched_h49ca900a__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_evidence.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_evidence.sv", 
                                                         45);
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__measurement_commit = 0U;
    co_await vlSelfRef.__VdlySched.delay(0x3e8ULL, 
                                         nullptr, "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_evidence.sv", 
                                         118);
    __Vtask_tb_cxltee_stage1_evidence__DOT__check__11__name = 
        std::string{"out-of-order measurement commit fails closed"};
    __Vtask_tb_cxltee_stage1_evidence__DOT__check__11__condition 
        = ((IData)(vlSelfRef.tb_cxltee_stage1_evidence__DOT__evidence_error) 
           & (~ (IData)(vlSelfRef.tb_cxltee_stage1_evidence__DOT__runtime_measurement_valid)));
    if (VL_UNLIKELY((1U & (~ (IData)(__Vtask_tb_cxltee_stage1_evidence__DOT__check__11__condition))))) {
        VL_WRITEF_NX("[%0t] %%Error: tb_cxltee_stage1_evidence.sv:37: Assertion failed in %Ntb_cxltee_stage1_evidence.check: FAIL: %@\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name(),
                     -1,&(__Vtask_tb_cxltee_stage1_evidence__DOT__check__11__name));
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_stage1_evidence.sv", 37, "");
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cxltee_stage1_evidence.sv:38: Assertion failed in %Ntb_cxltee_stage1_evidence.check\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name());
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_stage1_evidence.sv", 38, "");
    }
    VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxltee_stage1_evidence__DOT__check__11__name));
    co_await vlSelfRef.__VtrigSched_h49ca900a__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_evidence.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_evidence.sv", 
                                                         122);
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__rst_n = 0U;
    co_await vlSelfRef.__VtrigSched_h49ca900a__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_evidence.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_evidence.sv", 
                                                         123);
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__rst_n = 1U;
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__policy_state = 2U;
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__measurement_digest_in[0U] 
        = Vtb_cxltee_stage1_evidence__ConstPool__CONST_h997e551f_0[0U];
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__measurement_digest_in[1U] 
        = Vtb_cxltee_stage1_evidence__ConstPool__CONST_h997e551f_0[1U];
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__measurement_digest_in[2U] 
        = Vtb_cxltee_stage1_evidence__ConstPool__CONST_h997e551f_0[2U];
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__measurement_digest_in[3U] 
        = Vtb_cxltee_stage1_evidence__ConstPool__CONST_h997e551f_0[3U];
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__measurement_digest_in[4U] 
        = Vtb_cxltee_stage1_evidence__ConstPool__CONST_h997e551f_0[4U];
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__measurement_digest_in[5U] 
        = Vtb_cxltee_stage1_evidence__ConstPool__CONST_h997e551f_0[5U];
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__measurement_digest_in[6U] 
        = Vtb_cxltee_stage1_evidence__ConstPool__CONST_h997e551f_0[6U];
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__measurement_digest_in[7U] 
        = Vtb_cxltee_stage1_evidence__ConstPool__CONST_h997e551f_0[7U];
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__measurement_digest_in[8U] 
        = Vtb_cxltee_stage1_evidence__ConstPool__CONST_h997e551f_0[8U];
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__measurement_digest_in[9U] 
        = Vtb_cxltee_stage1_evidence__ConstPool__CONST_h997e551f_0[9U];
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__measurement_digest_in[0xaU] 
        = Vtb_cxltee_stage1_evidence__ConstPool__CONST_h997e551f_0[0xaU];
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__measurement_digest_in[0xbU] 
        = Vtb_cxltee_stage1_evidence__ConstPool__CONST_h997e551f_0[0xbU];
    co_await vlSelfRef.__VtrigSched_h49ca900a__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_evidence.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_evidence.sv", 
                                                         44);
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__measurement_commit = 1U;
    co_await vlSelfRef.__VtrigSched_h49ca900a__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_evidence.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_evidence.sv", 
                                                         45);
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__measurement_commit = 0U;
    co_await vlSelfRef.__VdlySched.delay(0x3e8ULL, 
                                         nullptr, "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_evidence.sv", 
                                         127);
    __Vtask_tb_cxltee_stage1_evidence__DOT__check__13__name = 
        std::string{"zero runtime measurement is rejected"};
    __Vtask_tb_cxltee_stage1_evidence__DOT__check__13__condition 
        = ((IData)(vlSelfRef.tb_cxltee_stage1_evidence__DOT__evidence_error) 
           & (~ (IData)(vlSelfRef.tb_cxltee_stage1_evidence__DOT__runtime_measurement_valid)));
    if (VL_UNLIKELY((1U & (~ (IData)(__Vtask_tb_cxltee_stage1_evidence__DOT__check__13__condition))))) {
        VL_WRITEF_NX("[%0t] %%Error: tb_cxltee_stage1_evidence.sv:37: Assertion failed in %Ntb_cxltee_stage1_evidence.check: FAIL: %@\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name(),
                     -1,&(__Vtask_tb_cxltee_stage1_evidence__DOT__check__13__name));
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_stage1_evidence.sv", 37, "");
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cxltee_stage1_evidence.sv:38: Assertion failed in %Ntb_cxltee_stage1_evidence.check\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name());
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_stage1_evidence.sv", 38, "");
    }
    VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxltee_stage1_evidence__DOT__check__13__name));
    co_await vlSelfRef.__VtrigSched_h49ca900a__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_evidence.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_evidence.sv", 
                                                         131);
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__rst_n = 0U;
    co_await vlSelfRef.__VtrigSched_h49ca900a__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_evidence.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_evidence.sv", 
                                                         132);
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__rst_n = 1U;
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__policy_state = 3U;
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__current_session_id = 0x55aaULL;
    __Vtask_tb_cxltee_stage1_evidence__DOT__pulse_attestation__14__reported_session = 0x55abULL;
    __Vtask_tb_cxltee_stage1_evidence__DOT__pulse_attestation__14__allow = 1U;
    co_await vlSelfRef.__VtrigSched_h49ca900a__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_evidence.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_evidence.sv", 
                                                         55);
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__attestation_allow 
        = __Vtask_tb_cxltee_stage1_evidence__DOT__pulse_attestation__14__allow;
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__attested_session_id 
        = __Vtask_tb_cxltee_stage1_evidence__DOT__pulse_attestation__14__reported_session;
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__attestation_commit = 1U;
    co_await vlSelfRef.__VtrigSched_h49ca900a__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_evidence.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_evidence.sv", 
                                                         59);
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__attestation_commit = 0U;
    co_await vlSelfRef.__VdlySched.delay(0x3e8ULL, 
                                         nullptr, "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_evidence.sv", 
                                         136);
    __Vtask_tb_cxltee_stage1_evidence__DOT__check__15__name = 
        std::string{"attestation for another session is rejected"};
    __Vtask_tb_cxltee_stage1_evidence__DOT__check__15__condition 
        = ((IData)(vlSelfRef.tb_cxltee_stage1_evidence__DOT__evidence_error) 
           & (~ (IData)(vlSelfRef.tb_cxltee_stage1_evidence__DOT__attestation_authorized)));
    if (VL_UNLIKELY((1U & (~ (IData)(__Vtask_tb_cxltee_stage1_evidence__DOT__check__15__condition))))) {
        VL_WRITEF_NX("[%0t] %%Error: tb_cxltee_stage1_evidence.sv:37: Assertion failed in %Ntb_cxltee_stage1_evidence.check: FAIL: %@\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name(),
                     -1,&(__Vtask_tb_cxltee_stage1_evidence__DOT__check__15__name));
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_stage1_evidence.sv", 37, "");
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cxltee_stage1_evidence.sv:38: Assertion failed in %Ntb_cxltee_stage1_evidence.check\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name());
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_stage1_evidence.sv", 38, "");
    }
    VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_cxltee_stage1_evidence__DOT__check__15__name));
    co_await vlSelfRef.__VtrigSched_h49ca900a__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_evidence.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_evidence.sv", 
                                                         140);
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__rst_n = 0U;
    co_await vlSelfRef.__VtrigSched_h49ca900a__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_evidence.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_evidence.sv", 
                                                         141);
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__rst_n = 1U;
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__policy_state = 3U;
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__current_session_id = 0x55aaULL;
    __Vtask_tb_cxltee_stage1_evidence__DOT__pulse_attestation__16__reported_session = 0x55aaULL;
    __Vtask_tb_cxltee_stage1_evidence__DOT__pulse_attestation__16__allow = 0U;
    co_await vlSelfRef.__VtrigSched_h49ca900a__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_evidence.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_evidence.sv", 
                                                         55);
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__attestation_allow 
        = __Vtask_tb_cxltee_stage1_evidence__DOT__pulse_attestation__16__allow;
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__attested_session_id 
        = __Vtask_tb_cxltee_stage1_evidence__DOT__pulse_attestation__16__reported_session;
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__attestation_commit = 1U;
    co_await vlSelfRef.__VtrigSched_h49ca900a__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cxltee_stage1_evidence.clk)", 
                                                         "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_evidence.sv", 
                                                         59);
    vlSelfRef.tb_cxltee_stage1_evidence__DOT__attestation_commit = 0U;
    co_await vlSelfRef.__VdlySched.delay(0x3e8ULL, 
                                         nullptr, "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_evidence.sv", 
                                         145);
    __Vtask_tb_cxltee_stage1_evidence__DOT__check__17__name = 
        std::string{"negative attestation is a clean denial"};
    __Vtask_tb_cxltee_stage1_evidence__DOT__check__17__condition 
        = (1U & ((~ (IData)(vlSelfRef.tb_cxltee_stage1_evidence__DOT__evidence_error)) 
                 & (~ (IData)(vlSelfRef.tb_cxltee_stage1_evidence__DOT__attestation_authorized))));
    if (VL_UNLIKELY((1U & (~ (IData)(__Vtask_tb_cxltee_stage1_evidence__DOT__check__17__condition))))) {
        VL_WRITEF_NX("[%0t] %%Error: tb_cxltee_stage1_evidence.sv:37: Assertion failed in %Ntb_cxltee_stage1_evidence.check: FAIL: %@\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name(),
                     -1,&(__Vtask_tb_cxltee_stage1_evidence__DOT__check__17__name));
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_stage1_evidence.sv", 37, "");
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cxltee_stage1_evidence.sv:38: Assertion failed in %Ntb_cxltee_stage1_evidence.check\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name());
        VL_STOP_MT("hardware_test_design/common/rv64/tb/tb_cxltee_stage1_evidence.sv", 38, "");
    }
    VL_WRITEF_NX("PASS: %@\nALL cxltee_stage1_evidence TESTS PASSED\n",0,
                 -1,&(__Vtask_tb_cxltee_stage1_evidence__DOT__check__17__name));
    VL_FINISH_MT("hardware_test_design/common/rv64/tb/tb_cxltee_stage1_evidence.sv", 150, "");
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_cxltee_stage1_evidence___024root___dump_triggers__act(Vtb_cxltee_stage1_evidence___024root* vlSelf);
#endif  // VL_DEBUG

void Vtb_cxltee_stage1_evidence___024root___eval_triggers__act(Vtb_cxltee_stage1_evidence___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_stage1_evidence__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_stage1_evidence___024root___eval_triggers__act\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__VactTriggered.set(0U, (((IData)(vlSelfRef.tb_cxltee_stage1_evidence__DOT__clk) 
                                        & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_cxltee_stage1_evidence__DOT__clk__0))) 
                                       | ((~ (IData)(vlSelfRef.tb_cxltee_stage1_evidence__DOT__rst_n)) 
                                          & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_cxltee_stage1_evidence__DOT__rst_n__0))));
    vlSelfRef.__VactTriggered.set(1U, vlSelfRef.__VdlySched.awaitingCurrentTime());
    vlSelfRef.__VactTriggered.set(2U, ((~ (IData)(vlSelfRef.tb_cxltee_stage1_evidence__DOT__clk)) 
                                       & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_cxltee_stage1_evidence__DOT__clk__0)));
    vlSelfRef.__Vtrigprevexpr___TOP__tb_cxltee_stage1_evidence__DOT__clk__0 
        = vlSelfRef.tb_cxltee_stage1_evidence__DOT__clk;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_cxltee_stage1_evidence__DOT__rst_n__0 
        = vlSelfRef.tb_cxltee_stage1_evidence__DOT__rst_n;
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vtb_cxltee_stage1_evidence___024root___dump_triggers__act(vlSelf);
    }
#endif
}
