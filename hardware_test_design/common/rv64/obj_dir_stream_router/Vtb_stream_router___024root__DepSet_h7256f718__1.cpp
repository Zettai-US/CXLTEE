// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_stream_router.h for the primary calling header

#include "Vtb_stream_router__pch.h"
#include "Vtb_stream_router___024root.h"

VL_INLINE_OPT VlCoroutine Vtb_stream_router___024root___eval_initial__TOP__Vtiming__1(Vtb_stream_router___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_stream_router__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_stream_router___024root___eval_initial__TOP__Vtiming__1\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    co_await vlSelfRef.__VdlySched.delay(0xbebc200ULL, 
                                         nullptr, "tb/tb_stream_router.sv", 
                                         287);
    VL_WRITEF_NX("TIMEOUT\n",0);
    VL_FINISH_MT("tb/tb_stream_router.sv", 289, "");
}

VL_INLINE_OPT VlCoroutine Vtb_stream_router___024root___eval_initial__TOP__Vtiming__2(Vtb_stream_router___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_stream_router__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_stream_router___024root___eval_initial__TOP__Vtiming__2\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    while (1U) {
        co_await vlSelfRef.__VdlySched.delay(0x7d0ULL, 
                                             nullptr, 
                                             "tb/tb_stream_router.sv", 
                                             28);
        vlSelfRef.tb_stream_router__DOT__clk = (1U 
                                                & (~ (IData)(vlSelfRef.tb_stream_router__DOT__clk)));
    }
}

void Vtb_stream_router___024root___act_comb__TOP__0(Vtb_stream_router___024root* vlSelf);

void Vtb_stream_router___024root___eval_act(Vtb_stream_router___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_stream_router__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_stream_router___024root___eval_act\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((5ULL & vlSelfRef.__VactTriggered.word(0U))) {
        Vtb_stream_router___024root___act_comb__TOP__0(vlSelf);
    }
}

VL_INLINE_OPT void Vtb_stream_router___024root___act_comb__TOP__0(Vtb_stream_router___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_stream_router__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_stream_router___024root___act_comb__TOP__0\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.tb_stream_router__DOT__wi_awready = ((IData)(vlSelfRef.tb_stream_router__DOT__wi_awvalid) 
                                                   & ((IData)(vlSelfRef.tb_stream_router__DOT__wi_wvalid) 
                                                      & ((0x10U 
                                                          != (IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_count)) 
                                                         | (IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__wi_route_spill))));
}

void Vtb_stream_router___024root___nba_sequent__TOP__0(Vtb_stream_router___024root* vlSelf);
void Vtb_stream_router___024root___nba_sequent__TOP__1(Vtb_stream_router___024root* vlSelf);
void Vtb_stream_router___024root___nba_sequent__TOP__2(Vtb_stream_router___024root* vlSelf);

