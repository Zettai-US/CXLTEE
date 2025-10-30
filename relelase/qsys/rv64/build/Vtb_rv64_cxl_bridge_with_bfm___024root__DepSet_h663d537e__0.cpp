// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_rv64_cxl_bridge_with_bfm.h for the primary calling header

#include "Vtb_rv64_cxl_bridge_with_bfm__pch.h"
#include "Vtb_rv64_cxl_bridge_with_bfm___024root.h"

VL_ATTR_COLD void Vtb_rv64_cxl_bridge_with_bfm___024root___eval_initial__TOP(Vtb_rv64_cxl_bridge_with_bfm___024root* vlSelf);
VlCoroutine Vtb_rv64_cxl_bridge_with_bfm___024root___eval_initial__TOP__Vtiming__0(Vtb_rv64_cxl_bridge_with_bfm___024root* vlSelf);
VlCoroutine Vtb_rv64_cxl_bridge_with_bfm___024root___eval_initial__TOP__Vtiming__1(Vtb_rv64_cxl_bridge_with_bfm___024root* vlSelf);
VlCoroutine Vtb_rv64_cxl_bridge_with_bfm___024root___eval_initial__TOP__Vtiming__2(Vtb_rv64_cxl_bridge_with_bfm___024root* vlSelf);
VlCoroutine Vtb_rv64_cxl_bridge_with_bfm___024root___eval_initial__TOP__Vtiming__3(Vtb_rv64_cxl_bridge_with_bfm___024root* vlSelf);

void Vtb_rv64_cxl_bridge_with_bfm___024root___eval_initial(Vtb_rv64_cxl_bridge_with_bfm___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_rv64_cxl_bridge_with_bfm__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_rv64_cxl_bridge_with_bfm___024root___eval_initial\n"); );
    // Body
    Vtb_rv64_cxl_bridge_with_bfm___024root___eval_initial__TOP(vlSelf);
    vlSelf->__Vm_traceActivity[1U] = 1U;
    Vtb_rv64_cxl_bridge_with_bfm___024root___eval_initial__TOP__Vtiming__0(vlSelf);
    Vtb_rv64_cxl_bridge_with_bfm___024root___eval_initial__TOP__Vtiming__1(vlSelf);
    Vtb_rv64_cxl_bridge_with_bfm___024root___eval_initial__TOP__Vtiming__2(vlSelf);
    Vtb_rv64_cxl_bridge_with_bfm___024root___eval_initial__TOP__Vtiming__3(vlSelf);
    vlSelf->__Vtrigprevexpr___TOP__tb_rv64_cxl_bridge_with_bfm__DOT__clk__0 
        = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__clk;
    vlSelf->__Vtrigprevexpr___TOP__tb_rv64_cxl_bridge_with_bfm__DOT__rstn__0 
        = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__rstn;
    vlSelf->__Vtrigprevexpr___TOP__tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ar_pending__0 
        = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ar_pending;
}

VL_INLINE_OPT VlCoroutine Vtb_rv64_cxl_bridge_with_bfm___024root___eval_initial__TOP__Vtiming__0(Vtb_rv64_cxl_bridge_with_bfm___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_rv64_cxl_bridge_with_bfm__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_rv64_cxl_bridge_with_bfm___024root___eval_initial__TOP__Vtiming__0\n"); );
    // Body
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__clk = 0U;
    while (1U) {
        co_await vlSelf->__VdlySched.delay(0x7d0ULL, 
                                           nullptr, 
                                           "tb_rv64_cxl_bridge_with_bfm.sv", 
                                           21);
        vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__clk 
            = (1U & (~ (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__clk)));
    }
}

VL_INLINE_OPT VlCoroutine Vtb_rv64_cxl_bridge_with_bfm___024root___eval_initial__TOP__Vtiming__1(Vtb_rv64_cxl_bridge_with_bfm___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_rv64_cxl_bridge_with_bfm__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_rv64_cxl_bridge_with_bfm___024root___eval_initial__TOP__Vtiming__1\n"); );
    // Body
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__rstn = 0U;
    co_await vlSelf->__VdlySched.delay(0x186a0ULL, 
                                       nullptr, "tb_rv64_cxl_bridge_with_bfm.sv", 
                                       27);
    co_await vlSelf->__VtrigSched_hd313acee__0.trigger(0U, 
                                                       nullptr, 
                                                       "@(posedge tb_rv64_cxl_bridge_with_bfm.clk)", 
                                                       "tb_rv64_cxl_bridge_with_bfm.sv", 
                                                       28);
    vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__rstn = 1U;
    VL_WRITEF("[%0t] Reset released\n",64,VL_TIME_UNITED_Q(1000),
              -9);
}

