// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_cxltee_axi_admission_gate.h for the primary calling header

#include "Vtb_cxltee_axi_admission_gate__pch.h"
#include "Vtb_cxltee_axi_admission_gate___024root.h"

VlCoroutine Vtb_cxltee_axi_admission_gate___024root___eval_initial__TOP__Vtiming__0(Vtb_cxltee_axi_admission_gate___024root* vlSelf);
VlCoroutine Vtb_cxltee_axi_admission_gate___024root___eval_initial__TOP__Vtiming__1(Vtb_cxltee_axi_admission_gate___024root* vlSelf);

void Vtb_cxltee_axi_admission_gate___024root___eval_initial(Vtb_cxltee_axi_admission_gate___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_axi_admission_gate__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_axi_admission_gate___024root___eval_initial\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    Vtb_cxltee_axi_admission_gate___024root___eval_initial__TOP__Vtiming__0(vlSelf);
    Vtb_cxltee_axi_admission_gate___024root___eval_initial__TOP__Vtiming__1(vlSelf);
    vlSelfRef.__Vtrigprevexpr___TOP__tb_cxltee_axi_admission_gate__DOT__clk__0 
        = vlSelfRef.tb_cxltee_axi_admission_gate__DOT__clk;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_cxltee_axi_admission_gate__DOT__rst_n__0 
        = vlSelfRef.tb_cxltee_axi_admission_gate__DOT__rst_n;
}

VL_INLINE_OPT VlCoroutine Vtb_cxltee_axi_admission_gate___024root___eval_initial__TOP__Vtiming__1(Vtb_cxltee_axi_admission_gate___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_axi_admission_gate__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_axi_admission_gate___024root___eval_initial__TOP__Vtiming__1\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    while (1U) {
        co_await vlSelfRef.__VdlySched.delay(0x1388ULL, 
                                             nullptr, 
                                             "hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 
                                             11);
        vlSelfRef.tb_cxltee_axi_admission_gate__DOT__clk 
            = (1U & (~ (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__clk)));
    }
}

void Vtb_cxltee_axi_admission_gate___024root___act_comb__TOP__0(Vtb_cxltee_axi_admission_gate___024root* vlSelf);

void Vtb_cxltee_axi_admission_gate___024root___eval_act(Vtb_cxltee_axi_admission_gate___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_axi_admission_gate__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_axi_admission_gate___024root___eval_act\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((0xeULL & vlSelfRef.__VactTriggered.word(0U))) {
        Vtb_cxltee_axi_admission_gate___024root___act_comb__TOP__0(vlSelf);
    }
}

VL_INLINE_OPT void Vtb_cxltee_axi_admission_gate___024root___act_comb__TOP__0(Vtb_cxltee_axi_admission_gate___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_axi_admission_gate__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_axi_admission_gate___024root___act_comb__TOP__0\n"); );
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
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__m_bready 
        = ((IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__dut__DOT____VdfgRegularize_h6a78cfbc_0_3) 
           & ((IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__dut__DOT__write_data_done) 
              & (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_bready)));
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__m_wvalid 
        = ((IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__dut__DOT____VdfgRegularize_h6a78cfbc_0_3) 
           & ((~ (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__dut__DOT__write_data_done)) 
              & (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_wvalid)));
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
}

void Vtb_cxltee_axi_admission_gate___024root___nba_sequent__TOP__0(Vtb_cxltee_axi_admission_gate___024root* vlSelf);
void Vtb_cxltee_axi_admission_gate___024root___nba_comb__TOP__0(Vtb_cxltee_axi_admission_gate___024root* vlSelf);

void Vtb_cxltee_axi_admission_gate___024root___eval_nba(Vtb_cxltee_axi_admission_gate___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_axi_admission_gate__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_axi_admission_gate___024root___eval_nba\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        Vtb_cxltee_axi_admission_gate___024root___nba_sequent__TOP__0(vlSelf);
    }
    if ((0xfULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        Vtb_cxltee_axi_admission_gate___024root___nba_comb__TOP__0(vlSelf);
    }
}