void Vtb_stream_router___024root___eval_nba(Vtb_stream_router___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_stream_router__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_stream_router___024root___eval_nba\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((2ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        Vtb_stream_router___024root___nba_sequent__TOP__0(vlSelf);
    }
    if ((1ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        Vtb_stream_router___024root___nba_sequent__TOP__1(vlSelf);
    }
    if ((2ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        Vtb_stream_router___024root___nba_sequent__TOP__2(vlSelf);
    }
    if ((7ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        Vtb_stream_router___024root___act_comb__TOP__0(vlSelf);
    }
}

extern const VlWide<16>/*511:0*/ Vtb_stream_router__ConstPool__CONST_h93e1b771_0;

VL_INLINE_OPT void Vtb_stream_router___024root___nba_sequent__TOP__0(Vtb_stream_router___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_stream_router__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_stream_router___024root___nba_sequent__TOP__0\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Init
    CData/*0:0*/ __Vdly__tb_stream_router__DOT__rs_rvalid;
    __Vdly__tb_stream_router__DOT__rs_rvalid = 0;
    CData/*0:0*/ __Vdly__tb_stream_router__DOT__dut__DOT__b_pending;
    __Vdly__tb_stream_router__DOT__dut__DOT__b_pending = 0;
    CData/*0:0*/ __Vdly__tb_stream_router__DOT__sp_awvalid;
    __Vdly__tb_stream_router__DOT__sp_awvalid = 0;
    CData/*0:0*/ __Vdly__tb_stream_router__DOT__dut__DOT__sp_in_flight;
    __Vdly__tb_stream_router__DOT__dut__DOT__sp_in_flight = 0;
    CData/*6:0*/ __Vdly__tb_stream_router__DOT__dut__DOT__sp_count;
    __Vdly__tb_stream_router__DOT__dut__DOT__sp_count = 0;
    VlWide<16>/*511:0*/ __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v0;
    VL_ZERO_W(512, __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v0);
    CData/*3:0*/ __VdlyDim0__tb_stream_router__DOT__dut__DOT__fifo_mem__v0;
    __VdlyDim0__tb_stream_router__DOT__dut__DOT__fifo_mem__v0 = 0;
    CData/*3:0*/ __Vdly__tb_stream_router__DOT__dut__DOT__fifo_wptr;
    __Vdly__tb_stream_router__DOT__dut__DOT__fifo_wptr = 0;
    CData/*0:0*/ __Vdly__tb_stream_router__DOT__dut__DOT__drain_in_flight;
    __Vdly__tb_stream_router__DOT__dut__DOT__drain_in_flight = 0;
    VlWide<16>/*511:0*/ __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v1;
    VL_ZERO_W(512, __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v1);
    CData/*3:0*/ __VdlyDim0__tb_stream_router__DOT__dut__DOT__fifo_mem__v1;
    __VdlyDim0__tb_stream_router__DOT__dut__DOT__fifo_mem__v1 = 0;
    CData/*0:0*/ __VdlySet__tb_stream_router__DOT__dut__DOT__fifo_mem__v0;
    __VdlySet__tb_stream_router__DOT__dut__DOT__fifo_mem__v0 = 0;
    CData/*0:0*/ __VdlySet__tb_stream_router__DOT__dut__DOT__fifo_mem__v1;
    __VdlySet__tb_stream_router__DOT__dut__DOT__fifo_mem__v1 = 0;
    VlWide<16>/*511:0*/ __Vtemp_3;
    // Body
    __Vdly__tb_stream_router__DOT__dut__DOT__b_pending 
        = vlSelfRef.tb_stream_router__DOT__dut__DOT__b_pending;
    __Vdly__tb_stream_router__DOT__rs_rvalid = vlSelfRef.tb_stream_router__DOT__rs_rvalid;
    vlSelfRef.__Vdly__tb_stream_router__DOT__sp_wvalid 
        = vlSelfRef.tb_stream_router__DOT__sp_wvalid;
    __Vdly__tb_stream_router__DOT__sp_awvalid = vlSelfRef.tb_stream_router__DOT__sp_awvalid;
    __Vdly__tb_stream_router__DOT__dut__DOT__sp_in_flight 
        = vlSelfRef.tb_stream_router__DOT__dut__DOT__sp_in_flight;
    __Vdly__tb_stream_router__DOT__dut__DOT__drain_in_flight 
        = vlSelfRef.tb_stream_router__DOT__dut__DOT__drain_in_flight;
    vlSelfRef.__Vdly__tb_stream_router__DOT__sp_araddr 
        = vlSelfRef.tb_stream_router__DOT__sp_araddr;
    vlSelfRef.__Vdly__tb_stream_router__DOT__sp_arvalid 
        = vlSelfRef.tb_stream_router__DOT__sp_arvalid;
    __Vdly__tb_stream_router__DOT__dut__DOT__fifo_wptr 
        = vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_wptr;
    __VdlySet__tb_stream_router__DOT__dut__DOT__fifo_mem__v0 = 0U;
    __VdlySet__tb_stream_router__DOT__dut__DOT__fifo_mem__v1 = 0U;
    __Vdly__tb_stream_router__DOT__dut__DOT__sp_count 
        = vlSelfRef.tb_stream_router__DOT__dut__DOT__sp_count;
    vlSelfRef.__Vdly__tb_stream_router__DOT__dut__DOT__fifo_count 
        = vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_count;
    if (vlSelfRef.tb_stream_router__DOT__rst_n) {
        if (vlSelfRef.tb_stream_router__DOT__wi_awready) {
            __Vdly__tb_stream_router__DOT__dut__DOT__b_pending = 1U;
            if ((0x10U == (IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_count))) {
                if (vlSelfRef.tb_stream_router__DOT__dut__DOT__wi_route_spill) {
                    __Vdly__tb_stream_router__DOT__sp_awvalid = 1U;
                    vlSelfRef.__Vdly__tb_stream_router__DOT__sp_wvalid = 1U;
                    __Vdly__tb_stream_router__DOT__dut__DOT__sp_in_flight = 1U;
                }
            }
            if (vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_full) {
                if (vlSelfRef.tb_stream_router__DOT__dut__DOT__wi_route_spill) {
                    __Vdly__tb_stream_router__DOT__dut__DOT__sp_count 
                        = (0x7fU & ((IData)(1U) + (IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__sp_count)));
                }
            } else {
                __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v0[0U] 
                    = vlSelfRef.tb_stream_router__DOT__wi_wdata[0U];
                __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v0[1U] 
                    = vlSelfRef.tb_stream_router__DOT__wi_wdata[1U];
                __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v0[2U] 
                    = vlSelfRef.tb_stream_router__DOT__wi_wdata[2U];
                __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v0[3U] 
                    = vlSelfRef.tb_stream_router__DOT__wi_wdata[3U];
                __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v0[4U] 
                    = vlSelfRef.tb_stream_router__DOT__wi_wdata[4U];
                __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v0[5U] 
                    = vlSelfRef.tb_stream_router__DOT__wi_wdata[5U];
                __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v0[6U] 
                    = vlSelfRef.tb_stream_router__DOT__wi_wdata[6U];
                __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v0[7U] 
                    = vlSelfRef.tb_stream_router__DOT__wi_wdata[7U];
                __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v0[8U] 
                    = vlSelfRef.tb_stream_router__DOT__wi_wdata[8U];
                __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v0[9U] 
                    = vlSelfRef.tb_stream_router__DOT__wi_wdata[9U];
                __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v0[0xaU] 
                    = vlSelfRef.tb_stream_router__DOT__wi_wdata[0xaU];
                __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v0[0xbU] 
                    = vlSelfRef.tb_stream_router__DOT__wi_wdata[0xbU];
                __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v0[0xcU] 
                    = vlSelfRef.tb_stream_router__DOT__wi_wdata[0xcU];
                __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v0[0xdU] 
                    = vlSelfRef.tb_stream_router__DOT__wi_wdata[0xdU];
                __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v0[0xeU] 
                    = vlSelfRef.tb_stream_router__DOT__wi_wdata[0xeU];
                __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v0[0xfU] 
                    = vlSelfRef.tb_stream_router__DOT__wi_wdata[0xfU];
                __VdlyDim0__tb_stream_router__DOT__dut__DOT__fifo_mem__v0 
                    = vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_wptr;
                __VdlySet__tb_stream_router__DOT__dut__DOT__fifo_mem__v0 = 1U;
                __Vdly__tb_stream_router__DOT__dut__DOT__fifo_wptr 
                    = ((0xfU == (IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_wptr))
                        ? 0U : (0xfU & ((IData)(1U) 
                                        + (IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_wptr))));
            }
        }
        if (((IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__b_pending) 
             & (IData)(vlSelfRef.tb_stream_router__DOT__wi_bready))) {
            __Vdly__tb_stream_router__DOT__dut__DOT__b_pending = 0U;
        }
        if (((IData)(vlSelfRef.tb_stream_router__DOT__rs_arvalid) 
             & (IData)(vlSelfRef.tb_stream_router__DOT__rs_arready))) {
            __Vdly__tb_stream_router__DOT__rs_rvalid = 1U;
        }
        if (((IData)(vlSelfRef.tb_stream_router__DOT__rs_rvalid) 
             & (IData)(vlSelfRef.tb_stream_router__DOT__rs_rready))) {
            __Vdly__tb_stream_router__DOT__rs_rvalid = 0U;
        }
        if (vlSelfRef.tb_stream_router__DOT__sp_awvalid) {
            __Vdly__tb_stream_router__DOT__sp_awvalid = 0U;
        }
        if (vlSelfRef.tb_stream_router__DOT__sp_wvalid) {
            vlSelfRef.__Vdly__tb_stream_router__DOT__sp_wvalid = 0U;
        }
        if (((((~ (IData)(vlSelfRef.tb_stream_router__DOT__sp_awvalid)) 
               & (~ (IData)(vlSelfRef.tb_stream_router__DOT__sp_wvalid))) 
              & (IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__sp_in_flight)) 
             & (IData)(vlSelfRef.tb_stream_router__DOT__sp_b_pending))) {
            __Vdly__tb_stream_router__DOT__dut__DOT__sp_in_flight = 0U;
        }
        if (((IData)(vlSelfRef.tb_stream_router__DOT__rs_arvalid) 
             & (~ (IData)(vlSelfRef.tb_stream_router__DOT__rs_rvalid)))) {
            if ((0U == (IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_count))) {
                vlSelfRef.tb_stream_router__DOT__rs_rresp = 2U;
                vlSelfRef.tb_stream_router__DOT__rs_rdata[0U] 
                    = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0U];
                vlSelfRef.tb_stream_router__DOT__rs_rdata[1U] 
                    = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[1U];
                vlSelfRef.tb_stream_router__DOT__rs_rdata[2U] 
                    = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[2U];
                vlSelfRef.tb_stream_router__DOT__rs_rdata[3U] 
                    = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[3U];
                vlSelfRef.tb_stream_router__DOT__rs_rdata[4U] 
                    = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[4U];
                vlSelfRef.tb_stream_router__DOT__rs_rdata[5U] 
                    = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[5U];
                vlSelfRef.tb_stream_router__DOT__rs_rdata[6U] 
                    = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[6U];
                vlSelfRef.tb_stream_router__DOT__rs_rdata[7U] 
                    = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[7U];
                vlSelfRef.tb_stream_router__DOT__rs_rdata[8U] 
                    = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[8U];
                vlSelfRef.tb_stream_router__DOT__rs_rdata[9U] 
                    = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[9U];
                vlSelfRef.tb_stream_router__DOT__rs_rdata[0xaU] 
                    = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xaU];
                vlSelfRef.tb_stream_router__DOT__rs_rdata[0xbU] 
                    = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xbU];
                vlSelfRef.tb_stream_router__DOT__rs_rdata[0xcU] 
                    = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xcU];
                vlSelfRef.tb_stream_router__DOT__rs_rdata[0xdU] 
                    = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xdU];
                vlSelfRef.tb_stream_router__DOT__rs_rdata[0xeU] 
                    = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xeU];
                vlSelfRef.tb_stream_router__DOT__rs_rdata[0xfU] 
                    = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xfU];
            } else {
                vlSelfRef.tb_stream_router__DOT__rs_rresp = 0U;
                vlSelfRef.tb_stream_router__DOT__rs_rdata[0U] 
                    = vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_mem
                    [vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_rptr][0U];
                vlSelfRef.tb_stream_router__DOT__rs_rdata[1U] 
                    = vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_mem
                    [vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_rptr][1U];
                vlSelfRef.tb_stream_router__DOT__rs_rdata[2U] 
                    = vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_mem
                    [vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_rptr][2U];
                vlSelfRef.tb_stream_router__DOT__rs_rdata[3U] 
                    = vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_mem
                    [vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_rptr][3U];
                vlSelfRef.tb_stream_router__DOT__rs_rdata[4U] 
                    = vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_mem
                    [vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_rptr][4U];
                vlSelfRef.tb_stream_router__DOT__rs_rdata[5U] 
                    = vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_mem
                    [vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_rptr][5U];
                vlSelfRef.tb_stream_router__DOT__rs_rdata[6U] 
                    = vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_mem
                    [vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_rptr][6U];
                vlSelfRef.tb_stream_router__DOT__rs_rdata[7U] 
                    = vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_mem
                    [vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_rptr][7U];
                vlSelfRef.tb_stream_router__DOT__rs_rdata[8U] 
                    = vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_mem
                    [vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_rptr][8U];
                vlSelfRef.tb_stream_router__DOT__rs_rdata[9U] 
                    = vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_mem
                    [vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_rptr][9U];
                vlSelfRef.tb_stream_router__DOT__rs_rdata[0xaU] 
                    = vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_mem
                    [vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_rptr][0xaU];
                vlSelfRef.tb_stream_router__DOT__rs_rdata[0xbU] 
                    = vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_mem
                    [vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_rptr][0xbU];
                vlSelfRef.tb_stream_router__DOT__rs_rdata[0xcU] 
                    = vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_mem
                    [vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_rptr][0xcU];
                vlSelfRef.tb_stream_router__DOT__rs_rdata[0xdU] 
                    = vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_mem
                    [vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_rptr][0xdU];
                vlSelfRef.tb_stream_router__DOT__rs_rdata[0xeU] 
                    = vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_mem
                    [vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_rptr][0xeU];
                vlSelfRef.tb_stream_router__DOT__rs_rdata[0xfU] 
                    = vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_mem
                    [vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_rptr][0xfU];
                vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_rptr 
                    = ((0xfU == (IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_rptr))
                        ? 0U : (0xfU & ((IData)(1U) 
                                        + (IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_rptr))));
            }
        }
        vlSelfRef.tb_stream_router__DOT__dut__DOT__unnamedblk1__DOT__do_fifo_push 
            = ((IData)(vlSelfRef.tb_stream_router__DOT__wi_awready) 
               & (~ (IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_full)));
        vlSelfRef.tb_stream_router__DOT__dut__DOT__unnamedblk1__DOT__do_fifo_pop 
            = (((IData)(vlSelfRef.tb_stream_router__DOT__rs_arvalid) 
                & (~ (IData)(vlSelfRef.tb_stream_router__DOT__rs_rvalid))) 
               & (~ (IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_empty)));
        vlSelfRef.tb_stream_router__DOT__dut__DOT__unnamedblk1__DOT__do_drain_push 
            = (((IData)(vlSelfRef.tb_stream_router__DOT__sp_r_pending) 
                & (IData)(vlSelfRef.tb_stream_router__DOT__sp_rready)) 
               & (IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__drain_in_flight));
        vlSelfRef.tb_stream_router__DOT__dut__DOT__unnamedblk1__DOT__count_next 
            = (0x1fU & ((((IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_count) 
                          + ((IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__unnamedblk1__DOT__do_fifo_push)
                              ? 1U : 0U)) + ((IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__unnamedblk1__DOT__do_drain_push)
                                              ? 1U : 0U)) 
                        - ((IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__unnamedblk1__DOT__do_fifo_pop)
                            ? 1U : 0U)));
        if (((((IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_lo_wm) 
               & (~ (IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__spill_empty))) 
              & (~ (IData)(vlSelfRef.tb_stream_router__DOT__sp_arvalid))) 
             & (~ (IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__drain_in_flight)))) {
            vlSelfRef.__Vdly__tb_stream_router__DOT__sp_arvalid = 1U;
            vlSelfRef.__Vdly__tb_stream_router__DOT__sp_araddr 
                = (0xfffffffffffffULL & (0x20000000ULL 
                                         + VL_SHIFTL_QQI(52,52,32, (QData)((IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__sp_rbeat)), 6U)));
            __Vdly__tb_stream_router__DOT__dut__DOT__drain_in_flight = 1U;
        }
        if (vlSelfRef.tb_stream_router__DOT__sp_arvalid) {
            vlSelfRef.__Vdly__tb_stream_router__DOT__sp_arvalid = 0U;
        }
        if ((((IData)(vlSelfRef.tb_stream_router__DOT__sp_r_pending) 
              & (IData)(vlSelfRef.tb_stream_router__DOT__sp_rready)) 
             & (IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__drain_in_flight))) {
            __Vdly__tb_stream_router__DOT__dut__DOT__sp_count 
                = (0x7fU & ((IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__sp_count) 
                            - (IData)(1U)));
            vlSelfRef.tb_stream_router__DOT__dut__DOT__sp_rbeat 
                = ((0x3fU == (IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__sp_rbeat))
                    ? 0U : (0x7fU & ((IData)(1U) + (IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__sp_rbeat))));
            VL_ASSIGN_W(512,__Vtemp_3, vlSelfRef.tb_stream_router__DOT__ddr_mem
                        .at(vlSelfRef.tb_stream_router__DOT__sp_r_addr_lat));
            if ((0U != vlSelfRef.tb_stream_router__DOT__ddr_mem.exists(vlSelfRef.tb_stream_router__DOT__sp_r_addr_lat))) {
                __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v1[0U] 
                    = __Vtemp_3[0U];
                __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v1[1U] 
                    = __Vtemp_3[1U];
                __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v1[2U] 
                    = __Vtemp_3[2U];
                __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v1[3U] 
                    = __Vtemp_3[3U];
                __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v1[4U] 
                    = __Vtemp_3[4U];
                __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v1[5U] 
                    = __Vtemp_3[5U];
                __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v1[6U] 
                    = __Vtemp_3[6U];
                __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v1[7U] 
                    = __Vtemp_3[7U];
                __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v1[8U] 
                    = __Vtemp_3[8U];
                __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v1[9U] 
                    = __Vtemp_3[9U];
                __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v1[0xaU] 
                    = __Vtemp_3[0xaU];
                __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v1[0xbU] 
                    = __Vtemp_3[0xbU];
                __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v1[0xcU] 
                    = __Vtemp_3[0xcU];
                __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v1[0xdU] 
                    = __Vtemp_3[0xdU];
                __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v1[0xeU] 
                    = __Vtemp_3[0xeU];
                __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v1[0xfU] 
                    = __Vtemp_3[0xfU];
            } else {
                __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v1[0U] 
                    = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0U];
                __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v1[1U] 
                    = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[1U];
                __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v1[2U] 
                    = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[2U];
                __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v1[3U] 
                    = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[3U];
                __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v1[4U] 
                    = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[4U];
                __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v1[5U] 
                    = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[5U];
                __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v1[6U] 
                    = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[6U];
                __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v1[7U] 
                    = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[7U];
                __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v1[8U] 
                    = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[8U];
                __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v1[9U] 
                    = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[9U];
                __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v1[0xaU] 
                    = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xaU];
                __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v1[0xbU] 
                    = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xbU];
                __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v1[0xcU] 
                    = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xcU];
                __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v1[0xdU] 
                    = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xdU];
                __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v1[0xeU] 
                    = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xeU];
                __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v1[0xfU] 
                    = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xfU];
            }
            __VdlyDim0__tb_stream_router__DOT__dut__DOT__fifo_mem__v1 
                = vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_wptr;
            __VdlySet__tb_stream_router__DOT__dut__DOT__fifo_mem__v1 = 1U;
            __Vdly__tb_stream_router__DOT__dut__DOT__drain_in_flight = 0U;
            __Vdly__tb_stream_router__DOT__dut__DOT__fifo_wptr 
                = ((0xfU == (IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_wptr))
                    ? 0U : (0xfU & ((IData)(1U) + (IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_wptr))));
        }
        vlSelfRef.__Vdly__tb_stream_router__DOT__dut__DOT__fifo_count 
            = vlSelfRef.tb_stream_router__DOT__dut__DOT__unnamedblk1__DOT__count_next;
    } else {
        __Vdly__tb_stream_router__DOT__dut__DOT__b_pending = 0U;
        __Vdly__tb_stream_router__DOT__rs_rvalid = 0U;
        __Vdly__tb_stream_router__DOT__dut__DOT__sp_in_flight = 0U;
        __Vdly__tb_stream_router__DOT__sp_awvalid = 0U;
        vlSelfRef.__Vdly__tb_stream_router__DOT__sp_wvalid = 0U;
        vlSelfRef.tb_stream_router__DOT__rs_rresp = 0U;
        vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_rptr = 0U;
        vlSelfRef.tb_stream_router__DOT__rs_rdata[0U] 
            = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0U];
        vlSelfRef.tb_stream_router__DOT__rs_rdata[1U] 
            = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[1U];
        vlSelfRef.tb_stream_router__DOT__rs_rdata[2U] 
            = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[2U];
        vlSelfRef.tb_stream_router__DOT__rs_rdata[3U] 
            = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[3U];
        vlSelfRef.tb_stream_router__DOT__rs_rdata[4U] 
            = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[4U];
        vlSelfRef.tb_stream_router__DOT__rs_rdata[5U] 
            = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[5U];
        vlSelfRef.tb_stream_router__DOT__rs_rdata[6U] 
            = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[6U];
        vlSelfRef.tb_stream_router__DOT__rs_rdata[7U] 
            = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[7U];
        vlSelfRef.tb_stream_router__DOT__rs_rdata[8U] 
            = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[8U];
        vlSelfRef.tb_stream_router__DOT__rs_rdata[9U] 
            = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[9U];
        vlSelfRef.tb_stream_router__DOT__rs_rdata[0xaU] 
            = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelfRef.tb_stream_router__DOT__rs_rdata[0xbU] 
            = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelfRef.tb_stream_router__DOT__rs_rdata[0xcU] 
            = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelfRef.tb_stream_router__DOT__rs_rdata[0xdU] 
            = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelfRef.tb_stream_router__DOT__rs_rdata[0xeU] 
            = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelfRef.tb_stream_router__DOT__rs_rdata[0xfU] 
            = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xfU];
        __Vdly__tb_stream_router__DOT__dut__DOT__fifo_wptr = 0U;
        vlSelfRef.tb_stream_router__DOT__dut__DOT__sp_rbeat = 0U;
        vlSelfRef.__Vdly__tb_stream_router__DOT__dut__DOT__fifo_count = 0U;
        __Vdly__tb_stream_router__DOT__dut__DOT__sp_count = 0U;
        __Vdly__tb_stream_router__DOT__dut__DOT__drain_in_flight = 0U;
        vlSelfRef.__Vdly__tb_stream_router__DOT__sp_arvalid = 0U;
        vlSelfRef.__Vdly__tb_stream_router__DOT__sp_araddr = 0ULL;
    }
    vlSelfRef.tb_stream_router__DOT__dut__DOT__b_pending 
        = __Vdly__tb_stream_router__DOT__dut__DOT__b_pending;
    vlSelfRef.tb_stream_router__DOT__sp_awvalid = __Vdly__tb_stream_router__DOT__sp_awvalid;
    vlSelfRef.tb_stream_router__DOT__dut__DOT__sp_in_flight 
        = __Vdly__tb_stream_router__DOT__dut__DOT__sp_in_flight;
    vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_wptr 
        = __Vdly__tb_stream_router__DOT__dut__DOT__fifo_wptr;
    vlSelfRef.tb_stream_router__DOT__dut__DOT__drain_in_flight 
        = __Vdly__tb_stream_router__DOT__dut__DOT__drain_in_flight;
    vlSelfRef.tb_stream_router__DOT__rs_rvalid = __Vdly__tb_stream_router__DOT__rs_rvalid;
    if (__VdlySet__tb_stream_router__DOT__dut__DOT__fifo_mem__v0) {
        vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_mem[__VdlyDim0__tb_stream_router__DOT__dut__DOT__fifo_mem__v0][0U] 
            = __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v0[0U];
        vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_mem[__VdlyDim0__tb_stream_router__DOT__dut__DOT__fifo_mem__v0][1U] 
            = __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v0[1U];
        vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_mem[__VdlyDim0__tb_stream_router__DOT__dut__DOT__fifo_mem__v0][2U] 
            = __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v0[2U];
        vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_mem[__VdlyDim0__tb_stream_router__DOT__dut__DOT__fifo_mem__v0][3U] 
            = __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v0[3U];
        vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_mem[__VdlyDim0__tb_stream_router__DOT__dut__DOT__fifo_mem__v0][4U] 
            = __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v0[4U];
        vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_mem[__VdlyDim0__tb_stream_router__DOT__dut__DOT__fifo_mem__v0][5U] 
            = __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v0[5U];
        vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_mem[__VdlyDim0__tb_stream_router__DOT__dut__DOT__fifo_mem__v0][6U] 
            = __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v0[6U];
        vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_mem[__VdlyDim0__tb_stream_router__DOT__dut__DOT__fifo_mem__v0][7U] 
            = __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v0[7U];
        vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_mem[__VdlyDim0__tb_stream_router__DOT__dut__DOT__fifo_mem__v0][8U] 
            = __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v0[8U];
        vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_mem[__VdlyDim0__tb_stream_router__DOT__dut__DOT__fifo_mem__v0][9U] 
            = __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v0[9U];
        vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_mem[__VdlyDim0__tb_stream_router__DOT__dut__DOT__fifo_mem__v0][0xaU] 
            = __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v0[0xaU];
        vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_mem[__VdlyDim0__tb_stream_router__DOT__dut__DOT__fifo_mem__v0][0xbU] 
            = __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v0[0xbU];
        vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_mem[__VdlyDim0__tb_stream_router__DOT__dut__DOT__fifo_mem__v0][0xcU] 
            = __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v0[0xcU];
        vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_mem[__VdlyDim0__tb_stream_router__DOT__dut__DOT__fifo_mem__v0][0xdU] 
            = __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v0[0xdU];
        vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_mem[__VdlyDim0__tb_stream_router__DOT__dut__DOT__fifo_mem__v0][0xeU] 
            = __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v0[0xeU];
        vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_mem[__VdlyDim0__tb_stream_router__DOT__dut__DOT__fifo_mem__v0][0xfU] 
            = __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v0[0xfU];
    }
    if (__VdlySet__tb_stream_router__DOT__dut__DOT__fifo_mem__v1) {
        vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_mem[__VdlyDim0__tb_stream_router__DOT__dut__DOT__fifo_mem__v1][0U] 
            = __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v1[0U];
        vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_mem[__VdlyDim0__tb_stream_router__DOT__dut__DOT__fifo_mem__v1][1U] 
            = __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v1[1U];
        vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_mem[__VdlyDim0__tb_stream_router__DOT__dut__DOT__fifo_mem__v1][2U] 
            = __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v1[2U];
        vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_mem[__VdlyDim0__tb_stream_router__DOT__dut__DOT__fifo_mem__v1][3U] 
            = __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v1[3U];
        vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_mem[__VdlyDim0__tb_stream_router__DOT__dut__DOT__fifo_mem__v1][4U] 
            = __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v1[4U];
        vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_mem[__VdlyDim0__tb_stream_router__DOT__dut__DOT__fifo_mem__v1][5U] 
            = __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v1[5U];
        vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_mem[__VdlyDim0__tb_stream_router__DOT__dut__DOT__fifo_mem__v1][6U] 
            = __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v1[6U];
        vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_mem[__VdlyDim0__tb_stream_router__DOT__dut__DOT__fifo_mem__v1][7U] 
            = __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v1[7U];
        vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_mem[__VdlyDim0__tb_stream_router__DOT__dut__DOT__fifo_mem__v1][8U] 
            = __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v1[8U];
        vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_mem[__VdlyDim0__tb_stream_router__DOT__dut__DOT__fifo_mem__v1][9U] 
            = __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v1[9U];
        vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_mem[__VdlyDim0__tb_stream_router__DOT__dut__DOT__fifo_mem__v1][0xaU] 
            = __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v1[0xaU];
        vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_mem[__VdlyDim0__tb_stream_router__DOT__dut__DOT__fifo_mem__v1][0xbU] 
            = __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v1[0xbU];
        vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_mem[__VdlyDim0__tb_stream_router__DOT__dut__DOT__fifo_mem__v1][0xcU] 
            = __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v1[0xcU];
        vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_mem[__VdlyDim0__tb_stream_router__DOT__dut__DOT__fifo_mem__v1][0xdU] 
            = __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v1[0xdU];
        vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_mem[__VdlyDim0__tb_stream_router__DOT__dut__DOT__fifo_mem__v1][0xeU] 
            = __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v1[0xeU];
        vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_mem[__VdlyDim0__tb_stream_router__DOT__dut__DOT__fifo_mem__v1][0xfU] 
            = __VdlyVal__tb_stream_router__DOT__dut__DOT__fifo_mem__v1[0xfU];
    }
    vlSelfRef.tb_stream_router__DOT__dut__DOT__sp_count 
        = __Vdly__tb_stream_router__DOT__dut__DOT__sp_count;
    vlSelfRef.tb_stream_router__DOT__rs_arready = (1U 
                                                   & (~ (IData)(vlSelfRef.tb_stream_router__DOT__rs_rvalid)));
    vlSelfRef.tb_stream_router__DOT__dut__DOT__spill_empty 
        = (0U == (IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__sp_count));
}

