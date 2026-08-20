// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Symbol table implementation internals

#include "Vtb_hdm_secure_record_translator__pch.h"
#include "Vtb_hdm_secure_record_translator.h"
#include "Vtb_hdm_secure_record_translator___024root.h"

// FUNCTIONS
Vtb_hdm_secure_record_translator__Syms::~Vtb_hdm_secure_record_translator__Syms()
{
}

Vtb_hdm_secure_record_translator__Syms::Vtb_hdm_secure_record_translator__Syms(VerilatedContext* contextp, const char* namep, Vtb_hdm_secure_record_translator* modelp)
    : VerilatedSyms{contextp}
    // Setup internal state of the Syms class
    , __Vm_modelp{modelp}
    // Setup module instances
    , TOP{this, namep}
{
        // Check resources
        Verilated::stackCheck(385996);
    // Configure time unit / time precision
    _vm_contextp__->timeunit(-9);
    _vm_contextp__->timeprecision(-12);
    // Setup each module's pointers to their submodules
    // Setup each module's pointer back to symbol table (for public functions)
    TOP.__Vconfigure(true);
}