VL_INLINE_OPT void Vtb_cxltee_axi_admission_gate___024root___nba_sequent__TOP__0(Vtb_cxltee_axi_admission_gate___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_axi_admission_gate__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_axi_admission_gate___024root___nba_sequent__TOP__0\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Init
    CData/*0:0*/ __Vdly__tb_cxltee_axi_admission_gate__DOT__write_busy;
    __Vdly__tb_cxltee_axi_admission_gate__DOT__write_busy = 0;
    CData/*4:0*/ __Vdly__tb_cxltee_axi_admission_gate__DOT__dut__DOT__write_beats_left;
    __Vdly__tb_cxltee_axi_admission_gate__DOT__dut__DOT__write_beats_left = 0;
    CData/*0:0*/ __Vdly__tb_cxltee_axi_admission_gate__DOT__read_busy;
    __Vdly__tb_cxltee_axi_admission_gate__DOT__read_busy = 0;
    CData/*0:0*/ __Vdly__tb_cxltee_axi_admission_gate__DOT__dut__DOT__read_admitted;
    __Vdly__tb_cxltee_axi_admission_gate__DOT__dut__DOT__read_admitted = 0;
    CData/*4:0*/ __Vdly__tb_cxltee_axi_admission_gate__DOT__dut__DOT__read_beats_left;
    __Vdly__tb_cxltee_axi_admission_gate__DOT__dut__DOT__read_beats_left = 0;
    // Body
    __Vdly__tb_cxltee_axi_admission_gate__DOT__dut__DOT__read_beats_left 
        = vlSelfRef.tb_cxltee_axi_admission_gate__DOT__dut__DOT__read_beats_left;
    __Vdly__tb_cxltee_axi_admission_gate__DOT__read_busy 
        = vlSelfRef.tb_cxltee_axi_admission_gate__DOT__read_busy;
    __Vdly__tb_cxltee_axi_admission_gate__DOT__dut__DOT__read_admitted 
        = vlSelfRef.tb_cxltee_axi_admission_gate__DOT__dut__DOT__read_admitted;
    __Vdly__tb_cxltee_axi_admission_gate__DOT__dut__DOT__write_beats_left 
        = vlSelfRef.tb_cxltee_axi_admission_gate__DOT__dut__DOT__write_beats_left;
    __Vdly__tb_cxltee_axi_admission_gate__DOT__write_busy 
        = vlSelfRef.tb_cxltee_axi_admission_gate__DOT__write_busy;
    if (vlSelfRef.tb_cxltee_axi_admission_gate__DOT__rst_n) {
        if ((((~ (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__read_busy)) 
              & (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_arvalid)) 
             & (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_arready))) {
            __Vdly__tb_cxltee_axi_admission_gate__DOT__read_busy = 1U;
            __Vdly__tb_cxltee_axi_admission_gate__DOT__dut__DOT__read_admitted 
                = vlSelfRef.tb_cxltee_axi_admission_gate__DOT__read_permit;
            vlSelfRef.tb_cxltee_axi_admission_gate__DOT__dut__DOT__denied_read_id 
                = vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_arid;
            __Vdly__tb_cxltee_axi_admission_gate__DOT__dut__DOT__read_beats_left 
                = (0x1fU & ((IData)(1U) + (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_arlen)));
        } else if ((((IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__read_busy) 
                     & (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_rvalid)) 
                    & (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_rready))) {
            if ((0U != (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__dut__DOT__read_beats_left))) {
                __Vdly__tb_cxltee_axi_admission_gate__DOT__dut__DOT__read_beats_left 
                    = (0x1fU & ((IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__dut__DOT__read_beats_left) 
                                - (IData)(1U)));
            }
            if ((((~ (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__dut__DOT__read_admitted)) 
                  & (1U == (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__dut__DOT__read_beats_left))) 
                 | ((IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__dut__DOT__read_admitted) 
                    & ((IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__m_rlast) 
                       | (1U == (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__dut__DOT__read_beats_left)))))) {
                __Vdly__tb_cxltee_axi_admission_gate__DOT__read_busy = 0U;
                __Vdly__tb_cxltee_axi_admission_gate__DOT__dut__DOT__read_admitted = 0U;
                __Vdly__tb_cxltee_axi_admission_gate__DOT__dut__DOT__read_beats_left = 0U;
            }
        }
        if ((((~ (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__write_busy)) 
              & (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_awvalid)) 
             & (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_awready))) {
            __Vdly__tb_cxltee_axi_admission_gate__DOT__write_busy = 1U;
            vlSelfRef.tb_cxltee_axi_admission_gate__DOT__dut__DOT__write_admitted 
                = vlSelfRef.tb_cxltee_axi_admission_gate__DOT__write_permit;
            vlSelfRef.tb_cxltee_axi_admission_gate__DOT__dut__DOT__write_data_done = 0U;
            vlSelfRef.tb_cxltee_axi_admission_gate__DOT__dut__DOT__write_protocol_error = 0U;
            vlSelfRef.tb_cxltee_axi_admission_gate__DOT__dut__DOT__denied_write_id 
                = vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_awid;
            __Vdly__tb_cxltee_axi_admission_gate__DOT__dut__DOT__write_beats_left 
                = (0x1fU & ((IData)(1U) + (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_awlen)));
        } else if (vlSelfRef.tb_cxltee_axi_admission_gate__DOT__write_busy) {
            if (((IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_wvalid) 
                 & (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_wready))) {
                if (((IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_wlast) 
                     != (1U == (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__dut__DOT__write_beats_left)))) {
                    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__dut__DOT__write_protocol_error = 1U;
                }
                if ((0U != (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__dut__DOT__write_beats_left))) {
                    __Vdly__tb_cxltee_axi_admission_gate__DOT__dut__DOT__write_beats_left 
                        = (0x1fU & ((IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__dut__DOT__write_beats_left) 
                                    - (IData)(1U)));
                }
                if ((1U == (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__dut__DOT__write_beats_left))) {
                    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__dut__DOT__write_data_done = 1U;
                }
            }
            if (((IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_bvalid) 
                 & (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_bready))) {
                __Vdly__tb_cxltee_axi_admission_gate__DOT__write_busy = 0U;
                vlSelfRef.tb_cxltee_axi_admission_gate__DOT__dut__DOT__write_admitted = 0U;
                vlSelfRef.tb_cxltee_axi_admission_gate__DOT__dut__DOT__write_data_done = 0U;
                __Vdly__tb_cxltee_axi_admission_gate__DOT__dut__DOT__write_beats_left = 0U;
            }
        }
    } else {
        __Vdly__tb_cxltee_axi_admission_gate__DOT__read_busy = 0U;
        __Vdly__tb_cxltee_axi_admission_gate__DOT__dut__DOT__read_admitted = 0U;
        vlSelfRef.tb_cxltee_axi_admission_gate__DOT__dut__DOT__denied_read_id = 0U;
        __Vdly__tb_cxltee_axi_admission_gate__DOT__dut__DOT__read_beats_left = 0U;
        __Vdly__tb_cxltee_axi_admission_gate__DOT__write_busy = 0U;
        vlSelfRef.tb_cxltee_axi_admission_gate__DOT__dut__DOT__write_admitted = 0U;
        vlSelfRef.tb_cxltee_axi_admission_gate__DOT__dut__DOT__write_data_done = 0U;
        vlSelfRef.tb_cxltee_axi_admission_gate__DOT__dut__DOT__write_protocol_error = 0U;
        vlSelfRef.tb_cxltee_axi_admission_gate__DOT__dut__DOT__denied_write_id = 0U;
        __Vdly__tb_cxltee_axi_admission_gate__DOT__dut__DOT__write_beats_left = 0U;
    }
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__dut__DOT__read_beats_left 
        = __Vdly__tb_cxltee_axi_admission_gate__DOT__dut__DOT__read_beats_left;
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__read_busy 
        = __Vdly__tb_cxltee_axi_admission_gate__DOT__read_busy;
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__dut__DOT__read_admitted 
        = __Vdly__tb_cxltee_axi_admission_gate__DOT__dut__DOT__read_admitted;
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__dut__DOT__write_beats_left 
        = __Vdly__tb_cxltee_axi_admission_gate__DOT__dut__DOT__write_beats_left;
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__write_busy 
        = __Vdly__tb_cxltee_axi_admission_gate__DOT__write_busy;
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__dut__DOT____VdfgRegularize_h6a78cfbc_0_3 
        = ((IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__dut__DOT__write_admitted) 
           & (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__write_busy));
}

