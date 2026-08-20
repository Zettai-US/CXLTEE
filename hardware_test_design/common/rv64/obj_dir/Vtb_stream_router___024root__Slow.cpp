// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_stream_router.h for the primary calling header

#include "Vtb_stream_router__pch.h"
#include "Vtb_stream_router__Syms.h"
#include "Vtb_stream_router___024root.h"

void Vtb_stream_router___024root___ctor_var_reset(Vtb_stream_router___024root* vlSelf);

Vtb_stream_router___024root::Vtb_stream_router___024root(Vtb_stream_router__Syms* symsp, const char* v__name)
    : VerilatedModule{v__name}
    , __VdlySched{*symsp->_vm_contextp__}
    , vlSymsp{symsp}
 {
    // Reset structure values
    Vtb_stream_router___024root___ctor_var_reset(this);
}

void Vtb_stream_router___024root::__Vconfigure(bool first) {
    (void)first;  // Prevent unused variable warning
}

Vtb_stream_router___024root::~Vtb_stream_router___024root() {
}
