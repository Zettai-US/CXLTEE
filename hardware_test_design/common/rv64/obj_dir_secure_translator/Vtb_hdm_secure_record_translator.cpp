// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Model implementation (design independent parts)

#include "Vtb_hdm_secure_record_translator__pch.h"

//============================================================
// Constructors

Vtb_hdm_secure_record_translator::Vtb_hdm_secure_record_translator(VerilatedContext* _vcontextp__, const char* _vcname__)
    : VerilatedModel{*_vcontextp__}
    , vlSymsp{new Vtb_hdm_secure_record_translator__Syms(contextp(), _vcname__, this)}
    , rootp{&(vlSymsp->TOP)}
{
    // Register model with the context
    contextp()->addModel(this);
}

Vtb_hdm_secure_record_translator::Vtb_hdm_secure_record_translator(const char* _vcname__)
    : Vtb_hdm_secure_record_translator(Verilated::threadContextp(), _vcname__)
{
}

//============================================================
// Destructor

Vtb_hdm_secure_record_translator::~Vtb_hdm_secure_record_translator() {
    delete vlSymsp;
}

//============================================================
// Evaluation function

#ifdef VL_DEBUG
void Vtb_hdm_secure_record_translator___024root___eval_debug_assertions(Vtb_hdm_secure_record_translator___024root* vlSelf);
#endif  // VL_DEBUG
void Vtb_hdm_secure_record_translator___024root___eval_static(Vtb_hdm_secure_record_translator___024root* vlSelf);
void Vtb_hdm_secure_record_translator___024root___eval_initial(Vtb_hdm_secure_record_translator___024root* vlSelf);
void Vtb_hdm_secure_record_translator___024root___eval_settle(Vtb_hdm_secure_record_translator___024root* vlSelf);
void Vtb_hdm_secure_record_translator___024root___eval(Vtb_hdm_secure_record_translator___024root* vlSelf);

void Vtb_hdm_secure_record_translator::eval_step() {
    VL_DEBUG_IF(VL_DBG_MSGF("+++++TOP Evaluate Vtb_hdm_secure_record_translator::eval_step\n"); );
#ifdef VL_DEBUG
    // Debug assertions
    Vtb_hdm_secure_record_translator___024root___eval_debug_assertions(&(vlSymsp->TOP));
#endif  // VL_DEBUG
    vlSymsp->__Vm_deleter.deleteAll();
    if (VL_UNLIKELY(!vlSymsp->__Vm_didInit)) {
        vlSymsp->__Vm_didInit = true;
        VL_DEBUG_IF(VL_DBG_MSGF("+ Initial\n"););
        Vtb_hdm_secure_record_translator___024root___eval_static(&(vlSymsp->TOP));
        Vtb_hdm_secure_record_translator___024root___eval_initial(&(vlSymsp->TOP));
        Vtb_hdm_secure_record_translator___024root___eval_settle(&(vlSymsp->TOP));
    }
    VL_DEBUG_IF(VL_DBG_MSGF("+ Eval\n"););
    Vtb_hdm_secure_record_translator___024root___eval(&(vlSymsp->TOP));
    // Evaluate cleanup
    Verilated::endOfEval(vlSymsp->__Vm_evalMsgQp);
}

//============================================================
// Events and timing
bool Vtb_hdm_secure_record_translator::eventsPending() { return !vlSymsp->TOP.__VdlySched.empty(); }

uint64_t Vtb_hdm_secure_record_translator::nextTimeSlot() { return vlSymsp->TOP.__VdlySched.nextTimeSlot(); }

//============================================================
// Utilities

const char* Vtb_hdm_secure_record_translator::name() const {
    return vlSymsp->name();
}

//============================================================
// Invoke final blocks

void Vtb_hdm_secure_record_translator___024root___eval_final(Vtb_hdm_secure_record_translator___024root* vlSelf);

VL_ATTR_COLD void Vtb_hdm_secure_record_translator::final() {
    Vtb_hdm_secure_record_translator___024root___eval_final(&(vlSymsp->TOP));
}

//============================================================
// Implementations of abstract methods from VerilatedModel

const char* Vtb_hdm_secure_record_translator::hierName() const { return vlSymsp->name(); }
const char* Vtb_hdm_secure_record_translator::modelName() const { return "Vtb_hdm_secure_record_translator"; }
unsigned Vtb_hdm_secure_record_translator::threads() const { return 1; }
void Vtb_hdm_secure_record_translator::prepareClone() const { contextp()->prepareClone(); }
void Vtb_hdm_secure_record_translator::atClone() const {
    contextp()->threadPoolpOnClone();
}
