// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vtb_rv64_cxl_bridge_with_bfm.h for the primary calling header

#ifndef VERILATED_VTB_RV64_CXL_BRIDGE_WITH_BFM___024UNIT_H_
#define VERILATED_VTB_RV64_CXL_BRIDGE_WITH_BFM___024UNIT_H_  // guard

#include "verilated.h"
#include "verilated_timing.h"


class Vtb_rv64_cxl_bridge_with_bfm__Syms;

class alignas(VL_CACHE_LINE_BYTES) Vtb_rv64_cxl_bridge_with_bfm___024unit final : public VerilatedModule {
  public:

    // INTERNAL VARIABLES
    Vtb_rv64_cxl_bridge_with_bfm__Syms* const vlSymsp;

    // CONSTRUCTORS
    Vtb_rv64_cxl_bridge_with_bfm___024unit(Vtb_rv64_cxl_bridge_with_bfm__Syms* symsp, const char* v__name);
    ~Vtb_rv64_cxl_bridge_with_bfm___024unit();
    VL_UNCOPYABLE(Vtb_rv64_cxl_bridge_with_bfm___024unit);

    // INTERNAL METHODS
    void __Vconfigure(bool first);
};


#endif  // guard