VL_INLINE_OPT void Vtb_stream_router___024root___nba_sequent__TOP__1(Vtb_stream_router___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_stream_router__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_stream_router___024root___nba_sequent__TOP__1\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Init
    CData/*0:0*/ __Vdly__tb_stream_router__DOT__sp_b_pending;
    __Vdly__tb_stream_router__DOT__sp_b_pending = 0;
    CData/*0:0*/ __Vdly__tb_stream_router__DOT__sp_r_pending;
    __Vdly__tb_stream_router__DOT__sp_r_pending = 0;
    // Body
    __Vdly__tb_stream_router__DOT__sp_b_pending = vlSelfRef.tb_stream_router__DOT__sp_b_pending;
    __Vdly__tb_stream_router__DOT__sp_r_pending = vlSelfRef.tb_stream_router__DOT__sp_r_pending;
    if (vlSelfRef.tb_stream_router__DOT__sp_wvalid) {
        vlSelfRef.tb_stream_router__DOT__spill_writes 
            = ((IData)(1U) + vlSelfRef.tb_stream_router__DOT__spill_writes);
        __Vdly__tb_stream_router__DOT__sp_b_pending = 1U;
        VL_ASSIGN_W(512,vlSelfRef.tb_stream_router__DOT__ddr_mem
                    .at(vlSelfRef.tb_stream_router__DOT__sp_awaddr), vlSelfRef.tb_stream_router__DOT__sp_wdata);
    } else if (((IData)(vlSelfRef.tb_stream_router__DOT__sp_b_pending) 
                & (IData)(vlSelfRef.tb_stream_router__DOT__sp_bready))) {
        __Vdly__tb_stream_router__DOT__sp_b_pending = 0U;
    }
    if (((IData)(vlSelfRef.tb_stream_router__DOT__sp_arvalid) 
         & (~ (IData)(vlSelfRef.tb_stream_router__DOT__sp_r_pending)))) {
        vlSelfRef.tb_stream_router__DOT__spill_reads 
            = ((IData)(1U) + vlSelfRef.tb_stream_router__DOT__spill_reads);
        __Vdly__tb_stream_router__DOT__sp_r_pending = 1U;
        vlSelfRef.tb_stream_router__DOT__sp_r_addr_lat 
            = vlSelfRef.tb_stream_router__DOT__sp_araddr;
    } else if (((IData)(vlSelfRef.tb_stream_router__DOT__sp_r_pending) 
                & (IData)(vlSelfRef.tb_stream_router__DOT__sp_rready))) {
        __Vdly__tb_stream_router__DOT__sp_r_pending = 0U;
    }
    vlSelfRef.tb_stream_router__DOT__sp_b_pending = __Vdly__tb_stream_router__DOT__sp_b_pending;
    vlSelfRef.tb_stream_router__DOT__sp_r_pending = __Vdly__tb_stream_router__DOT__sp_r_pending;
}

