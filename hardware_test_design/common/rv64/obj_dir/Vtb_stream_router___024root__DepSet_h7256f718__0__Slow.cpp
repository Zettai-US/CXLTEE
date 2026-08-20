// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_stream_router.h for the primary calling header

#include "Vtb_stream_router__pch.h"
#include "Vtb_stream_router___024root.h"

VL_ATTR_COLD void Vtb_stream_router___024root___eval_static__TOP(Vtb_stream_router___024root* vlSelf);

VL_ATTR_COLD void Vtb_stream_router___024root___eval_static(Vtb_stream_router___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_stream_router__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_stream_router___024root___eval_static\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    Vtb_stream_router___024root___eval_static__TOP(vlSelf);
}

extern const VlWide<16>/*511:0*/ Vtb_stream_router__ConstPool__CONST_h93e1b771_0;

VL_ATTR_COLD void Vtb_stream_router___024root___eval_static__TOP(Vtb_stream_router___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_stream_router__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_stream_router___024root___eval_static__TOP\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Init
    IData/*31:0*/ tb_stream_router__DOT__test_num;
    tb_stream_router__DOT__test_num = 0;
    // Body
    vlSelfRef.tb_stream_router__DOT__clk = 0U;
    vlSelfRef.tb_stream_router__DOT__rst_n = 0U;
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0U] = 
        Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[1U] = 
        Vtb_stream_router__ConstPool__CONST_h93e1b771_0[1U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[2U] = 
        Vtb_stream_router__ConstPool__CONST_h93e1b771_0[2U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[3U] = 
        Vtb_stream_router__ConstPool__CONST_h93e1b771_0[3U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[4U] = 
        Vtb_stream_router__ConstPool__CONST_h93e1b771_0[4U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[5U] = 
        Vtb_stream_router__ConstPool__CONST_h93e1b771_0[5U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[6U] = 
        Vtb_stream_router__ConstPool__CONST_h93e1b771_0[6U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[7U] = 
        Vtb_stream_router__ConstPool__CONST_h93e1b771_0[7U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[8U] = 
        Vtb_stream_router__ConstPool__CONST_h93e1b771_0[8U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[9U] = 
        Vtb_stream_router__ConstPool__CONST_h93e1b771_0[9U];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xaU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xaU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xbU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xbU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xcU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xcU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xdU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xdU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xeU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xeU];
    vlSelfRef.tb_stream_router__DOT__wi_wdata[0xfU] 
        = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xfU];
    vlSelfRef.tb_stream_router__DOT__spill_writes = 0U;
    vlSelfRef.tb_stream_router__DOT__spill_reads = 0U;
    vlSelfRef.tb_stream_router__DOT__sp_b_pending = 0U;
    vlSelfRef.tb_stream_router__DOT__sp_r_pending = 0U;
    vlSelfRef.tb_stream_router__DOT__errors = 0U;
    tb_stream_router__DOT__test_num = 0U;
}

VL_ATTR_COLD void Vtb_stream_router___024root___eval_final(Vtb_stream_router___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_stream_router__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_stream_router___024root___eval_final\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_stream_router___024root___dump_triggers__stl(Vtb_stream_router___024root* vlSelf);
#endif  // VL_DEBUG
VL_ATTR_COLD bool Vtb_stream_router___024root___eval_phase__stl(Vtb_stream_router___024root* vlSelf);

VL_ATTR_COLD void Vtb_stream_router___024root___eval_settle(Vtb_stream_router___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_stream_router__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_stream_router___024root___eval_settle\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Init
    IData/*31:0*/ __VstlIterCount;
    CData/*0:0*/ __VstlContinue;
    // Body
    __VstlIterCount = 0U;
    vlSelfRef.__VstlFirstIteration = 1U;
    __VstlContinue = 1U;
    while (__VstlContinue) {
        if (VL_UNLIKELY((0x64U < __VstlIterCount))) {
#ifdef VL_DEBUG
            Vtb_stream_router___024root___dump_triggers__stl(vlSelf);
#endif
            VL_FATAL_MT("tb/tb_stream_router.sv", 19, "", "Settle region did not converge.");
        }
        __VstlIterCount = ((IData)(1U) + __VstlIterCount);
        __VstlContinue = 0U;
        if (Vtb_stream_router___024root___eval_phase__stl(vlSelf)) {
            __VstlContinue = 1U;
        }
        vlSelfRef.__VstlFirstIteration = 0U;
    }
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_stream_router___024root___dump_triggers__stl(Vtb_stream_router___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_stream_router__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_stream_router___024root___dump_triggers__stl\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1U & (~ vlSelfRef.__VstlTriggered.any()))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelfRef.__VstlTriggered.word(0U))) {
        VL_DBG_MSGF("         'stl' region trigger index 0 is active: Internal 'stl' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD void Vtb_stream_router___024root___stl_sequent__TOP__0(Vtb_stream_router___024root* vlSelf);

VL_ATTR_COLD void Vtb_stream_router___024root___eval_stl(Vtb_stream_router___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_stream_router__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_stream_router___024root___eval_stl\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1ULL & vlSelfRef.__VstlTriggered.word(0U))) {
        Vtb_stream_router___024root___stl_sequent__TOP__0(vlSelf);
    }
}

VL_ATTR_COLD void Vtb_stream_router___024root___stl_sequent__TOP__0(Vtb_stream_router___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_stream_router__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_stream_router___024root___stl_sequent__TOP__0\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_empty 
        = (0U == (IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_count));
    vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_lo_wm 
        = (2U >= (IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_count));
    vlSelfRef.tb_stream_router__DOT__dut__DOT__spill_empty 
        = (0U == (IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__sp_count));
    vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_full 
        = (0x10U == (IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_count));
    vlSelfRef.tb_stream_router__DOT__rs_arready = (1U 
                                                   & (~ (IData)(vlSelfRef.tb_stream_router__DOT__rs_rvalid)));
    vlSelfRef.tb_stream_router__DOT__dut__DOT__wi_route_spill 
        = ((~ ((0x40U == (IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__sp_count)) 
               | (IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__sp_in_flight))) 
           & (0x10U == (IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_count)));
    vlSelfRef.tb_stream_router__DOT__wi_awready = ((IData)(vlSelfRef.tb_stream_router__DOT__wi_awvalid) 
                                                   & ((IData)(vlSelfRef.tb_stream_router__DOT__wi_wvalid) 
                                                      & ((0x10U 
                                                          != (IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_count)) 
                                                         | (IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__wi_route_spill))));
}

VL_ATTR_COLD void Vtb_stream_router___024root___eval_triggers__stl(Vtb_stream_router___024root* vlSelf);

VL_ATTR_COLD bool Vtb_stream_router___024root___eval_phase__stl(Vtb_stream_router___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_stream_router__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_stream_router___024root___eval_phase__stl\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Init
    CData/*0:0*/ __VstlExecute;
    // Body
    Vtb_stream_router___024root___eval_triggers__stl(vlSelf);
    __VstlExecute = vlSelfRef.__VstlTriggered.any();
    if (__VstlExecute) {
        Vtb_stream_router___024root___eval_stl(vlSelf);
    }
    return (__VstlExecute);
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_stream_router___024root___dump_triggers__act(Vtb_stream_router___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_stream_router__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_stream_router___024root___dump_triggers__act\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1U & (~ vlSelfRef.__VactTriggered.any()))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelfRef.__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 0 is active: @(posedge tb_stream_router.clk)\n");
    }
    if ((2ULL & vlSelfRef.__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 1 is active: @(posedge tb_stream_router.clk or negedge tb_stream_router.rst_n)\n");
    }
    if ((4ULL & vlSelfRef.__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 2 is active: @(negedge tb_stream_router.clk)\n");
    }
    if ((8ULL & vlSelfRef.__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 3 is active: @([true] __VdlySched.awaitingCurrentTime())\n");
    }
}
#endif  // VL_DEBUG

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_stream_router___024root___dump_triggers__nba(Vtb_stream_router___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_stream_router__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_stream_router___024root___dump_triggers__nba\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1U & (~ vlSelfRef.__VnbaTriggered.any()))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 0 is active: @(posedge tb_stream_router.clk)\n");
    }
    if ((2ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 1 is active: @(posedge tb_stream_router.clk or negedge tb_stream_router.rst_n)\n");
    }
    if ((4ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 2 is active: @(negedge tb_stream_router.clk)\n");
    }
    if ((8ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 3 is active: @([true] __VdlySched.awaitingCurrentTime())\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD void Vtb_stream_router___024root___ctor_var_reset(Vtb_stream_router___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_stream_router__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_stream_router___024root___ctor_var_reset\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelf->tb_stream_router__DOT__clk = VL_RAND_RESET_I(1);
    vlSelf->tb_stream_router__DOT__rst_n = VL_RAND_RESET_I(1);
    vlSelf->tb_stream_router__DOT__wi_awvalid = VL_RAND_RESET_I(1);
    vlSelf->tb_stream_router__DOT__wi_awready = VL_RAND_RESET_I(1);
    vlSelf->tb_stream_router__DOT__wi_wvalid = VL_RAND_RESET_I(1);
    VL_RAND_RESET_W(512, vlSelf->tb_stream_router__DOT__wi_wdata);
    vlSelf->tb_stream_router__DOT__wi_bready = VL_RAND_RESET_I(1);
    vlSelf->tb_stream_router__DOT__rs_arvalid = VL_RAND_RESET_I(1);
    vlSelf->tb_stream_router__DOT__rs_arready = VL_RAND_RESET_I(1);
    vlSelf->tb_stream_router__DOT__rs_rvalid = VL_RAND_RESET_I(1);
    vlSelf->tb_stream_router__DOT__rs_rready = VL_RAND_RESET_I(1);
    VL_RAND_RESET_W(512, vlSelf->tb_stream_router__DOT__rs_rdata);
    vlSelf->tb_stream_router__DOT__rs_rresp = VL_RAND_RESET_I(2);
    vlSelf->tb_stream_router__DOT__sp_awvalid = VL_RAND_RESET_I(1);
    vlSelf->tb_stream_router__DOT__sp_awaddr = VL_RAND_RESET_Q(52);
    vlSelf->tb_stream_router__DOT__sp_wvalid = VL_RAND_RESET_I(1);
    VL_RAND_RESET_W(512, vlSelf->tb_stream_router__DOT__sp_wdata);
    vlSelf->tb_stream_router__DOT__sp_bready = VL_RAND_RESET_I(1);
    vlSelf->tb_stream_router__DOT__sp_arvalid = VL_RAND_RESET_I(1);
    vlSelf->tb_stream_router__DOT__sp_araddr = VL_RAND_RESET_Q(52);
    vlSelf->tb_stream_router__DOT__sp_rready = VL_RAND_RESET_I(1);
    VL_RAND_RESET_W(512, vlSelf->tb_stream_router__DOT__ddr_mem.atDefault().data());
    vlSelf->tb_stream_router__DOT__spill_writes = 0;
    vlSelf->tb_stream_router__DOT__spill_reads = 0;
    vlSelf->tb_stream_router__DOT__sp_b_pending = VL_RAND_RESET_I(1);
    vlSelf->tb_stream_router__DOT__sp_r_pending = VL_RAND_RESET_I(1);
    vlSelf->tb_stream_router__DOT__sp_r_addr_lat = VL_RAND_RESET_Q(52);
    vlSelf->tb_stream_router__DOT__errors = 0;
    for (int __Vi0 = 0; __Vi0 < 16; ++__Vi0) {
        VL_RAND_RESET_W(512, vlSelf->tb_stream_router__DOT__dut__DOT__fifo_mem[__Vi0]);
    }
    vlSelf->tb_stream_router__DOT__dut__DOT__fifo_wptr = VL_RAND_RESET_I(4);
    vlSelf->tb_stream_router__DOT__dut__DOT__fifo_rptr = VL_RAND_RESET_I(4);
    vlSelf->tb_stream_router__DOT__dut__DOT__fifo_count = VL_RAND_RESET_I(5);
    vlSelf->tb_stream_router__DOT__dut__DOT__fifo_full = VL_RAND_RESET_I(1);
    vlSelf->tb_stream_router__DOT__dut__DOT__fifo_empty = VL_RAND_RESET_I(1);
    vlSelf->tb_stream_router__DOT__dut__DOT__fifo_lo_wm = VL_RAND_RESET_I(1);
    vlSelf->tb_stream_router__DOT__dut__DOT__sp_wbeat = VL_RAND_RESET_I(7);
    vlSelf->tb_stream_router__DOT__dut__DOT__sp_rbeat = VL_RAND_RESET_I(7);
    vlSelf->tb_stream_router__DOT__dut__DOT__sp_count = VL_RAND_RESET_I(7);
    vlSelf->tb_stream_router__DOT__dut__DOT__spill_empty = VL_RAND_RESET_I(1);
    vlSelf->tb_stream_router__DOT__dut__DOT__sp_in_flight = VL_RAND_RESET_I(1);
    vlSelf->tb_stream_router__DOT__dut__DOT__drain_in_flight = VL_RAND_RESET_I(1);
    vlSelf->tb_stream_router__DOT__dut__DOT__wi_route_spill = VL_RAND_RESET_I(1);
    vlSelf->tb_stream_router__DOT__dut__DOT__b_pending = VL_RAND_RESET_I(1);
    vlSelf->tb_stream_router__DOT__dut__DOT__unnamedblk1__DOT__do_fifo_push = VL_RAND_RESET_I(1);
    vlSelf->tb_stream_router__DOT__dut__DOT__unnamedblk1__DOT__do_fifo_pop = VL_RAND_RESET_I(1);
    vlSelf->tb_stream_router__DOT__dut__DOT__unnamedblk1__DOT__do_drain_push = VL_RAND_RESET_I(1);
    vlSelf->tb_stream_router__DOT__dut__DOT__unnamedblk1__DOT__count_next = VL_RAND_RESET_I(5);
    vlSelf->__Vdly__tb_stream_router__DOT__sp_wvalid = VL_RAND_RESET_I(1);
    vlSelf->__Vdly__tb_stream_router__DOT__sp_arvalid = VL_RAND_RESET_I(1);
    vlSelf->__Vdly__tb_stream_router__DOT__sp_araddr = VL_RAND_RESET_Q(52);
    vlSelf->__Vdly__tb_stream_router__DOT__dut__DOT__fifo_count = VL_RAND_RESET_I(5);
    vlSelf->__Vtrigprevexpr___TOP__tb_stream_router__DOT__clk__0 = VL_RAND_RESET_I(1);
    vlSelf->__Vtrigprevexpr___TOP__tb_stream_router__DOT__rst_n__0 = VL_RAND_RESET_I(1);
}
