// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vtb_stream_router.h for the primary calling header

#ifndef VERILATED_VTB_STREAM_ROUTER___024ROOT_H_
#define VERILATED_VTB_STREAM_ROUTER___024ROOT_H_  // guard

#include "verilated.h"
#include "verilated_timing.h"


class Vtb_stream_router__Syms;

class alignas(VL_CACHE_LINE_BYTES) Vtb_stream_router___024root final : public VerilatedModule {
  public:

    // DESIGN SPECIFIC STATE
    CData/*0:0*/ tb_stream_router__DOT__clk;
    CData/*0:0*/ tb_stream_router__DOT__rst_n;
    CData/*0:0*/ tb_stream_router__DOT__wi_awvalid;
    CData/*0:0*/ tb_stream_router__DOT__wi_awready;
    CData/*0:0*/ tb_stream_router__DOT__wi_wvalid;
    CData/*0:0*/ tb_stream_router__DOT__wi_bready;
    CData/*0:0*/ tb_stream_router__DOT__rs_arvalid;
    CData/*0:0*/ tb_stream_router__DOT__rs_arready;
    CData/*0:0*/ tb_stream_router__DOT__rs_rvalid;
    CData/*0:0*/ tb_stream_router__DOT__rs_rready;
    CData/*1:0*/ tb_stream_router__DOT__rs_rresp;
    CData/*0:0*/ tb_stream_router__DOT__sp_awvalid;
    CData/*0:0*/ tb_stream_router__DOT__sp_wvalid;
    CData/*0:0*/ tb_stream_router__DOT__sp_bready;
    CData/*0:0*/ tb_stream_router__DOT__sp_arvalid;
    CData/*0:0*/ tb_stream_router__DOT__sp_rready;
    CData/*0:0*/ tb_stream_router__DOT__sp_b_pending;
    CData/*0:0*/ tb_stream_router__DOT__sp_r_pending;
    CData/*3:0*/ tb_stream_router__DOT__dut__DOT__fifo_wptr;
    CData/*3:0*/ tb_stream_router__DOT__dut__DOT__fifo_rptr;
    CData/*4:0*/ tb_stream_router__DOT__dut__DOT__fifo_count;
    CData/*0:0*/ tb_stream_router__DOT__dut__DOT__fifo_full;
    CData/*0:0*/ tb_stream_router__DOT__dut__DOT__fifo_empty;
    CData/*0:0*/ tb_stream_router__DOT__dut__DOT__fifo_lo_wm;
    CData/*6:0*/ tb_stream_router__DOT__dut__DOT__sp_wbeat;
    CData/*6:0*/ tb_stream_router__DOT__dut__DOT__sp_rbeat;
    CData/*6:0*/ tb_stream_router__DOT__dut__DOT__sp_count;
    CData/*0:0*/ tb_stream_router__DOT__dut__DOT__spill_empty;
    CData/*0:0*/ tb_stream_router__DOT__dut__DOT__sp_in_flight;
    CData/*0:0*/ tb_stream_router__DOT__dut__DOT__drain_in_flight;
    CData/*0:0*/ tb_stream_router__DOT__dut__DOT__wi_route_spill;
    CData/*0:0*/ tb_stream_router__DOT__dut__DOT__b_pending;
    CData/*0:0*/ tb_stream_router__DOT__dut__DOT__unnamedblk1__DOT__do_fifo_push;
    CData/*0:0*/ tb_stream_router__DOT__dut__DOT__unnamedblk1__DOT__do_fifo_pop;
    CData/*0:0*/ tb_stream_router__DOT__dut__DOT__unnamedblk1__DOT__do_drain_push;
    CData/*4:0*/ tb_stream_router__DOT__dut__DOT__unnamedblk1__DOT__count_next;
    CData/*0:0*/ __Vdly__tb_stream_router__DOT__sp_wvalid;
    CData/*0:0*/ __Vdly__tb_stream_router__DOT__sp_arvalid;
    CData/*4:0*/ __Vdly__tb_stream_router__DOT__dut__DOT__fifo_count;
    CData/*0:0*/ __VstlFirstIteration;
    CData/*0:0*/ __Vtrigprevexpr___TOP__tb_stream_router__DOT__clk__0;
    CData/*0:0*/ __Vtrigprevexpr___TOP__tb_stream_router__DOT__rst_n__0;
    CData/*0:0*/ __VactContinue;
    VlWide<16>/*511:0*/ tb_stream_router__DOT__wi_wdata;
    VlWide<16>/*511:0*/ tb_stream_router__DOT__rs_rdata;
    VlWide<16>/*511:0*/ tb_stream_router__DOT__sp_wdata;
    IData/*31:0*/ tb_stream_router__DOT__spill_writes;
    IData/*31:0*/ tb_stream_router__DOT__spill_reads;
    IData/*31:0*/ tb_stream_router__DOT__errors;
    IData/*31:0*/ __VactIterCount;
    QData/*51:0*/ tb_stream_router__DOT__sp_awaddr;
    QData/*51:0*/ tb_stream_router__DOT__sp_araddr;
    QData/*51:0*/ tb_stream_router__DOT__sp_r_addr_lat;
    QData/*51:0*/ __Vdly__tb_stream_router__DOT__sp_araddr;
    VlUnpacked<VlWide<16>/*511:0*/, 16> tb_stream_router__DOT__dut__DOT__fifo_mem;
    VlAssocArray<QData/*51:0*/, VlWide<16>/*511:0*/> tb_stream_router__DOT__ddr_mem;
    VlDelayScheduler __VdlySched;
    VlTriggerScheduler __VtrigSched_h1761c52e__0;
    VlTriggerScheduler __VtrigSched_h1761c4ed__0;
    VlTriggerVec<1> __VstlTriggered;
    VlTriggerVec<4> __VactTriggered;
    VlTriggerVec<4> __VnbaTriggered;

    // INTERNAL VARIABLES
    Vtb_stream_router__Syms* const vlSymsp;

    // CONSTRUCTORS
    Vtb_stream_router___024root(Vtb_stream_router__Syms* symsp, const char* v__name);
    ~Vtb_stream_router___024root();
    VL_UNCOPYABLE(Vtb_stream_router___024root);

    // INTERNAL METHODS
    void __Vconfigure(bool first);
};


#endif  // guard
