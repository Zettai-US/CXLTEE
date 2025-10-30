// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Symbol table implementation internals

#include "Vtb_rv64_cxl_bridge_with_bfm__pch.h"
#include "Vtb_rv64_cxl_bridge_with_bfm.h"
#include "Vtb_rv64_cxl_bridge_with_bfm___024root.h"
#include "Vtb_rv64_cxl_bridge_with_bfm___024unit.h"

// FUNCTIONS
Vtb_rv64_cxl_bridge_with_bfm__Syms::~Vtb_rv64_cxl_bridge_with_bfm__Syms()
{
#ifdef VM_TRACE
    if (__Vm_dumping) _traceDumpClose();
#endif  // VM_TRACE
}

void Vtb_rv64_cxl_bridge_with_bfm__Syms::_traceDump() {
    const VerilatedLockGuard lock(__Vm_dumperMutex);
    __Vm_dumperp->dump(VL_TIME_Q());
}

void Vtb_rv64_cxl_bridge_with_bfm__Syms::_traceDumpOpen() {
    const VerilatedLockGuard lock(__Vm_dumperMutex);
    if (VL_UNLIKELY(!__Vm_dumperp)) {
        __Vm_dumperp = new VerilatedVcdC();
        __Vm_modelp->trace(__Vm_dumperp, 0, 0);
        std::string dumpfile = _vm_contextp__->dumpfileCheck();
        __Vm_dumperp->open(dumpfile.c_str());
        __Vm_dumping = true;
    }
}

void Vtb_rv64_cxl_bridge_with_bfm__Syms::_traceDumpClose() {
    const VerilatedLockGuard lock(__Vm_dumperMutex);
    __Vm_dumping = false;
    VL_DO_CLEAR(delete __Vm_dumperp, __Vm_dumperp = nullptr);
}

Vtb_rv64_cxl_bridge_with_bfm__Syms::Vtb_rv64_cxl_bridge_with_bfm__Syms(VerilatedContext* contextp, const char* namep, Vtb_rv64_cxl_bridge_with_bfm* modelp)
    : VerilatedSyms{contextp}
    // Setup internal state of the Syms class
    , __Vm_modelp{modelp}
    // Setup module instances
    , TOP{this, namep}
{
    // Configure time unit / time precision
    _vm_contextp__->timeunit(-9);
    _vm_contextp__->timeprecision(-12);
    // Setup each module's pointers to their submodules
    // Setup each module's pointer back to symbol table (for public functions)
    TOP.__Vconfigure(true);
    // Setup scopes
    __Vscope_tb_rv64_cxl_bridge_with_bfm.configure(this, name(), "tb_rv64_cxl_bridge_with_bfm", "tb_rv64_cxl_bridge_with_bfm", -9, VerilatedScope::SCOPE_OTHER);
    __Vscope_tb_rv64_cxl_bridge_with_bfm__addr_check.configure(this, name(), "tb_rv64_cxl_bridge_with_bfm.addr_check", "addr_check", -9, VerilatedScope::SCOPE_OTHER);
    __Vscope_tb_rv64_cxl_bridge_with_bfm__bfm.configure(this, name(), "tb_rv64_cxl_bridge_with_bfm.bfm", "bfm", -9, VerilatedScope::SCOPE_OTHER);
    __Vscope_tb_rv64_cxl_bridge_with_bfm__check_write.configure(this, name(), "tb_rv64_cxl_bridge_with_bfm.check_write", "check_write", -9, VerilatedScope::SCOPE_OTHER);
}
