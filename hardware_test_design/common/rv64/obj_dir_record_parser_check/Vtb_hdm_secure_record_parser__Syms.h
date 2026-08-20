// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Symbol table internal header
//
// Internal details; most calling programs do not need this header,
// unless using verilator public meta comments.

#ifndef VERILATED_VTB_HDM_SECURE_RECORD_PARSER__SYMS_H_
#define VERILATED_VTB_HDM_SECURE_RECORD_PARSER__SYMS_H_  // guard

#include "verilated.h"

// INCLUDE MODEL CLASS

#include "Vtb_hdm_secure_record_parser.h"

// INCLUDE MODULE CLASSES
#include "Vtb_hdm_secure_record_parser___024root.h"

// SYMS CLASS (contains all model state)
class alignas(VL_CACHE_LINE_BYTES)Vtb_hdm_secure_record_parser__Syms final : public VerilatedSyms {
  public:
    // INTERNAL STATE
    Vtb_hdm_secure_record_parser* const __Vm_modelp;
    VlDeleter __Vm_deleter;
    bool __Vm_didInit = false;

    // MODULE INSTANCE STATE
    Vtb_hdm_secure_record_parser___024root TOP;

    // CONSTRUCTORS
    Vtb_hdm_secure_record_parser__Syms(VerilatedContext* contextp, const char* namep, Vtb_hdm_secure_record_parser* modelp);
    ~Vtb_hdm_secure_record_parser__Syms();

    // METHODS
    const char* name() { return TOP.name(); }
};

#endif  // guard
