// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vtb_hdm_secure_record_parser.h for the primary calling header

#ifndef VERILATED_VTB_HDM_SECURE_RECORD_PARSER___024ROOT_H_
#define VERILATED_VTB_HDM_SECURE_RECORD_PARSER___024ROOT_H_  // guard

#include "verilated.h"
#include "verilated_timing.h"


class Vtb_hdm_secure_record_parser__Syms;

class alignas(VL_CACHE_LINE_BYTES) Vtb_hdm_secure_record_parser___024root final : public VerilatedModule {
  public:

    // DESIGN SPECIFIC STATE
    CData/*0:0*/ tb_hdm_secure_record_parser__DOT__clk;
    CData/*0:0*/ tb_hdm_secure_record_parser__DOT__rst_n;
    CData/*0:0*/ tb_hdm_secure_record_parser__DOT__clear_error;
    CData/*0:0*/ tb_hdm_secure_record_parser__DOT__in_valid;
    CData/*0:0*/ tb_hdm_secure_record_parser__DOT__in_ready;
    CData/*0:0*/ tb_hdm_secure_record_parser__DOT__record_ready;
    CData/*0:0*/ tb_hdm_secure_record_parser__DOT__cipher_valid;
    CData/*0:0*/ tb_hdm_secure_record_parser__DOT__cipher_ready;
    CData/*0:0*/ tb_hdm_secure_record_parser__DOT__tag_ready;
    CData/*7:0*/ tb_hdm_secure_record_parser__DOT__error_status;
    CData/*2:0*/ tb_hdm_secure_record_parser__DOT__dut__DOT__state;
    CData/*2:0*/ tb_hdm_secure_record_parser__DOT__dut__DOT__header_index;
    CData/*0:0*/ tb_hdm_secure_record_parser__DOT__dut__DOT__in_fire;
    CData/*0:0*/ tb_hdm_secure_record_parser__DOT__dut__DOT__record_fire;
    CData/*0:0*/ tb_hdm_secure_record_parser__DOT__dut__DOT__tag_fire;
    CData/*0:0*/ tb_hdm_secure_record_parser__DOT__dut__DOT__header_fields_valid;
    CData/*0:0*/ tb_hdm_secure_record_parser__DOT__dut__DOT__length_valid;
    CData/*0:0*/ __VstlFirstIteration;
    CData/*0:0*/ __Vtrigprevexpr___TOP__tb_hdm_secure_record_parser__DOT__clk__0;
    CData/*0:0*/ __Vtrigprevexpr___TOP__tb_hdm_secure_record_parser__DOT__rst_n__0;
    CData/*0:0*/ __VactContinue;
    SData/*15:0*/ tb_hdm_secure_record_parser__DOT__dut__DOT__cipher_words_remaining;
    IData/*31:0*/ tb_hdm_secure_record_parser__DOT__errors;
    IData/*31:0*/ tb_hdm_secure_record_parser__DOT__cipher_beats;
    VlWide<4>/*127:0*/ tb_hdm_secure_record_parser__DOT__dut__DOT__captured_tag;
    IData/*31:0*/ __VactIterCount;
    QData/*63:0*/ tb_hdm_secure_record_parser__DOT__in_data;
    VlUnpacked<QData/*63:0*/, 8> tb_hdm_secure_record_parser__DOT__captured_cipher;
    VlUnpacked<CData/*0:0*/, 8> tb_hdm_secure_record_parser__DOT__captured_last;
    VlUnpacked<QData/*63:0*/, 8> tb_hdm_secure_record_parser__DOT__dut__DOT__header_word;
    VlDelayScheduler __VdlySched;
    VlTriggerScheduler __VtrigSched_hb49d1c23__0;
    VlTriggerScheduler __VtrigSched_hb49d1be4__0;
    VlTriggerVec<1> __VstlTriggered;
    VlTriggerVec<4> __VactTriggered;
    VlTriggerVec<4> __VnbaTriggered;

    // INTERNAL VARIABLES
    Vtb_hdm_secure_record_parser__Syms* const vlSymsp;

    // CONSTRUCTORS
    Vtb_hdm_secure_record_parser___024root(Vtb_hdm_secure_record_parser__Syms* symsp, const char* v__name);
    ~Vtb_hdm_secure_record_parser___024root();
    VL_UNCOPYABLE(Vtb_hdm_secure_record_parser___024root);

    // INTERNAL METHODS
    void __Vconfigure(bool first);
};


#endif  // guard
