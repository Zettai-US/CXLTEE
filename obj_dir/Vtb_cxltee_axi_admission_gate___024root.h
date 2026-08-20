// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vtb_cxltee_axi_admission_gate.h for the primary calling header

#ifndef VERILATED_VTB_CXLTEE_AXI_ADMISSION_GATE___024ROOT_H_
#define VERILATED_VTB_CXLTEE_AXI_ADMISSION_GATE___024ROOT_H_  // guard

#include "verilated.h"
#include "verilated_timing.h"


class Vtb_cxltee_axi_admission_gate__Syms;

class alignas(VL_CACHE_LINE_BYTES) Vtb_cxltee_axi_admission_gate___024root final : public VerilatedModule {
  public:

    // DESIGN SPECIFIC STATE
    CData/*0:0*/ tb_cxltee_axi_admission_gate__DOT__clk;
    CData/*0:0*/ tb_cxltee_axi_admission_gate__DOT__rst_n;
    CData/*0:0*/ tb_cxltee_axi_admission_gate__DOT__write_permit;
    CData/*0:0*/ tb_cxltee_axi_admission_gate__DOT__read_permit;
    CData/*0:0*/ tb_cxltee_axi_admission_gate__DOT__s_awvalid;
    CData/*0:0*/ tb_cxltee_axi_admission_gate__DOT__s_awready;
    CData/*3:0*/ tb_cxltee_axi_admission_gate__DOT__s_awid;
    CData/*3:0*/ tb_cxltee_axi_admission_gate__DOT__s_awlen;
    CData/*0:0*/ tb_cxltee_axi_admission_gate__DOT__s_wvalid;
    CData/*0:0*/ tb_cxltee_axi_admission_gate__DOT__s_wready;
    CData/*0:0*/ tb_cxltee_axi_admission_gate__DOT__s_wlast;
    CData/*0:0*/ tb_cxltee_axi_admission_gate__DOT__s_bvalid;
    CData/*0:0*/ tb_cxltee_axi_admission_gate__DOT__s_bready;
    CData/*3:0*/ tb_cxltee_axi_admission_gate__DOT__s_bid;
    CData/*1:0*/ tb_cxltee_axi_admission_gate__DOT__s_bresp;
    CData/*0:0*/ tb_cxltee_axi_admission_gate__DOT__s_arvalid;
    CData/*0:0*/ tb_cxltee_axi_admission_gate__DOT__s_arready;
    CData/*3:0*/ tb_cxltee_axi_admission_gate__DOT__s_arid;
    CData/*3:0*/ tb_cxltee_axi_admission_gate__DOT__s_arlen;
    CData/*0:0*/ tb_cxltee_axi_admission_gate__DOT__s_rvalid;
    CData/*0:0*/ tb_cxltee_axi_admission_gate__DOT__s_rready;
    CData/*3:0*/ tb_cxltee_axi_admission_gate__DOT__s_rid;
    CData/*1:0*/ tb_cxltee_axi_admission_gate__DOT__s_rresp;
    CData/*0:0*/ tb_cxltee_axi_admission_gate__DOT__s_rlast;
    CData/*0:0*/ tb_cxltee_axi_admission_gate__DOT__m_awvalid;
    CData/*0:0*/ tb_cxltee_axi_admission_gate__DOT__m_awready;
    CData/*0:0*/ tb_cxltee_axi_admission_gate__DOT__m_wvalid;
    CData/*0:0*/ tb_cxltee_axi_admission_gate__DOT__m_wready;
    CData/*0:0*/ tb_cxltee_axi_admission_gate__DOT__m_bvalid;
    CData/*0:0*/ tb_cxltee_axi_admission_gate__DOT__m_bready;
    CData/*3:0*/ tb_cxltee_axi_admission_gate__DOT__m_bid;
    CData/*1:0*/ tb_cxltee_axi_admission_gate__DOT__m_bresp;
    CData/*0:0*/ tb_cxltee_axi_admission_gate__DOT__m_arvalid;
    CData/*0:0*/ tb_cxltee_axi_admission_gate__DOT__m_arready;
    CData/*0:0*/ tb_cxltee_axi_admission_gate__DOT__m_rvalid;
    CData/*0:0*/ tb_cxltee_axi_admission_gate__DOT__m_rready;
    CData/*3:0*/ tb_cxltee_axi_admission_gate__DOT__m_rid;
    CData/*1:0*/ tb_cxltee_axi_admission_gate__DOT__m_rresp;
    CData/*0:0*/ tb_cxltee_axi_admission_gate__DOT__m_rlast;
    CData/*0:0*/ tb_cxltee_axi_admission_gate__DOT__write_busy;
    CData/*0:0*/ tb_cxltee_axi_admission_gate__DOT__read_busy;
    CData/*0:0*/ tb_cxltee_axi_admission_gate__DOT__dut__DOT__write_admitted;
    CData/*0:0*/ tb_cxltee_axi_admission_gate__DOT__dut__DOT__write_data_done;
    CData/*0:0*/ tb_cxltee_axi_admission_gate__DOT__dut__DOT__write_protocol_error;
    CData/*3:0*/ tb_cxltee_axi_admission_gate__DOT__dut__DOT__denied_write_id;
    CData/*4:0*/ tb_cxltee_axi_admission_gate__DOT__dut__DOT__write_beats_left;
    CData/*0:0*/ tb_cxltee_axi_admission_gate__DOT__dut__DOT__read_admitted;
    CData/*3:0*/ tb_cxltee_axi_admission_gate__DOT__dut__DOT__denied_read_id;
    CData/*4:0*/ tb_cxltee_axi_admission_gate__DOT__dut__DOT__read_beats_left;
    CData/*0:0*/ tb_cxltee_axi_admission_gate__DOT__dut__DOT____VdfgRegularize_h6a78cfbc_0_3;
    CData/*0:0*/ __VstlFirstIteration;
    CData/*0:0*/ __Vtrigprevexpr___TOP__tb_cxltee_axi_admission_gate__DOT__clk__0;
    CData/*0:0*/ __Vtrigprevexpr___TOP__tb_cxltee_axi_admission_gate__DOT__rst_n__0;
    CData/*0:0*/ __VactContinue;
    IData/*31:0*/ tb_cxltee_axi_admission_gate__DOT__s_rdata;
    IData/*31:0*/ tb_cxltee_axi_admission_gate__DOT__m_rdata;
    IData/*31:0*/ __VactIterCount;
    VlDelayScheduler __VdlySched;
    VlTriggerScheduler __VtrigSched_hffcd660d__0;
    VlTriggerScheduler __VtrigSched_hffcd654e__0;
    VlTriggerVec<1> __VstlTriggered;
    VlTriggerVec<4> __VactTriggered;
    VlTriggerVec<4> __VnbaTriggered;

    // INTERNAL VARIABLES
    Vtb_cxltee_axi_admission_gate__Syms* const vlSymsp;

    // CONSTRUCTORS
    Vtb_cxltee_axi_admission_gate___024root(Vtb_cxltee_axi_admission_gate__Syms* symsp, const char* v__name);
    ~Vtb_cxltee_axi_admission_gate___024root();
    VL_UNCOPYABLE(Vtb_cxltee_axi_admission_gate___024root);

    // INTERNAL METHODS
    void __Vconfigure(bool first);
};


#endif  // guard
