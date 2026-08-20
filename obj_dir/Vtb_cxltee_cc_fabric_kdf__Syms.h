// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Symbol table internal header
//
// Internal details; most calling programs do not need this header,
// unless using verilator public meta comments.

#ifndef VERILATED_VTB_CXLTEE_CC_FABRIC_KDF__SYMS_H_
#define VERILATED_VTB_CXLTEE_CC_FABRIC_KDF__SYMS_H_  // guard

#include "verilated.h"

// INCLUDE MODEL CLASS

#include "Vtb_cxltee_cc_fabric_kdf.h"

// INCLUDE MODULE CLASSES
#include "Vtb_cxltee_cc_fabric_kdf___024root.h"

// SYMS CLASS (contains all model state)
class alignas(VL_CACHE_LINE_BYTES)Vtb_cxltee_cc_fabric_kdf__Syms final : public VerilatedSyms {
  public:
    // INTERNAL STATE
    Vtb_cxltee_cc_fabric_kdf* const __Vm_modelp;
    VlDeleter __Vm_deleter;
    bool __Vm_didInit = false;

    // MODULE INSTANCE STATE
    Vtb_cxltee_cc_fabric_kdf___024root TOP;

    // SCOPE NAMES
    VerilatedScope __Vscope_tb_cxltee_cc_fabric_kdf;
    VerilatedScope __Vscope_tb_cxltee_cc_fabric_kdf__check;
    VerilatedScope __Vscope_tb_cxltee_cc_fabric_kdf__dut;
    VerilatedScope __Vscope_tb_cxltee_cc_fabric_kdf__dut__u_hmac;
    VerilatedScope __Vscope_tb_cxltee_cc_fabric_kdf__dut__u_hmac__u_compress;

    // CONSTRUCTORS
    Vtb_cxltee_cc_fabric_kdf__Syms(VerilatedContext* contextp, const char* namep, Vtb_cxltee_cc_fabric_kdf* modelp);
    ~Vtb_cxltee_cc_fabric_kdf__Syms();

    // METHODS
    const char* name() { return TOP.name(); }
};

#endif  // guard
