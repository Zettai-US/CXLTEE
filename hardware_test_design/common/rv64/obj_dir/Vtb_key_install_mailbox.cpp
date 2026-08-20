// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Model implementation (design independent parts)

#include "Vtb_key_install_mailbox__pch.h"

//============================================================
// Constructors

Vtb_key_install_mailbox::Vtb_key_install_mailbox(VerilatedContext* _vcontextp__, const char* _vcname__)
    : VerilatedModel{*_vcontextp__}
    , vlSymsp{new Vtb_key_install_mailbox__Syms(contextp(), _vcname__, this)}
    , rootp{&(vlSymsp->TOP)}
{
    // Register model with the context
    contextp()->addModel(this);
}

Vtb_key_install_mailbox::Vtb_key_install_mailbox(const char* _vcname__)
    : Vtb_key_install_mailbox(Verilated::threadContextp(), _vcname__)
{
}

//============================================================
// Destructor

Vtb_key_install_mailbox::~Vtb_key_install_mailbox() {
    delete vlSymsp;
}

//============================================================
// Evaluation function

#ifdef VL_DEBUG
void Vtb_key_install_mailbox___024root___eval_debug_assertions(Vtb_key_install_mailbox___024root* vlSelf);
#endif  // VL_DEBUG
void Vtb_key_install_mailbox___024root___eval_static(Vtb_key_install_mailbox___024root* vlSelf);
void Vtb_key_install_mailbox___024root___eval_initial(Vtb_key_install_mailbox___024root* vlSelf);
void Vtb_key_install_mailbox___024root___eval_settle(Vtb_key_install_mailbox___024root* vlSelf);
void Vtb_key_install_mailbox___024root___eval(Vtb_key_install_mailbox___024root* vlSelf);

void Vtb_key_install_mailbox::eval_step() {
    VL_DEBUG_IF(VL_DBG_MSGF("+++++TOP Evaluate Vtb_key_install_mailbox::eval_step\n"); );
#ifdef VL_DEBUG
    // Debug assertions
    Vtb_key_install_mailbox___024root___eval_debug_assertions(&(vlSymsp->TOP));
#endif  // VL_DEBUG
    vlSymsp->__Vm_deleter.deleteAll();
    if (VL_UNLIKELY(!vlSymsp->__Vm_didInit)) {
        vlSymsp->__Vm_didInit = true;
        VL_DEBUG_IF(VL_DBG_MSGF("+ Initial\n"););
        Vtb_key_install_mailbox___024root___eval_static(&(vlSymsp->TOP));
        Vtb_key_install_mailbox___024root___eval_initial(&(vlSymsp->TOP));
        Vtb_key_install_mailbox___024root___eval_settle(&(vlSymsp->TOP));
    }
    VL_DEBUG_IF(VL_DBG_MSGF("+ Eval\n"););
    Vtb_key_install_mailbox___024root___eval(&(vlSymsp->TOP));
    // Evaluate cleanup
    Verilated::endOfEval(vlSymsp->__Vm_evalMsgQp);
}

//============================================================
// Events and timing
bool Vtb_key_install_mailbox::eventsPending() { return !vlSymsp->TOP.__VdlySched.empty(); }

uint64_t Vtb_key_install_mailbox::nextTimeSlot() { return vlSymsp->TOP.__VdlySched.nextTimeSlot(); }

//============================================================
// Utilities

const char* Vtb_key_install_mailbox::name() const {
    return vlSymsp->name();
}

//============================================================
// Invoke final blocks

void Vtb_key_install_mailbox___024root___eval_final(Vtb_key_install_mailbox___024root* vlSelf);

VL_ATTR_COLD void Vtb_key_install_mailbox::final() {
    Vtb_key_install_mailbox___024root___eval_final(&(vlSymsp->TOP));
}

//============================================================
// Implementations of abstract methods from VerilatedModel

const char* Vtb_key_install_mailbox::hierName() const { return vlSymsp->name(); }
const char* Vtb_key_install_mailbox::modelName() const { return "Vtb_key_install_mailbox"; }
unsigned Vtb_key_install_mailbox::threads() const { return 1; }
void Vtb_key_install_mailbox::prepareClone() const { contextp()->prepareClone(); }
void Vtb_key_install_mailbox::atClone() const {
    contextp()->threadPoolpOnClone();
}
