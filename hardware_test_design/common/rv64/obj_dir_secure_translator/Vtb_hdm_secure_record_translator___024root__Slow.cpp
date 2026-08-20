// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_hdm_secure_record_translator.h for the primary calling header

#include "Vtb_hdm_secure_record_translator__pch.h"
#include "Vtb_hdm_secure_record_translator__Syms.h"
#include "Vtb_hdm_secure_record_translator___024root.h"

void Vtb_hdm_secure_record_translator___024root___ctor_var_reset(Vtb_hdm_secure_record_translator___024root* vlSelf);

Vtb_hdm_secure_record_translator___024root::Vtb_hdm_secure_record_translator___024root(Vtb_hdm_secure_record_translator__Syms* symsp, const char* v__name)
    : VerilatedModule{v__name}
    , __VdlySched{*symsp->_vm_contextp__}
    , vlSymsp{symsp}
 {
    // Reset structure values
    Vtb_hdm_secure_record_translator___024root___ctor_var_reset(this);
}

void Vtb_hdm_secure_record_translator___024root::__Vconfigure(bool first) {
    (void)first;  // Prevent unused variable warning
}

Vtb_hdm_secure_record_translator___024root::~Vtb_hdm_secure_record_translator___024root() {
}
