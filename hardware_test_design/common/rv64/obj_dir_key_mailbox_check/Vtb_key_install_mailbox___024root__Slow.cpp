// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_key_install_mailbox.h for the primary calling header

#include "Vtb_key_install_mailbox__pch.h"
#include "Vtb_key_install_mailbox__Syms.h"
#include "Vtb_key_install_mailbox___024root.h"

void Vtb_key_install_mailbox___024root___ctor_var_reset(Vtb_key_install_mailbox___024root* vlSelf);

Vtb_key_install_mailbox___024root::Vtb_key_install_mailbox___024root(Vtb_key_install_mailbox__Syms* symsp, const char* v__name)
    : VerilatedModule{v__name}
    , __VdlySched{*symsp->_vm_contextp__}
    , vlSymsp{symsp}
 {
    // Reset structure values
    Vtb_key_install_mailbox___024root___ctor_var_reset(this);
}

void Vtb_key_install_mailbox___024root::__Vconfigure(bool first) {
    (void)first;  // Prevent unused variable warning
}

Vtb_key_install_mailbox___024root::~Vtb_key_install_mailbox___024root() {
}
