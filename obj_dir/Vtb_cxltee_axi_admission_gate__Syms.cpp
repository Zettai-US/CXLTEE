// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Symbol table implementation internals

#include "Vtb_cxltee_axi_admission_gate__pch.h"
#include "Vtb_cxltee_axi_admission_gate.h"
#include "Vtb_cxltee_axi_admission_gate___024root.h"

// FUNCTIONS
Vtb_cxltee_axi_admission_gate__Syms::~Vtb_cxltee_axi_admission_gate__Syms()
{
}

Vtb_cxltee_axi_admission_gate__Syms::Vtb_cxltee_axi_admission_gate__Syms(VerilatedContext* contextp, const char* namep, Vtb_cxltee_axi_admission_gate* modelp)
    : VerilatedSyms{contextp}
    // Setup internal state of the Syms class
    , __Vm_modelp{modelp}
    // Setup module instances
    , TOP{this, namep}
{
        // Check resources
        Verilated::stackCheck(163);
    // Configure time unit / time precision
    _vm_contextp__->timeunit(-9);
    _vm_contextp__->timeprecision(-12);
    // Setup each module's pointers to their submodules
    // Setup each module's pointer back to symbol table (for public functions)
    TOP.__Vconfigure(true);
    // Setup scopes
    __Vscope_tb_cxltee_axi_admission_gate.configure(this, name(), "tb_cxltee_axi_admission_gate", "tb_cxltee_axi_admission_gate", -9, VerilatedScope::SCOPE_OTHER);
    __Vscope_tb_cxltee_axi_admission_gate__check.configure(this, name(), "tb_cxltee_axi_admission_gate.check", "check", -9, VerilatedScope::SCOPE_OTHER);
}
