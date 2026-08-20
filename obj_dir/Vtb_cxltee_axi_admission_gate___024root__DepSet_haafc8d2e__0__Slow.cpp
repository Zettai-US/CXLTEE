// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_cxltee_axi_admission_gate.h for the primary calling header

#include "Vtb_cxltee_axi_admission_gate__pch.h"
#include "Vtb_cxltee_axi_admission_gate___024root.h"

VL_ATTR_COLD void Vtb_cxltee_axi_admission_gate___024root___eval_static__TOP(Vtb_cxltee_axi_admission_gate___024root* vlSelf);

VL_ATTR_COLD void Vtb_cxltee_axi_admission_gate___024root___eval_static(Vtb_cxltee_axi_admission_gate___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_axi_admission_gate__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_axi_admission_gate___024root___eval_static\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    Vtb_cxltee_axi_admission_gate___024root___eval_static__TOP(vlSelf);
}

VL_ATTR_COLD void Vtb_cxltee_axi_admission_gate___024root___eval_static__TOP(Vtb_cxltee_axi_admission_gate___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_axi_admission_gate__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_axi_admission_gate___024root___eval_static__TOP\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__clk = 0U;
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__rst_n = 0U;
}

VL_ATTR_COLD void Vtb_cxltee_axi_admission_gate___024root___eval_final(Vtb_cxltee_axi_admission_gate___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_axi_admission_gate__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_axi_admission_gate___024root___eval_final\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_cxltee_axi_admission_gate___024root___dump_triggers__stl(Vtb_cxltee_axi_admission_gate___024root* vlSelf);
#endif  // VL_DEBUG
VL_ATTR_COLD bool Vtb_cxltee_axi_admission_gate___024root___eval_phase__stl(Vtb_cxltee_axi_admission_gate___024root* vlSelf);

VL_ATTR_COLD void Vtb_cxltee_axi_admission_gate___024root___eval_settle(Vtb_cxltee_axi_admission_gate___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_axi_admission_gate__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_axi_admission_gate___024root___eval_settle\n"); );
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
            Vtb_cxltee_axi_admission_gate___024root___dump_triggers__stl(vlSelf);
#endif
            VL_FATAL_MT("hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 3, "", "Settle region did not converge.");
        }
        __VstlIterCount = ((IData)(1U) + __VstlIterCount);
        __VstlContinue = 0U;
        if (Vtb_cxltee_axi_admission_gate___024root___eval_phase__stl(vlSelf)) {
            __VstlContinue = 1U;
        }
        vlSelfRef.__VstlFirstIteration = 0U;
    }
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_cxltee_axi_admission_gate___024root___dump_triggers__stl(Vtb_cxltee_axi_admission_gate___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_axi_admission_gate__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_axi_admission_gate___024root___dump_triggers__stl\n"); );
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

VL_ATTR_COLD void Vtb_cxltee_axi_admission_gate___024root___stl_sequent__TOP__0(Vtb_cxltee_axi_admission_gate___024root* vlSelf);

VL_ATTR_COLD void Vtb_cxltee_axi_admission_gate___024root___eval_stl(Vtb_cxltee_axi_admission_gate___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_axi_admission_gate__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_axi_admission_gate___024root___eval_stl\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1ULL & vlSelfRef.__VstlTriggered.word(0U))) {
        Vtb_cxltee_axi_admission_gate___024root___stl_sequent__TOP__0(vlSelf);
    }
}