VL_INLINE_OPT void Vtb_stream_router___024root___nba_sequent__TOP__2(Vtb_stream_router___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_stream_router__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_stream_router___024root___nba_sequent__TOP__2\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.tb_stream_router__DOT__sp_araddr = vlSelfRef.__Vdly__tb_stream_router__DOT__sp_araddr;
    vlSelfRef.tb_stream_router__DOT__sp_arvalid = vlSelfRef.__Vdly__tb_stream_router__DOT__sp_arvalid;
    vlSelfRef.tb_stream_router__DOT__sp_wvalid = vlSelfRef.__Vdly__tb_stream_router__DOT__sp_wvalid;
    if ((1U & (~ (IData)(vlSelfRef.tb_stream_router__DOT__rst_n)))) {
        vlSelfRef.tb_stream_router__DOT__sp_bready = 1U;
        vlSelfRef.tb_stream_router__DOT__sp_rready = 1U;
    }
    if (vlSelfRef.tb_stream_router__DOT__rst_n) {
        if (vlSelfRef.tb_stream_router__DOT__wi_awready) {
            if ((0x10U == (IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_count))) {
                if (vlSelfRef.tb_stream_router__DOT__dut__DOT__wi_route_spill) {
                    vlSelfRef.tb_stream_router__DOT__sp_wdata[0U] 
                        = vlSelfRef.tb_stream_router__DOT__wi_wdata[0U];
                    vlSelfRef.tb_stream_router__DOT__sp_wdata[1U] 
                        = vlSelfRef.tb_stream_router__DOT__wi_wdata[1U];
                    vlSelfRef.tb_stream_router__DOT__sp_wdata[2U] 
                        = vlSelfRef.tb_stream_router__DOT__wi_wdata[2U];
                    vlSelfRef.tb_stream_router__DOT__sp_wdata[3U] 
                        = vlSelfRef.tb_stream_router__DOT__wi_wdata[3U];
                    vlSelfRef.tb_stream_router__DOT__sp_wdata[4U] 
                        = vlSelfRef.tb_stream_router__DOT__wi_wdata[4U];
                    vlSelfRef.tb_stream_router__DOT__sp_wdata[5U] 
                        = vlSelfRef.tb_stream_router__DOT__wi_wdata[5U];
                    vlSelfRef.tb_stream_router__DOT__sp_wdata[6U] 
                        = vlSelfRef.tb_stream_router__DOT__wi_wdata[6U];
                    vlSelfRef.tb_stream_router__DOT__sp_wdata[7U] 
                        = vlSelfRef.tb_stream_router__DOT__wi_wdata[7U];
                    vlSelfRef.tb_stream_router__DOT__sp_wdata[8U] 
                        = vlSelfRef.tb_stream_router__DOT__wi_wdata[8U];
                    vlSelfRef.tb_stream_router__DOT__sp_wdata[9U] 
                        = vlSelfRef.tb_stream_router__DOT__wi_wdata[9U];
                    vlSelfRef.tb_stream_router__DOT__sp_wdata[0xaU] 
                        = vlSelfRef.tb_stream_router__DOT__wi_wdata[0xaU];
                    vlSelfRef.tb_stream_router__DOT__sp_wdata[0xbU] 
                        = vlSelfRef.tb_stream_router__DOT__wi_wdata[0xbU];
                    vlSelfRef.tb_stream_router__DOT__sp_wdata[0xcU] 
                        = vlSelfRef.tb_stream_router__DOT__wi_wdata[0xcU];
                    vlSelfRef.tb_stream_router__DOT__sp_wdata[0xdU] 
                        = vlSelfRef.tb_stream_router__DOT__wi_wdata[0xdU];
                    vlSelfRef.tb_stream_router__DOT__sp_wdata[0xeU] 
                        = vlSelfRef.tb_stream_router__DOT__wi_wdata[0xeU];
                    vlSelfRef.tb_stream_router__DOT__sp_wdata[0xfU] 
                        = vlSelfRef.tb_stream_router__DOT__wi_wdata[0xfU];
                    vlSelfRef.tb_stream_router__DOT__sp_awaddr 
                        = (0xfffffffffffffULL & (0x20000000ULL 
                                                 + 
                                                 VL_SHIFTL_QQI(52,52,32, (QData)((IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__sp_wbeat)), 6U)));
                    vlSelfRef.tb_stream_router__DOT__dut__DOT__sp_wbeat 
                        = ((0x3fU == (IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__sp_wbeat))
                            ? 0U : (0x7fU & ((IData)(1U) 
                                             + (IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__sp_wbeat))));
                }
            }
        }
    } else {
        vlSelfRef.tb_stream_router__DOT__sp_wdata[0U] 
            = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0U];
        vlSelfRef.tb_stream_router__DOT__sp_wdata[1U] 
            = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[1U];
        vlSelfRef.tb_stream_router__DOT__sp_wdata[2U] 
            = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[2U];
        vlSelfRef.tb_stream_router__DOT__sp_wdata[3U] 
            = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[3U];
        vlSelfRef.tb_stream_router__DOT__sp_wdata[4U] 
            = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[4U];
        vlSelfRef.tb_stream_router__DOT__sp_wdata[5U] 
            = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[5U];
        vlSelfRef.tb_stream_router__DOT__sp_wdata[6U] 
            = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[6U];
        vlSelfRef.tb_stream_router__DOT__sp_wdata[7U] 
            = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[7U];
        vlSelfRef.tb_stream_router__DOT__sp_wdata[8U] 
            = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[8U];
        vlSelfRef.tb_stream_router__DOT__sp_wdata[9U] 
            = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[9U];
        vlSelfRef.tb_stream_router__DOT__sp_wdata[0xaU] 
            = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xaU];
        vlSelfRef.tb_stream_router__DOT__sp_wdata[0xbU] 
            = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xbU];
        vlSelfRef.tb_stream_router__DOT__sp_wdata[0xcU] 
            = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xcU];
        vlSelfRef.tb_stream_router__DOT__sp_wdata[0xdU] 
            = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xdU];
        vlSelfRef.tb_stream_router__DOT__sp_wdata[0xeU] 
            = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xeU];
        vlSelfRef.tb_stream_router__DOT__sp_wdata[0xfU] 
            = Vtb_stream_router__ConstPool__CONST_h93e1b771_0[0xfU];
        vlSelfRef.tb_stream_router__DOT__dut__DOT__sp_wbeat = 0U;
        vlSelfRef.tb_stream_router__DOT__sp_awaddr = 0ULL;
    }
    vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_count 
        = vlSelfRef.__Vdly__tb_stream_router__DOT__dut__DOT__fifo_count;
    vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_empty 
        = (0U == (IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_count));
    vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_lo_wm 
        = (2U >= (IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_count));
    vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_full 
        = (0x10U == (IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_count));
    vlSelfRef.tb_stream_router__DOT__dut__DOT__wi_route_spill 
        = ((~ ((0x40U == (IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__sp_count)) 
               | (IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__sp_in_flight))) 
           & (0x10U == (IData)(vlSelfRef.tb_stream_router__DOT__dut__DOT__fifo_count)));
}

