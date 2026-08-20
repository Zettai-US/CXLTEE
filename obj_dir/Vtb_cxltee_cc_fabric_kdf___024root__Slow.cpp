// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_cxltee_cc_fabric_kdf.h for the primary calling header

#include "Vtb_cxltee_cc_fabric_kdf__pch.h"
#include "Vtb_cxltee_cc_fabric_kdf__Syms.h"
#include "Vtb_cxltee_cc_fabric_kdf___024root.h"

void Vtb_cxltee_cc_fabric_kdf___024root___ctor_var_reset(Vtb_cxltee_cc_fabric_kdf___024root* vlSelf);

Vtb_cxltee_cc_fabric_kdf___024root::Vtb_cxltee_cc_fabric_kdf___024root(Vtb_cxltee_cc_fabric_kdf__Syms* symsp, const char* v__name)
    : VerilatedModule{v__name}
    , __VdlySched{*symsp->_vm_contextp__}
    , vlSymsp{symsp}
 {
    // Reset structure values
    Vtb_cxltee_cc_fabric_kdf___024root___ctor_var_reset(this);
}

void Vtb_cxltee_cc_fabric_kdf___024root::__Vconfigure(bool first) {
    (void)first;  // Prevent unused variable warning
}

Vtb_cxltee_cc_fabric_kdf___024root::~Vtb_cxltee_cc_fabric_kdf___024root() {
}
