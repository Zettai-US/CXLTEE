// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_cxltee_stage1_evidence.h for the primary calling header

#include "Vtb_cxltee_stage1_evidence__pch.h"
#include "Vtb_cxltee_stage1_evidence___024root.h"

VlCoroutine Vtb_cxltee_stage1_evidence___024root___eval_initial__TOP__Vtiming__0(Vtb_cxltee_stage1_evidence___024root* vlSelf);
VlCoroutine Vtb_cxltee_stage1_evidence___024root___eval_initial__TOP__Vtiming__1(Vtb_cxltee_stage1_evidence___024root* vlSelf);

void Vtb_cxltee_stage1_evidence___024root___eval_initial(Vtb_cxltee_stage1_evidence___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_stage1_evidence__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_stage1_evidence___024root___eval_initial\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    Vtb_cxltee_stage1_evidence___024root___eval_initial__TOP__Vtiming__0(vlSelf);
    Vtb_cxltee_stage1_evidence___024root___eval_initial__TOP__Vtiming__1(vlSelf);
    vlSelfRef.__Vtrigprevexpr___TOP__tb_cxltee_stage1_evidence__DOT__clk__0 
        = vlSelfRef.tb_cxltee_stage1_evidence__DOT__clk;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_cxltee_stage1_evidence__DOT__rst_n__0 
        = vlSelfRef.tb_cxltee_stage1_evidence__DOT__rst_n;
}

VL_INLINE_OPT VlCoroutine Vtb_cxltee_stage1_evidence___024root___eval_initial__TOP__Vtiming__1(Vtb_cxltee_stage1_evidence___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_stage1_evidence__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_stage1_evidence___024root___eval_initial__TOP__Vtiming__1\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    while (1U) {
        co_await vlSelfRef.__VdlySched.delay(0x1388ULL, 
                                             nullptr, 
                                             "hardware_test_design/common/rv64/tb/tb_cxltee_stage1_evidence.sv", 
                                             6);
        vlSelfRef.__VdlyVal__tb_cxltee_stage1_evidence__DOT__clk__v0 
            = (1U & (~ (IData)(vlSelfRef.tb_cxltee_stage1_evidence__DOT__clk)));
        vlSelfRef.__VdlySet__tb_cxltee_stage1_evidence__DOT__clk__v0 = 1U;
    }
}

void Vtb_cxltee_stage1_evidence___024root___eval_act(Vtb_cxltee_stage1_evidence___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_stage1_evidence__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_stage1_evidence___024root___eval_act\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
}

void Vtb_cxltee_stage1_evidence___024root___nba_sequent__TOP__0(Vtb_cxltee_stage1_evidence___024root* vlSelf);
void Vtb_cxltee_stage1_evidence___024root___nba_sequent__TOP__1(Vtb_cxltee_stage1_evidence___024root* vlSelf);

void Vtb_cxltee_stage1_evidence___024root___eval_nba(Vtb_cxltee_stage1_evidence___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_stage1_evidence__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_stage1_evidence___024root___eval_nba\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        Vtb_cxltee_stage1_evidence___024root___nba_sequent__TOP__0(vlSelf);
    }
    if ((2ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        Vtb_cxltee_stage1_evidence___024root___nba_sequent__TOP__1(vlSelf);
    }
}

extern const VlWide<12>/*383:0*/ Vtb_cxltee_stage1_evidence__ConstPool__CONST_h997e551f_0;