VL_INLINE_OPT void Vtb_cxltee_axi_admission_gate___024root___nba_comb__TOP__0(Vtb_cxltee_axi_admission_gate___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_axi_admission_gate__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_axi_admission_gate___024root___nba_comb__TOP__0\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_arready 
        = (1U & ((~ (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__read_busy)) 
                 & ((~ (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__read_permit)) 
                    | (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__m_arready))));
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__m_arvalid 
        = ((~ (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__read_busy)) 
           & ((IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__read_permit) 
              & (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_arvalid)));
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
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_rvalid 
        = ((IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__read_busy) 
           & ((~ (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__dut__DOT__read_admitted)) 
              | (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__m_rvalid)));
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__m_rready 
        = ((IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__read_busy) 
           & ((IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__dut__DOT__read_admitted) 
              & (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_rready)));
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
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__m_bready 
        = ((IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__dut__DOT____VdfgRegularize_h6a78cfbc_0_3) 
           & ((IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__dut__DOT__write_data_done) 
              & (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_bready)));
    vlSelfRef.tb_cxltee_axi_admission_gate__DOT__m_wvalid 
        = ((IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__dut__DOT____VdfgRegularize_h6a78cfbc_0_3) 
           & ((~ (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__dut__DOT__write_data_done)) 
              & (IData)(vlSelfRef.tb_cxltee_axi_admission_gate__DOT__s_wvalid)));
}