void Vtb_stream_router___024root___timing_resume(Vtb_stream_router___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_stream_router__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_stream_router___024root___timing_resume\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1ULL & vlSelfRef.__VactTriggered.word(0U))) {
        vlSelfRef.__VtrigSched_h1761c52e__0.resume(
                                                   "@(posedge tb_stream_router.clk)");
    }
    if ((4ULL & vlSelfRef.__VactTriggered.word(0U))) {
        vlSelfRef.__VtrigSched_h1761c4ed__0.resume(
                                                   "@(negedge tb_stream_router.clk)");
    }
    if ((8ULL & vlSelfRef.__VactTriggered.word(0U))) {
        vlSelfRef.__VdlySched.resume();
    }
}

void Vtb_stream_router___024root___timing_commit(Vtb_stream_router___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_stream_router__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_stream_router___024root___timing_commit\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((! (1ULL & vlSelfRef.__VactTriggered.word(0U)))) {
        vlSelfRef.__VtrigSched_h1761c52e__0.commit(
                                                   "@(posedge tb_stream_router.clk)");
    }
    if ((! (4ULL & vlSelfRef.__VactTriggered.word(0U)))) {
        vlSelfRef.__VtrigSched_h1761c4ed__0.commit(
                                                   "@(negedge tb_stream_router.clk)");
    }
}

