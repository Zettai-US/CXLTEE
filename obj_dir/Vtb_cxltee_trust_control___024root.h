// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vtb_cxltee_trust_control.h for the primary calling header

#ifndef VERILATED_VTB_CXLTEE_TRUST_CONTROL___024ROOT_H_
#define VERILATED_VTB_CXLTEE_TRUST_CONTROL___024ROOT_H_  // guard

#include "verilated.h"
#include "verilated_timing.h"


class Vtb_cxltee_trust_control__Syms;

class alignas(VL_CACHE_LINE_BYTES) Vtb_cxltee_trust_control___024root final : public VerilatedModule {
  public:

    // DESIGN SPECIFIC STATE
    // Anonymous structures to workaround compiler member-count bugs
    struct {
        CData/*0:0*/ tb_cxltee_trust_control__DOT__clk;
        CData/*0:0*/ tb_cxltee_trust_control__DOT__rst_n;
        CData/*0:0*/ tb_cxltee_trust_control__DOT__boot_wr_en;
        CData/*7:0*/ tb_cxltee_trust_control__DOT__boot_addr;
        CData/*0:0*/ tb_cxltee_trust_control__DOT__trust_wr_en;
        CData/*0:0*/ tb_cxltee_trust_control__DOT__session_ready;
        CData/*0:0*/ tb_cxltee_trust_control__DOT__session_revoke;
        CData/*0:0*/ tb_cxltee_trust_control__DOT__external_fatal_error;
        CData/*0:0*/ tb_cxltee_trust_control__DOT__crypto_direction;
        CData/*0:0*/ tb_cxltee_trust_control__DOT__active_key_valid;
        CData/*0:0*/ tb_cxltee_trust_control__DOT__req_valid;
        CData/*3:0*/ tb_cxltee_trust_control__DOT__req_source;
        CData/*0:0*/ tb_cxltee_trust_control__DOT__request_grant;
        CData/*0:0*/ tb_cxltee_trust_control__DOT__request_deny;
        CData/*2:0*/ tb_cxltee_trust_control__DOT__policy_state;
        CData/*0:0*/ tb_cxltee_trust_control__DOT__control_plane_enable;
        CData/*0:0*/ tb_cxltee_trust_control__DOT__bulk_data_enable;
        CData/*0:0*/ tb_cxltee_trust_control__DOT__security_zeroize;
        CData/*0:0*/ tb_cxltee_trust_control__DOT__iopmp_locked;
        CData/*0:0*/ tb_cxltee_trust_control__DOT__keys_ready;
        CData/*0:0*/ tb_cxltee_trust_control__DOT__dut__DOT__measurement_commit;
        CData/*0:0*/ tb_cxltee_trust_control__DOT__dut__DOT__debug_commit;
        CData/*0:0*/ tb_cxltee_trust_control__DOT__dut__DOT__debug_allow;
        CData/*0:0*/ tb_cxltee_trust_control__DOT__dut__DOT__attestation_commit;
        CData/*0:0*/ tb_cxltee_trust_control__DOT__dut__DOT__attestation_allow;
        CData/*0:0*/ tb_cxltee_trust_control__DOT__dut__DOT__runtime_measurement_valid;
        CData/*0:0*/ tb_cxltee_trust_control__DOT__dut__DOT__debug_policy_ok;
        CData/*0:0*/ tb_cxltee_trust_control__DOT__dut__DOT__attestation_authorized;
        CData/*0:0*/ tb_cxltee_trust_control__DOT__dut__DOT__evidence_error;
        CData/*0:0*/ tb_cxltee_trust_control__DOT__dut__DOT__iopmp_cfg_write;
        CData/*0:0*/ tb_cxltee_trust_control__DOT__dut__DOT__iopmp_cfg_entry_enable;
        CData/*0:0*/ tb_cxltee_trust_control__DOT__dut__DOT__iopmp_cfg_lock;
        CData/*1:0*/ tb_cxltee_trust_control__DOT__dut__DOT__iopmp_cfg_index;
        CData/*0:0*/ tb_cxltee_trust_control__DOT__dut__DOT__key_install_valid;
        CData/*0:0*/ tb_cxltee_trust_control__DOT__dut__DOT__key_install_direction;
        CData/*0:0*/ tb_cxltee_trust_control__DOT__dut__DOT__key_install_next;
        CData/*0:0*/ tb_cxltee_trust_control__DOT__dut__DOT__key_rotate_valid;
        CData/*0:0*/ tb_cxltee_trust_control__DOT__dut__DOT__key_rotate_direction;
        CData/*0:0*/ tb_cxltee_trust_control__DOT__dut__DOT__u_evidence__DOT__measurement_locked;
        CData/*0:0*/ tb_cxltee_trust_control__DOT__dut__DOT__u_evidence__DOT__debug_locked;
        CData/*0:0*/ tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__iopmp_config_error;
        CData/*0:0*/ tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__key_rotation_error;
        CData/*0:0*/ tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__fatal_security_error;
        CData/*0:0*/ tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT____Vcellinp__u_key_vault__install_authorized;
        CData/*0:0*/ tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_boot_control__DOT__cmd_valid;
        CData/*7:0*/ tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_boot_control__DOT__cmd;
        CData/*0:0*/ tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_boot_control__DOT__u_policy__DOT__persistent_preconditions;
        CData/*0:0*/ tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_boot_control__DOT__u_policy__DOT__run_preconditions;
        CData/*3:0*/ tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_enable;
        CData/*0:0*/ tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__lock_validation_error;
        CData/*0:0*/ tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_active_valid;
        CData/*0:0*/ tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_valid;
        CData/*0:0*/ tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_active_valid;
        CData/*0:0*/ tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_valid;
        CData/*0:0*/ __VdlyVal__tb_cxltee_trust_control__DOT__clk__v0;
        CData/*0:0*/ __VdlySet__tb_cxltee_trust_control__DOT__clk__v0;
        CData/*0:0*/ __VstlFirstIteration;
        CData/*0:0*/ __Vtrigprevexpr___TOP__tb_cxltee_trust_control__DOT__clk__0;
        CData/*0:0*/ __Vtrigprevexpr___TOP__tb_cxltee_trust_control__DOT__rst_n__0;
        CData/*0:0*/ __VactContinue;
        SData/*11:0*/ tb_cxltee_trust_control__DOT__trust_addr;
        SData/*15:0*/ tb_cxltee_trust_control__DOT__dut__DOT__iopmp_cfg_source_mask;
        IData/*31:0*/ tb_cxltee_trust_control__DOT__boot_wdata;
        IData/*31:0*/ tb_cxltee_trust_control__DOT__trust_wdata;
    };
    struct {
        VlWide<8>/*255:0*/ tb_cxltee_trust_control__DOT__active_key_to_crypto;
        IData/*31:0*/ tb_cxltee_trust_control__DOT__req_length_bytes;
        VlWide<12>/*383:0*/ tb_cxltee_trust_control__DOT__runtime_measurement_digest;
        IData/*31:0*/ tb_cxltee_trust_control__DOT__runtime_security_version;
        VlWide<12>/*383:0*/ tb_cxltee_trust_control__DOT__dut__DOT__measurement_digest;
        IData/*31:0*/ tb_cxltee_trust_control__DOT__dut__DOT__security_version;
        VlWide<8>/*255:0*/ tb_cxltee_trust_control__DOT__dut__DOT__key_install_data;
        IData/*31:0*/ tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__attested_session_lo;
        IData/*31:0*/ tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__attested_session_hi;
        IData/*31:0*/ tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__iopmp_base_lo;
        IData/*31:0*/ tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__iopmp_base_hi;
        IData/*31:0*/ tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__iopmp_limit_lo;
        IData/*31:0*/ tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__iopmp_limit_hi;
        IData/*31:0*/ tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT____Vlvbound_h47dda98b__0;
        VlWide<8>/*255:0*/ tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_active_key;
        VlWide<8>/*255:0*/ tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__tx_next_key;
        VlWide<8>/*255:0*/ tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_active_key;
        VlWide<8>/*255:0*/ tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_key_vault__DOT__rx_next_key;
        IData/*31:0*/ __VactIterCount;
        QData/*63:0*/ tb_cxltee_trust_control__DOT__current_session_id;
        QData/*63:0*/ tb_cxltee_trust_control__DOT__req_address;
        QData/*63:0*/ tb_cxltee_trust_control__DOT__authorized_session_id;
        QData/*63:0*/ tb_cxltee_trust_control__DOT__dut__DOT__attested_session_id;
        VlUnpacked<IData/*31:0*/, 12> tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__measurement_words;
        VlUnpacked<IData/*31:0*/, 8> tb_cxltee_trust_control__DOT__dut__DOT__u_stage1_mmio__DOT__key_words;
        VlUnpacked<QData/*63:0*/, 4> tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_base;
        VlUnpacked<QData/*63:0*/, 4> tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_limit;
        VlUnpacked<SData/*15:0*/, 4> tb_cxltee_trust_control__DOT__dut__DOT__u_boundary__DOT__u_iopmp__DOT__entry_source_mask;
    };
    VlDelayScheduler __VdlySched;
    VlTriggerScheduler __VtrigSched_h7605322c__0;
    VlTriggerVec<1> __VstlTriggered;
    VlTriggerVec<3> __VactTriggered;
    VlTriggerVec<3> __VnbaTriggered;

    // INTERNAL VARIABLES
    Vtb_cxltee_trust_control__Syms* const vlSymsp;

    // CONSTRUCTORS
    Vtb_cxltee_trust_control___024root(Vtb_cxltee_trust_control__Syms* symsp, const char* v__name);
    ~Vtb_cxltee_trust_control___024root();
    VL_UNCOPYABLE(Vtb_cxltee_trust_control___024root);

    // INTERNAL METHODS
    void __Vconfigure(bool first);
};


#endif  // guard