void Vtb_rv64_cxl_bridge_with_bfm___024root___eval_act(Vtb_rv64_cxl_bridge_with_bfm___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_rv64_cxl_bridge_with_bfm__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_rv64_cxl_bridge_with_bfm___024root___eval_act\n"); );
}

void Vtb_rv64_cxl_bridge_with_bfm___024root___nba_sequent__TOP__0(Vtb_rv64_cxl_bridge_with_bfm___024root* vlSelf);

void Vtb_rv64_cxl_bridge_with_bfm___024root___eval_nba(Vtb_rv64_cxl_bridge_with_bfm___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_rv64_cxl_bridge_with_bfm__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_rv64_cxl_bridge_with_bfm___024root___eval_nba\n"); );
    // Body
    if ((1ULL & vlSelf->__VnbaTriggered.word(0U))) {
        Vtb_rv64_cxl_bridge_with_bfm___024root___nba_sequent__TOP__0(vlSelf);
        vlSelf->__Vm_traceActivity[3U] = 1U;
    }
}

void Vtb_rv64_cxl_bridge_with_bfm___024root___timing_resume(Vtb_rv64_cxl_bridge_with_bfm___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_rv64_cxl_bridge_with_bfm__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_rv64_cxl_bridge_with_bfm___024root___timing_resume\n"); );
    // Body
    if ((1ULL & vlSelf->__VactTriggered.word(0U))) {
        vlSelf->__VtrigSched_hd313acee__0.resume("@(posedge tb_rv64_cxl_bridge_with_bfm.clk)");
    }
    if ((4ULL & vlSelf->__VactTriggered.word(0U))) {
        vlSelf->__VtrigSched_h7a3aa82e__0.resume("@([changed] tb_rv64_cxl_bridge_with_bfm.rstn)");
    }
    if ((8ULL & vlSelf->__VactTriggered.word(0U))) {
        vlSelf->__VtrigSched_h8e9c3add__0.resume("@(posedge tb_rv64_cxl_bridge_with_bfm.dut.ar_pending)");
    }
    if ((2ULL & vlSelf->__VactTriggered.word(0U))) {
        vlSelf->__VdlySched.resume();
    }
}

void Vtb_rv64_cxl_bridge_with_bfm___024root___timing_commit(Vtb_rv64_cxl_bridge_with_bfm___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_rv64_cxl_bridge_with_bfm__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_rv64_cxl_bridge_with_bfm___024root___timing_commit\n"); );
    // Body
    if ((! (1ULL & vlSelf->__VactTriggered.word(0U)))) {
        vlSelf->__VtrigSched_hd313acee__0.commit("@(posedge tb_rv64_cxl_bridge_with_bfm.clk)");
    }
    if ((! (4ULL & vlSelf->__VactTriggered.word(0U)))) {
        vlSelf->__VtrigSched_h7a3aa82e__0.commit("@([changed] tb_rv64_cxl_bridge_with_bfm.rstn)");
    }
    if ((! (8ULL & vlSelf->__VactTriggered.word(0U)))) {
        vlSelf->__VtrigSched_h8e9c3add__0.commit("@(posedge tb_rv64_cxl_bridge_with_bfm.dut.ar_pending)");
    }
}

void Vtb_rv64_cxl_bridge_with_bfm___024root___eval_triggers__act(Vtb_rv64_cxl_bridge_with_bfm___024root* vlSelf);