VL_INLINE_OPT void Vtb_cxltee_stage1_evidence___024root___nba_sequent__TOP__0(Vtb_cxltee_stage1_evidence___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_stage1_evidence__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_stage1_evidence___024root___nba_sequent__TOP__0\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if (vlSelfRef.tb_cxltee_stage1_evidence__DOT__rst_n) {
        if (((IData)(vlSelfRef.tb_cxltee_stage1_evidence__DOT__session_revoke) 
             | (IData)(vlSelfRef.tb_cxltee_stage1_evidence__DOT__security_zeroize))) {
            vlSelfRef.tb_cxltee_stage1_evidence__DOT__authorized_session_id = 0ULL;
            vlSelfRef.tb_cxltee_stage1_evidence__DOT__attestation_authorized = 0U;
        } else if (vlSelfRef.tb_cxltee_stage1_evidence__DOT__attestation_commit) {
            vlSelfRef.tb_cxltee_stage1_evidence__DOT__authorized_session_id 
                = (((3U != (IData)(vlSelfRef.tb_cxltee_stage1_evidence__DOT__policy_state)) 
                    & (4U != (IData)(vlSelfRef.tb_cxltee_stage1_evidence__DOT__policy_state)))
                    ? 0ULL : ((IData)(vlSelfRef.tb_cxltee_stage1_evidence__DOT__attestation_allow)
                               ? (((0ULL == vlSelfRef.tb_cxltee_stage1_evidence__DOT__current_session_id) 
                                   | (vlSelfRef.tb_cxltee_stage1_evidence__DOT__attested_session_id 
                                      != vlSelfRef.tb_cxltee_stage1_evidence__DOT__current_session_id))
                                   ? 0ULL : vlSelfRef.tb_cxltee_stage1_evidence__DOT__current_session_id)
                               : 0ULL));
            vlSelfRef.tb_cxltee_stage1_evidence__DOT__attestation_authorized 
                = ((1U & (~ ((3U != (IData)(vlSelfRef.tb_cxltee_stage1_evidence__DOT__policy_state)) 
                             & (4U != (IData)(vlSelfRef.tb_cxltee_stage1_evidence__DOT__policy_state))))) 
                   && ((IData)(vlSelfRef.tb_cxltee_stage1_evidence__DOT__attestation_allow) 
                       && (1U & (~ ((0ULL == vlSelfRef.tb_cxltee_stage1_evidence__DOT__current_session_id) 
                                    | (vlSelfRef.tb_cxltee_stage1_evidence__DOT__attested_session_id 
                                       != vlSelfRef.tb_cxltee_stage1_evidence__DOT__current_session_id))))));
        }
        if (vlSelfRef.tb_cxltee_stage1_evidence__DOT__measurement_commit) {
            if ((((2U != (IData)(vlSelfRef.tb_cxltee_stage1_evidence__DOT__policy_state)) 
                  | (IData)(vlSelfRef.tb_cxltee_stage1_evidence__DOT__dut__DOT__measurement_locked)) 
                 | (0U == ((((((((((((Vtb_cxltee_stage1_evidence__ConstPool__CONST_h997e551f_0[0U] 
                                      ^ vlSelfRef.tb_cxltee_stage1_evidence__DOT__measurement_digest_in[0U]) 
                                     | (Vtb_cxltee_stage1_evidence__ConstPool__CONST_h997e551f_0[1U] 
                                        ^ vlSelfRef.tb_cxltee_stage1_evidence__DOT__measurement_digest_in[1U])) 
                                    | (Vtb_cxltee_stage1_evidence__ConstPool__CONST_h997e551f_0[2U] 
                                       ^ vlSelfRef.tb_cxltee_stage1_evidence__DOT__measurement_digest_in[2U])) 
                                   | (Vtb_cxltee_stage1_evidence__ConstPool__CONST_h997e551f_0[3U] 
                                      ^ vlSelfRef.tb_cxltee_stage1_evidence__DOT__measurement_digest_in[3U])) 
                                  | (Vtb_cxltee_stage1_evidence__ConstPool__CONST_h997e551f_0[4U] 
                                     ^ vlSelfRef.tb_cxltee_stage1_evidence__DOT__measurement_digest_in[4U])) 
                                 | (Vtb_cxltee_stage1_evidence__ConstPool__CONST_h997e551f_0[5U] 
                                    ^ vlSelfRef.tb_cxltee_stage1_evidence__DOT__measurement_digest_in[5U])) 
                                | (Vtb_cxltee_stage1_evidence__ConstPool__CONST_h997e551f_0[6U] 
                                   ^ vlSelfRef.tb_cxltee_stage1_evidence__DOT__measurement_digest_in[6U])) 
                               | (Vtb_cxltee_stage1_evidence__ConstPool__CONST_h997e551f_0[7U] 
                                  ^ vlSelfRef.tb_cxltee_stage1_evidence__DOT__measurement_digest_in[7U])) 
                              | (Vtb_cxltee_stage1_evidence__ConstPool__CONST_h997e551f_0[8U] 
                                 ^ vlSelfRef.tb_cxltee_stage1_evidence__DOT__measurement_digest_in[8U])) 
                             | (Vtb_cxltee_stage1_evidence__ConstPool__CONST_h997e551f_0[9U] 
                                ^ vlSelfRef.tb_cxltee_stage1_evidence__DOT__measurement_digest_in[9U])) 
                            | (Vtb_cxltee_stage1_evidence__ConstPool__CONST_h997e551f_0[0xaU] 
                               ^ vlSelfRef.tb_cxltee_stage1_evidence__DOT__measurement_digest_in[0xaU])) 
                           | (Vtb_cxltee_stage1_evidence__ConstPool__CONST_h997e551f_0[0xbU] 
                              ^ vlSelfRef.tb_cxltee_stage1_evidence__DOT__measurement_digest_in[0xbU]))))) {
                vlSelfRef.tb_cxltee_stage1_evidence__DOT__evidence_error = 1U;
            } else {
                vlSelfRef.tb_cxltee_stage1_evidence__DOT__dut__DOT__measurement_locked = 1U;
                vlSelfRef.tb_cxltee_stage1_evidence__DOT__runtime_measurement_valid = 1U;
                vlSelfRef.tb_cxltee_stage1_evidence__DOT__runtime_measurement_digest[0U] 
                    = vlSelfRef.tb_cxltee_stage1_evidence__DOT__measurement_digest_in[0U];
                vlSelfRef.tb_cxltee_stage1_evidence__DOT__runtime_measurement_digest[1U] 
                    = vlSelfRef.tb_cxltee_stage1_evidence__DOT__measurement_digest_in[1U];
                vlSelfRef.tb_cxltee_stage1_evidence__DOT__runtime_measurement_digest[2U] 
                    = vlSelfRef.tb_cxltee_stage1_evidence__DOT__measurement_digest_in[2U];
                vlSelfRef.tb_cxltee_stage1_evidence__DOT__runtime_measurement_digest[3U] 
                    = vlSelfRef.tb_cxltee_stage1_evidence__DOT__measurement_digest_in[3U];
                vlSelfRef.tb_cxltee_stage1_evidence__DOT__runtime_measurement_digest[4U] 
                    = vlSelfRef.tb_cxltee_stage1_evidence__DOT__measurement_digest_in[4U];
                vlSelfRef.tb_cxltee_stage1_evidence__DOT__runtime_measurement_digest[5U] 
                    = vlSelfRef.tb_cxltee_stage1_evidence__DOT__measurement_digest_in[5U];
                vlSelfRef.tb_cxltee_stage1_evidence__DOT__runtime_measurement_digest[6U] 
                    = vlSelfRef.tb_cxltee_stage1_evidence__DOT__measurement_digest_in[6U];
                vlSelfRef.tb_cxltee_stage1_evidence__DOT__runtime_measurement_digest[7U] 
                    = vlSelfRef.tb_cxltee_stage1_evidence__DOT__measurement_digest_in[7U];
                vlSelfRef.tb_cxltee_stage1_evidence__DOT__runtime_measurement_digest[8U] 
                    = vlSelfRef.tb_cxltee_stage1_evidence__DOT__measurement_digest_in[8U];
                vlSelfRef.tb_cxltee_stage1_evidence__DOT__runtime_measurement_digest[9U] 
                    = vlSelfRef.tb_cxltee_stage1_evidence__DOT__measurement_digest_in[9U];
                vlSelfRef.tb_cxltee_stage1_evidence__DOT__runtime_measurement_digest[0xaU] 
                    = vlSelfRef.tb_cxltee_stage1_evidence__DOT__measurement_digest_in[0xaU];
                vlSelfRef.tb_cxltee_stage1_evidence__DOT__runtime_measurement_digest[0xbU] 
                    = vlSelfRef.tb_cxltee_stage1_evidence__DOT__measurement_digest_in[0xbU];
                vlSelfRef.tb_cxltee_stage1_evidence__DOT__runtime_security_version 
                    = vlSelfRef.tb_cxltee_stage1_evidence__DOT__security_version_in;
            }
        }
        if (vlSelfRef.tb_cxltee_stage1_evidence__DOT__debug_commit) {
            if (((2U != (IData)(vlSelfRef.tb_cxltee_stage1_evidence__DOT__policy_state)) 
                 | (IData)(vlSelfRef.tb_cxltee_stage1_evidence__DOT__dut__DOT__debug_locked))) {
                vlSelfRef.tb_cxltee_stage1_evidence__DOT__evidence_error = 1U;
            } else {
                vlSelfRef.tb_cxltee_stage1_evidence__DOT__dut__DOT__debug_locked = 1U;
                vlSelfRef.tb_cxltee_stage1_evidence__DOT__debug_policy_ok 
                    = vlSelfRef.tb_cxltee_stage1_evidence__DOT__debug_allow;
            }
        }
        if ((1U & (~ ((IData)(vlSelfRef.tb_cxltee_stage1_evidence__DOT__session_revoke) 
                      | (IData)(vlSelfRef.tb_cxltee_stage1_evidence__DOT__security_zeroize))))) {
            if (vlSelfRef.tb_cxltee_stage1_evidence__DOT__attestation_commit) {
                if (((3U != (IData)(vlSelfRef.tb_cxltee_stage1_evidence__DOT__policy_state)) 
                     & (4U != (IData)(vlSelfRef.tb_cxltee_stage1_evidence__DOT__policy_state)))) {
                    vlSelfRef.tb_cxltee_stage1_evidence__DOT__evidence_error = 1U;
                } else if (vlSelfRef.tb_cxltee_stage1_evidence__DOT__attestation_allow) {
                    if (((0ULL == vlSelfRef.tb_cxltee_stage1_evidence__DOT__current_session_id) 
                         | (vlSelfRef.tb_cxltee_stage1_evidence__DOT__attested_session_id 
                            != vlSelfRef.tb_cxltee_stage1_evidence__DOT__current_session_id))) {
                        vlSelfRef.tb_cxltee_stage1_evidence__DOT__evidence_error = 1U;
                    }
                }
            }
        }
    } else {
        vlSelfRef.tb_cxltee_stage1_evidence__DOT__authorized_session_id = 0ULL;
        vlSelfRef.tb_cxltee_stage1_evidence__DOT__attestation_authorized = 0U;
        vlSelfRef.tb_cxltee_stage1_evidence__DOT__dut__DOT__measurement_locked = 0U;
        vlSelfRef.tb_cxltee_stage1_evidence__DOT__dut__DOT__debug_locked = 0U;
        vlSelfRef.tb_cxltee_stage1_evidence__DOT__runtime_measurement_valid = 0U;
        vlSelfRef.tb_cxltee_stage1_evidence__DOT__runtime_measurement_digest[0U] 
            = Vtb_cxltee_stage1_evidence__ConstPool__CONST_h997e551f_0[0U];
        vlSelfRef.tb_cxltee_stage1_evidence__DOT__runtime_measurement_digest[1U] 
            = Vtb_cxltee_stage1_evidence__ConstPool__CONST_h997e551f_0[1U];
        vlSelfRef.tb_cxltee_stage1_evidence__DOT__runtime_measurement_digest[2U] 
            = Vtb_cxltee_stage1_evidence__ConstPool__CONST_h997e551f_0[2U];
        vlSelfRef.tb_cxltee_stage1_evidence__DOT__runtime_measurement_digest[3U] 
            = Vtb_cxltee_stage1_evidence__ConstPool__CONST_h997e551f_0[3U];
        vlSelfRef.tb_cxltee_stage1_evidence__DOT__runtime_measurement_digest[4U] 
            = Vtb_cxltee_stage1_evidence__ConstPool__CONST_h997e551f_0[4U];
        vlSelfRef.tb_cxltee_stage1_evidence__DOT__runtime_measurement_digest[5U] 
            = Vtb_cxltee_stage1_evidence__ConstPool__CONST_h997e551f_0[5U];
        vlSelfRef.tb_cxltee_stage1_evidence__DOT__runtime_measurement_digest[6U] 
            = Vtb_cxltee_stage1_evidence__ConstPool__CONST_h997e551f_0[6U];
        vlSelfRef.tb_cxltee_stage1_evidence__DOT__runtime_measurement_digest[7U] 
            = Vtb_cxltee_stage1_evidence__ConstPool__CONST_h997e551f_0[7U];
        vlSelfRef.tb_cxltee_stage1_evidence__DOT__runtime_measurement_digest[8U] 
            = Vtb_cxltee_stage1_evidence__ConstPool__CONST_h997e551f_0[8U];
        vlSelfRef.tb_cxltee_stage1_evidence__DOT__runtime_measurement_digest[9U] 
            = Vtb_cxltee_stage1_evidence__ConstPool__CONST_h997e551f_0[9U];
        vlSelfRef.tb_cxltee_stage1_evidence__DOT__runtime_measurement_digest[0xaU] 
            = Vtb_cxltee_stage1_evidence__ConstPool__CONST_h997e551f_0[0xaU];
        vlSelfRef.tb_cxltee_stage1_evidence__DOT__runtime_measurement_digest[0xbU] 
            = Vtb_cxltee_stage1_evidence__ConstPool__CONST_h997e551f_0[0xbU];
        vlSelfRef.tb_cxltee_stage1_evidence__DOT__runtime_security_version = 0U;
        vlSelfRef.tb_cxltee_stage1_evidence__DOT__debug_policy_ok = 0U;
        vlSelfRef.tb_cxltee_stage1_evidence__DOT__evidence_error = 0U;
    }
}

