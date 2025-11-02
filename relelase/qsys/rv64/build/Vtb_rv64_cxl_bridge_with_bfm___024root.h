// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vtb_rv64_cxl_bridge_with_bfm.h for the primary calling header

#ifndef VERILATED_VTB_RV64_CXL_BRIDGE_WITH_BFM___024ROOT_H_
#define VERILATED_VTB_RV64_CXL_BRIDGE_WITH_BFM___024ROOT_H_  // guard

#include "verilated.h"
#include "verilated_timing.h"


class Vtb_rv64_cxl_bridge_with_bfm__Syms;

class alignas(VL_CACHE_LINE_BYTES) Vtb_rv64_cxl_bridge_with_bfm___024root final : public VerilatedModule {
  public:

    // DESIGN SPECIFIC STATE
    // Anonymous structures to workaround compiler member-count bugs
    struct {
        CData/*0:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__clk;
        CData/*0:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ar_pending;
        CData/*0:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__rstn;
        CData/*0:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_valid;
        CData/*2:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_opcode;
        CData/*2:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_param;
        CData/*2:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_size;
        CData/*7:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_source;
        CData/*0:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_corrupt;
        CData/*0:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__tl_b_ready;
        CData/*0:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__tl_c_valid;
        CData/*2:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__tl_c_opcode;
        CData/*2:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__tl_c_param;
        CData/*2:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__tl_c_size;
        CData/*7:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__tl_c_source;
        CData/*0:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__tl_c_corrupt;
        CData/*0:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__tl_d_ready;
        CData/*2:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__tl_d_opcode;
        CData/*2:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__tl_d_param;
        CData/*7:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__tl_d_source;
        CData/*0:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__tl_d_denied;
        CData/*0:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__tl_e_valid;
        CData/*0:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__axi_awready;
        CData/*0:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__axi_wready;
        CData/*0:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__axi_bvalid;
        CData/*1:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__axi_bresp;
        CData/*0:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__axi_arready;
        CData/*4:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__axi_aruser;
        CData/*0:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__axi_rvalid;
        CData/*0:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__axi_rlast;
        CData/*1:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__axi_rresp;
        CData/*0:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__axi_ruser;
        CData/*0:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__enable_coherence;
        CData/*4:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__pending_awuser;
        CData/*0:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__aw_received;
        CData/*0:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__w_received;
        CData/*7:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__next_source_id;
        CData/*3:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id;
        CData/*3:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__lookup_tracker_id;
        CData/*0:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__tracker_alloc_valid;
        CData/*0:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__tracker_lookup_valid;
        CData/*0:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ch_a_fire;
        CData/*3:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ar_tracker_id;
        CData/*0:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_pending;
        CData/*3:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id;
        CData/*0:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_pending;
        CData/*3:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id;
        CData/*3:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__b_tracker_id;
        CData/*0:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__b_tracker_valid;
        CData/*0:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_pending;
        CData/*3:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id;
        CData/*0:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_fire;
        CData/*0:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__needs_grant_ack;
        CData/*3:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__e_tracker_id;
        CData/*0:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__e_tracker_valid;
        CData/*0:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h718abe39__0;
        CData/*7:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h69ce5f31__0;
        CData/*2:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_he4c043d9__0;
        CData/*2:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_hdf3e5aaa__0;
        CData/*2:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_he4b6ec43__0;
        CData/*0:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h6444af31__0;
        CData/*0:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h9b8bac1e__0;
        CData/*0:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h72fc8399__0;
        CData/*2:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_he5099d68__0;
    };
    struct {
        CData/*0:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h9b8bac1e__1;
        CData/*0:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h72fc8399__1;
        CData/*2:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_he5099d68__1;
        CData/*0:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h72fc8399__2;
        CData/*2:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_he5099d68__2;
        CData/*0:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h9b8bac1e__2;
        CData/*0:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h72fc8399__3;
        CData/*2:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_he5099d68__3;
        CData/*2:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h2f62973b__0;
        CData/*0:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h87783b6f__0;
        CData/*0:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h8d871d44__0;
        CData/*2:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h633bb6da__0;
        CData/*2:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_hcdd0873f__0;
        CData/*2:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h16a4c76e__0;
        CData/*0:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_hd988dabf__0;
        CData/*2:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h0456edb9__0;
        CData/*2:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h6e05e3df__0;
        CData/*0:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h885ed1d1__0;
        CData/*0:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h49ceafb0__0;
        CData/*2:0*/ __Vfunc_acquire_to_cxl_read_opcode__7__Vfuncout;
        CData/*2:0*/ __Vfunc_acquire_to_cxl_read_opcode__7__tl_param;
        CData/*2:0*/ __Vfunc_grant_param_from_acquire__8__Vfuncout;
        CData/*2:0*/ __Vfunc_grant_param_from_acquire__8__acquire_param;
        CData/*0:0*/ __Vfunc_grant_param_from_acquire__8__grant_exclusive;
        CData/*2:0*/ __Vfunc_grant_param_from_acquire__9__Vfuncout;
        CData/*2:0*/ __Vfunc_grant_param_from_acquire__9__acquire_param;
        CData/*0:0*/ __Vfunc_grant_param_from_acquire__9__grant_exclusive;
        CData/*0:0*/ __VstlFirstIteration;
        CData/*0:0*/ __Vtrigprevexpr___TOP__tb_rv64_cxl_bridge_with_bfm__DOT__clk__0;
        CData/*0:0*/ __Vtrigprevexpr___TOP__tb_rv64_cxl_bridge_with_bfm__DOT__rstn__0;
        CData/*0:0*/ __Vtrigprevexpr___TOP__tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ar_pending__0;
        CData/*0:0*/ __VactDidInit;
        CData/*0:0*/ __VactContinue;
        SData/*11:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__tl_d_sink;
        SData/*11:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__tl_e_sink;
        SData/*11:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__axi_bid;
        SData/*11:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__axi_arid;
        SData/*11:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__axi_rid;
        SData/*11:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__pending_awid;
        SData/*15:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__tracker_free;
        SData/*11:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h00740a5f__0;
        SData/*15:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_ha3979d93__0;
        SData/*15:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_hbd8a1c41__0;
        VlWide<16>/*511:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_data;
        VlWide<16>/*511:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__tl_c_data;
        VlWide<16>/*511:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__axi_rdata;
        VlWide<16>/*511:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata;
        IData/*31:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__test_passed;
        IData/*31:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__test_failed;
        IData/*31:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__unnamedblk3__DOT__i;
        IData/*31:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__acquire_count;
        IData/*31:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__get_count;
        IData/*31:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__put_count;
        IData/*31:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__grant_count;
        IData/*31:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__probe_count;
        IData/*31:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk1__DOT__i;
        IData/*31:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk2__DOT__i;
        IData/*31:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk3__DOT__i;
        IData/*31:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk4__DOT__i;
        IData/*31:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk5__DOT__i;
        IData/*31:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk6__DOT__i;
        IData/*31:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk7__DOT__i;
        IData/*31:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk8__DOT__i;
        IData/*31:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk9__DOT__i;
    };
    struct {
        IData/*31:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk10__DOT__i;
        VlWide<16>/*511:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_hfdd5a2bc__0;
        VlWide<16>/*511:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h4e7ce006__0;
        IData/*31:0*/ __VactIterCount;
        QData/*51:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_address;
        QData/*63:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_mask;
        QData/*51:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__tl_c_address;
        QData/*51:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__axi_araddr;
        QData/*51:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__base_start_address;
        QData/*51:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__pending_awaddr;
        QData/*45:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__unnamedblk1__DOT__cache_line;
        QData/*45:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__unnamedblk2__DOT__cache_line;
        QData/*51:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__check_write__DOT__cxl_addr;
        QData/*51:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__addr_check__DOT__expected_addr;
        VlWide<19>/*580:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn;
        VlWide<308>/*9855:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers;
        QData/*51:0*/ tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT____Vlvbound_h703bbeb8__0;
        VlUnpacked<CData/*0:0*/, 4> __Vm_traceActivity;
    };
    VlQueue<SData/*11:0*/> tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__pending_grant_acks;
    VlAssocArray<QData/*45:0*/, VlWide<16>/*511:0*/> tb_rv64_cxl_bridge_with_bfm__DOT__host_memory;
    VlQueue<VlWide<19>/*580:0*/> tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__a_fifo;
    VlDelayScheduler __VdlySched;
    VlTriggerScheduler __VtrigSched_hd313acee__0;
    VlTriggerScheduler __VtrigSched_h7a3aa82e__0;
    VlTriggerScheduler __VtrigSched_h8e9c3add__0;
    VlTriggerVec<1> __VstlTriggered;
    VlTriggerVec<4> __VactTriggered;
    VlTriggerVec<4> __VnbaTriggered;

    // INTERNAL VARIABLES
    Vtb_rv64_cxl_bridge_with_bfm__Syms* const vlSymsp;

    // CONSTRUCTORS
    Vtb_rv64_cxl_bridge_with_bfm___024root(Vtb_rv64_cxl_bridge_with_bfm__Syms* symsp, const char* v__name);
    ~Vtb_rv64_cxl_bridge_with_bfm___024root();
    VL_UNCOPYABLE(Vtb_rv64_cxl_bridge_with_bfm___024root);

    // INTERNAL METHODS
    void __Vconfigure(bool first);
};


#endif  // guard
