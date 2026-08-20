// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vtb_cxl_gpu_pull_window.h for the primary calling header

#ifndef VERILATED_VTB_CXL_GPU_PULL_WINDOW___024ROOT_H_
#define VERILATED_VTB_CXL_GPU_PULL_WINDOW___024ROOT_H_  // guard

#include "verilated.h"
#include "verilated_timing.h"


class Vtb_cxl_gpu_pull_window__Syms;

class alignas(VL_CACHE_LINE_BYTES) Vtb_cxl_gpu_pull_window___024root final : public VerilatedModule {
  public:

    // DESIGN SPECIFIC STATE
    CData/*0:0*/ tb_cxl_gpu_pull_window__DOT__clk;
    CData/*0:0*/ tb_cxl_gpu_pull_window__DOT__rst_n;
    CData/*0:0*/ tb_cxl_gpu_pull_window__DOT__avmm_write;
    CData/*0:0*/ tb_cxl_gpu_pull_window__DOT__avmm_read;
    CData/*7:0*/ tb_cxl_gpu_pull_window__DOT__avmm_byteenable;
    CData/*0:0*/ tb_cxl_gpu_pull_window__DOT__avmm_readdatavalid;
    CData/*0:0*/ tb_cxl_gpu_pull_window__DOT__stream_valid;
    CData/*7:0*/ tb_cxl_gpu_pull_window__DOT__error_status;
    CData/*1:0*/ tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_wptr;
    CData/*1:0*/ tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_rptr;
    CData/*2:0*/ tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_count;
    CData/*0:0*/ tb_cxl_gpu_pull_window__DOT__dut__DOT__pattern_mode;
    CData/*0:0*/ tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_empty;
    CData/*0:0*/ tb_cxl_gpu_pull_window__DOT__dut__DOT__stream_push;
    CData/*0:0*/ tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_pull;
    CData/*0:0*/ tb_cxl_gpu_pull_window__DOT__dut__DOT__soft_reset;
    CData/*0:0*/ __VstlFirstIteration;
    CData/*0:0*/ __Vtrigprevexpr___TOP__tb_cxl_gpu_pull_window__DOT__clk__0;
    CData/*0:0*/ __Vtrigprevexpr___TOP__tb_cxl_gpu_pull_window__DOT__rst_n__0;
    CData/*0:0*/ __VactContinue;
    IData/*21:0*/ tb_cxl_gpu_pull_window__DOT__avmm_address;
    IData/*31:0*/ tb_cxl_gpu_pull_window__DOT__fifo_credits;
    IData/*31:0*/ tb_cxl_gpu_pull_window__DOT__fifo_fill;
    IData/*31:0*/ tb_cxl_gpu_pull_window__DOT__errors;
    IData/*31:0*/ __VactIterCount;
    QData/*63:0*/ tb_cxl_gpu_pull_window__DOT__avmm_writedata;
    QData/*63:0*/ tb_cxl_gpu_pull_window__DOT__avmm_readdata;
    QData/*63:0*/ tb_cxl_gpu_pull_window__DOT__stream_data;
    VlUnpacked<QData/*63:0*/, 4> tb_cxl_gpu_pull_window__DOT__dut__DOT__fifo_mem;
    VlDelayScheduler __VdlySched;
    VlTriggerScheduler __VtrigSched_hd9edaf94__0;
    VlTriggerScheduler __VtrigSched_hd9edaf53__0;
    VlTriggerVec<1> __VstlTriggered;
    VlTriggerVec<4> __VactTriggered;
    VlTriggerVec<4> __VnbaTriggered;

    // INTERNAL VARIABLES
    Vtb_cxl_gpu_pull_window__Syms* const vlSymsp;

    // CONSTRUCTORS
    Vtb_cxl_gpu_pull_window___024root(Vtb_cxl_gpu_pull_window__Syms* symsp, const char* v__name);
    ~Vtb_cxl_gpu_pull_window___024root();
    VL_UNCOPYABLE(Vtb_cxl_gpu_pull_window___024root);

    // INTERNAL METHODS
    void __Vconfigure(bool first);
};


#endif  // guard
