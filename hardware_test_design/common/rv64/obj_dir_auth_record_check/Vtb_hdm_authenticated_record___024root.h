// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vtb_hdm_authenticated_record.h for the primary calling header

#ifndef VERILATED_VTB_HDM_AUTHENTICATED_RECORD___024ROOT_H_
#define VERILATED_VTB_HDM_AUTHENTICATED_RECORD___024ROOT_H_  // guard

#include "verilated.h"
#include "verilated_timing.h"


class Vtb_hdm_authenticated_record__Syms;

class alignas(VL_CACHE_LINE_BYTES) Vtb_hdm_authenticated_record___024root final : public VerilatedModule {
  public:

    // DESIGN SPECIFIC STATE
    CData/*0:0*/ tb_hdm_authenticated_record__DOT__clk;
    CData/*0:0*/ tb_hdm_authenticated_record__DOT__rst_n;
    CData/*0:0*/ tb_hdm_authenticated_record__DOT__session_valid;
    CData/*0:0*/ tb_hdm_authenticated_record__DOT__direction_in;
    CData/*0:0*/ tb_hdm_authenticated_record__DOT__record_valid;
    CData/*0:0*/ tb_hdm_authenticated_record__DOT__record_ready;
    CData/*0:0*/ tb_hdm_authenticated_record__DOT__record_direction;
    CData/*0:0*/ tb_hdm_authenticated_record__DOT__data_valid;
    CData/*7:0*/ tb_hdm_authenticated_record__DOT__data_keep;
    CData/*0:0*/ tb_hdm_authenticated_record__DOT__data_last;
    CData/*0:0*/ tb_hdm_authenticated_record__DOT__auth_valid;
    CData/*0:0*/ tb_hdm_authenticated_record__DOT__auth_pass;
    CData/*0:0*/ tb_hdm_authenticated_record__DOT__out_ready;
    CData/*0:0*/ tb_hdm_authenticated_record__DOT__clear_errors;
    CData/*0:0*/ tb_hdm_authenticated_record__DOT__record_accepted;
    CData/*7:0*/ tb_hdm_authenticated_record__DOT__error_status;
    CData/*2:0*/ tb_hdm_authenticated_record__DOT__dut__DOT__state;
    CData/*0:0*/ tb_hdm_authenticated_record__DOT__dut__DOT__session_active;
    CData/*0:0*/ tb_hdm_authenticated_record__DOT__dut__DOT__active_direction;
    CData/*7:0*/ tb_hdm_authenticated_record__DOT__dut__DOT__expected_final_keep;
    CData/*0:0*/ tb_hdm_authenticated_record__DOT__dut__DOT__session_fire;
    CData/*0:0*/ tb_hdm_authenticated_record__DOT__dut__DOT__record_fire;
    CData/*0:0*/ tb_hdm_authenticated_record__DOT__dut__DOT__data_fire;
    CData/*0:0*/ tb_hdm_authenticated_record__DOT__dut__DOT__auth_fire;
    CData/*0:0*/ tb_hdm_authenticated_record__DOT__dut__DOT__out_fire;
    CData/*0:0*/ tb_hdm_authenticated_record__DOT__dut__DOT__metadata_session_ok;
    CData/*0:0*/ tb_hdm_authenticated_record__DOT__dut__DOT__metadata_sequence_ok;
    CData/*0:0*/ tb_hdm_authenticated_record__DOT__dut__DOT__metadata_length_ok;
    CData/*0:0*/ tb_hdm_authenticated_record__DOT__dut__DOT__metadata_nonce_ok;
    CData/*0:0*/ __VstlFirstIteration;
    CData/*0:0*/ __Vtrigprevexpr___TOP__tb_hdm_authenticated_record__DOT__clk__0;
    CData/*0:0*/ __Vtrigprevexpr___TOP__tb_hdm_authenticated_record__DOT__rst_n__0;
    CData/*0:0*/ __VactContinue;
    SData/*15:0*/ tb_hdm_authenticated_record__DOT__stream_id_in;
    SData/*15:0*/ tb_hdm_authenticated_record__DOT__record_stream_id;
    SData/*15:0*/ tb_hdm_authenticated_record__DOT__record_length;
    SData/*15:0*/ tb_hdm_authenticated_record__DOT__dut__DOT__active_stream_id;
    SData/*15:0*/ tb_hdm_authenticated_record__DOT__dut__DOT__expected_beats;
    SData/*15:0*/ tb_hdm_authenticated_record__DOT__dut__DOT__captured_beats;
    SData/*15:0*/ tb_hdm_authenticated_record__DOT__dut__DOT__release_index;
    SData/*15:0*/ tb_hdm_authenticated_record__DOT__dut__DOT__scrub_index;
    SData/*15:0*/ tb_hdm_authenticated_record__DOT__dut__DOT__scrub_count;
    IData/*31:0*/ tb_hdm_authenticated_record__DOT__epoch_in;
    IData/*31:0*/ tb_hdm_authenticated_record__DOT__record_epoch;
    VlWide<3>/*95:0*/ tb_hdm_authenticated_record__DOT__record_nonce;
    IData/*31:0*/ tb_hdm_authenticated_record__DOT__errors;
    IData/*31:0*/ tb_hdm_authenticated_record__DOT__output_beats;
    IData/*31:0*/ tb_hdm_authenticated_record__DOT__dut__DOT__active_epoch;
    IData/*31:0*/ __VactIterCount;
    QData/*63:0*/ tb_hdm_authenticated_record__DOT__session_id_in;
    QData/*63:0*/ tb_hdm_authenticated_record__DOT__initial_sequence_in;
    QData/*63:0*/ tb_hdm_authenticated_record__DOT__record_session_id;
    QData/*63:0*/ tb_hdm_authenticated_record__DOT__record_sequence;
    QData/*63:0*/ tb_hdm_authenticated_record__DOT__data;
    QData/*63:0*/ tb_hdm_authenticated_record__DOT__expected_sequence;
    QData/*63:0*/ tb_hdm_authenticated_record__DOT__dut__DOT__active_session_id;
    VlUnpacked<QData/*63:0*/, 8> tb_hdm_authenticated_record__DOT__captured_data;
    VlUnpacked<CData/*7:0*/, 8> tb_hdm_authenticated_record__DOT__captured_keep;
    VlUnpacked<CData/*0:0*/, 8> tb_hdm_authenticated_record__DOT__captured_last;
    VlUnpacked<QData/*63:0*/, 8> tb_hdm_authenticated_record__DOT__dut__DOT__record_data;
    VlUnpacked<CData/*7:0*/, 8> tb_hdm_authenticated_record__DOT__dut__DOT__record_keep;
    VlDelayScheduler __VdlySched;
    VlTriggerScheduler __VtrigSched_h1ac61723__0;
    VlTriggerScheduler __VtrigSched_h1ac616e4__0;
    VlTriggerVec<1> __VstlTriggered;
    VlTriggerVec<4> __VactTriggered;
    VlTriggerVec<4> __VnbaTriggered;

    // INTERNAL VARIABLES
    Vtb_hdm_authenticated_record__Syms* const vlSymsp;

    // CONSTRUCTORS
    Vtb_hdm_authenticated_record___024root(Vtb_hdm_authenticated_record__Syms* symsp, const char* v__name);
    ~Vtb_hdm_authenticated_record___024root();
    VL_UNCOPYABLE(Vtb_hdm_authenticated_record___024root);

    // INTERNAL METHODS
    void __Vconfigure(bool first);
};


#endif  // guard
