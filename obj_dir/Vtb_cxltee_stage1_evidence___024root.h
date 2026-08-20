// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vtb_cxltee_stage1_evidence.h for the primary calling header

#ifndef VERILATED_VTB_CXLTEE_STAGE1_EVIDENCE___024ROOT_H_
#define VERILATED_VTB_CXLTEE_STAGE1_EVIDENCE___024ROOT_H_  // guard

#include "verilated.h"
#include "verilated_timing.h"


class Vtb_cxltee_stage1_evidence__Syms;

class alignas(VL_CACHE_LINE_BYTES) Vtb_cxltee_stage1_evidence___024root final : public VerilatedModule {
  public:

    // DESIGN SPECIFIC STATE
    CData/*0:0*/ tb_cxltee_stage1_evidence__DOT__clk;
    CData/*0:0*/ tb_cxltee_stage1_evidence__DOT__rst_n;
    CData/*2:0*/ tb_cxltee_stage1_evidence__DOT__policy_state;
    CData/*0:0*/ tb_cxltee_stage1_evidence__DOT__measurement_commit;
    CData/*0:0*/ tb_cxltee_stage1_evidence__DOT__debug_commit;
    CData/*0:0*/ tb_cxltee_stage1_evidence__DOT__debug_allow;
    CData/*0:0*/ tb_cxltee_stage1_evidence__DOT__attestation_commit;
    CData/*0:0*/ tb_cxltee_stage1_evidence__DOT__attestation_allow;
    CData/*0:0*/ tb_cxltee_stage1_evidence__DOT__session_revoke;
    CData/*0:0*/ tb_cxltee_stage1_evidence__DOT__security_zeroize;
    CData/*0:0*/ tb_cxltee_stage1_evidence__DOT__runtime_measurement_valid;
    CData/*0:0*/ tb_cxltee_stage1_evidence__DOT__debug_policy_ok;
    CData/*0:0*/ tb_cxltee_stage1_evidence__DOT__attestation_authorized;
    CData/*0:0*/ tb_cxltee_stage1_evidence__DOT__evidence_error;
    CData/*0:0*/ tb_cxltee_stage1_evidence__DOT__dut__DOT__measurement_locked;
    CData/*0:0*/ tb_cxltee_stage1_evidence__DOT__dut__DOT__debug_locked;
    CData/*0:0*/ __VdlyVal__tb_cxltee_stage1_evidence__DOT__clk__v0;
    CData/*0:0*/ __VdlySet__tb_cxltee_stage1_evidence__DOT__clk__v0;
    CData/*0:0*/ __Vtrigprevexpr___TOP__tb_cxltee_stage1_evidence__DOT__clk__0;
    CData/*0:0*/ __Vtrigprevexpr___TOP__tb_cxltee_stage1_evidence__DOT__rst_n__0;
    CData/*0:0*/ __VactContinue;
    VlWide<12>/*383:0*/ tb_cxltee_stage1_evidence__DOT__measurement_digest_in;
    IData/*31:0*/ tb_cxltee_stage1_evidence__DOT__security_version_in;
    VlWide<12>/*383:0*/ tb_cxltee_stage1_evidence__DOT__runtime_measurement_digest;
    IData/*31:0*/ tb_cxltee_stage1_evidence__DOT__runtime_security_version;
    IData/*31:0*/ __VactIterCount;
    QData/*63:0*/ tb_cxltee_stage1_evidence__DOT__attested_session_id;
    QData/*63:0*/ tb_cxltee_stage1_evidence__DOT__current_session_id;
    QData/*63:0*/ tb_cxltee_stage1_evidence__DOT__authorized_session_id;
    VlDelayScheduler __VdlySched;
    VlTriggerScheduler __VtrigSched_h49ca900a__0;
    VlTriggerVec<3> __VactTriggered;
    VlTriggerVec<3> __VnbaTriggered;

    // INTERNAL VARIABLES
    Vtb_cxltee_stage1_evidence__Syms* const vlSymsp;

    // CONSTRUCTORS
    Vtb_cxltee_stage1_evidence___024root(Vtb_cxltee_stage1_evidence__Syms* symsp, const char* v__name);
    ~Vtb_cxltee_stage1_evidence___024root();
    VL_UNCOPYABLE(Vtb_cxltee_stage1_evidence___024root);

    // INTERNAL METHODS
    void __Vconfigure(bool first);
};


#endif  // guard