void Vtb_cxltee_axi_admission_gate___024root___timing_resume(Vtb_cxltee_axi_admission_gate___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_axi_admission_gate__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_axi_admission_gate___024root___timing_resume\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((2ULL & vlSelfRef.__VactTriggered.word(0U))) {
        vlSelfRef.__VtrigSched_hffcd660d__0.resume(
                                                   "@(negedge tb_cxltee_axi_admission_gate.clk)");
    }
    if ((4ULL & vlSelfRef.__VactTriggered.word(0U))) {
        vlSelfRef.__VtrigSched_hffcd654e__0.resume(
                                                   "@(posedge tb_cxltee_axi_admission_gate.clk)");
    }
    if ((8ULL & vlSelfRef.__VactTriggered.word(0U))) {
        vlSelfRef.__VdlySched.resume();
    }
}

void Vtb_cxltee_axi_admission_gate___024root___timing_commit(Vtb_cxltee_axi_admission_gate___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_axi_admission_gate__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_axi_admission_gate___024root___timing_commit\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((! (2ULL & vlSelfRef.__VactTriggered.word(0U)))) {
        vlSelfRef.__VtrigSched_hffcd660d__0.commit(
                                                   "@(negedge tb_cxltee_axi_admission_gate.clk)");
    }
    if ((! (4ULL & vlSelfRef.__VactTriggered.word(0U)))) {
        vlSelfRef.__VtrigSched_hffcd654e__0.commit(
                                                   "@(posedge tb_cxltee_axi_admission_gate.clk)");
    }
}

void Vtb_cxltee_axi_admission_gate___024root___eval_triggers__act(Vtb_cxltee_axi_admission_gate___024root* vlSelf);

