// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vtb_hdm_stream_ingress.h for the primary calling header

#ifndef VERILATED_VTB_HDM_STREAM_INGRESS___024ROOT_H_
#define VERILATED_VTB_HDM_STREAM_INGRESS___024ROOT_H_  // guard

#include "verilated.h"
#include "verilated_timing.h"


class Vtb_hdm_stream_ingress__Syms;

class alignas(VL_CACHE_LINE_BYTES) Vtb_hdm_stream_ingress___024root final : public VerilatedModule {
  public:

    // DESIGN SPECIFIC STATE
    CData/*0:0*/ tb_hdm_stream_ingress__DOT__clk;
    CData/*0:0*/ tb_hdm_stream_ingress__DOT__rst_n;
    CData/*0:0*/ tb_hdm_stream_ingress__DOT__keys_valid;
    CData/*0:0*/ tb_hdm_stream_ingress__DOT__s_awvalid;
    CData/*7:0*/ tb_hdm_stream_ingress__DOT__s_awid;
    CData/*2:0*/ tb_hdm_stream_ingress__DOT__s_awsize;
    CData/*1:0*/ tb_hdm_stream_ingress__DOT__s_awburst;
    CData/*0:0*/ tb_hdm_stream_ingress__DOT__s_wvalid;
    CData/*0:0*/ tb_hdm_stream_ingress__DOT__s_wlast;
    CData/*0:0*/ tb_hdm_stream_ingress__DOT__s_bvalid;
    CData/*0:0*/ tb_hdm_stream_ingress__DOT__s_bready;
    CData/*7:0*/ tb_hdm_stream_ingress__DOT__s_bid;
    CData/*1:0*/ tb_hdm_stream_ingress__DOT__s_bresp;
    CData/*0:0*/ tb_hdm_stream_ingress__DOT__s_arvalid;
    CData/*7:0*/ tb_hdm_stream_ingress__DOT__s_arid;
    CData/*0:0*/ tb_hdm_stream_ingress__DOT__s_rvalid;
    CData/*0:0*/ tb_hdm_stream_ingress__DOT__s_rready;
    CData/*7:0*/ tb_hdm_stream_ingress__DOT__s_rid;
    CData/*0:0*/ tb_hdm_stream_ingress__DOT__stream_ready;
    CData/*7:0*/ tb_hdm_stream_ingress__DOT__error_status;
    CData/*2:0*/ tb_hdm_stream_ingress__DOT__dut__DOT__stream_idx;
    CData/*0:0*/ tb_hdm_stream_ingress__DOT__dut__DOT__holding;
    CData/*0:0*/ tb_hdm_stream_ingress__DOT__dut__DOT__aw_pending;
    CData/*7:0*/ tb_hdm_stream_ingress__DOT__dut__DOT__aw_id_q;
    CData/*2:0*/ tb_hdm_stream_ingress__DOT__dut__DOT__aw_size_q;
    CData/*1:0*/ tb_hdm_stream_ingress__DOT__dut__DOT__aw_burst_q;
    CData/*0:0*/ tb_hdm_stream_ingress__DOT__dut__DOT__w_pending;
    CData/*0:0*/ tb_hdm_stream_ingress__DOT__dut__DOT__w_last_q;
    CData/*0:0*/ tb_hdm_stream_ingress__DOT__dut__DOT__drop_active;
    CData/*7:0*/ tb_hdm_stream_ingress__DOT__dut__DOT__drop_bid;
    CData/*0:0*/ tb_hdm_stream_ingress__DOT__dut__DOT__write_idle;
    CData/*0:0*/ tb_hdm_stream_ingress__DOT__dut__DOT__aw_fire;
    CData/*0:0*/ tb_hdm_stream_ingress__DOT__dut__DOT__w_fire;
    CData/*7:0*/ tb_hdm_stream_ingress__DOT__dut__DOT__write_id;
    CData/*0:0*/ tb_hdm_stream_ingress__DOT__dut__DOT__write_last;
    CData/*0:0*/ tb_hdm_stream_ingress__DOT__dut__DOT__protocol_ok;
    CData/*0:0*/ tb_hdm_stream_ingress__DOT__dut__DOT__write_complete;
    CData/*0:0*/ tb_hdm_stream_ingress__DOT__dut__DOT__stream_allowed;
    CData/*0:0*/ tb_hdm_stream_ingress__DOT__dut__DOT__read_accept;
    CData/*0:0*/ tb_hdm_stream_ingress__DOT__dut__DOT__stream_fire;
    CData/*0:0*/ tb_hdm_stream_ingress__DOT__dut__DOT____VdfgRegularize_hef596efa_0_1;
    CData/*0:0*/ __VstlFirstIteration;
    CData/*0:0*/ __Vtrigprevexpr___TOP__tb_hdm_stream_ingress__DOT__clk__0;
    CData/*0:0*/ __Vtrigprevexpr___TOP__tb_hdm_stream_ingress__DOT__rst_n__0;
    CData/*0:0*/ __VactContinue;
    SData/*9:0*/ tb_hdm_stream_ingress__DOT__s_awlen;
    SData/*9:0*/ tb_hdm_stream_ingress__DOT__dut__DOT__aw_len_q;
    VlWide<16>/*511:0*/ tb_hdm_stream_ingress__DOT__s_wdata;
    IData/*31:0*/ tb_hdm_stream_ingress__DOT__errors;
    VlWide<16>/*511:0*/ tb_hdm_stream_ingress__DOT__dut__DOT__held_data;
    VlWide<16>/*511:0*/ tb_hdm_stream_ingress__DOT__dut__DOT__pending_wdata;
    VlWide<16>/*511:0*/ tb_hdm_stream_ingress__DOT__dut__DOT__write_data;
    IData/*31:0*/ __VactIterCount;
    QData/*63:0*/ tb_hdm_stream_ingress__DOT__dut__DOT__stream_word;
    VlDelayScheduler __VdlySched;
    VlTriggerScheduler __VtrigSched_hc1c3a724__0;
    VlTriggerScheduler __VtrigSched_hc1c3a6e3__0;
    VlTriggerVec<1> __VstlTriggered;
    VlTriggerVec<4> __VactTriggered;
    VlTriggerVec<4> __VnbaTriggered;

    // INTERNAL VARIABLES
    Vtb_hdm_stream_ingress__Syms* const vlSymsp;

    // CONSTRUCTORS
    Vtb_hdm_stream_ingress___024root(Vtb_hdm_stream_ingress__Syms* symsp, const char* v__name);
    ~Vtb_hdm_stream_ingress___024root();
    VL_UNCOPYABLE(Vtb_hdm_stream_ingress___024root);

    // INTERNAL METHODS
    void __Vconfigure(bool first);
};


#endif  // guard
