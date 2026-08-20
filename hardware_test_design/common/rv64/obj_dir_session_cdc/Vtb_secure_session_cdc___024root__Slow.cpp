// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_secure_session_cdc.h for the primary calling header

#include "Vtb_secure_session_cdc__pch.h"
#include "Vtb_secure_session_cdc__Syms.h"
#include "Vtb_secure_session_cdc___024root.h"

void Vtb_secure_session_cdc___024root___ctor_var_reset(Vtb_secure_session_cdc___024root* vlSelf);

Vtb_secure_session_cdc___024root::Vtb_secure_session_cdc___024root(Vtb_secure_session_cdc__Syms* symsp, const char* v__name)
    : VerilatedModule{v__name}
    , __VdlySched{*symsp->_vm_contextp__}
    , vlSymsp{symsp}
 {
    // Reset structure values
    Vtb_secure_session_cdc___024root___ctor_var_reset(this);
}

void Vtb_secure_session_cdc___024root::__Vconfigure(bool first) {
    (void)first;  // Prevent unused variable warning
}

Vtb_secure_session_cdc___024root::~Vtb_secure_session_cdc___024root() {
}
