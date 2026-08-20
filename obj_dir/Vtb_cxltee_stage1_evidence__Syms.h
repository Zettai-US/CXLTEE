// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Symbol table internal header
//
// Internal details; most calling programs do not need this header,
// unless using verilator public meta comments.

#ifndef VERILATED_VTB_CXLTEE_STAGE1_EVIDENCE__SYMS_H_
#define VERILATED_VTB_CXLTEE_STAGE1_EVIDENCE__SYMS_H_  // guard

#include "verilated.h"

// INCLUDE MODEL CLASS

#include "Vtb_cxltee_stage1_evidence.h"

// INCLUDE MODULE CLASSES
#include "Vtb_cxltee_stage1_evidence___024root.h"

// SYMS CLASS (contains all model state)
class alignas(VL_CACHE_LINE_BYTES)Vtb_cxltee_stage1_evidence__Syms final : public VerilatedSyms {
  public:
    // INTERNAL STATE
    Vtb_cxltee_stage1_evidence* const __Vm_modelp;
    VlDeleter __Vm_deleter;
    bool __Vm_didInit = false;

    // MODULE INSTANCE STATE
    Vtb_cxltee_stage1_evidence___024root TOP;

    // SCOPE NAMES
    VerilatedScope __Vscope_tb_cxltee_stage1_evidence;
    VerilatedScope __Vscope_tb_cxltee_stage1_evidence__check;

    // CONSTRUCTORS
    Vtb_cxltee_stage1_evidence__Syms(VerilatedContext* contextp, const char* namep, Vtb_cxltee_stage1_evidence* modelp);
    ~Vtb_cxltee_stage1_evidence__Syms();

    // METHODS
    const char* name() { return TOP.name(); }
};

#endif  // guard
