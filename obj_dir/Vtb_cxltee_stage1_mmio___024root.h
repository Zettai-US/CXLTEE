// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vtb_cxltee_stage1_mmio.h for the primary calling header

#ifndef VERILATED_VTB_CXLTEE_STAGE1_MMIO___024ROOT_H_
#define VERILATED_VTB_CXLTEE_STAGE1_MMIO___024ROOT_H_  // guard

#include "verilated.h"
#include "verilated_timing.h"


class Vtb_cxltee_stage1_mmio__Syms;

class alignas(VL_CACHE_LINE_BYTES) Vtb_cxltee_stage1_mmio___024root final : public VerilatedModule {
  public:

    // DESIGN SPECIFIC STATE
    CData/*0:0*/ tb_cxltee_stage1_mmio__DOT__clk;
    CData/*0:0*/ tb_cxltee_stage1_mmio__DOT__rst_n;
    CData/*0:0*/ tb_cxltee_stage1_mmio__DOT__wr_en;
    CData/*0:0*/ tb_cxltee_stage1_mmio__DOT__rd_en;
    CData/*0:0*/ tb_cxltee_stage1_mmio__DOT__measurement_commit;
    CData/*0:0*/ tb_cxltee_stage1_mmio__DOT__debug_commit;
    CData/*0:0*/ tb_cxltee_stage1_mmio__DOT__debug_allow;
    CData/*0:0*/ tb_cxltee_stage1_mmio__DOT__attestation_commit;
    CData/*0:0*/ tb_cxltee_stage1_mmio__DOT__attestation_allow;
    CData/*0:0*/ tb_cxltee_stage1_mmio__DOT__iopmp_cfg_write;
    CData/*0:0*/ tb_cxltee_stage1_mmio__DOT__iopmp_cfg_entry_enable;
    CData/*0:0*/ tb_cxltee_stage1_mmio__DOT__iopmp_cfg_lock;
    CData/*1:0*/ tb_cxltee_stage1_mmio__DOT__iopmp_cfg_index;
    CData/*0:0*/ tb_cxltee_stage1_mmio__DOT__key_install_valid;
    CData/*0:0*/ tb_cxltee_stage1_mmio__DOT__key_install_direction;
    CData/*0:0*/ tb_cxltee_stage1_mmio__DOT__key_install_next;
    CData/*0:0*/ tb_cxltee_stage1_mmio__DOT__key_rotate_valid;
    CData/*0:0*/ tb_cxltee_stage1_mmio__DOT__key_rotate_direction;
    CData/*0:0*/ __VdlyVal__tb_cxltee_stage1_mmio__DOT__clk__v0;
    CData/*0:0*/ __VdlySet__tb_cxltee_stage1_mmio__DOT__clk__v0;
    CData/*0:0*/ __VstlFirstIteration;
    CData/*0:0*/ __Vtrigprevexpr___TOP__tb_cxltee_stage1_mmio__DOT__clk__0;
    CData/*0:0*/ __Vtrigprevexpr___TOP__tb_cxltee_stage1_mmio__DOT__rst_n__0;
    CData/*0:0*/ __VactContinue;
    SData/*11:0*/ tb_cxltee_stage1_mmio__DOT__addr;
    SData/*15:0*/ tb_cxltee_stage1_mmio__DOT__iopmp_cfg_source_mask;
    IData/*31:0*/ tb_cxltee_stage1_mmio__DOT__wdata;
    IData/*31:0*/ tb_cxltee_stage1_mmio__DOT__rdata;
    IData/*31:0*/ tb_cxltee_stage1_mmio__DOT__security_version;
    VlWide<8>/*255:0*/ tb_cxltee_stage1_mmio__DOT__key_install_data;
    IData/*31:0*/ tb_cxltee_stage1_mmio__DOT__dut__DOT__attested_session_lo;
    IData/*31:0*/ tb_cxltee_stage1_mmio__DOT__dut__DOT__attested_session_hi;
    IData/*31:0*/ tb_cxltee_stage1_mmio__DOT__dut__DOT__iopmp_base_lo;
    IData/*31:0*/ tb_cxltee_stage1_mmio__DOT__dut__DOT__iopmp_base_hi;
    IData/*31:0*/ tb_cxltee_stage1_mmio__DOT__dut__DOT__iopmp_limit_lo;
    IData/*31:0*/ tb_cxltee_stage1_mmio__DOT__dut__DOT__iopmp_limit_hi;
    IData/*31:0*/ tb_cxltee_stage1_mmio__DOT__dut__DOT____Vlvbound_h47dda98b__0;
    IData/*31:0*/ __VactIterCount;
    VlUnpacked<IData/*31:0*/, 12> tb_cxltee_stage1_mmio__DOT__dut__DOT__measurement_words;
    VlUnpacked<IData/*31:0*/, 8> tb_cxltee_stage1_mmio__DOT__dut__DOT__key_words;
    VlDelayScheduler __VdlySched;
    VlTriggerScheduler __VtrigSched_he13b10ab__0;
    VlTriggerVec<1> __VstlTriggered;
    VlTriggerVec<3> __VactTriggered;
    VlTriggerVec<3> __VnbaTriggered;

    // INTERNAL VARIABLES
    Vtb_cxltee_stage1_mmio__Syms* const vlSymsp;

    // CONSTRUCTORS
    Vtb_cxltee_stage1_mmio___024root(Vtb_cxltee_stage1_mmio__Syms* symsp, const char* v__name);
    ~Vtb_cxltee_stage1_mmio___024root();
    VL_UNCOPYABLE(Vtb_cxltee_stage1_mmio___024root);

    // INTERNAL METHODS
    void __Vconfigure(bool first);
};


#endif  // guard
