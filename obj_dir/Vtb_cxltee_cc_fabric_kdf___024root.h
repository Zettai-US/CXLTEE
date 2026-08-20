// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vtb_cxltee_cc_fabric_kdf.h for the primary calling header

#ifndef VERILATED_VTB_CXLTEE_CC_FABRIC_KDF___024ROOT_H_
#define VERILATED_VTB_CXLTEE_CC_FABRIC_KDF___024ROOT_H_  // guard

#include "verilated.h"
#include "verilated_timing.h"


class Vtb_cxltee_cc_fabric_kdf__Syms;

class alignas(VL_CACHE_LINE_BYTES) Vtb_cxltee_cc_fabric_kdf___024root final : public VerilatedModule {
  public:

    // DESIGN SPECIFIC STATE
    // Anonymous structures to workaround compiler member-count bugs
    struct {
        CData/*0:0*/ tb_cxltee_cc_fabric_kdf__DOT__clk;
        CData/*0:0*/ tb_cxltee_cc_fabric_kdf__DOT__rst_n;
        CData/*0:0*/ tb_cxltee_cc_fabric_kdf__DOT__seed_valid;
        CData/*0:0*/ tb_cxltee_cc_fabric_kdf__DOT__derive_valid;
        CData/*0:0*/ tb_cxltee_cc_fabric_kdf__DOT__operation_authorized;
        CData/*0:0*/ tb_cxltee_cc_fabric_kdf__DOT__clear_error;
        CData/*0:0*/ tb_cxltee_cc_fabric_kdf__DOT__security_zeroize;
        CData/*0:0*/ tb_cxltee_cc_fabric_kdf__DOT__seed_accepted;
        CData/*0:0*/ tb_cxltee_cc_fabric_kdf__DOT__derive_accepted;
        CData/*0:0*/ tb_cxltee_cc_fabric_kdf__DOT__seeded;
        CData/*0:0*/ tb_cxltee_cc_fabric_kdf__DOT__busy;
        CData/*0:0*/ tb_cxltee_cc_fabric_kdf__DOT__done;
        CData/*0:0*/ tb_cxltee_cc_fabric_kdf__DOT__operation_error;
        CData/*0:0*/ tb_cxltee_cc_fabric_kdf__DOT__key_install_valid;
        CData/*0:0*/ tb_cxltee_cc_fabric_kdf__DOT__key_install_direction;
        CData/*4:0*/ tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__state;
        CData/*0:0*/ tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__command_was_seed;
        CData/*0:0*/ tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_start;
        CData/*0:0*/ tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_ready;
        CData/*0:0*/ tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_done;
        CData/*1:0*/ tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_label;
        CData/*0:0*/ tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__internal_zeroize;
        CData/*0:0*/ tb_cxltee_cc_fabric_kdf__DOT__dut__DOT___Vpast_0_0;
        CData/*3:0*/ tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__state;
        CData/*1:0*/ tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__label_latched;
        CData/*0:0*/ tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_start;
        CData/*0:0*/ tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_ready;
        CData/*0:0*/ tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_done;
        CData/*0:0*/ tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT___Vpast_0_0;
        CData/*6:0*/ tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__round;
        CData/*0:0*/ tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__busy;
        CData/*0:0*/ tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT___Vpast_0_0;
        CData/*0:0*/ __VdlyVal__tb_cxltee_cc_fabric_kdf__DOT__clk__v0;
        CData/*0:0*/ __VdlySet__tb_cxltee_cc_fabric_kdf__DOT__clk__v0;
        CData/*0:0*/ __Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__key_install_valid;
        CData/*0:0*/ __Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__operation_authorized;
        CData/*0:0*/ __Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__seeded;
        CData/*0:0*/ __Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__busy;
        CData/*0:0*/ __Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT___Vpast_0_0;
        CData/*0:0*/ __Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__derive_accepted;
        CData/*0:0*/ __Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__security_zeroize;
        CData/*0:0*/ __Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_start;
        CData/*0:0*/ __Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_ready;
        CData/*0:0*/ __Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT___Vpast_0_0;
        CData/*0:0*/ __Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__internal_zeroize;
        CData/*0:0*/ __Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_start;
        CData/*0:0*/ __Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_ready;
        CData/*0:0*/ __Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT___Vpast_0_0;
        CData/*0:0*/ __VstlFirstIteration;
        CData/*0:0*/ __Vtrigprevexpr___TOP__tb_cxltee_cc_fabric_kdf__DOT__clk__0;
        CData/*0:0*/ __Vtrigprevexpr___TOP__tb_cxltee_cc_fabric_kdf__DOT__rst_n__0;
        CData/*0:0*/ __VactContinue;
        VlWide<8>/*255:0*/ tb_cxltee_cc_fabric_kdf__DOT__export_master_key;
        IData/*31:0*/ tb_cxltee_cc_fabric_kdf__DOT__generation;
        VlWide<8>/*255:0*/ tb_cxltee_cc_fabric_kdf__DOT__key_install_data;
        VlWide<8>/*255:0*/ tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__emk_latched;
        VlWide<8>/*255:0*/ tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__seed;
        VlWide<8>/*255:0*/ tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__h2d_key;
        VlWide<8>/*255:0*/ tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__d2h_key;
        VlWide<8>/*255:0*/ tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_key;
        VlWide<8>/*255:0*/ tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest;
        VlWide<8>/*255:0*/ tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__key_latched;
        VlWide<8>/*255:0*/ tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__inner_digest;
        VlWide<8>/*255:0*/ tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_initial_state;
    };
    struct {
        VlWide<8>/*255:0*/ tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out;
        VlWide<16>/*511:0*/ tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_block;
        IData/*31:0*/ tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__a;
        IData/*31:0*/ tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__b;
        IData/*31:0*/ tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__c;
        IData/*31:0*/ tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__d;
        IData/*31:0*/ tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__e;
        IData/*31:0*/ tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__f;
        IData/*31:0*/ tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__g;
        IData/*31:0*/ tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__h;
        IData/*31:0*/ tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__compress__DOT__wt;
        IData/*31:0*/ tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__compress__DOT__t1;
        IData/*31:0*/ tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__compress__DOT__t2;
        IData/*31:0*/ tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__compress__DOT__na;
        IData/*31:0*/ tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__compress__DOT__nb;
        IData/*31:0*/ tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__compress__DOT__nc;
        IData/*31:0*/ tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__compress__DOT__nd;
        IData/*31:0*/ tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__compress__DOT__ne;
        IData/*31:0*/ tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__compress__DOT__nf;
        IData/*31:0*/ tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__compress__DOT__ng;
        IData/*31:0*/ tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__compress__DOT__nh;
        IData/*31:0*/ __Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__generation;
        VlWide<8>/*255:0*/ __Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__key_install_data;
        VlWide<8>/*255:0*/ __Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__hmac_digest;
        VlWide<8>/*255:0*/ __Vsampled_TOP__tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__comp_state_out;
        IData/*31:0*/ __VactIterCount;
        VlUnpacked<IData/*31:0*/, 8> tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__base;
        VlUnpacked<IData/*31:0*/, 64> tb_cxltee_cc_fabric_kdf__DOT__dut__DOT__u_hmac__DOT__u_compress__DOT__w;
    };
    VlDelayScheduler __VdlySched;
    VlTriggerScheduler __VtrigSched_h48cc3282__0;
    VlTriggerVec<1> __VstlTriggered;
    VlTriggerVec<4> __VactTriggered;
    VlTriggerVec<4> __VnbaTriggered;

    // INTERNAL VARIABLES
    Vtb_cxltee_cc_fabric_kdf__Syms* const vlSymsp;

    // CONSTRUCTORS
    Vtb_cxltee_cc_fabric_kdf___024root(Vtb_cxltee_cc_fabric_kdf__Syms* symsp, const char* v__name);
    ~Vtb_cxltee_cc_fabric_kdf___024root();
    VL_UNCOPYABLE(Vtb_cxltee_cc_fabric_kdf___024root);

    // INTERNAL METHODS
    void __Vconfigure(bool first);
};


#endif  // guard