VL_INLINE_OPT void Vtb_cxltee_stage1_evidence___024root___nba_sequent__TOP__1(Vtb_cxltee_stage1_evidence___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_stage1_evidence__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_stage1_evidence___024root___nba_sequent__TOP__1\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if (vlSelfRef.__VdlySet__tb_cxltee_stage1_evidence__DOT__clk__v0) {
        vlSelfRef.__VdlySet__tb_cxltee_stage1_evidence__DOT__clk__v0 = 0U;
        vlSelfRef.tb_cxltee_stage1_evidence__DOT__clk 
            = vlSelfRef.__VdlyVal__tb_cxltee_stage1_evidence__DOT__clk__v0;
    }
}

void Vtb_cxltee_stage1_evidence___024root___timing_resume(Vtb_cxltee_stage1_evidence___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_stage1_evidence__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_stage1_evidence___024root___timing_resume\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((4ULL & vlSelfRef.__VactTriggered.word(0U))) {
        vlSelfRef.__VtrigSched_h49ca900a__0.resume(
                                                   "@(negedge tb_cxltee_stage1_evidence.clk)");
    }
    if ((2ULL & vlSelfRef.__VactTriggered.word(0U))) {
        vlSelfRef.__VdlySched.resume();
    }
}

void Vtb_cxltee_stage1_evidence___024root___timing_commit(Vtb_cxltee_stage1_evidence___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_stage1_evidence__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_stage1_evidence___024root___timing_commit\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((! (4ULL & vlSelfRef.__VactTriggered.word(0U)))) {
        vlSelfRef.__VtrigSched_h49ca900a__0.commit(
                                                   "@(negedge tb_cxltee_stage1_evidence.clk)");
    }
}

