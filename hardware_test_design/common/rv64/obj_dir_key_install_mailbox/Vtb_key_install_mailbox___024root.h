// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vtb_key_install_mailbox.h for the primary calling header

#ifndef VERILATED_VTB_KEY_INSTALL_MAILBOX___024ROOT_H_
#define VERILATED_VTB_KEY_INSTALL_MAILBOX___024ROOT_H_  // guard

#include "verilated.h"
#include "verilated_timing.h"


class Vtb_key_install_mailbox__Syms;

class alignas(VL_CACHE_LINE_BYTES) Vtb_key_install_mailbox___024root final : public VerilatedModule {
  public:

    // DESIGN SPECIFIC STATE
    CData/*0:0*/ tb_key_install_mailbox__DOT__clk;
    CData/*0:0*/ tb_key_install_mailbox__DOT__rst_n;
    CData/*0:0*/ tb_key_install_mailbox__DOT__avmm_write;
    CData/*0:0*/ tb_key_install_mailbox__DOT__avmm_read;
    CData/*0:0*/ tb_key_install_mailbox__DOT__avmm_waitrequest;
    CData/*0:0*/ tb_key_install_mailbox__DOT__avmm_readdatavalid;
    CData/*0:0*/ tb_key_install_mailbox__DOT__msg_ready;
    CData/*0:0*/ tb_key_install_mailbox__DOT__msg_consume;
    CData/*3:0*/ tb_key_install_mailbox__DOT__dut__DOT__idle_cnt;
    CData/*0:0*/ tb_key_install_mailbox__DOT__dut__DOT__in_payload;
    CData/*7:0*/ tb_key_install_mailbox__DOT__dut__DOT____Vlvbound_h27faa1a4__0;
    CData/*0:0*/ tb_key_install_mailbox__DOT__dut__DOT____Vlvbound_h4781e1f3__0;
    CData/*0:0*/ __VstlFirstIteration;
    CData/*0:0*/ __Vtrigprevexpr___TOP__tb_key_install_mailbox__DOT__clk__0;
    CData/*0:0*/ __Vtrigprevexpr___TOP__tb_key_install_mailbox__DOT__rst_n__0;
    CData/*0:0*/ __VactContinue;
    IData/*21:0*/ tb_key_install_mailbox__DOT__avmm_address;
    IData/*31:0*/ tb_key_install_mailbox__DOT__errors;
    IData/*18:0*/ tb_key_install_mailbox__DOT__dut__DOT__word_written;
    IData/*31:0*/ __VactIterCount;
    QData/*63:0*/ tb_key_install_mailbox__DOT__avmm_writedata;
    QData/*63:0*/ tb_key_install_mailbox__DOT__avmm_readdata;
    VlWide<38>/*1215:0*/ tb_key_install_mailbox__DOT__msg_data;
    VlUnpacked<QData/*63:0*/, 19> tb_key_install_mailbox__DOT__dut__DOT__payload;
    VlDelayScheduler __VdlySched;
    VlTriggerScheduler __VtrigSched_h1f00842d__0;
    VlTriggerScheduler __VtrigSched_h1f0083ee__0;
    VlTriggerVec<1> __VstlTriggered;
    VlTriggerVec<4> __VactTriggered;
    VlTriggerVec<4> __VnbaTriggered;

    // INTERNAL VARIABLES
    Vtb_key_install_mailbox__Syms* const vlSymsp;

    // CONSTRUCTORS
    Vtb_key_install_mailbox___024root(Vtb_key_install_mailbox__Syms* symsp, const char* v__name);
    ~Vtb_key_install_mailbox___024root();
    VL_UNCOPYABLE(Vtb_key_install_mailbox___024root);

    // INTERNAL METHODS
    void __Vconfigure(bool first);
};


#endif  // guard
