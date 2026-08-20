// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Symbol table implementation internals

#include "Vtb_cxltee_trust_control__pch.h"
#include "Vtb_cxltee_trust_control.h"
#include "Vtb_cxltee_trust_control___024root.h"

// FUNCTIONS
Vtb_cxltee_trust_control__Syms::~Vtb_cxltee_trust_control__Syms()
{
}

Vtb_cxltee_trust_control__Syms::Vtb_cxltee_trust_control__Syms(VerilatedContext* contextp, const char* namep, Vtb_cxltee_trust_control* modelp)
    : VerilatedSyms{contextp}
    // Setup internal state of the Syms class
    , __Vm_modelp{modelp}
    // Setup module instances
    , TOP{this, namep}
{
        // Check resources
        Verilated::stackCheck(1432);
    // Configure time unit / time precision
    _vm_contextp__->timeunit(-9);
    _vm_contextp__->timeprecision(-12);
    // Setup each module's pointers to their submodules
    // Setup each module's pointer back to symbol table (for public functions)
    TOP.__Vconfigure(true);
    // Setup scopes
    __Vscope_tb_cxltee_trust_control.configure(this, name(), "tb_cxltee_trust_control", "tb_cxltee_trust_control", -9, VerilatedScope::SCOPE_OTHER);
    __Vscope_tb_cxltee_trust_control__check.configure(this, name(), "tb_cxltee_trust_control.check", "check", -9, VerilatedScope::SCOPE_OTHER);
}