VL_ATTR_COLD void Vtb_cxltee_axi_admission_gate___024root___stl_sequent__TOP__0(Vtb_cxltee_axi_admission_gate___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_axi_admission_gate__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_axi_admission_gate___024root___stl_sequent__TOP__0\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if (vlSelfRef.tb_cxltee_axi_admission_gate__DOT__dut__DOT__read_admitted) {
        vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_rdata 
            = vlSelfRef.tb_cxltee_axi_admission_gate__DOT__m_rdata;
        vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_rresp 
            = vlSelfRef.tb_cxltee_axi_admission_gate__DOT__m_rresp;
        vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_rid 
            = vlSelfRef.tb_cxltee_axi_admission_gate__DOT__m_rid;
        vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_rlast 
            = vlSelfRef.tb_cxltee_axi_admission_gate__DOT__m_rlast;
    } else {
        vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_rdata = 0U;
        vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_rresp = 3U;
        vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_rid 
            = vlSelfRef.tb_cxltee_axi_admission_gate__DOT__dut__DOT__denied_read_id;
        vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_rlast 
            = (1U == (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__dut__DOT__read_beats_left));
    }
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_awready 
        = (1U & ((~ (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__write_busy)) 
                 & ((~ (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__write_permit)) 
                    | (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__m_awready))));
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__m_awvalid 
        = ((~ (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__write_busy)) 
           & ((IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_awvalid) 
              & (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__write_permit)));
    if (vlSelfRef.tb_cxltee_axi_admission_gate__DOT__dut__DOT__write_admitted) {
        vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_bid 
            = vlSelfRef.tb_cxltee_axi_admission_gate__DOT__m_bid;
        vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_bresp 
            = ((IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__dut__DOT__write_protocol_error)
                ? 3U : (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__m_bresp));
    } else {
        vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_bid 
            = vlSelfRef.tb_cxltee_axi_admission_gate__DOT__dut__DOT__denied_write_id;
        vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_bresp = 3U;
    }
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_arready 
        = (1U & ((~ (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__read_busy)) 
                 & ((~ (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__read_permit)) 
                    | (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__m_arready))));
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__m_arvalid 
        = ((~ (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__read_busy)) 
           & ((IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__read_permit) 
              & (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_arvalid)));
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_rvalid 
        = ((IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__read_busy) 
           & ((~ (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__dut__DOT__read_admitted)) 
              | (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__m_rvalid)));
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__m_rready 
        = ((IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__read_busy) 
           & ((IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__dut__DOT__read_admitted) 
              & (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_rready)));
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_wready 
        = ((IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__write_busy) 
           & ((~ (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__dut__DOT__write_data_done)) 
              & ((~ (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__dut__DOT__write_admitted)) 
                 | (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__m_wready))));
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_bvalid 
        = ((IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__write_busy) 
           & ((IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__dut__DOT__write_data_done) 
              & ((~ (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__dut__DOT__write_admitted)) 
                 | (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__m_bvalid))));
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__dut__DOT____VdfgRegularize_h6a78cfbc_0_3 
        = ((IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__dut__DOT__write_admitted) 
           & (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__write_busy));
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__m_bready 
        = ((IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__dut__DOT____VdfgRegularize_h6a78cfbc_0_3) 
           & ((IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__dut__DOT__write_data_done) 
              & (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_bready)));
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__m_wvalid 
        = ((IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__dut__DOT____VdfgRegularize_h6a78cfbc_0_3) 
           & ((~ (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__dut__DOT__write_data_done)) 
              & (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_wvalid)));
}

VL_ATTR_COLD void Vtb_cxltee_axi_admission_gate___024root___eval_triggers__stl(Vtb_cxltee_axi_admission_gate___024root* vlSelf);

