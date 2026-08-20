// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_cxl_gpu_pull_window.h for the primary calling header

#include "Vtb_cxl_gpu_pull_window__pch.h"
#include "Vtb_cxl_gpu_pull_window__Syms.h"
#include "Vtb_cxl_gpu_pull_window___024root.h"

void Vtb_cxl_gpu_pull_window___024root___ctor_var_reset(Vtb_cxl_gpu_pull_window___024root* vlSelf);

Vtb_cxl_gpu_pull_window___024root::Vtb_cxl_gpu_pull_window___024root(Vtb_cxl_gpu_pull_window__Syms* symsp, const char* v__name)
    : VerilatedModule{v__name}
    , __VdlySched{*symsp->_vm_contextp__}
    , vlSymsp{symsp}
 {
    // Reset structure values
    Vtb_cxl_gpu_pull_window___024root___ctor_var_reset(this);
}

void Vtb_cxl_gpu_pull_window___024root::__Vconfigure(bool first) {
    (void)first;  // Prevent unused variable warning
}

Vtb_cxl_gpu_pull_window___024root::~Vtb_cxl_gpu_pull_window___024root() {
}