bool Vtb_cxltee_axi_admission_gate___024root___eval_phase__act(Vtb_cxltee_axi_admission_gate___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_axi_admission_gate__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_axi_admission_gate___024root___eval_phase__act\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Init
    VlTriggerVec<4> __VpreTriggered;
    CData/*0:0*/ __VactExecute;
    // Body
    Vtb_cxltee_axi_admission_gate___024root___eval_triggers__act(vlSelf);
    Vtb_cxltee_axi_admission_gate___024root___timing_commit(vlSelf);
    __VactExecute = vlSelfRef.__VactTriggered.any();
    if (__VactExecute) {
        __VpreTriggered.andNot(vlSelfRef.__VactTriggered, vlSelfRef.__VnbaTriggered);
        vlSelfRef.__VnbaTriggered.thisOr(vlSelfRef.__VactTriggered);
        Vtb_cxltee_axi_admission_gate___024root___timing_resume(vlSelf);
        Vtb_cxltee_axi_admission_gate___024root___eval_act(vlSelf);
    }
    return (__VactExecute);
}

bool Vtb_cxltee_axi_admission_gate___024root___eval_phase__nba(Vtb_cxltee_axi_admission_gate___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_axi_admission_gate__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_axi_admission_gate___024root___eval_phase__nba\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Init
    CData/*0:0*/ __VnbaExecute;
    // Body
    __VnbaExecute = vlSelfRef.__VnbaTriggered.any();
    if (__VnbaExecute) {
        Vtb_cxltee_axi_admission_gate___024root___eval_nba(vlSelf);
        vlSelfRef.__VnbaTriggered.clear();
    }
    return (__VnbaExecute);
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_cxltee_axi_admission_gate___024root___dump_triggers__nba(Vtb_cxltee_axi_admission_gate___024root* vlSelf);
#endif  // VL_DEBUG
#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_cxltee_axi_admission_gate___024root___dump_triggers__act(Vtb_cxltee_axi_admission_gate___024root* vlSelf);
#endif  // VL_DEBUG

void Vtb_cxltee_axi_admission_gate___024root___eval(Vtb_cxltee_axi_admission_gate___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_axi_admission_gate__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_axi_admission_gate___024root___eval\n"); );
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
            Vtb_cxltee_axi_admission_gate___024root___dump_triggers__nba(vlSelf);
#endif
            VL_FATAL_MT("hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 3, "", "NBA region did not converge.");
        }
        __VnbaIterCount = ((IData)(1U) + __VnbaIterCount);
        __VnbaContinue = 0U;
        vlSelfRef.__VactIterCount = 0U;
        vlSelfRef.__VactContinue = 1U;
        while (vlSelfRef.__VactContinue) {
            if (VL_UNLIKELY((0x64U < vlSelfRef.__VactIterCount))) {
#ifdef VL_DEBUG
                Vtb_cxltee_axi_admission_gate___024root___dump_triggers__act(vlSelf);
#endif
                VL_FATAL_MT("hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv", 3, "", "Active region did not converge.");
            }
            vlSelfRef.__VactIterCount = ((IData)(1U) 
                                         + vlSelfRef.__VactIterCount);
            vlSelfRef.__VactContinue = 0U;
            if (Vtb_cxltee_axi_admission_gate___024root___eval_phase__act(vlSelf)) {
                vlSelfRef.__VactContinue = 1U;
            }
        }
        if (Vtb_cxltee_axi_admission_gate___024root___eval_phase__nba(vlSelf)) {
            __VnbaContinue = 1U;
        }
    }
}

#ifdef VL_DEBUG
void Vtb_cxltee_axi_admission_gate___024root___eval_debug_assertions(Vtb_cxltee_axi_admission_gate___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_cxltee_axi_admission_gate__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cxltee_axi_admission_gate___024root___eval_debug_assertions\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
}
#endif  // VL_DEBUG