void Vtb_stream_router___024root___eval_triggers__act(Vtb_stream_router___024root* vlSelf);

bool Vtb_stream_router___024root___eval_phase__act(Vtb_stream_router___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_stream_router__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_stream_router___024root___eval_phase__act\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Init
    VlTriggerVec<4> __VpreTriggered;
    CData/*0:0*/ __VactExecute;
    // Body
    Vtb_stream_router___024root___eval_triggers__act(vlSelf);
    Vtb_stream_router___024root___timing_commit(vlSelf);
    __VactExecute = vlSelfRef.__VactTriggered.any();
    if (__VactExecute) {
        __VpreTriggered.andNot(vlSelfRef.__VactTriggered, vlSelfRef.__VnbaTriggered);
        vlSelfRef.__VnbaTriggered.thisOr(vlSelfRef.__VactTriggered);
        Vtb_stream_router___024root___timing_resume(vlSelf);
        Vtb_stream_router___024root___eval_act(vlSelf);
    }
    return (__VactExecute);
}

bool Vtb_stream_router___024root___eval_phase__nba(Vtb_stream_router___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_stream_router__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_stream_router___024root___eval_phase__nba\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Init
    CData/*0:0*/ __VnbaExecute;
    // Body
    __VnbaExecute = vlSelfRef.__VnbaTriggered.any();
    if (__VnbaExecute) {
        Vtb_stream_router___024root___eval_nba(vlSelf);
        vlSelfRef.__VnbaTriggered.clear();
    }
    return (__VnbaExecute);
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_stream_router___024root___dump_triggers__nba(Vtb_stream_router___024root* vlSelf);
#endif  // VL_DEBUG
#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_stream_router___024root___dump_triggers__act(Vtb_stream_router___024root* vlSelf);
#endif  // VL_DEBUG

void Vtb_stream_router___024root___eval(Vtb_stream_router___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_stream_router__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_stream_router___024root___eval\n"); );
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
            Vtb_stream_router___024root___dump_triggers__nba(vlSelf);
#endif
            VL_FATAL_MT("tb/tb_stream_router.sv", 19, "", "NBA region did not converge.");
        }
        __VnbaIterCount = ((IData)(1U) + __VnbaIterCount);
        __VnbaContinue = 0U;
        vlSelfRef.__VactIterCount = 0U;
        vlSelfRef.__VactContinue = 1U;
        while (vlSelfRef.__VactContinue) {
            if (VL_UNLIKELY((0x64U < vlSelfRef.__VactIterCount))) {
#ifdef VL_DEBUG
                Vtb_stream_router___024root___dump_triggers__act(vlSelf);
#endif
                VL_FATAL_MT("tb/tb_stream_router.sv", 19, "", "Active region did not converge.");
            }
            vlSelfRef.__VactIterCount = ((IData)(1U) 
                                         + vlSelfRef.__VactIterCount);
            vlSelfRef.__VactContinue = 0U;
            if (Vtb_stream_router___024root___eval_phase__act(vlSelf)) {
                vlSelfRef.__VactContinue = 1U;
            }
        }
        if (Vtb_stream_router___024root___eval_phase__nba(vlSelf)) {
            __VnbaContinue = 1U;
        }
    }
}

#ifdef VL_DEBUG
void Vtb_stream_router___024root___eval_debug_assertions(Vtb_stream_router___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_stream_router__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_stream_router___024root___eval_debug_assertions\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
}
#endif  // VL_DEBUG
