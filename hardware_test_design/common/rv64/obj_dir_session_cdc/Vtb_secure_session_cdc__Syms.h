// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Symbol table internal header
//
// Internal details; most calling programs do not need this header,
// unless using verilator public meta comments.

#ifndef VERILATED_VTB_SECURE_SESSION_CDC__SYMS_H_
#define VERILATED_VTB_SECURE_SESSION_CDC__SYMS_H_  // guard

#include "verilated.h"

// INCLUDE MODEL CLASS

#include "Vtb_secure_session_cdc.h"

// INCLUDE MODULE CLASSES
#include "Vtb_secure_session_cdc___024root.h"

// SYMS CLASS (contains all model state)
class alignas(VL_CACHE_LINE_BYTES)Vtb_secure_session_cdc__Syms final : public VerilatedSyms {
  public:
    // INTERNAL STATE
    Vtb_secure_session_cdc* const __Vm_modelp;
    VlDeleter __Vm_deleter;
    bool __Vm_didInit = false;

    // MODULE INSTANCE STATE
    Vtb_secure_session_cdc___024root TOP;

    // CONSTRUCTORS
    Vtb_secure_session_cdc__Syms(VerilatedContext* contextp, const char* namep, Vtb_secure_session_cdc* modelp);
    ~Vtb_secure_session_cdc__Syms();

    // METHODS
    const char* name() { return TOP.name(); }
};

#endif  // guard