VL_ATTR_COLD bool Vtb_cxltee_axi_admission_gate___024root___eval_phase__stl(Vtb_cxltee_axi_admission_gate___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_axi_admission_gate__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_axi_admission_gate___024root___eval_phase__stl\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Init
    CData/*0:0*/ __VstlExecute;
    // Body
    Vtb_cxltee_axi_admission_gate___024root___eval_triggers__stl(vlSelf);
    __VstlExecute = vlSelfRef.__VstlTriggered.any();
    if (__VstlExecute) {
        Vtb_cxltee_axi_admission_gate___024root___eval_stl(vlSelf);
    }
    return (__VstlExecute);
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_cxltee_axi_admission_gate___024root___dump_triggers__act(Vtb_cxltee_axi_admission_gate___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_axi_admission_gate__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_axi_admission_gate___024root___dump_triggers__act\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1U & (~ vlSelfRef.__VactTriggered.any()))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelfRef.__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 0 is active: @(posedge tb_cxltee_axi_admission_gate.clk or negedge tb_cxltee_axi_admission_gate.rst_n)\n");
    }
    if ((2ULL & vlSelfRef.__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 1 is active: @(negedge tb_cxltee_axi_admission_gate.clk)\n");
    }
    if ((4ULL & vlSelfRef.__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 2 is active: @(posedge tb_cxltee_axi_admission_gate.clk)\n");
    }
    if ((8ULL & vlSelfRef.__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 3 is active: @([true] __VdlySched.awaitingCurrentTime())\n");
    }
}
#endif  // VL_DEBUG

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_cxltee_axi_admission_gate___024root___dump_triggers__nba(Vtb_cxltee_axi_admission_gate___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_axi_admission_gate__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_axi_admission_gate___024root___dump_triggers__nba\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1U & (~ vlSelfRef.__VnbaTriggered.any()))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 0 is active: @(posedge tb_cxltee_axi_admission_gate.clk or negedge tb_cxltee_axi_admission_gate.rst_n)\n");
    }
    if ((2ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 1 is active: @(negedge tb_cxltee_axi_admission_gate.clk)\n");
    }
    if ((4ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 2 is active: @(posedge tb_cxltee_axi_admission_gate.clk)\n");
    }
    if ((8ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 3 is active: @([true] __VdlySched.awaitingCurrentTime())\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD void Vtb_cxltee_axi_admission_gate___024root___ctor_var_reset(Vtb_cxltee_axi_admission_gate___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_axi_admission_gate__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_axi_admission_gate___024root___ctor_var_reset\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelf->tb_cxltee_axi_admission_gate__DOT__clk = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_axi_admission_gate__DOT__rst_n = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_axi_admission_gate__DOT__write_permit = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_axi_admission_gate__DOT__read_permit = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_axi_admission_gate__DOT__s_awvalid = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_axi_admission_gate__DOT__s_awready = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_axi_admission_gate__DOT__s_awid = VL_RAND_RESET_I(4);
    vlSelf->tb_cxltee_axi_admission_gate__DOT__s_awlen = VL_RAND_RESET_I(4);
    vlSelf->tb_cxltee_axi_admission_gate__DOT__s_wvalid = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_axi_admission_gate__DOT__s_wready = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_axi_admission_gate__DOT__s_wlast = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_axi_admission_gate__DOT__s_bvalid = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_axi_admission_gate__DOT__s_bready = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_axi_admission_gate__DOT__s_bid = VL_RAND_RESET_I(4);
    vlSelf->tb_cxltee_axi_admission_gate__DOT__s_bresp = VL_RAND_RESET_I(2);
    vlSelf->tb_cxltee_axi_admission_gate__DOT__s_arvalid = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_axi_admission_gate__DOT__s_arready = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_axi_admission_gate__DOT__s_arid = VL_RAND_RESET_I(4);
    vlSelf->tb_cxltee_axi_admission_gate__DOT__s_arlen = VL_RAND_RESET_I(4);
    vlSelf->tb_cxltee_axi_admission_gate__DOT__s_rvalid = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_axi_admission_gate__DOT__s_rready = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_axi_admission_gate__DOT__s_rid = VL_RAND_RESET_I(4);
    vlSelf->tb_cxltee_axi_admission_gate__DOT__s_rdata = VL_RAND_RESET_I(32);
    vlSelf->tb_cxltee_axi_admission_gate__DOT__s_rresp = VL_RAND_RESET_I(2);
    vlSelf->tb_cxltee_axi_admission_gate__DOT__s_rlast = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_axi_admission_gate__DOT__m_awvalid = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_axi_admission_gate__DOT__m_awready = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_axi_admission_gate__DOT__m_wvalid = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_axi_admission_gate__DOT__m_wready = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_axi_admission_gate__DOT__m_bvalid = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_axi_admission_gate__DOT__m_bready = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_axi_admission_gate__DOT__m_bid = VL_RAND_RESET_I(4);
    vlSelf->tb_cxltee_axi_admission_gate__DOT__m_bresp = VL_RAND_RESET_I(2);
    vlSelf->tb_cxltee_axi_admission_gate__DOT__m_arvalid = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_axi_admission_gate__DOT__m_arready = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_axi_admission_gate__DOT__m_rvalid = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_axi_admission_gate__DOT__m_rready = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_axi_admission_gate__DOT__m_rid = VL_RAND_RESET_I(4);
    vlSelf->tb_cxltee_axi_admission_gate__DOT__m_rdata = VL_RAND_RESET_I(32);
    vlSelf->tb_cxltee_axi_admission_gate__DOT__m_rresp = VL_RAND_RESET_I(2);
    vlSelf->tb_cxltee_axi_admission_gate__DOT__m_rlast = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_axi_admission_gate__DOT__write_busy = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_axi_admission_gate__DOT__read_busy = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_axi_admission_gate__DOT__dut__DOT__write_admitted = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_axi_admission_gate__DOT__dut__DOT__write_data_done = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_axi_admission_gate__DOT__dut__DOT__write_protocol_error = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_axi_admission_gate__DOT__dut__DOT__denied_write_id = VL_RAND_RESET_I(4);
    vlSelf->tb_cxltee_axi_admission_gate__DOT__dut__DOT__write_beats_left = VL_RAND_RESET_I(5);
    vlSelf->tb_cxltee_axi_admission_gate__DOT__dut__DOT__read_admitted = VL_RAND_RESET_I(1);
    vlSelf->tb_cxltee_axi_admission_gate__DOT__dut__DOT__denied_read_id = VL_RAND_RESET_I(4);
    vlSelf->tb_cxltee_axi_admission_gate__DOT__dut__DOT__read_beats_left = VL_RAND_RESET_I(5);
    vlSelf->tb_cxltee_axi_admission_gate__DOT__dut__DOT____VdfgRegularize_h6a78cfbc_0_3 = VL_RAND_RESET_I(1);
    vlSelf->__Vtrigprevexpr___TOP__tb_cxltee_axi_admission_gate__DOT__clk__0 = VL_RAND_RESET_I(1);
    vlSelf->__Vtrigprevexpr___TOP__tb_cxltee_axi_admission_gate__DOT__rst_n__0 = VL_RAND_RESET_I(1);
}