void Vtb_cxltee_stage1_evidence___024root___eval_triggers__act(Vtb_cxltee_stage1_evidence___024root* vlSelf);

bool Vtb_cxltee_stage1_evidence___024root___eval_phase__act(Vtb_cxltee_stage1_evidence___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_stage1_evidence__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_stage1_evidence___024root___eval_phase__act\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Init
    VlTriggerVec<3> __VpreTriggered;
    CData/*0:0*/ __VactExecute;
    // Body
    Vtb_cxltee_stage1_evidence___024root___eval_triggers__act(vlSelf);
    Vtb_cxltee_stage1_evidence___024root___timing_commit(vlSelf);
    __VactExecute = vlSelfRef.__VactTriggered.any();
    if (__VactExecute) {
        __VpreTriggered.andNot(vlSelfRef.__VactTriggered, vlSelfRef.__VnbaTriggered);
        vlSelfRef.__VnbaTriggered.thisOr(vlSelfRef.__VactTriggered);
        Vtb_cxltee_stage1_evidence___024root___timing_resume(vlSelf);
        Vtb_cxltee_stage1_evidence___024root___eval_act(vlSelf);
    }
    return (__VactExecute);
}

bool Vtb_cxltee_stage1_evidence___024root___eval_phase__nba(Vtb_cxltee_stage1_evidence___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_stage1_evidence__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_stage1_evidence___024root___eval_phase__nba\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Init
    CData/*0:0*/ __VnbaExecute;
    // Body
    __VnbaExecute = vlSelfRef.__VnbaTriggered.any();
    if (__VnbaExecute) {
        Vtb_cxltee_stage1_evidence___024root___eval_nba(vlSelf);
        vlSelfRef.__VnbaTriggered.clear();
    }
    return (__VnbaExecute);
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_cxltee_stage1_evidence___024root___dump_triggers__nba(Vtb_cxltee_stage1_evidence___024root* vlSelf);
#endif  // VL_DEBUG
#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_cxltee_stage1_evidence___024root___dump_triggers__act(Vtb_cxltee_stage1_evidence___024root* vlSelf);
#endif  // VL_DEBUG

void Vtb_cxltee_stage1_evidence___024root___eval(Vtb_cxltee_stage1_evidence___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_stage1_evidence__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_stage1_evidence___024root___eval\n"); );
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
            Vtb_cxltee_stage1_evidence___024root___dump_triggers__nba(vlSelf);
#endif
            VL_FATAL_MT("hardware_test_design/common/rv64/tb/tb_cxltee_stage1_evidence.sv", 3, "", "NBA region did not converge.");
        }
        __VnbaIterCount = ((IData)(1U) + __VnbaIterCount);
        __VnbaContinue = 0U;
        vlSelfRef.__VactIterCount = 0U;
        vlSelfRef.__VactContinue = 1U;
        while (vlSelfRef.__VactContinue) {
            if (VL_UNLIKELY((0x64U < vlSelfRef.__VactIterCount))) {
#ifdef VL_DEBUG
                Vtb_cxltee_stage1_evidence___024root___dump_triggers__act(vlSelf);
#endif
                VL_FATAL_MT("hardware_test_design/common/rv64/tb/tb_cxltee_stage1_evidence.sv", 3, "", "Active region did not converge.");
            }
            vlSelfRef.__VactIterCount = ((IData)(1U) 
                                         + vlSelfRef.__VactIterCount);
            vlSelfRef.__VactContinue = 0U;
            if (Vtb_cxltee_stage1_evidence___024root___eval_phase__act(vlSelf)) {
                vlSelfRef.__VactContinue = 1U;
            }
        }
        if (Vtb_cxltee_stage1_evidence___024root___eval_phase__nba(vlSelf)) {
            __VnbaContinue = 1U;
        }
    }
}

#ifdef VL_DEBUG
void Vtb_cxltee_stage1_evidence___024root___eval_debug_assertions(Vtb_cxltee_stage1_evidence___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_stage1_evidence__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_stage1_evidence___024root___eval_debug_assertions\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
}
#endif  // VL_DEBUG
