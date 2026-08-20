// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Symbol table implementation internals

#include "Vtb_cxltee_stage1_evidence__pch.h"
#include "Vtb_cxltee_stage1_evidence.h"
#include "Vtb_cxltee_stage1_evidence___024root.h"

// FUNCTIONS
Vtb_cxltee_stage1_evidence__Syms::~Vtb_cxltee_stage1_evidence__Syms()
{
}

Vtb_cxltee_stage1_evidence__Syms::Vtb_cxltee_stage1_evidence__Syms(VerilatedContext* contextp, const char* namep, Vtb_cxltee_stage1_evidence* modelp)
    : VerilatedSyms{contextp}
    // Setup internal state of the Syms class
    , __Vm_modelp{modelp}
    // Setup module instances
    , TOP{this, namep}
{
        // Check resources
        Verilated::stackCheck(138);
    // Configure time unit / time precision
    _vm_contextp__->timeunit(-9);
    _vm_contextp__->timeprecision(-12);
    // Setup each module's pointers to their submodules
    // Setup each module's pointer back to symbol table (for public functions)
    TOP.__Vconfigure(true);
    // Setup scopes
    __Vscope_tb_cxltee_stage1_evidence.configure(this, name(), "tb_cxltee_stage1_evidence", "tb_cxltee_stage1_evidence", -9, VerilatedScope::SCOPE_OTHER);
    __Vscope_tb_cxltee_stage1_evidence__check.configure(this, name(), "tb_cxltee_stage1_evidence.check", "check", -9, VerilatedScope::SCOPE_OTHER);
}
