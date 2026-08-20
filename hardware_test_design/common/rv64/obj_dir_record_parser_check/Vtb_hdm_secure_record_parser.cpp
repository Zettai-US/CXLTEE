// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Model implementation (design independent parts)

#include "Vtb_hdm_secure_record_parser__pch.h"

//============================================================
// Constructors

Vtb_hdm_secure_record_parser::Vtb_hdm_secure_record_parser(VerilatedContext* _vcontextp__, const char* _vcname__)
    : VerilatedModel{*_vcontextp__}
    , vlSymsp{new Vtb_hdm_secure_record_parser__Syms(contextp(), _vcname__, this)}
    , rootp{&(vlSymsp->TOP)}
{
    // Register model with the context
    contextp()->addModel(this);
}

Vtb_hdm_secure_record_parser::Vtb_hdm_secure_record_parser(const char* _vcname__)
    : Vtb_hdm_secure_record_parser(Verilated::threadContextp(), _vcname__)
{
}

//============================================================
// Destructor

Vtb_hdm_secure_record_parser::~Vtb_hdm_secure_record_parser() {
    delete vlSymsp;
}

//============================================================
// Evaluation function

#ifdef VL_DEBUG
void Vtb_hdm_secure_record_parser___024root___eval_debug_assertions(Vtb_hdm_secure_record_parser___024root* vlSelf);
#endif  // VL_DEBUG
void Vtb_hdm_secure_record_parser___024root___eval_static(Vtb_hdm_secure_record_parser___024root* vlSelf);
void Vtb_hdm_secure_record_parser___024root___eval_initial(Vtb_hdm_secure_record_parser___024root* vlSelf);
void Vtb_hdm_secure_record_parser___024root___eval_settle(Vtb_hdm_secure_record_parser___024root* vlSelf);
void Vtb_hdm_secure_record_parser___024root___eval(Vtb_hdm_secure_record_parser___024root* vlSelf);

void Vtb_hdm_secure_record_parser::eval_step() {
    VL_DEBUG_IF(VL_DBG_MSGF("+++++TOP Evaluate Vtb_hdm_secure_record_parser::eval_step\n"); );
#ifdef VL_DEBUG
    // Debug assertions
    Vtb_hdm_secure_record_parser___024root___eval_debug_assertions(&(vlSymsp->TOP));
#endif  // VL_DEBUG
    vlSymsp->__Vm_deleter.deleteAll();
    if (VL_UNLIKELY(!vlSymsp->__Vm_didInit)) {
        vlSymsp->__Vm_didInit = true;
        VL_DEBUG_IF(VL_DBG_MSGF("+ Initial\n"););
        Vtb_hdm_secure_record_parser___024root___eval_static(&(vlSymsp->TOP));
        Vtb_hdm_secure_record_parser___024root___eval_initial(&(vlSymsp->TOP));
        Vtb_hdm_secure_record_parser___024root___eval_settle(&(vlSymsp->TOP));
    }
    VL_DEBUG_IF(VL_DBG_MSGF("+ Eval\n"););
    Vtb_hdm_secure_record_parser___024root___eval(&(vlSymsp->TOP));
    // Evaluate cleanup
    Verilated::endOfEval(vlSymsp->__Vm_evalMsgQp);
}

//============================================================
// Events and timing
bool Vtb_hdm_secure_record_parser::eventsPending() { return !vlSymsp->TOP.__VdlySched.empty(); }

uint64_t Vtb_hdm_secure_record_parser::nextTimeSlot() { return vlSymsp->TOP.__VdlySched.nextTimeSlot(); }

//============================================================
// Utilities

const char* Vtb_hdm_secure_record_parser::name() const {
    return vlSymsp->name();
}

//============================================================
// Invoke final blocks

void Vtb_hdm_secure_record_parser___024root___eval_final(Vtb_hdm_secure_record_parser___024root* vlSelf);

VL_ATTR_COLD void Vtb_hdm_secure_record_parser::final() {
    Vtb_hdm_secure_record_parser___024root___eval_final(&(vlSymsp->TOP));
}

//============================================================
// Implementations of abstract methods from VerilatedModel

const char* Vtb_hdm_secure_record_parser::hierName() const { return vlSymsp->name(); }
const char* Vtb_hdm_secure_record_parser::modelName() const { return "Vtb_hdm_secure_record_parser"; }
unsigned Vtb_hdm_secure_record_parser::threads() const { return 1; }
void Vtb_hdm_secure_record_parser::prepareClone() const { contextp()->prepareClone(); }
void Vtb_hdm_secure_record_parser::atClone() const {
    contextp()->threadPoolpOnClone();
}
