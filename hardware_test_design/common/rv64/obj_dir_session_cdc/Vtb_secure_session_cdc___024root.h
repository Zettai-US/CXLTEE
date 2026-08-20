// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vtb_secure_session_cdc.h for the primary calling header

#ifndef VERILATED_VTB_SECURE_SESSION_CDC___024ROOT_H_
#define VERILATED_VTB_SECURE_SESSION_CDC___024ROOT_H_  // guard

#include "verilated.h"
#include "verilated_timing.h"


class Vtb_secure_session_cdc__Syms;

class alignas(VL_CACHE_LINE_BYTES) Vtb_secure_session_cdc___024root final : public VerilatedModule {
  public:

    // DESIGN SPECIFIC STATE
    CData/*0:0*/ tb_secure_session_cdc__DOT__src_clk;
    CData/*0:0*/ tb_secure_session_cdc__DOT__dst_clk;
    CData/*0:0*/ tb_secure_session_cdc__DOT__src_rst_n;
    CData/*0:0*/ tb_secure_session_cdc__DOT__dst_rst_n;
    CData/*0:0*/ tb_secure_session_cdc__DOT__src_commit;
    CData/*0:0*/ tb_secure_session_cdc__DOT__src_revoke;
    CData/*0:0*/ tb_secure_session_cdc__DOT__src_ready;
    CData/*0:0*/ tb_secure_session_cdc__DOT__direction_src;
    CData/*0:0*/ tb_secure_session_cdc__DOT__session_valid_dst;
    CData/*0:0*/ tb_secure_session_cdc__DOT__session_update_dst;
    CData/*0:0*/ tb_secure_session_cdc__DOT__session_revoke_dst;
    CData/*0:0*/ tb_secure_session_cdc__DOT__direction_dst;
    CData/*0:0*/ tb_secure_session_cdc__DOT__dut__DOT__req_toggle_src;
    CData/*0:0*/ tb_secure_session_cdc__DOT__dut__DOT__revoke_hold;
    CData/*0:0*/ tb_secure_session_cdc__DOT__dut__DOT__direction_hold;
    CData/*0:0*/ tb_secure_session_cdc__DOT__dut__DOT__ack_toggle_dst;
    CData/*0:0*/ tb_secure_session_cdc__DOT__dut__DOT__ack_meta_src;
    CData/*0:0*/ tb_secure_session_cdc__DOT__dut__DOT__ack_sync_src;
    CData/*0:0*/ tb_secure_session_cdc__DOT__dut__DOT__req_meta_dst;
    CData/*0:0*/ tb_secure_session_cdc__DOT__dut__DOT__req_sync_dst;
    CData/*0:0*/ tb_secure_session_cdc__DOT__dut__DOT__req_seen_dst;
    CData/*0:0*/ __Vdly__tb_secure_session_cdc__DOT__dut__DOT__req_toggle_src;
    CData/*0:0*/ __VstlFirstIteration;
    CData/*0:0*/ __Vtrigprevexpr___TOP__tb_secure_session_cdc__DOT__dst_clk__0;
    CData/*0:0*/ __Vtrigprevexpr___TOP__tb_secure_session_cdc__DOT__src_clk__0;
    CData/*0:0*/ __Vtrigprevexpr___TOP__tb_secure_session_cdc__DOT__src_rst_n__0;
    CData/*0:0*/ __Vtrigprevexpr___TOP__tb_secure_session_cdc__DOT__dst_rst_n__0;
    CData/*0:0*/ __Vtrigprevexpr___TOP__tb_secure_session_cdc__DOT__session_update_dst__0;
    CData/*0:0*/ __Vtrigprevexpr_h16d0f798__0;
    CData/*0:0*/ __Vtrigprevexpr___TOP__tb_secure_session_cdc__DOT__session_revoke_dst__0;
    CData/*0:0*/ __VactDidInit;
    CData/*0:0*/ __VactContinue;
    SData/*15:0*/ tb_secure_session_cdc__DOT__stream_id_src;
    SData/*15:0*/ tb_secure_session_cdc__DOT__stream_id_dst;
    SData/*15:0*/ tb_secure_session_cdc__DOT__dut__DOT__stream_id_hold;
    IData/*31:0*/ tb_secure_session_cdc__DOT__epoch_src;
    VlWide<8>/*255:0*/ tb_secure_session_cdc__DOT__k1_key_src;
    VlWide<8>/*255:0*/ tb_secure_session_cdc__DOT__k2_key_src;
    IData/*31:0*/ tb_secure_session_cdc__DOT__epoch_dst;
    VlWide<8>/*255:0*/ tb_secure_session_cdc__DOT__k1_key_dst;
    VlWide<8>/*255:0*/ tb_secure_session_cdc__DOT__k2_key_dst;
    IData/*31:0*/ tb_secure_session_cdc__DOT__errors;
    IData/*31:0*/ tb_secure_session_cdc__DOT__update_count;
    IData/*31:0*/ tb_secure_session_cdc__DOT__revoke_count;
    IData/*31:0*/ tb_secure_session_cdc__DOT__dut__DOT__epoch_hold;
    VlWide<8>/*255:0*/ tb_secure_session_cdc__DOT__dut__DOT__k1_key_hold;
    VlWide<8>/*255:0*/ tb_secure_session_cdc__DOT__dut__DOT__k2_key_hold;
    IData/*31:0*/ __VactIterCount;
    QData/*63:0*/ tb_secure_session_cdc__DOT__session_id_src;
    QData/*63:0*/ tb_secure_session_cdc__DOT__initial_sequence_src;
    QData/*63:0*/ tb_secure_session_cdc__DOT__session_id_dst;
    QData/*63:0*/ tb_secure_session_cdc__DOT__initial_sequence_dst;
    QData/*63:0*/ tb_secure_session_cdc__DOT__dut__DOT__session_id_hold;
    QData/*63:0*/ tb_secure_session_cdc__DOT__dut__DOT__initial_sequence_hold;
    VlDelayScheduler __VdlySched;
    VlTriggerScheduler __VtrigSched_h681593ad__0;
    VlTriggerScheduler __VtrigSched_h6815936e__0;
    VlTriggerScheduler __VtrigSched_hbbfbb5cc__0;
    VlTriggerScheduler __VtrigSched_h736c0895__0;
    VlTriggerScheduler __VtrigSched_h8e772f69__0;
    VlTriggerScheduler __VtrigSched_hc9c2990b__0;
    VlTriggerVec<1> __VstlTriggered;
    VlTriggerVec<10> __VactTriggered;
    VlTriggerVec<10> __VnbaTriggered;

    // INTERNAL VARIABLES
    Vtb_secure_session_cdc__Syms* const vlSymsp;

    // CONSTRUCTORS
    Vtb_secure_session_cdc___024root(Vtb_secure_session_cdc__Syms* symsp, const char* v__name);
    ~Vtb_secure_session_cdc___024root();
    VL_UNCOPYABLE(Vtb_secure_session_cdc___024root);

    // INTERNAL METHODS
    void __Vconfigure(bool first);
};


#endif  // guard
