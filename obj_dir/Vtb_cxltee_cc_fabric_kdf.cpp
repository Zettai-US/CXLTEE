// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Model implementation (design independent parts)

#include "Vtb_cxltee_cc_fabric_kdf__pch.h"

//============================================================
// Constructors

Vtb_cxltee_cc_fabric_kdf::Vtb_cxltee_cc_fabric_kdf(VerilatedContext* _vcontextp__, const char* _vcname__)
    : VerilatedModel{*_vcontextp__}
    , vlSymsp{new Vtb_cxltee_cc_fabric_kdf__Syms(contextp(), _vcname__, this)}
    , rootp{&(vlSymsp->TOP)}
{
    // Register model with the context
    contextp()->addModel(this);
}

Vtb_cxltee_cc_fabric_kdf::Vtb_cxltee_cc_fabric_kdf(const char* _vcname__)
    : Vtb_cxltee_cc_fabric_kdf(Verilated::threadContextp(), _vcname__)
{
}

//============================================================
// Destructor

Vtb_cxltee_cc_fabric_kdf::~Vtb_cxltee_cc_fabric_kdf() {
    delete vlSymsp;
}

//============================================================
// Evaluation function

#ifdef VL_DEBUG
void Vtb_cxltee_cc_fabric_kdf___024root___eval_debug_assertions(Vtb_cxltee_cc_fabric_kdf___024root* vlSelf);
#endif  // VL_DEBUG
void Vtb_cxltee_cc_fabric_kdf___024root___eval_static(Vtb_cxltee_cc_fabric_kdf___024root* vlSelf);
void Vtb_cxltee_cc_fabric_kdf___024root___eval_initial(Vtb_cxltee_cc_fabric_kdf___024root* vlSelf);
void Vtb_cxltee_cc_fabric_kdf___024root___eval_settle(Vtb_cxltee_cc_fabric_kdf___024root* vlSelf);
void Vtb_cxltee_cc_fabric_kdf___024root___eval(Vtb_cxltee_cc_fabric_kdf___024root* vlSelf);

void Vtb_cxltee_cc_fabric_kdf::eval_step() {
    VL_DEBUG_IF(VL_DBG_MSGF("+++++TOP Evaluate Vtb_cxltee_cc_fabric_kdf::eval_step\n"); );
#ifdef VL_DEBUG
    // Debug assertions
    Vtb_cxltee_cc_fabric_kdf___024root___eval_debug_assertions(&(vlSymsp->TOP));
#endif  // VL_DEBUG
    vlSymsp->__Vm_deleter.deleteAll();
    if (VL_UNLIKELY(!vlSymsp->__Vm_didInit)) {
        vlSymsp->__Vm_didInit = true;
        VL_DEBUG_IF(VL_DBG_MSGF("+ Initial\n"););
        Vtb_cxltee_cc_fabric_kdf___024root___eval_static(&(vlSymsp->TOP));
        Vtb_cxltee_cc_fabric_kdf___024root___eval_initial(&(vlSymsp->TOP));
        Vtb_cxltee_cc_fabric_kdf___024root___eval_settle(&(vlSymsp->TOP));
    }
    VL_DEBUG_IF(VL_DBG_MSGF("+ Eval\n"););
    Vtb_cxltee_cc_fabric_kdf___024root___eval(&(vlSymsp->TOP));
    // Evaluate cleanup
    Verilated::endOfEval(vlSymsp->__Vm_evalMsgQp);
}

//============================================================
// Events and timing
bool Vtb_cxltee_cc_fabric_kdf::eventsPending() { return !vlSymsp->TOP.__VdlySched.empty(); }

uint64_t Vtb_cxltee_cc_fabric_kdf::nextTimeSlot() { return vlSymsp->TOP.__VdlySched.nextTimeSlot(); }

//============================================================
// Utilities

const char* Vtb_cxltee_cc_fabric_kdf::name() const {
    return vlSymsp->name();
}

//============================================================
// Invoke final blocks

void Vtb_cxltee_cc_fabric_kdf___024root___eval_final(Vtb_cxltee_cc_fabric_kdf___024root* vlSelf);

VL_ATTR_COLD void Vtb_cxltee_cc_fabric_kdf::final() {
    Vtb_cxltee_cc_fabric_kdf___024root___eval_final(&(vlSymsp->TOP));
}

//============================================================
// Implementations of abstract methods from VerilatedModel

const char* Vtb_cxltee_cc_fabric_kdf::hierName() const { return vlSymsp->name(); }
const char* Vtb_cxltee_cc_fabric_kdf::modelName() const { return "Vtb_cxltee_cc_fabric_kdf"; }
unsigned Vtb_cxltee_cc_fabric_kdf::threads() const { return 1; }
void Vtb_cxltee_cc_fabric_kdf::prepareClone() const { contextp()->prepareClone(); }
void Vtb_cxltee_cc_fabric_kdf::atClone() const {
    contextp()->threadPoolpOnClone();
}
