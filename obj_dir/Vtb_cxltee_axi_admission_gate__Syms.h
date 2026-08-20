// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Symbol table internal header
//
// Internal details; most calling programs do not need this header,
// unless using verilator public meta comments.

#ifndef VERILATED_VTB_CXLTEE_AXI_ADMISSION_GATE__SYMS_H_
#define VERILATED_VTB_CXLTEE_AXI_ADMISSION_GATE__SYMS_H_  // guard

#include "verilated.h"

// INCLUDE MODEL CLASS

#include "Vtb_cxltee_axi_admission_gate.h"

// INCLUDE MODULE CLASSES
#include "Vtb_cxltee_axi_admission_gate___024root.h"

// SYMS CLASS (contains all model state)
class alignas(VL_CACHE_LINE_BYTES)Vtb_cxltee_axi_admission_gate__Syms final : public VerilatedSyms {
  public:
    // INTERNAL STATE
    Vtb_cxltee_axi_admission_gate* const __Vm_modelp;
    VlDeleter __Vm_deleter;
    bool __Vm_didInit = false;

    // MODULE INSTANCE STATE
    Vtb_cxltee_axi_admission_gate___024root TOP;

    // SCOPE NAMES
    VerilatedScope __Vscope_tb_cxltee_axi_admission_gate;
    VerilatedScope __Vscope_tb_cxltee_axi_admission_gate__check;

    // CONSTRUCTORS
    Vtb_cxltee_axi_admission_gate__Syms(VerilatedContext* contextp, const char* namep, Vtb_cxltee_axi_admission_gate* modelp);
    ~Vtb_cxltee_axi_admission_gate__Syms();

    // METHODS
    const char* name() { return TOP.name(); }
};

#endif  // guard
