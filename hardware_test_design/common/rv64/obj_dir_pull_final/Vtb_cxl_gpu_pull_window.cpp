// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Model implementation (design independent parts)

#include "Vtb_cxl_gpu_pull_window__pch.h"

//============================================================
// Constructors

Vtb_cxl_gpu_pull_window::Vtb_cxl_gpu_pull_window(VerilatedContext* _vcontextp__, const char* _vcname__)
    : VerilatedModel{*_vcontextp__}
    , vlSymsp{new Vtb_cxl_gpu_pull_window__Syms(contextp(), _vcname__, this)}
    , rootp{&(vlSymsp->TOP)}
{
    // Register model with the context
    contextp()->addModel(this);
}

Vtb_cxl_gpu_pull_window::Vtb_cxl_gpu_pull_window(const char* _vcname__)
    : Vtb_cxl_gpu_pull_window(Verilated::threadContextp(), _vcname__)
{
}

//============================================================
// Destructor

Vtb_cxl_gpu_pull_window::~Vtb_cxl_gpu_pull_window() {
    delete vlSymsp;
}

//============================================================
// Evaluation function

#ifdef VL_DEBUG
void Vtb_cxl_gpu_pull_window___024root___eval_debug_assertions(Vtb_cxl_gpu_pull_window___024root* vlSelf);
#endif  // VL_DEBUG
void Vtb_cxl_gpu_pull_window___024root___eval_static(Vtb_cxl_gpu_pull_window___024root* vlSelf);
void Vtb_cxl_gpu_pull_window___024root___eval_initial(Vtb_cxl_gpu_pull_window___024root* vlSelf);
void Vtb_cxl_gpu_pull_window___024root___eval_settle(Vtb_cxl_gpu_pull_window___024root* vlSelf);
void Vtb_cxl_gpu_pull_window___024root___eval(Vtb_cxl_gpu_pull_window___024root* vlSelf);

void Vtb_cxl_gpu_pull_window::eval_step() {
    VL_DEBUG_IF(VL_DBG_MSGF("+++++TOP Evaluate Vtb_cxl_gpu_pull_window::eval_step\n"); );
#ifdef VL_DEBUG
    // Debug assertions
    Vtb_cxl_gpu_pull_window___024root___eval_debug_assertions(&(vlSymsp->TOP));
#endif  // VL_DEBUG
    vlSymsp->__Vm_deleter.deleteAll();
    if (VL_UNLIKELY(!vlSymsp->__Vm_didInit)) {
        vlSymsp->__Vm_didInit = true;
        VL_DEBUG_IF(VL_DBG_MSGF("+ Initial\n"););
        Vtb_cxl_gpu_pull_window___024root___eval_static(&(vlSymsp->TOP));
        Vtb_cxl_gpu_pull_window___024root___eval_initial(&(vlSymsp->TOP));
        Vtb_cxl_gpu_pull_window___024root___eval_settle(&(vlSymsp->TOP));
    }
    VL_DEBUG_IF(VL_DBG_MSGF("+ Eval\n"););
    Vtb_cxl_gpu_pull_window___024root___eval(&(vlSymsp->TOP));
    // Evaluate cleanup
    Verilated::endOfEval(vlSymsp->__Vm_evalMsgQp);
}

//============================================================
// Events and timing
bool Vtb_cxl_gpu_pull_window::eventsPending() { return !vlSymsp->TOP.__VdlySched.empty(); }

uint64_t Vtb_cxl_gpu_pull_window::nextTimeSlot() { return vlSymsp->TOP.__VdlySched.nextTimeSlot(); }

//============================================================
// Utilities

const char* Vtb_cxl_gpu_pull_window::name() const {
    return vlSymsp->name();
}

//============================================================
// Invoke final blocks

void Vtb_cxl_gpu_pull_window___024root___eval_final(Vtb_cxl_gpu_pull_window___024root* vlSelf);

VL_ATTR_COLD void Vtb_cxl_gpu_pull_window::final() {
    Vtb_cxl_gpu_pull_window___024root___eval_final(&(vlSymsp->TOP));
}

//============================================================
// Implementations of abstract methods from VerilatedModel

const char* Vtb_cxl_gpu_pull_window::hierName() const { return vlSymsp->name(); }
const char* Vtb_cxl_gpu_pull_window::modelName() const { return "Vtb_cxl_gpu_pull_window"; }
unsigned Vtb_cxl_gpu_pull_window::threads() const { return 1; }
void Vtb_cxl_gpu_pull_window::prepareClone() const { contextp()->prepareClone(); }
void Vtb_cxl_gpu_pull_window::atClone() const {
    contextp()->threadPoolpOnClone();
}
