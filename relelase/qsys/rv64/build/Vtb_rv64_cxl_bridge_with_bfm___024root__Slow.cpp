// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_rv64_cxl_bridge_with_bfm.h for the primary calling header

#include "Vtb_rv64_cxl_bridge_with_bfm__pch.h"
#include "Vtb_rv64_cxl_bridge_with_bfm__Syms.h"
#include "Vtb_rv64_cxl_bridge_with_bfm___024root.h"

void Vtb_rv64_cxl_bridge_with_bfm___024root___ctor_var_reset(Vtb_rv64_cxl_bridge_with_bfm___024root* vlSelf);

Vtb_rv64_cxl_bridge_with_bfm___024root::Vtb_rv64_cxl_bridge_with_bfm___024root(Vtb_rv64_cxl_bridge_with_bfm__Syms* symsp, const char* v__name)
    : VerilatedModule{v__name}
    , __VdlySched{*symsp->_vm_contextp__}
    , vlSymsp{symsp}
 {
    // Reset structure values
    Vtb_rv64_cxl_bridge_with_bfm___024root___ctor_var_reset(this);
}

void Vtb_rv64_cxl_bridge_with_bfm___024root::__Vconfigure(bool first) {
    if (false && first) {}  // Prevent unused
}

Vtb_rv64_cxl_bridge_with_bfm___024root::~Vtb_rv64_cxl_bridge_with_bfm___024root() {
}