bool Vtb_rv64_cxl_bridge_with_bfm___024root___eval_phase__act(Vtb_rv64_cxl_bridge_with_bfm___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_rv64_cxl_bridge_with_bfm__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_rv64_cxl_bridge_with_bfm___024root___eval_phase__act\n"); );
    // Init
    VlTriggerVec<4> __VpreTriggered;
    CData/*0:0*/ __VactExecute;
    // Body
    Vtb_rv64_cxl_bridge_with_bfm___024root___eval_triggers__act(vlSelf);
    Vtb_rv64_cxl_bridge_with_bfm___024root___timing_commit(vlSelf);
    __VactExecute = vlSelf->__VactTriggered.any();
    if (__VactExecute) {
        __VpreTriggered.andNot(vlSelf->__VactTriggered, vlSelf->__VnbaTriggered);
        vlSelf->__VnbaTriggered.thisOr(vlSelf->__VactTriggered);
        Vtb_rv64_cxl_bridge_with_bfm___024root___timing_resume(vlSelf);
        Vtb_rv64_cxl_bridge_with_bfm___024root___eval_act(vlSelf);
    }
    return (__VactExecute);
}

bool Vtb_rv64_cxl_bridge_with_bfm___024root___eval_phase__nba(Vtb_rv64_cxl_bridge_with_bfm___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_rv64_cxl_bridge_with_bfm__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_rv64_cxl_bridge_with_bfm___024root___eval_phase__nba\n"); );
    // Init
    CData/*0:0*/ __VnbaExecute;
    // Body
    __VnbaExecute = vlSelf->__VnbaTriggered.any();
    if (__VnbaExecute) {
        Vtb_rv64_cxl_bridge_with_bfm___024root___eval_nba(vlSelf);
        vlSelf->__VnbaTriggered.clear();
    }
    return (__VnbaExecute);
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_rv64_cxl_bridge_with_bfm___024root___dump_triggers__nba(Vtb_rv64_cxl_bridge_with_bfm___024root* vlSelf);
#endif  // VL_DEBUG
#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_rv64_cxl_bridge_with_bfm___024root___dump_triggers__act(Vtb_rv64_cxl_bridge_with_bfm___024root* vlSelf);
#endif  // VL_DEBUG

void Vtb_rv64_cxl_bridge_with_bfm___024root___eval(Vtb_rv64_cxl_bridge_with_bfm___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_rv64_cxl_bridge_with_bfm__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_rv64_cxl_bridge_with_bfm___024root___eval\n"); );
    // Init
    IData/*31:0*/ __VnbaIterCount;
    CData/*0:0*/ __VnbaContinue;
    // Body
    __VnbaIterCount = 0U;
    __VnbaContinue = 1U;
    while (__VnbaContinue) {
        if (VL_UNLIKELY((0x64U < __VnbaIterCount))) {
#ifdef VL_DEBUG
            Vtb_rv64_cxl_bridge_with_bfm___024root___dump_triggers__nba(vlSelf);
#endif
            VL_FATAL_MT("tb_rv64_cxl_bridge_with_bfm.sv", 9, "", "NBA region did not converge.");
        }
        __VnbaIterCount = ((IData)(1U) + __VnbaIterCount);
        __VnbaContinue = 0U;
        vlSelf->__VactIterCount = 0U;
        vlSelf->__VactContinue = 1U;
        while (vlSelf->__VactContinue) {
            if (VL_UNLIKELY((0x64U < vlSelf->__VactIterCount))) {
#ifdef VL_DEBUG
                Vtb_rv64_cxl_bridge_with_bfm___024root___dump_triggers__act(vlSelf);
#endif
                VL_FATAL_MT("tb_rv64_cxl_bridge_with_bfm.sv", 9, "", "Active region did not converge.");
            }
            vlSelf->__VactIterCount = ((IData)(1U) 
                                       + vlSelf->__VactIterCount);
            vlSelf->__VactContinue = 0U;
            if (Vtb_rv64_cxl_bridge_with_bfm___024root___eval_phase__act(vlSelf)) {
                vlSelf->__VactContinue = 1U;
            }
        }
        if (Vtb_rv64_cxl_bridge_with_bfm___024root___eval_phase__nba(vlSelf)) {
            __VnbaContinue = 1U;
        }
    }
}

#ifdef VL_DEBUG
void Vtb_rv64_cxl_bridge_with_bfm___024root___eval_debug_assertions(Vtb_rv64_cxl_bridge_with_bfm___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_rv64_cxl_bridge_with_bfm__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_rv64_cxl_bridge_with_bfm___024root___eval_debug_assertions\n"); );
}
#endif  // VL_DEBUG
