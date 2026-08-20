// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Symbol table implementation internals

#include "Vtb_cxltee_cc_fabric_kdf__pch.h"
#include "Vtb_cxltee_cc_fabric_kdf.h"
#include "Vtb_cxltee_cc_fabric_kdf___024root.h"

// FUNCTIONS
Vtb_cxltee_cc_fabric_kdf__Syms::~Vtb_cxltee_cc_fabric_kdf__Syms()
{
}

Vtb_cxltee_cc_fabric_kdf__Syms::Vtb_cxltee_cc_fabric_kdf__Syms(VerilatedContext* contextp, const char* namep, Vtb_cxltee_cc_fabric_kdf* modelp)
    : VerilatedSyms{contextp}
    // Setup internal state of the Syms class
    , __Vm_modelp{modelp}
    // Setup module instances
    , TOP{this, namep}
{
        // Check resources
        Verilated::stackCheck(2870);
    // Configure time unit / time precision
    _vm_contextp__->timeunit(-9);
    _vm_contextp__->timeprecision(-12);
    // Setup each module's pointers to their submodules
    // Setup each module's pointer back to symbol table (for public functions)
    TOP.__Vconfigure(true);
    // Setup scopes
    __Vscope_tb_cxltee_cc_fabric_kdf.configure(this, name(), "tb_cxltee_cc_fabric_kdf", "tb_cxltee_cc_fabric_kdf", -9, VerilatedScope::SCOPE_OTHER);
    __Vscope_tb_cxltee_cc_fabric_kdf__check.configure(this, name(), "tb_cxltee_cc_fabric_kdf.check", "check", -9, VerilatedScope::SCOPE_OTHER);
    __Vscope_tb_cxltee_cc_fabric_kdf__dut.configure(this, name(), "tb_cxltee_cc_fabric_kdf.dut", "dut", -9, VerilatedScope::SCOPE_OTHER);
    __Vscope_tb_cxltee_cc_fabric_kdf__dut__u_hmac.configure(this, name(), "tb_cxltee_cc_fabric_kdf.dut.u_hmac", "u_hmac", -9, VerilatedScope::SCOPE_OTHER);
    __Vscope_tb_cxltee_cc_fabric_kdf__dut__u_hmac__u_compress.configure(this, name(), "tb_cxltee_cc_fabric_kdf.dut.u_hmac.u_compress", "u_compress", -9, VerilatedScope::SCOPE_OTHER);
}
