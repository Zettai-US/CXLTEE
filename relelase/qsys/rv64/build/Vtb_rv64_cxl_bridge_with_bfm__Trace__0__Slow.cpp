// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Tracing implementation internals
#include "verilated_vcd_c.h"
#include "Vtb_rv64_cxl_bridge_with_bfm__Syms.h"


VL_ATTR_COLD void Vtb_rv64_cxl_bridge_with_bfm___024root__trace_init_sub__TOP__tilelink_cxl_pkg__0(Vtb_rv64_cxl_bridge_with_bfm___024root* vlSelf, VerilatedVcd* tracep);

VL_ATTR_COLD void Vtb_rv64_cxl_bridge_with_bfm___024root__trace_init_sub__TOP__0(Vtb_rv64_cxl_bridge_with_bfm___024root* vlSelf, VerilatedVcd* tracep) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_rv64_cxl_bridge_with_bfm__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_rv64_cxl_bridge_with_bfm___024root__trace_init_sub__TOP__0\n"); );
    // Init
    const int c = vlSymsp->__Vm_baseCode;
    // Body
    tracep->pushPrefix("tilelink_cxl_pkg", VerilatedTracePrefixType::SCOPE_MODULE);
    Vtb_rv64_cxl_bridge_with_bfm___024root__trace_init_sub__TOP__tilelink_cxl_pkg__0(vlSelf, tracep);
    tracep->popPrefix();
    tracep->pushPrefix("tb_rv64_cxl_bridge_with_bfm", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBit(c+677,0,"clk",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+678,0,"rstn",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+19,0,"tl_a_valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+20,0,"tl_a_ready",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+21,0,"tl_a_opcode",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+22,0,"tl_a_param",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+23,0,"tl_a_size",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+24,0,"tl_a_source",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 7,0);
    tracep->declQuad(c+25,0,"tl_a_address",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 51,0);
    tracep->declQuad(c+27,0,"tl_a_mask",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 63,0);
    tracep->declArray(c+29,0,"tl_a_data",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 511,0);
    tracep->declBit(c+45,0,"tl_a_corrupt",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+681,0,"tl_b_valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+46,0,"tl_b_ready",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+682,0,"tl_b_opcode",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+682,0,"tl_b_param",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+683,0,"tl_b_size",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+684,0,"tl_b_source",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 7,0);
    tracep->declQuad(c+685,0,"tl_b_address",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 51,0);
    tracep->declQuad(c+687,0,"tl_b_mask",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 63,0);
    tracep->declArray(c+689,0,"tl_b_data",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 511,0);
    tracep->declBit(c+47,0,"tl_c_valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+705,0,"tl_c_ready",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+48,0,"tl_c_opcode",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+49,0,"tl_c_param",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+50,0,"tl_c_size",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+51,0,"tl_c_source",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 7,0);
    tracep->declQuad(c+52,0,"tl_c_address",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 51,0);
    tracep->declArray(c+54,0,"tl_c_data",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 511,0);
    tracep->declBit(c+70,0,"tl_c_corrupt",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+71,0,"tl_d_valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+72,0,"tl_d_ready",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+73,0,"tl_d_opcode",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+74,0,"tl_d_param",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+75,0,"tl_d_size",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+76,0,"tl_d_source",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 7,0);
    tracep->declBus(c+77,0,"tl_d_sink",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declArray(c+78,0,"tl_d_data",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 511,0);
    tracep->declBit(c+94,0,"tl_d_denied",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+95,0,"tl_d_corrupt",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+96,0,"tl_e_valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+705,0,"tl_e_ready",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+97,0,"tl_e_sink",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declBit(c+98,0,"axi_awvalid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+99,0,"axi_awready",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+100,0,"axi_awid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declQuad(c+679,0,"axi_awaddr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 51,0);
    tracep->declBus(c+684,0,"axi_awlen",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 7,0);
    tracep->declBus(c+683,0,"axi_awsize",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+706,0,"axi_awburst",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->pushPrefix("axi_awuser", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBit(c+2,0,"target_hdm",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+3,0,"do_not_send_d2hreq",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+4,0,"opcode",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->popPrefix();
    tracep->declBit(c+101,0,"axi_wvalid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+102,0,"axi_wready",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declArray(c+103,0,"axi_wdata",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 511,0);
    tracep->declQuad(c+687,0,"axi_wstrb",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 63,0);
    tracep->declBit(c+705,0,"axi_wlast",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->pushPrefix("axi_wuser", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBit(c+119,0,"poison",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->declBit(c+120,0,"axi_bvalid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+705,0,"axi_bready",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+121,0,"axi_bid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declBus(c+122,0,"axi_bresp",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBit(c+123,0,"axi_arvalid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+124,0,"axi_arready",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+125,0,"axi_arid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declQuad(c+126,0,"axi_araddr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 51,0);
    tracep->declBus(c+684,0,"axi_arlen",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 7,0);
    tracep->declBus(c+683,0,"axi_arsize",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+706,0,"axi_arburst",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->pushPrefix("axi_aruser", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBit(c+128,0,"target_hdm",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+129,0,"do_not_send_d2hreq",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+130,0,"opcode",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->popPrefix();
    tracep->declBit(c+131,0,"axi_rvalid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+705,0,"axi_rready",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+132,0,"axi_rid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declArray(c+133,0,"axi_rdata",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 511,0);
    tracep->declBit(c+149,0,"axi_rlast",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+150,0,"axi_rresp",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->pushPrefix("axi_ruser", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBit(c+151,0,"poison",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->declQuad(c+5,0,"base_start_address",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 51,0);
    tracep->declBit(c+7,0,"enable_coherence",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+152,0,"pending_awid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declQuad(c+153,0,"pending_awaddr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 51,0);
    tracep->declBus(c+155,0,"pending_awuser",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBit(c+156,0,"aw_received",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declArray(c+157,0,"pending_wdata",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 511,0);
    tracep->declBit(c+173,0,"w_received",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+8,0,"test_passed",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::INT, false,-1, 31,0);
    tracep->declBus(c+9,0,"test_failed",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::INT, false,-1, 31,0);
    tracep->pushPrefix("addr_check", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declQuad(c+10,0,"expected_addr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 51,0);
    tracep->popPrefix();
    tracep->pushPrefix("bfm", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBus(c+707,0,"ADDR_WIDTH",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+708,0,"DATA_WIDTH",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+709,0,"SOURCE_WIDTH",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+677,0,"clk",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+678,0,"rstn",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+19,0,"tl_a_valid",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+20,0,"tl_a_ready",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+21,0,"tl_a_opcode",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+22,0,"tl_a_param",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+23,0,"tl_a_size",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+24,0,"tl_a_source",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 7,0);
    tracep->declQuad(c+25,0,"tl_a_address",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 51,0);
    tracep->declQuad(c+27,0,"tl_a_mask",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 63,0);
    tracep->declArray(c+29,0,"tl_a_data",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 511,0);
    tracep->declBit(c+45,0,"tl_a_corrupt",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+681,0,"tl_b_valid",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+46,0,"tl_b_ready",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+682,0,"tl_b_opcode",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+682,0,"tl_b_param",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+683,0,"tl_b_size",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+684,0,"tl_b_source",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 7,0);
    tracep->declQuad(c+685,0,"tl_b_address",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 51,0);
    tracep->declQuad(c+687,0,"tl_b_mask",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 63,0);
    tracep->declArray(c+689,0,"tl_b_data",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 511,0);
    tracep->declBit(c+47,0,"tl_c_valid",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+705,0,"tl_c_ready",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+48,0,"tl_c_opcode",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+49,0,"tl_c_param",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+50,0,"tl_c_size",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+51,0,"tl_c_source",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 7,0);
    tracep->declQuad(c+52,0,"tl_c_address",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 51,0);
    tracep->declArray(c+54,0,"tl_c_data",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 511,0);
    tracep->declBit(c+70,0,"tl_c_corrupt",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+71,0,"tl_d_valid",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+72,0,"tl_d_ready",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+73,0,"tl_d_opcode",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+74,0,"tl_d_param",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+75,0,"tl_d_size",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+76,0,"tl_d_source",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 7,0);
    tracep->declBus(c+77,0,"tl_d_sink",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declArray(c+78,0,"tl_d_data",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 511,0);
    tracep->declBit(c+94,0,"tl_d_denied",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+95,0,"tl_d_corrupt",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+96,0,"tl_e_valid",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+705,0,"tl_e_ready",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+97,0,"tl_e_sink",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declBus(c+12,0,"next_source_id",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 7,0);
    tracep->declBus(c+13,0,"acquire_count",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::INT, false,-1, 31,0);
    tracep->declBus(c+14,0,"get_count",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::INT, false,-1, 31,0);
    tracep->declBus(c+15,0,"put_count",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::INT, false,-1, 31,0);
    tracep->declBus(c+174,0,"grant_count",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::INT, false,-1, 31,0);
    tracep->declBus(c+1,0,"probe_count",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::INT, false,-1, 31,0);
    tracep->pushPrefix("unnamedblk1", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->pushPrefix("txn", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+175,0,"opcode",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+176,0,"param",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+177,0,"size",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+178,0,"source",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 7,0);
    tracep->declQuad(c+179,0,"address",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 51,0);
    tracep->declArray(c+181,0,"data",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 511,0);
    tracep->popPrefix();
    tracep->popPrefix();
    tracep->popPrefix();
    tracep->pushPrefix("check_write", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declQuad(c+16,0,"cxl_addr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 51,0);
    tracep->popPrefix();
    tracep->pushPrefix("dut", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBus(c+707,0,"ADDR_WIDTH",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+708,0,"DATA_WIDTH",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+710,0,"ID_WIDTH",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+709,0,"TL_SOURCE_WIDTH",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+711,0,"NUM_TRACKERS",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+677,0,"clk",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+678,0,"rstn",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+19,0,"tl_a_valid",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+20,0,"tl_a_ready",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+21,0,"tl_a_opcode",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+22,0,"tl_a_param",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+23,0,"tl_a_size",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+24,0,"tl_a_source",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 7,0);
    tracep->declQuad(c+25,0,"tl_a_address",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 51,0);
    tracep->declQuad(c+27,0,"tl_a_mask",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 63,0);
    tracep->declArray(c+29,0,"tl_a_data",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 511,0);
    tracep->declBit(c+45,0,"tl_a_corrupt",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+681,0,"tl_b_valid",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+46,0,"tl_b_ready",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+682,0,"tl_b_opcode",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+682,0,"tl_b_param",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+683,0,"tl_b_size",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+684,0,"tl_b_source",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 7,0);
    tracep->declQuad(c+685,0,"tl_b_address",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 51,0);
    tracep->declQuad(c+687,0,"tl_b_mask",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 63,0);
    tracep->declArray(c+689,0,"tl_b_data",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 511,0);
    tracep->declBit(c+47,0,"tl_c_valid",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+705,0,"tl_c_ready",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+48,0,"tl_c_opcode",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+49,0,"tl_c_param",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+50,0,"tl_c_size",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+51,0,"tl_c_source",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 7,0);
    tracep->declQuad(c+52,0,"tl_c_address",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 51,0);
    tracep->declArray(c+54,0,"tl_c_data",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 511,0);
    tracep->declBit(c+70,0,"tl_c_corrupt",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+71,0,"tl_d_valid",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+72,0,"tl_d_ready",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+73,0,"tl_d_opcode",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+74,0,"tl_d_param",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+75,0,"tl_d_size",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+76,0,"tl_d_source",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 7,0);
    tracep->declBus(c+77,0,"tl_d_sink",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declArray(c+78,0,"tl_d_data",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 511,0);
    tracep->declBit(c+94,0,"tl_d_denied",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+95,0,"tl_d_corrupt",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+96,0,"tl_e_valid",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+705,0,"tl_e_ready",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+97,0,"tl_e_sink",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declBit(c+98,0,"axi_awvalid",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+99,0,"axi_awready",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+100,0,"axi_awid",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declQuad(c+679,0,"axi_awaddr",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 51,0);
    tracep->declBus(c+684,0,"axi_awlen",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 7,0);
    tracep->declBus(c+683,0,"axi_awsize",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+706,0,"axi_awburst",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->pushPrefix("axi_awuser", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBit(c+2,0,"target_hdm",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+3,0,"do_not_send_d2hreq",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+4,0,"opcode",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->popPrefix();
    tracep->declBit(c+101,0,"axi_wvalid",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+102,0,"axi_wready",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declArray(c+103,0,"axi_wdata",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 511,0);
    tracep->declQuad(c+687,0,"axi_wstrb",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 63,0);
    tracep->declBit(c+705,0,"axi_wlast",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->pushPrefix("axi_wuser", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBit(c+119,0,"poison",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->declBit(c+120,0,"axi_bvalid",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+705,0,"axi_bready",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+121,0,"axi_bid",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declBus(c+122,0,"axi_bresp",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBit(c+123,0,"axi_arvalid",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+124,0,"axi_arready",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+125,0,"axi_arid",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declQuad(c+126,0,"axi_araddr",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 51,0);
    tracep->declBus(c+684,0,"axi_arlen",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 7,0);
    tracep->declBus(c+683,0,"axi_arsize",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+706,0,"axi_arburst",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->pushPrefix("axi_aruser", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBit(c+128,0,"target_hdm",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+129,0,"do_not_send_d2hreq",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+130,0,"opcode",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->popPrefix();
    tracep->declBit(c+131,0,"axi_rvalid",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+705,0,"axi_rready",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+132,0,"axi_rid",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declArray(c+133,0,"axi_rdata",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 511,0);
    tracep->declBit(c+149,0,"axi_rlast",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+150,0,"axi_rresp",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->pushPrefix("axi_ruser", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBit(c+151,0,"poison",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->declQuad(c+5,0,"base_start_address",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 51,0);
    tracep->declBit(c+7,0,"enable_coherence",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->pushPrefix("trackers", VerilatedTracePrefixType::ARRAY_PACKED);
    tracep->pushPrefix("[0]", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBit(c+197,0,"valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+198,0,"tl_source",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 7,0);
    tracep->declBus(c+199,0,"axi_id",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declQuad(c+200,0,"address",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 51,0);
    tracep->declBus(c+202,0,"size",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+203,0,"tl_opcode",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+204,0,"tl_param",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+205,0,"state",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+206,0,"is_read",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declArray(c+207,0,"data",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 511,0);
    tracep->declBit(c+223,0,"corrupt",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+224,0,"denied",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("[1]", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBit(c+225,0,"valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+226,0,"tl_source",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 7,0);
    tracep->declBus(c+227,0,"axi_id",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declQuad(c+228,0,"address",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 51,0);
    tracep->declBus(c+230,0,"size",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+231,0,"tl_opcode",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+232,0,"tl_param",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+233,0,"state",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+234,0,"is_read",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declArray(c+235,0,"data",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 511,0);
    tracep->declBit(c+251,0,"corrupt",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+252,0,"denied",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("[2]", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBit(c+253,0,"valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+254,0,"tl_source",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 7,0);
    tracep->declBus(c+255,0,"axi_id",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declQuad(c+256,0,"address",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 51,0);
    tracep->declBus(c+258,0,"size",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+259,0,"tl_opcode",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+260,0,"tl_param",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+261,0,"state",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+262,0,"is_read",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declArray(c+263,0,"data",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 511,0);
    tracep->declBit(c+279,0,"corrupt",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+280,0,"denied",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("[3]", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBit(c+281,0,"valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+282,0,"tl_source",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 7,0);
    tracep->declBus(c+283,0,"axi_id",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declQuad(c+284,0,"address",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 51,0);
    tracep->declBus(c+286,0,"size",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+287,0,"tl_opcode",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+288,0,"tl_param",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+289,0,"state",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+290,0,"is_read",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declArray(c+291,0,"data",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 511,0);
    tracep->declBit(c+307,0,"corrupt",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+308,0,"denied",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("[4]", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBit(c+309,0,"valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+310,0,"tl_source",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 7,0);
    tracep->declBus(c+311,0,"axi_id",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declQuad(c+312,0,"address",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 51,0);
    tracep->declBus(c+314,0,"size",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+315,0,"tl_opcode",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+316,0,"tl_param",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+317,0,"state",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+318,0,"is_read",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declArray(c+319,0,"data",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 511,0);
    tracep->declBit(c+335,0,"corrupt",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+336,0,"denied",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("[5]", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBit(c+337,0,"valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+338,0,"tl_source",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 7,0);
    tracep->declBus(c+339,0,"axi_id",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declQuad(c+340,0,"address",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 51,0);
    tracep->declBus(c+342,0,"size",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+343,0,"tl_opcode",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+344,0,"tl_param",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+345,0,"state",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+346,0,"is_read",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declArray(c+347,0,"data",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 511,0);
    tracep->declBit(c+363,0,"corrupt",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+364,0,"denied",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("[6]", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBit(c+365,0,"valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+366,0,"tl_source",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 7,0);
    tracep->declBus(c+367,0,"axi_id",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declQuad(c+368,0,"address",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 51,0);
    tracep->declBus(c+370,0,"size",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+371,0,"tl_opcode",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+372,0,"tl_param",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+373,0,"state",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+374,0,"is_read",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declArray(c+375,0,"data",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 511,0);
    tracep->declBit(c+391,0,"corrupt",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+392,0,"denied",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("[7]", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBit(c+393,0,"valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+394,0,"tl_source",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 7,0);
    tracep->declBus(c+395,0,"axi_id",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declQuad(c+396,0,"address",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 51,0);
    tracep->declBus(c+398,0,"size",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+399,0,"tl_opcode",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+400,0,"tl_param",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+401,0,"state",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+402,0,"is_read",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declArray(c+403,0,"data",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 511,0);
    tracep->declBit(c+419,0,"corrupt",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+420,0,"denied",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("[8]", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBit(c+421,0,"valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+422,0,"tl_source",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 7,0);
    tracep->declBus(c+423,0,"axi_id",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declQuad(c+424,0,"address",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 51,0);
    tracep->declBus(c+426,0,"size",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+427,0,"tl_opcode",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+428,0,"tl_param",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+429,0,"state",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+430,0,"is_read",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declArray(c+431,0,"data",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 511,0);
    tracep->declBit(c+447,0,"corrupt",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+448,0,"denied",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("[9]", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBit(c+449,0,"valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+450,0,"tl_source",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 7,0);
    tracep->declBus(c+451,0,"axi_id",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declQuad(c+452,0,"address",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 51,0);
    tracep->declBus(c+454,0,"size",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+455,0,"tl_opcode",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+456,0,"tl_param",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+457,0,"state",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+458,0,"is_read",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declArray(c+459,0,"data",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 511,0);
    tracep->declBit(c+475,0,"corrupt",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+476,0,"denied",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("[10]", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBit(c+477,0,"valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+478,0,"tl_source",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 7,0);
    tracep->declBus(c+479,0,"axi_id",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declQuad(c+480,0,"address",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 51,0);
    tracep->declBus(c+482,0,"size",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+483,0,"tl_opcode",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+484,0,"tl_param",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+485,0,"state",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+486,0,"is_read",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declArray(c+487,0,"data",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 511,0);
    tracep->declBit(c+503,0,"corrupt",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+504,0,"denied",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("[11]", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBit(c+505,0,"valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+506,0,"tl_source",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 7,0);
    tracep->declBus(c+507,0,"axi_id",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declQuad(c+508,0,"address",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 51,0);
    tracep->declBus(c+510,0,"size",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+511,0,"tl_opcode",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+512,0,"tl_param",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+513,0,"state",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+514,0,"is_read",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declArray(c+515,0,"data",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 511,0);
    tracep->declBit(c+531,0,"corrupt",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+532,0,"denied",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("[12]", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBit(c+533,0,"valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+534,0,"tl_source",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 7,0);
    tracep->declBus(c+535,0,"axi_id",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declQuad(c+536,0,"address",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 51,0);
    tracep->declBus(c+538,0,"size",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+539,0,"tl_opcode",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+540,0,"tl_param",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+541,0,"state",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+542,0,"is_read",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declArray(c+543,0,"data",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 511,0);
    tracep->declBit(c+559,0,"corrupt",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+560,0,"denied",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("[13]", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBit(c+561,0,"valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+562,0,"tl_source",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 7,0);
    tracep->declBus(c+563,0,"axi_id",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declQuad(c+564,0,"address",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 51,0);
    tracep->declBus(c+566,0,"size",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+567,0,"tl_opcode",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+568,0,"tl_param",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+569,0,"state",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+570,0,"is_read",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declArray(c+571,0,"data",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 511,0);
    tracep->declBit(c+587,0,"corrupt",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+588,0,"denied",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("[14]", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBit(c+589,0,"valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+590,0,"tl_source",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 7,0);
    tracep->declBus(c+591,0,"axi_id",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declQuad(c+592,0,"address",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 51,0);
    tracep->declBus(c+594,0,"size",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+595,0,"tl_opcode",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+596,0,"tl_param",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+597,0,"state",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+598,0,"is_read",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declArray(c+599,0,"data",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 511,0);
    tracep->declBit(c+615,0,"corrupt",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+616,0,"denied",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("[15]", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBit(c+617,0,"valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+618,0,"tl_source",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 7,0);
    tracep->declBus(c+619,0,"axi_id",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declQuad(c+620,0,"address",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 51,0);
    tracep->declBus(c+622,0,"size",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+623,0,"tl_opcode",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+624,0,"tl_param",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+625,0,"state",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+626,0,"is_read",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declArray(c+627,0,"data",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 511,0);
    tracep->declBit(c+643,0,"corrupt",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+644,0,"denied",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->popPrefix();
    tracep->declBus(c+645,0,"tracker_free",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 15,0);
    tracep->declBus(c+646,0,"alloc_tracker_id",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 3,0);
    tracep->declBus(c+647,0,"lookup_tracker_id",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 3,0);
    tracep->declBit(c+648,0,"tracker_alloc_valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+649,0,"tracker_lookup_valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+650,0,"ch_a_fire",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+123,0,"ar_pending",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+651,0,"ar_tracker_id",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 3,0);
    tracep->declBit(c+652,0,"ar_fire",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+131,0,"r_fire",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+98,0,"aw_pending",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+653,0,"aw_tracker_id",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 3,0);
    tracep->declBit(c+654,0,"aw_fire",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+101,0,"w_pending",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+655,0,"w_tracker_id",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 3,0);
    tracep->declBit(c+656,0,"w_fire",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+120,0,"b_fire",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+657,0,"b_tracker_id",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 3,0);
    tracep->declBit(c+658,0,"b_tracker_valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+71,0,"d_pending",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+659,0,"d_tracker_id",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 3,0);
    tracep->declBit(c+660,0,"d_fire",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+661,0,"needs_grant_ack",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+96,0,"e_fire",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+662,0,"e_tracker_id",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 3,0);
    tracep->declBit(c+663,0,"e_tracker_valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->pushPrefix("unnamedblk1", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBus(c+664,0,"i",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::INT, false,-1, 31,0);
    tracep->popPrefix();
    tracep->pushPrefix("unnamedblk2", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBus(c+665,0,"i",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::INT, false,-1, 31,0);
    tracep->popPrefix();
    tracep->pushPrefix("unnamedblk3", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBus(c+666,0,"i",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::INT, false,-1, 31,0);
    tracep->popPrefix();
    tracep->pushPrefix("unnamedblk4", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBus(c+667,0,"i",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::INT, false,-1, 31,0);
    tracep->popPrefix();
    tracep->pushPrefix("unnamedblk5", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBus(c+668,0,"i",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::INT, false,-1, 31,0);
    tracep->popPrefix();
    tracep->pushPrefix("unnamedblk6", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBus(c+669,0,"i",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::INT, false,-1, 31,0);
    tracep->popPrefix();
    tracep->pushPrefix("unnamedblk7", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBus(c+670,0,"i",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::INT, false,-1, 31,0);
    tracep->popPrefix();
    tracep->pushPrefix("unnamedblk8", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBus(c+671,0,"i",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::INT, false,-1, 31,0);
    tracep->popPrefix();
    tracep->pushPrefix("unnamedblk9", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBus(c+672,0,"i",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::INT, false,-1, 31,0);
    tracep->popPrefix();
    tracep->popPrefix();
    tracep->pushPrefix("unnamedblk1", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declQuad(c+673,0,"cache_line",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 51,6);
    tracep->popPrefix();
    tracep->pushPrefix("unnamedblk2", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declQuad(c+675,0,"cache_line",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 51,6);
    tracep->popPrefix();
    tracep->pushPrefix("unnamedblk3", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBus(c+18,0,"i",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::INT, false,-1, 31,0);
    tracep->popPrefix();
    tracep->popPrefix();
}

VL_ATTR_COLD void Vtb_rv64_cxl_bridge_with_bfm___024root__trace_init_sub__TOP__tilelink_cxl_pkg__0(Vtb_rv64_cxl_bridge_with_bfm___024root* vlSelf, VerilatedVcd* tracep) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_rv64_cxl_bridge_with_bfm__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_rv64_cxl_bridge_with_bfm___024root__trace_init_sub__TOP__tilelink_cxl_pkg__0\n"); );
    // Init
    const int c = vlSymsp->__Vm_baseCode;
    // Body
    tracep->declBus(c+712,0,"ADDR_WIDTH",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::INT, false,-1, 31,0);
    tracep->declBus(c+713,0,"DATA_WIDTH",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::INT, false,-1, 31,0);
    tracep->declBus(c+714,0,"DATA_BYTES",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::INT, false,-1, 31,0);
    tracep->declBus(c+715,0,"TL_SOURCE_WIDTH",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::INT, false,-1, 31,0);
    tracep->declBus(c+716,0,"AXI_ID_WIDTH",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::INT, false,-1, 31,0);
    tracep->declBus(c+716,0,"TL_SINK_WIDTH",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::INT, false,-1, 31,0);
    tracep->declBus(c+717,0,"NUM_TRACKERS",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::INT, false,-1, 31,0);
    tracep->declBus(c+714,0,"CACHELINE_SIZE",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::INT, false,-1, 31,0);
    tracep->declBus(c+713,0,"CACHELINE_BITS",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::INT, false,-1, 31,0);
}

VL_ATTR_COLD void Vtb_rv64_cxl_bridge_with_bfm___024root__trace_init_top(Vtb_rv64_cxl_bridge_with_bfm___024root* vlSelf, VerilatedVcd* tracep) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_rv64_cxl_bridge_with_bfm__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_rv64_cxl_bridge_with_bfm___024root__trace_init_top\n"); );
    // Body
    Vtb_rv64_cxl_bridge_with_bfm___024root__trace_init_sub__TOP__0(vlSelf, tracep);
}

VL_ATTR_COLD void Vtb_rv64_cxl_bridge_with_bfm___024root__trace_const_0(void* voidSelf, VerilatedVcd::Buffer* bufp);
VL_ATTR_COLD void Vtb_rv64_cxl_bridge_with_bfm___024root__trace_full_0(void* voidSelf, VerilatedVcd::Buffer* bufp);
void Vtb_rv64_cxl_bridge_with_bfm___024root__trace_chg_0(void* voidSelf, VerilatedVcd::Buffer* bufp);
void Vtb_rv64_cxl_bridge_with_bfm___024root__trace_cleanup(void* voidSelf, VerilatedVcd* /*unused*/);

VL_ATTR_COLD void Vtb_rv64_cxl_bridge_with_bfm___024root__trace_register(Vtb_rv64_cxl_bridge_with_bfm___024root* vlSelf, VerilatedVcd* tracep) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_rv64_cxl_bridge_with_bfm__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_rv64_cxl_bridge_with_bfm___024root__trace_register\n"); );
    // Body
    tracep->addConstCb(&Vtb_rv64_cxl_bridge_with_bfm___024root__trace_const_0, 0U, vlSelf);
    tracep->addFullCb(&Vtb_rv64_cxl_bridge_with_bfm___024root__trace_full_0, 0U, vlSelf);
    tracep->addChgCb(&Vtb_rv64_cxl_bridge_with_bfm___024root__trace_chg_0, 0U, vlSelf);
    tracep->addCleanupCb(&Vtb_rv64_cxl_bridge_with_bfm___024root__trace_cleanup, vlSelf);
}

VL_ATTR_COLD void Vtb_rv64_cxl_bridge_with_bfm___024root__trace_const_0_sub_0(Vtb_rv64_cxl_bridge_with_bfm___024root* vlSelf, VerilatedVcd::Buffer* bufp);

VL_ATTR_COLD void Vtb_rv64_cxl_bridge_with_bfm___024root__trace_const_0(void* voidSelf, VerilatedVcd::Buffer* bufp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_rv64_cxl_bridge_with_bfm___024root__trace_const_0\n"); );
    // Init
    Vtb_rv64_cxl_bridge_with_bfm___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vtb_rv64_cxl_bridge_with_bfm___024root*>(voidSelf);
    Vtb_rv64_cxl_bridge_with_bfm__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    // Body
    Vtb_rv64_cxl_bridge_with_bfm___024root__trace_const_0_sub_0((&vlSymsp->TOP), bufp);
}

extern const VlWide<16>/*511:0*/ Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0;

VL_ATTR_COLD void Vtb_rv64_cxl_bridge_with_bfm___024root__trace_const_0_sub_0(Vtb_rv64_cxl_bridge_with_bfm___024root* vlSelf, VerilatedVcd::Buffer* bufp) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_rv64_cxl_bridge_with_bfm__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_rv64_cxl_bridge_with_bfm___024root__trace_const_0_sub_0\n"); );
    // Init
    uint32_t* const oldp VL_ATTR_UNUSED = bufp->oldp(vlSymsp->__Vm_baseCode);
    // Body
    bufp->fullBit(oldp+681,(0U));
    bufp->fullCData(oldp+682,(0U),3);
    bufp->fullCData(oldp+683,(6U),3);
    bufp->fullCData(oldp+684,(0U),8);
    bufp->fullQData(oldp+685,(0ULL),52);
    bufp->fullQData(oldp+687,(0xffffffffffffffffULL),64);
    bufp->fullWData(oldp+689,(Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0),512);
    bufp->fullBit(oldp+705,(1U));
    bufp->fullCData(oldp+706,(0U),2);
    bufp->fullIData(oldp+707,(0x34U),32);
    bufp->fullIData(oldp+708,(0x200U),32);
    bufp->fullIData(oldp+709,(8U),32);
    bufp->fullIData(oldp+710,(0xcU),32);
    bufp->fullIData(oldp+711,(0x10U),32);
    bufp->fullIData(oldp+712,(0x34U),32);
    bufp->fullIData(oldp+713,(0x200U),32);
    bufp->fullIData(oldp+714,(0x40U),32);
    bufp->fullIData(oldp+715,(8U),32);
    bufp->fullIData(oldp+716,(0xcU),32);
    bufp->fullIData(oldp+717,(0x10U),32);
}

VL_ATTR_COLD void Vtb_rv64_cxl_bridge_with_bfm___024root__trace_full_0_sub_0(Vtb_rv64_cxl_bridge_with_bfm___024root* vlSelf, VerilatedVcd::Buffer* bufp);

VL_ATTR_COLD void Vtb_rv64_cxl_bridge_with_bfm___024root__trace_full_0(void* voidSelf, VerilatedVcd::Buffer* bufp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_rv64_cxl_bridge_with_bfm___024root__trace_full_0\n"); );
    // Init
    Vtb_rv64_cxl_bridge_with_bfm___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vtb_rv64_cxl_bridge_with_bfm___024root*>(voidSelf);
    Vtb_rv64_cxl_bridge_with_bfm__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    // Body
    Vtb_rv64_cxl_bridge_with_bfm___024root__trace_full_0_sub_0((&vlSymsp->TOP), bufp);
}

VL_ATTR_COLD void Vtb_rv64_cxl_bridge_with_bfm___024root__trace_full_0_sub_0(Vtb_rv64_cxl_bridge_with_bfm___024root* vlSelf, VerilatedVcd::Buffer* bufp) {
    if (false && vlSelf) {}  // Prevent unused
    Vtb_rv64_cxl_bridge_with_bfm__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_rv64_cxl_bridge_with_bfm___024root__trace_full_0_sub_0\n"); );
    // Init
    uint32_t* const oldp VL_ATTR_UNUSED = bufp->oldp(vlSymsp->__Vm_baseCode);
    VlWide<16>/*511:0*/ __Vtemp_3;
    VlWide<16>/*511:0*/ __Vtemp_6;
    VlWide<16>/*511:0*/ __Vtemp_7;
    VlWide<16>/*511:0*/ __Vtemp_8;
    VlWide<16>/*511:0*/ __Vtemp_9;
    VlWide<16>/*511:0*/ __Vtemp_10;
    VlWide<16>/*511:0*/ __Vtemp_11;
    VlWide<16>/*511:0*/ __Vtemp_12;
    VlWide<16>/*511:0*/ __Vtemp_13;
    VlWide<16>/*511:0*/ __Vtemp_14;
    VlWide<16>/*511:0*/ __Vtemp_15;
    VlWide<16>/*511:0*/ __Vtemp_16;
    VlWide<16>/*511:0*/ __Vtemp_17;
    VlWide<16>/*511:0*/ __Vtemp_18;
    VlWide<16>/*511:0*/ __Vtemp_19;
    VlWide<16>/*511:0*/ __Vtemp_20;
    VlWide<16>/*511:0*/ __Vtemp_21;
    VlWide<16>/*511:0*/ __Vtemp_22;
    VlWide<16>/*511:0*/ __Vtemp_23;
    // Body
    bufp->fullIData(oldp+1,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__probe_count),32);
    bufp->fullBit(oldp+2,(0U));
    bufp->fullBit(oldp+3,((1U & (~ (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__enable_coherence)))));
    bufp->fullCData(oldp+4,(0U),3);
    bufp->fullQData(oldp+5,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__base_start_address),52);
    bufp->fullBit(oldp+7,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__enable_coherence));
    bufp->fullIData(oldp+8,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__test_passed),32);
    bufp->fullIData(oldp+9,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__test_failed),32);
    bufp->fullQData(oldp+10,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__addr_check__DOT__expected_addr),52);
    bufp->fullCData(oldp+12,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__next_source_id),8);
    bufp->fullIData(oldp+13,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__acquire_count),32);
    bufp->fullIData(oldp+14,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__get_count),32);
    bufp->fullIData(oldp+15,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__put_count),32);
    bufp->fullQData(oldp+16,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__check_write__DOT__cxl_addr),52);
    bufp->fullIData(oldp+18,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__unnamedblk3__DOT__i),32);
    bufp->fullBit(oldp+19,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_valid));
    bufp->fullBit(oldp+20,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_ready));
    bufp->fullCData(oldp+21,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_opcode),3);
    bufp->fullCData(oldp+22,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_param),3);
    bufp->fullCData(oldp+23,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_size),3);
    bufp->fullCData(oldp+24,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_source),8);
    bufp->fullQData(oldp+25,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_address),52);
    bufp->fullQData(oldp+27,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_mask),64);
    bufp->fullWData(oldp+29,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_data),512);
    bufp->fullBit(oldp+45,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_a_corrupt));
    bufp->fullBit(oldp+46,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_b_ready));
    bufp->fullBit(oldp+47,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_c_valid));
    bufp->fullCData(oldp+48,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_c_opcode),3);
    bufp->fullCData(oldp+49,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_c_param),3);
    bufp->fullCData(oldp+50,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_c_size),3);
    bufp->fullCData(oldp+51,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_c_source),8);
    bufp->fullQData(oldp+52,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_c_address),52);
    bufp->fullWData(oldp+54,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_c_data),512);
    bufp->fullBit(oldp+70,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_c_corrupt));
    bufp->fullBit(oldp+71,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_pending));
    bufp->fullBit(oldp+72,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_d_ready));
    bufp->fullCData(oldp+73,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_d_opcode),3);
    bufp->fullCData(oldp+74,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_d_param),3);
    bufp->fullCData(oldp+75,(((0x257fU >= ((IData)(0x20cU) 
                                           + (0x3fffU 
                                              & ((IData)(0x258U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))
                               ? (7U & (((0U == (0x1fU 
                                                 & ((IData)(0x20cU) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x258U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                                          ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                                  (((IData)(0x20eU) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x258U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                                   >> 5U)] 
                                                  << 
                                                  ((IData)(0x20U) 
                                                   - 
                                                   (0x1fU 
                                                    & ((IData)(0x20cU) 
                                                       + 
                                                       (0x3fffU 
                                                        & ((IData)(0x258U) 
                                                           * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                                        | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                           (((IData)(0x20cU) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                            >> 5U)] 
                                           >> (0x1fU 
                                               & ((IData)(0x20cU) 
                                                  + 
                                                  (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))))
                               : 0U)),3);
    bufp->fullCData(oldp+76,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_d_source),8);
    bufp->fullSData(oldp+77,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_d_sink),12);
    if ((0x257fU >= ((IData)(2U) + (0x3fffU & ((IData)(0x258U) 
                                               * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))) {
        __Vtemp_3[0U] = (((0U == (0x1fU & ((IData)(2U) 
                                           + (0x3fffU 
                                              & ((IData)(0x258U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                           ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                   ((IData)(1U) + (
                                                   ((IData)(2U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x258U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                                   >> 5U))] 
                                   << ((IData)(0x20U) 
                                       - (0x1fU & ((IData)(2U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x258U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                         | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                            (((IData)(2U) + (0x3fffU 
                                             & ((IData)(0x258U) 
                                                * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                             >> 5U)] >> (0x1fU & ((IData)(2U) 
                                                  + 
                                                  (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
        __Vtemp_3[1U] = (((0U == (0x1fU & ((IData)(2U) 
                                           + (0x3fffU 
                                              & ((IData)(0x258U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                           ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                   ((IData)(2U) + (
                                                   ((IData)(2U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x258U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                                   >> 5U))] 
                                   << ((IData)(0x20U) 
                                       - (0x1fU & ((IData)(2U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x258U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                         | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                            ((IData)(1U) + (((IData)(2U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                            >> 5U))] 
                            >> (0x1fU & ((IData)(2U) 
                                         + (0x3fffU 
                                            & ((IData)(0x258U) 
                                               * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
        __Vtemp_3[2U] = (((0U == (0x1fU & ((IData)(2U) 
                                           + (0x3fffU 
                                              & ((IData)(0x258U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                           ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                   ((IData)(3U) + (
                                                   ((IData)(2U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x258U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                                   >> 5U))] 
                                   << ((IData)(0x20U) 
                                       - (0x1fU & ((IData)(2U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x258U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                         | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                            ((IData)(2U) + (((IData)(2U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                            >> 5U))] 
                            >> (0x1fU & ((IData)(2U) 
                                         + (0x3fffU 
                                            & ((IData)(0x258U) 
                                               * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
        __Vtemp_3[3U] = (((0U == (0x1fU & ((IData)(2U) 
                                           + (0x3fffU 
                                              & ((IData)(0x258U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                           ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                   ((IData)(4U) + (
                                                   ((IData)(2U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x258U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                                   >> 5U))] 
                                   << ((IData)(0x20U) 
                                       - (0x1fU & ((IData)(2U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x258U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                         | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                            ((IData)(3U) + (((IData)(2U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                            >> 5U))] 
                            >> (0x1fU & ((IData)(2U) 
                                         + (0x3fffU 
                                            & ((IData)(0x258U) 
                                               * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
        __Vtemp_3[4U] = (((0U == (0x1fU & ((IData)(2U) 
                                           + (0x3fffU 
                                              & ((IData)(0x258U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                           ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                   ((IData)(5U) + (
                                                   ((IData)(2U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x258U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                                   >> 5U))] 
                                   << ((IData)(0x20U) 
                                       - (0x1fU & ((IData)(2U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x258U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                         | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                            ((IData)(4U) + (((IData)(2U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                            >> 5U))] 
                            >> (0x1fU & ((IData)(2U) 
                                         + (0x3fffU 
                                            & ((IData)(0x258U) 
                                               * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
        __Vtemp_3[5U] = (((0U == (0x1fU & ((IData)(2U) 
                                           + (0x3fffU 
                                              & ((IData)(0x258U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                           ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                   ((IData)(6U) + (
                                                   ((IData)(2U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x258U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                                   >> 5U))] 
                                   << ((IData)(0x20U) 
                                       - (0x1fU & ((IData)(2U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x258U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                         | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                            ((IData)(5U) + (((IData)(2U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                            >> 5U))] 
                            >> (0x1fU & ((IData)(2U) 
                                         + (0x3fffU 
                                            & ((IData)(0x258U) 
                                               * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
        __Vtemp_3[6U] = (((0U == (0x1fU & ((IData)(2U) 
                                           + (0x3fffU 
                                              & ((IData)(0x258U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                           ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                   ((IData)(7U) + (
                                                   ((IData)(2U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x258U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                                   >> 5U))] 
                                   << ((IData)(0x20U) 
                                       - (0x1fU & ((IData)(2U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x258U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                         | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                            ((IData)(6U) + (((IData)(2U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                            >> 5U))] 
                            >> (0x1fU & ((IData)(2U) 
                                         + (0x3fffU 
                                            & ((IData)(0x258U) 
                                               * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
        __Vtemp_3[7U] = (((0U == (0x1fU & ((IData)(2U) 
                                           + (0x3fffU 
                                              & ((IData)(0x258U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                           ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                   ((IData)(8U) + (
                                                   ((IData)(2U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x258U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                                   >> 5U))] 
                                   << ((IData)(0x20U) 
                                       - (0x1fU & ((IData)(2U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x258U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                         | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                            ((IData)(7U) + (((IData)(2U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                            >> 5U))] 
                            >> (0x1fU & ((IData)(2U) 
                                         + (0x3fffU 
                                            & ((IData)(0x258U) 
                                               * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
        __Vtemp_3[8U] = (((0U == (0x1fU & ((IData)(2U) 
                                           + (0x3fffU 
                                              & ((IData)(0x258U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                           ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                   ((IData)(9U) + (
                                                   ((IData)(2U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x258U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                                   >> 5U))] 
                                   << ((IData)(0x20U) 
                                       - (0x1fU & ((IData)(2U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x258U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                         | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                            ((IData)(8U) + (((IData)(2U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                            >> 5U))] 
                            >> (0x1fU & ((IData)(2U) 
                                         + (0x3fffU 
                                            & ((IData)(0x258U) 
                                               * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
        __Vtemp_3[9U] = (((0U == (0x1fU & ((IData)(2U) 
                                           + (0x3fffU 
                                              & ((IData)(0x258U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                           ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                   ((IData)(0xaU) + 
                                    (((IData)(2U) + 
                                      (0x3fffU & ((IData)(0x258U) 
                                                  * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                     >> 5U))] << ((IData)(0x20U) 
                                                  - 
                                                  (0x1fU 
                                                   & ((IData)(2U) 
                                                      + 
                                                      (0x3fffU 
                                                       & ((IData)(0x258U) 
                                                          * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                         | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                            ((IData)(9U) + (((IData)(2U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                            >> 5U))] 
                            >> (0x1fU & ((IData)(2U) 
                                         + (0x3fffU 
                                            & ((IData)(0x258U) 
                                               * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
        __Vtemp_3[0xaU] = (((0U == (0x1fU & ((IData)(2U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                             ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                     ((IData)(0xbU) 
                                      + (((IData)(2U) 
                                          + (0x3fffU 
                                             & ((IData)(0x258U) 
                                                * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                         >> 5U))] << 
                                     ((IData)(0x20U) 
                                      - (0x1fU & ((IData)(2U) 
                                                  + 
                                                  (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                           | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                              ((IData)(0xaU) + (((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                                >> 5U))] 
                              >> (0x1fU & ((IData)(2U) 
                                           + (0x3fffU 
                                              & ((IData)(0x258U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
        __Vtemp_3[0xbU] = (((0U == (0x1fU & ((IData)(2U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                             ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                     ((IData)(0xcU) 
                                      + (((IData)(2U) 
                                          + (0x3fffU 
                                             & ((IData)(0x258U) 
                                                * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                         >> 5U))] << 
                                     ((IData)(0x20U) 
                                      - (0x1fU & ((IData)(2U) 
                                                  + 
                                                  (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                           | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                              ((IData)(0xbU) + (((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                                >> 5U))] 
                              >> (0x1fU & ((IData)(2U) 
                                           + (0x3fffU 
                                              & ((IData)(0x258U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
        __Vtemp_3[0xcU] = (((0U == (0x1fU & ((IData)(2U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                             ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                     ((IData)(0xdU) 
                                      + (((IData)(2U) 
                                          + (0x3fffU 
                                             & ((IData)(0x258U) 
                                                * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                         >> 5U))] << 
                                     ((IData)(0x20U) 
                                      - (0x1fU & ((IData)(2U) 
                                                  + 
                                                  (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                           | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                              ((IData)(0xcU) + (((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                                >> 5U))] 
                              >> (0x1fU & ((IData)(2U) 
                                           + (0x3fffU 
                                              & ((IData)(0x258U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
        __Vtemp_3[0xdU] = (((0U == (0x1fU & ((IData)(2U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                             ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                     ((IData)(0xeU) 
                                      + (((IData)(2U) 
                                          + (0x3fffU 
                                             & ((IData)(0x258U) 
                                                * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                         >> 5U))] << 
                                     ((IData)(0x20U) 
                                      - (0x1fU & ((IData)(2U) 
                                                  + 
                                                  (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                           | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                              ((IData)(0xdU) + (((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                                >> 5U))] 
                              >> (0x1fU & ((IData)(2U) 
                                           + (0x3fffU 
                                              & ((IData)(0x258U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
        __Vtemp_3[0xeU] = (((0U == (0x1fU & ((IData)(2U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                             ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                     ((IData)(0xfU) 
                                      + (((IData)(2U) 
                                          + (0x3fffU 
                                             & ((IData)(0x258U) 
                                                * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                         >> 5U))] << 
                                     ((IData)(0x20U) 
                                      - (0x1fU & ((IData)(2U) 
                                                  + 
                                                  (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                           | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                              ((IData)(0xeU) + (((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                                >> 5U))] 
                              >> (0x1fU & ((IData)(2U) 
                                           + (0x3fffU 
                                              & ((IData)(0x258U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
        __Vtemp_3[0xfU] = (((0U == (0x1fU & ((IData)(2U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                             ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                     ((IData)(0x10U) 
                                      + (((IData)(2U) 
                                          + (0x3fffU 
                                             & ((IData)(0x258U) 
                                                * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                         >> 5U))] << 
                                     ((IData)(0x20U) 
                                      - (0x1fU & ((IData)(2U) 
                                                  + 
                                                  (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                           | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                              ((IData)(0xfU) + (((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                                >> 5U))] 
                              >> (0x1fU & ((IData)(2U) 
                                           + (0x3fffU 
                                              & ((IData)(0x258U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
    } else {
        __Vtemp_3[0U] = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0U];
        __Vtemp_3[1U] = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[1U];
        __Vtemp_3[2U] = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[2U];
        __Vtemp_3[3U] = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[3U];
        __Vtemp_3[4U] = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[4U];
        __Vtemp_3[5U] = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[5U];
        __Vtemp_3[6U] = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[6U];
        __Vtemp_3[7U] = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[7U];
        __Vtemp_3[8U] = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[8U];
        __Vtemp_3[9U] = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[9U];
        __Vtemp_3[0xaU] = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xaU];
        __Vtemp_3[0xbU] = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xbU];
        __Vtemp_3[0xcU] = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xcU];
        __Vtemp_3[0xdU] = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xdU];
        __Vtemp_3[0xeU] = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xeU];
        __Vtemp_3[0xfU] = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xfU];
    }
    bufp->fullWData(oldp+78,(__Vtemp_3),512);
    bufp->fullBit(oldp+94,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_d_denied));
    bufp->fullBit(oldp+95,(((0x257fU >= ((IData)(1U) 
                                         + (0x3fffU 
                                            & ((IData)(0x258U) 
                                               * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))) 
                            && (1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                      (((IData)(1U) 
                                        + (0x3fffU 
                                           & ((IData)(0x258U) 
                                              * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                       >> 5U)] >> (0x1fU 
                                                   & ((IData)(1U) 
                                                      + 
                                                      (0x3fffU 
                                                       & ((IData)(0x258U) 
                                                          * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))))));
    bufp->fullBit(oldp+96,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_e_valid));
    bufp->fullSData(oldp+97,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_e_sink),12);
    bufp->fullBit(oldp+98,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_pending));
    bufp->fullBit(oldp+99,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_awready));
    bufp->fullSData(oldp+100,(((0x257fU >= ((IData)(0x243U) 
                                            + (0x3fffU 
                                               & ((IData)(0x258U) 
                                                  * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id)))))
                                ? (0xfffU & (((0U == 
                                               (0x1fU 
                                                & ((IData)(0x243U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x258U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id))))))
                                               ? 0U
                                               : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                                  (((IData)(0x24eU) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x258U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id)))) 
                                                   >> 5U)] 
                                                  << 
                                                  ((IData)(0x20U) 
                                                   - 
                                                   (0x1fU 
                                                    & ((IData)(0x243U) 
                                                       + 
                                                       (0x3fffU 
                                                        & ((IData)(0x258U) 
                                                           * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id)))))))) 
                                             | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                                (((IData)(0x243U) 
                                                  + 
                                                  (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id)))) 
                                                 >> 5U)] 
                                                >> 
                                                (0x1fU 
                                                 & ((IData)(0x243U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x258U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id))))))))
                                : 0U)),12);
    bufp->fullBit(oldp+101,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_pending));
    bufp->fullBit(oldp+102,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_wready));
    if ((0x257fU >= ((IData)(2U) + (0x3fffU & ((IData)(0x258U) 
                                               * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))) {
        __Vtemp_6[0U] = (((0U == (0x1fU & ((IData)(2U) 
                                           + (0x3fffU 
                                              & ((IData)(0x258U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                           ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                   ((IData)(1U) + (
                                                   ((IData)(2U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x258U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                                   >> 5U))] 
                                   << ((IData)(0x20U) 
                                       - (0x1fU & ((IData)(2U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x258U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                         | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                            (((IData)(2U) + (0x3fffU 
                                             & ((IData)(0x258U) 
                                                * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                             >> 5U)] >> (0x1fU & ((IData)(2U) 
                                                  + 
                                                  (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
        __Vtemp_6[1U] = (((0U == (0x1fU & ((IData)(2U) 
                                           + (0x3fffU 
                                              & ((IData)(0x258U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                           ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                   ((IData)(2U) + (
                                                   ((IData)(2U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x258U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                                   >> 5U))] 
                                   << ((IData)(0x20U) 
                                       - (0x1fU & ((IData)(2U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x258U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                         | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                            ((IData)(1U) + (((IData)(2U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                            >> 5U))] 
                            >> (0x1fU & ((IData)(2U) 
                                         + (0x3fffU 
                                            & ((IData)(0x258U) 
                                               * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
        __Vtemp_6[2U] = (((0U == (0x1fU & ((IData)(2U) 
                                           + (0x3fffU 
                                              & ((IData)(0x258U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                           ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                   ((IData)(3U) + (
                                                   ((IData)(2U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x258U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                                   >> 5U))] 
                                   << ((IData)(0x20U) 
                                       - (0x1fU & ((IData)(2U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x258U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                         | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                            ((IData)(2U) + (((IData)(2U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                            >> 5U))] 
                            >> (0x1fU & ((IData)(2U) 
                                         + (0x3fffU 
                                            & ((IData)(0x258U) 
                                               * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
        __Vtemp_6[3U] = (((0U == (0x1fU & ((IData)(2U) 
                                           + (0x3fffU 
                                              & ((IData)(0x258U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                           ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                   ((IData)(4U) + (
                                                   ((IData)(2U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x258U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                                   >> 5U))] 
                                   << ((IData)(0x20U) 
                                       - (0x1fU & ((IData)(2U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x258U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                         | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                            ((IData)(3U) + (((IData)(2U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                            >> 5U))] 
                            >> (0x1fU & ((IData)(2U) 
                                         + (0x3fffU 
                                            & ((IData)(0x258U) 
                                               * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
        __Vtemp_6[4U] = (((0U == (0x1fU & ((IData)(2U) 
                                           + (0x3fffU 
                                              & ((IData)(0x258U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                           ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                   ((IData)(5U) + (
                                                   ((IData)(2U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x258U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                                   >> 5U))] 
                                   << ((IData)(0x20U) 
                                       - (0x1fU & ((IData)(2U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x258U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                         | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                            ((IData)(4U) + (((IData)(2U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                            >> 5U))] 
                            >> (0x1fU & ((IData)(2U) 
                                         + (0x3fffU 
                                            & ((IData)(0x258U) 
                                               * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
        __Vtemp_6[5U] = (((0U == (0x1fU & ((IData)(2U) 
                                           + (0x3fffU 
                                              & ((IData)(0x258U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                           ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                   ((IData)(6U) + (
                                                   ((IData)(2U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x258U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                                   >> 5U))] 
                                   << ((IData)(0x20U) 
                                       - (0x1fU & ((IData)(2U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x258U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                         | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                            ((IData)(5U) + (((IData)(2U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                            >> 5U))] 
                            >> (0x1fU & ((IData)(2U) 
                                         + (0x3fffU 
                                            & ((IData)(0x258U) 
                                               * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
        __Vtemp_6[6U] = (((0U == (0x1fU & ((IData)(2U) 
                                           + (0x3fffU 
                                              & ((IData)(0x258U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                           ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                   ((IData)(7U) + (
                                                   ((IData)(2U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x258U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                                   >> 5U))] 
                                   << ((IData)(0x20U) 
                                       - (0x1fU & ((IData)(2U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x258U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                         | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                            ((IData)(6U) + (((IData)(2U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                            >> 5U))] 
                            >> (0x1fU & ((IData)(2U) 
                                         + (0x3fffU 
                                            & ((IData)(0x258U) 
                                               * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
        __Vtemp_6[7U] = (((0U == (0x1fU & ((IData)(2U) 
                                           + (0x3fffU 
                                              & ((IData)(0x258U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                           ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                   ((IData)(8U) + (
                                                   ((IData)(2U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x258U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                                   >> 5U))] 
                                   << ((IData)(0x20U) 
                                       - (0x1fU & ((IData)(2U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x258U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                         | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                            ((IData)(7U) + (((IData)(2U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                            >> 5U))] 
                            >> (0x1fU & ((IData)(2U) 
                                         + (0x3fffU 
                                            & ((IData)(0x258U) 
                                               * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
        __Vtemp_6[8U] = (((0U == (0x1fU & ((IData)(2U) 
                                           + (0x3fffU 
                                              & ((IData)(0x258U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                           ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                   ((IData)(9U) + (
                                                   ((IData)(2U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x258U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                                   >> 5U))] 
                                   << ((IData)(0x20U) 
                                       - (0x1fU & ((IData)(2U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x258U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                         | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                            ((IData)(8U) + (((IData)(2U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                            >> 5U))] 
                            >> (0x1fU & ((IData)(2U) 
                                         + (0x3fffU 
                                            & ((IData)(0x258U) 
                                               * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
        __Vtemp_6[9U] = (((0U == (0x1fU & ((IData)(2U) 
                                           + (0x3fffU 
                                              & ((IData)(0x258U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                           ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                   ((IData)(0xaU) + 
                                    (((IData)(2U) + 
                                      (0x3fffU & ((IData)(0x258U) 
                                                  * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                     >> 5U))] << ((IData)(0x20U) 
                                                  - 
                                                  (0x1fU 
                                                   & ((IData)(2U) 
                                                      + 
                                                      (0x3fffU 
                                                       & ((IData)(0x258U) 
                                                          * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                         | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                            ((IData)(9U) + (((IData)(2U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                            >> 5U))] 
                            >> (0x1fU & ((IData)(2U) 
                                         + (0x3fffU 
                                            & ((IData)(0x258U) 
                                               * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
        __Vtemp_6[0xaU] = (((0U == (0x1fU & ((IData)(2U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                             ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                     ((IData)(0xbU) 
                                      + (((IData)(2U) 
                                          + (0x3fffU 
                                             & ((IData)(0x258U) 
                                                * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                         >> 5U))] << 
                                     ((IData)(0x20U) 
                                      - (0x1fU & ((IData)(2U) 
                                                  + 
                                                  (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                           | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                              ((IData)(0xaU) + (((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                                >> 5U))] 
                              >> (0x1fU & ((IData)(2U) 
                                           + (0x3fffU 
                                              & ((IData)(0x258U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
        __Vtemp_6[0xbU] = (((0U == (0x1fU & ((IData)(2U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                             ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                     ((IData)(0xcU) 
                                      + (((IData)(2U) 
                                          + (0x3fffU 
                                             & ((IData)(0x258U) 
                                                * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                         >> 5U))] << 
                                     ((IData)(0x20U) 
                                      - (0x1fU & ((IData)(2U) 
                                                  + 
                                                  (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                           | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                              ((IData)(0xbU) + (((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                                >> 5U))] 
                              >> (0x1fU & ((IData)(2U) 
                                           + (0x3fffU 
                                              & ((IData)(0x258U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
        __Vtemp_6[0xcU] = (((0U == (0x1fU & ((IData)(2U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                             ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                     ((IData)(0xdU) 
                                      + (((IData)(2U) 
                                          + (0x3fffU 
                                             & ((IData)(0x258U) 
                                                * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                         >> 5U))] << 
                                     ((IData)(0x20U) 
                                      - (0x1fU & ((IData)(2U) 
                                                  + 
                                                  (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                           | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                              ((IData)(0xcU) + (((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                                >> 5U))] 
                              >> (0x1fU & ((IData)(2U) 
                                           + (0x3fffU 
                                              & ((IData)(0x258U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
        __Vtemp_6[0xdU] = (((0U == (0x1fU & ((IData)(2U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                             ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                     ((IData)(0xeU) 
                                      + (((IData)(2U) 
                                          + (0x3fffU 
                                             & ((IData)(0x258U) 
                                                * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                         >> 5U))] << 
                                     ((IData)(0x20U) 
                                      - (0x1fU & ((IData)(2U) 
                                                  + 
                                                  (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                           | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                              ((IData)(0xdU) + (((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                                >> 5U))] 
                              >> (0x1fU & ((IData)(2U) 
                                           + (0x3fffU 
                                              & ((IData)(0x258U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
        __Vtemp_6[0xeU] = (((0U == (0x1fU & ((IData)(2U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                             ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                     ((IData)(0xfU) 
                                      + (((IData)(2U) 
                                          + (0x3fffU 
                                             & ((IData)(0x258U) 
                                                * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                         >> 5U))] << 
                                     ((IData)(0x20U) 
                                      - (0x1fU & ((IData)(2U) 
                                                  + 
                                                  (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                           | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                              ((IData)(0xeU) + (((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                                >> 5U))] 
                              >> (0x1fU & ((IData)(2U) 
                                           + (0x3fffU 
                                              & ((IData)(0x258U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
        __Vtemp_6[0xfU] = (((0U == (0x1fU & ((IData)(2U) 
                                             + (0x3fffU 
                                                & ((IData)(0x258U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                             ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                     ((IData)(0x10U) 
                                      + (((IData)(2U) 
                                          + (0x3fffU 
                                             & ((IData)(0x258U) 
                                                * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                         >> 5U))] << 
                                     ((IData)(0x20U) 
                                      - (0x1fU & ((IData)(2U) 
                                                  + 
                                                  (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                           | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                              ((IData)(0xfU) + (((IData)(2U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                                >> 5U))] 
                              >> (0x1fU & ((IData)(2U) 
                                           + (0x3fffU 
                                              & ((IData)(0x258U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
    } else {
        __Vtemp_6[0U] = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0U];
        __Vtemp_6[1U] = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[1U];
        __Vtemp_6[2U] = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[2U];
        __Vtemp_6[3U] = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[3U];
        __Vtemp_6[4U] = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[4U];
        __Vtemp_6[5U] = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[5U];
        __Vtemp_6[6U] = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[6U];
        __Vtemp_6[7U] = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[7U];
        __Vtemp_6[8U] = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[8U];
        __Vtemp_6[9U] = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[9U];
        __Vtemp_6[0xaU] = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xaU];
        __Vtemp_6[0xbU] = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xbU];
        __Vtemp_6[0xcU] = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xcU];
        __Vtemp_6[0xdU] = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xdU];
        __Vtemp_6[0xeU] = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xeU];
        __Vtemp_6[0xfU] = Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0[0xfU];
    }
    bufp->fullWData(oldp+103,(__Vtemp_6),512);
    bufp->fullBit(oldp+119,(((0x257fU >= ((IData)(1U) 
                                          + (0x3fffU 
                                             & ((IData)(0x258U) 
                                                * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))) 
                             && (1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                       (((IData)(1U) 
                                         + (0x3fffU 
                                            & ((IData)(0x258U) 
                                               * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                        >> 5U)] >> 
                                       (0x1fU & ((IData)(1U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))))));
    bufp->fullBit(oldp+120,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_bvalid));
    bufp->fullSData(oldp+121,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_bid),12);
    bufp->fullCData(oldp+122,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_bresp),2);
    bufp->fullBit(oldp+123,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ar_pending));
    bufp->fullBit(oldp+124,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_arready));
    bufp->fullSData(oldp+125,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_arid),12);
    bufp->fullQData(oldp+126,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_araddr),52);
    bufp->fullBit(oldp+128,((1U & ((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_aruser) 
                                   >> 4U))));
    bufp->fullBit(oldp+129,((1U & ((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_aruser) 
                                   >> 3U))));
    bufp->fullCData(oldp+130,((7U & (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_aruser))),3);
    bufp->fullBit(oldp+131,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rvalid));
    bufp->fullSData(oldp+132,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rid),12);
    bufp->fullWData(oldp+133,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rdata),512);
    bufp->fullBit(oldp+149,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rlast));
    bufp->fullCData(oldp+150,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_rresp),2);
    bufp->fullBit(oldp+151,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_ruser));
    bufp->fullSData(oldp+152,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__pending_awid),12);
    bufp->fullQData(oldp+153,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__pending_awaddr),52);
    bufp->fullCData(oldp+155,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__pending_awuser),5);
    bufp->fullBit(oldp+156,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__aw_received));
    bufp->fullWData(oldp+157,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__pending_wdata),512);
    bufp->fullBit(oldp+173,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__w_received));
    bufp->fullIData(oldp+174,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__grant_count),32);
    bufp->fullCData(oldp+175,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[0x12U] 
                                     >> 2U))),3);
    bufp->fullCData(oldp+176,((7U & ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[0x12U] 
                                      << 1U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[0x11U] 
                                                >> 0x1fU)))),3);
    bufp->fullCData(oldp+177,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[0x11U] 
                                     >> 0x1cU))),3);
    bufp->fullCData(oldp+178,((0xffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[0x11U] 
                                        >> 0x14U))),8);
    bufp->fullQData(oldp+179,((0xfffffffffffffULL & 
                               (((QData)((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[0x11U])) 
                                 << 0x20U) | (QData)((IData)(
                                                             vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[0x10U]))))),52);
    __Vtemp_7[0U] = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[0U];
    __Vtemp_7[1U] = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[1U];
    __Vtemp_7[2U] = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[2U];
    __Vtemp_7[3U] = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[3U];
    __Vtemp_7[4U] = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[4U];
    __Vtemp_7[5U] = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[5U];
    __Vtemp_7[6U] = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[6U];
    __Vtemp_7[7U] = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[7U];
    __Vtemp_7[8U] = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[8U];
    __Vtemp_7[9U] = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[9U];
    __Vtemp_7[0xaU] = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[0xaU];
    __Vtemp_7[0xbU] = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[0xbU];
    __Vtemp_7[0xcU] = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[0xcU];
    __Vtemp_7[0xdU] = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[0xdU];
    __Vtemp_7[0xeU] = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[0xeU];
    __Vtemp_7[0xfU] = vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__bfm__DOT__unnamedblk1__DOT__txn[0xfU];
    bufp->fullWData(oldp+181,(__Vtemp_7),512);
    bufp->fullBit(oldp+197,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x12U] 
                                   >> 0x17U))));
    bufp->fullCData(oldp+198,((0xffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x12U] 
                                        >> 0xfU))),8);
    bufp->fullSData(oldp+199,((0xfffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x12U] 
                                         >> 3U))),12);
    bufp->fullQData(oldp+200,((0xfffffffffffffULL & 
                               (((QData)((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x12U])) 
                                 << 0x31U) | (((QData)((IData)(
                                                               vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x11U])) 
                                               << 0x11U) 
                                              | ((QData)((IData)(
                                                                 vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10U])) 
                                                 >> 0xfU))))),52);
    bufp->fullCData(oldp+202,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10U] 
                                     >> 0xcU))),3);
    bufp->fullCData(oldp+203,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10U] 
                                     >> 9U))),3);
    bufp->fullCData(oldp+204,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10U] 
                                     >> 6U))),3);
    bufp->fullCData(oldp+205,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10U] 
                                     >> 3U))),3);
    bufp->fullBit(oldp+206,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10U] 
                                   >> 2U))));
    __Vtemp_8[0U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[1U] 
                      << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0U] 
                                   >> 2U));
    __Vtemp_8[1U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[2U] 
                      << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[1U] 
                                   >> 2U));
    __Vtemp_8[2U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[3U] 
                      << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[2U] 
                                   >> 2U));
    __Vtemp_8[3U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[4U] 
                      << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[3U] 
                                   >> 2U));
    __Vtemp_8[4U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[5U] 
                      << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[4U] 
                                   >> 2U));
    __Vtemp_8[5U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[6U] 
                      << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[5U] 
                                   >> 2U));
    __Vtemp_8[6U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[7U] 
                      << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[6U] 
                                   >> 2U));
    __Vtemp_8[7U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[8U] 
                      << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[7U] 
                                   >> 2U));
    __Vtemp_8[8U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[9U] 
                      << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[8U] 
                                   >> 2U));
    __Vtemp_8[9U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xaU] 
                      << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[9U] 
                                   >> 2U));
    __Vtemp_8[0xaU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbU] 
                        << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xaU] 
                                     >> 2U));
    __Vtemp_8[0xbU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xcU] 
                        << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbU] 
                                     >> 2U));
    __Vtemp_8[0xcU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xdU] 
                        << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xcU] 
                                     >> 2U));
    __Vtemp_8[0xdU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xeU] 
                        << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xdU] 
                                     >> 2U));
    __Vtemp_8[0xeU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xfU] 
                        << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xeU] 
                                     >> 2U));
    __Vtemp_8[0xfU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10U] 
                        << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xfU] 
                                     >> 2U));
    bufp->fullWData(oldp+207,(__Vtemp_8),512);
    bufp->fullBit(oldp+223,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0U] 
                                   >> 1U))));
    bufp->fullBit(oldp+224,((1U & vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0U])));
    bufp->fullBit(oldp+225,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x25U] 
                                   >> 0xfU))));
    bufp->fullCData(oldp+226,((0xffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x25U] 
                                        >> 7U))),8);
    bufp->fullSData(oldp+227,((0xfffU & ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x25U] 
                                          << 5U) | 
                                         (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x24U] 
                                          >> 0x1bU)))),12);
    bufp->fullQData(oldp+228,((0xfffffffffffffULL & 
                               (((QData)((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x24U])) 
                                 << 0x19U) | ((QData)((IData)(
                                                              vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x23U])) 
                                              >> 7U)))),52);
    bufp->fullCData(oldp+230,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x23U] 
                                     >> 4U))),3);
    bufp->fullCData(oldp+231,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x23U] 
                                     >> 1U))),3);
    bufp->fullCData(oldp+232,((7U & ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x23U] 
                                      << 2U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x22U] 
                                                >> 0x1eU)))),3);
    bufp->fullCData(oldp+233,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x22U] 
                                     >> 0x1bU))),3);
    bufp->fullBit(oldp+234,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x22U] 
                                   >> 0x1aU))));
    __Vtemp_9[0U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x13U] 
                      << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x12U] 
                                >> 0x1aU));
    __Vtemp_9[1U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x14U] 
                      << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x13U] 
                                >> 0x1aU));
    __Vtemp_9[2U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x15U] 
                      << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x14U] 
                                >> 0x1aU));
    __Vtemp_9[3U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x16U] 
                      << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x15U] 
                                >> 0x1aU));
    __Vtemp_9[4U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x17U] 
                      << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x16U] 
                                >> 0x1aU));
    __Vtemp_9[5U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x18U] 
                      << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x17U] 
                                >> 0x1aU));
    __Vtemp_9[6U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x19U] 
                      << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x18U] 
                                >> 0x1aU));
    __Vtemp_9[7U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x1aU] 
                      << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x19U] 
                                >> 0x1aU));
    __Vtemp_9[8U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x1bU] 
                      << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x1aU] 
                                >> 0x1aU));
    __Vtemp_9[9U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x1cU] 
                      << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x1bU] 
                                >> 0x1aU));
    __Vtemp_9[0xaU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x1dU] 
                        << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x1cU] 
                                  >> 0x1aU));
    __Vtemp_9[0xbU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x1eU] 
                        << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x1dU] 
                                  >> 0x1aU));
    __Vtemp_9[0xcU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x1fU] 
                        << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x1eU] 
                                  >> 0x1aU));
    __Vtemp_9[0xdU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x20U] 
                        << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x1fU] 
                                  >> 0x1aU));
    __Vtemp_9[0xeU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x21U] 
                        << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x20U] 
                                  >> 0x1aU));
    __Vtemp_9[0xfU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x22U] 
                        << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x21U] 
                                  >> 0x1aU));
    bufp->fullWData(oldp+235,(__Vtemp_9),512);
    bufp->fullBit(oldp+251,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x12U] 
                                   >> 0x19U))));
    bufp->fullBit(oldp+252,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x12U] 
                                   >> 0x18U))));
    bufp->fullBit(oldp+253,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x38U] 
                                   >> 7U))));
    bufp->fullCData(oldp+254,((0xffU & ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x38U] 
                                         << 1U) | (
                                                   vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x37U] 
                                                   >> 0x1fU)))),8);
    bufp->fullSData(oldp+255,((0xfffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x37U] 
                                         >> 0x13U))),12);
    bufp->fullQData(oldp+256,((0xfffffffffffffULL & 
                               (((QData)((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x37U])) 
                                 << 0x21U) | (((QData)((IData)(
                                                               vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x36U])) 
                                               << 1U) 
                                              | ((QData)((IData)(
                                                                 vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x35U])) 
                                                 >> 0x1fU))))),52);
    bufp->fullCData(oldp+258,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x35U] 
                                     >> 0x1cU))),3);
    bufp->fullCData(oldp+259,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x35U] 
                                     >> 0x19U))),3);
    bufp->fullCData(oldp+260,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x35U] 
                                     >> 0x16U))),3);
    bufp->fullCData(oldp+261,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x35U] 
                                     >> 0x13U))),3);
    bufp->fullBit(oldp+262,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x35U] 
                                   >> 0x12U))));
    __Vtemp_10[0U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x26U] 
                       << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x25U] 
                                   >> 0x12U));
    __Vtemp_10[1U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x27U] 
                       << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x26U] 
                                   >> 0x12U));
    __Vtemp_10[2U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x28U] 
                       << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x27U] 
                                   >> 0x12U));
    __Vtemp_10[3U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x29U] 
                       << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x28U] 
                                   >> 0x12U));
    __Vtemp_10[4U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x2aU] 
                       << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x29U] 
                                   >> 0x12U));
    __Vtemp_10[5U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x2bU] 
                       << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x2aU] 
                                   >> 0x12U));
    __Vtemp_10[6U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x2cU] 
                       << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x2bU] 
                                   >> 0x12U));
    __Vtemp_10[7U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x2dU] 
                       << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x2cU] 
                                   >> 0x12U));
    __Vtemp_10[8U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x2eU] 
                       << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x2dU] 
                                   >> 0x12U));
    __Vtemp_10[9U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x2fU] 
                       << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x2eU] 
                                   >> 0x12U));
    __Vtemp_10[0xaU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x30U] 
                         << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x2fU] 
                                     >> 0x12U));
    __Vtemp_10[0xbU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x31U] 
                         << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x30U] 
                                     >> 0x12U));
    __Vtemp_10[0xcU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x32U] 
                         << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x31U] 
                                     >> 0x12U));
    __Vtemp_10[0xdU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x33U] 
                         << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x32U] 
                                     >> 0x12U));
    __Vtemp_10[0xeU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x34U] 
                         << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x33U] 
                                     >> 0x12U));
    __Vtemp_10[0xfU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x35U] 
                         << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x34U] 
                                     >> 0x12U));
    bufp->fullWData(oldp+263,(__Vtemp_10),512);
    bufp->fullBit(oldp+279,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x25U] 
                                   >> 0x11U))));
    bufp->fullBit(oldp+280,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x25U] 
                                   >> 0x10U))));
    bufp->fullBit(oldp+281,((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4aU] 
                             >> 0x1fU)));
    bufp->fullCData(oldp+282,((0xffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4aU] 
                                        >> 0x17U))),8);
    bufp->fullSData(oldp+283,((0xfffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4aU] 
                                         >> 0xbU))),12);
    bufp->fullQData(oldp+284,((0xfffffffffffffULL & 
                               (((QData)((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4aU])) 
                                 << 0x29U) | (((QData)((IData)(
                                                               vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x49U])) 
                                               << 9U) 
                                              | ((QData)((IData)(
                                                                 vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x48U])) 
                                                 >> 0x17U))))),52);
    bufp->fullCData(oldp+286,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x48U] 
                                     >> 0x14U))),3);
    bufp->fullCData(oldp+287,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x48U] 
                                     >> 0x11U))),3);
    bufp->fullCData(oldp+288,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x48U] 
                                     >> 0xeU))),3);
    bufp->fullCData(oldp+289,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x48U] 
                                     >> 0xbU))),3);
    bufp->fullBit(oldp+290,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x48U] 
                                   >> 0xaU))));
    __Vtemp_11[0U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x39U] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x38U] 
                                    >> 0xaU));
    __Vtemp_11[1U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x3aU] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x39U] 
                                    >> 0xaU));
    __Vtemp_11[2U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x3bU] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x3aU] 
                                    >> 0xaU));
    __Vtemp_11[3U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x3cU] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x3bU] 
                                    >> 0xaU));
    __Vtemp_11[4U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x3dU] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x3cU] 
                                    >> 0xaU));
    __Vtemp_11[5U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x3eU] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x3dU] 
                                    >> 0xaU));
    __Vtemp_11[6U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x3fU] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x3eU] 
                                    >> 0xaU));
    __Vtemp_11[7U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x40U] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x3fU] 
                                    >> 0xaU));
    __Vtemp_11[8U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x41U] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x40U] 
                                    >> 0xaU));
    __Vtemp_11[9U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x42U] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x41U] 
                                    >> 0xaU));
    __Vtemp_11[0xaU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x43U] 
                         << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x42U] 
                                      >> 0xaU));
    __Vtemp_11[0xbU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x44U] 
                         << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x43U] 
                                      >> 0xaU));
    __Vtemp_11[0xcU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x45U] 
                         << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x44U] 
                                      >> 0xaU));
    __Vtemp_11[0xdU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x46U] 
                         << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x45U] 
                                      >> 0xaU));
    __Vtemp_11[0xeU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x47U] 
                         << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x46U] 
                                      >> 0xaU));
    __Vtemp_11[0xfU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x48U] 
                         << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x47U] 
                                      >> 0xaU));
    bufp->fullWData(oldp+291,(__Vtemp_11),512);
    bufp->fullBit(oldp+307,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x38U] 
                                   >> 9U))));
    bufp->fullBit(oldp+308,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x38U] 
                                   >> 8U))));
    bufp->fullBit(oldp+309,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5dU] 
                                   >> 0x17U))));
    bufp->fullCData(oldp+310,((0xffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5dU] 
                                        >> 0xfU))),8);
    bufp->fullSData(oldp+311,((0xfffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5dU] 
                                         >> 3U))),12);
    bufp->fullQData(oldp+312,((0xfffffffffffffULL & 
                               (((QData)((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5dU])) 
                                 << 0x31U) | (((QData)((IData)(
                                                               vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5cU])) 
                                               << 0x11U) 
                                              | ((QData)((IData)(
                                                                 vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5bU])) 
                                                 >> 0xfU))))),52);
    bufp->fullCData(oldp+314,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5bU] 
                                     >> 0xcU))),3);
    bufp->fullCData(oldp+315,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5bU] 
                                     >> 9U))),3);
    bufp->fullCData(oldp+316,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5bU] 
                                     >> 6U))),3);
    bufp->fullCData(oldp+317,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5bU] 
                                     >> 3U))),3);
    bufp->fullBit(oldp+318,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5bU] 
                                   >> 2U))));
    __Vtemp_12[0U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4cU] 
                       << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4bU] 
                                    >> 2U));
    __Vtemp_12[1U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4dU] 
                       << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4cU] 
                                    >> 2U));
    __Vtemp_12[2U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4eU] 
                       << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4dU] 
                                    >> 2U));
    __Vtemp_12[3U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4fU] 
                       << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4eU] 
                                    >> 2U));
    __Vtemp_12[4U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x50U] 
                       << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4fU] 
                                    >> 2U));
    __Vtemp_12[5U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x51U] 
                       << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x50U] 
                                    >> 2U));
    __Vtemp_12[6U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x52U] 
                       << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x51U] 
                                    >> 2U));
    __Vtemp_12[7U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x53U] 
                       << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x52U] 
                                    >> 2U));
    __Vtemp_12[8U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x54U] 
                       << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x53U] 
                                    >> 2U));
    __Vtemp_12[9U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x55U] 
                       << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x54U] 
                                    >> 2U));
    __Vtemp_12[0xaU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x56U] 
                         << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x55U] 
                                      >> 2U));
    __Vtemp_12[0xbU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x57U] 
                         << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x56U] 
                                      >> 2U));
    __Vtemp_12[0xcU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x58U] 
                         << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x57U] 
                                      >> 2U));
    __Vtemp_12[0xdU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x59U] 
                         << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x58U] 
                                      >> 2U));
    __Vtemp_12[0xeU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5aU] 
                         << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x59U] 
                                      >> 2U));
    __Vtemp_12[0xfU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5bU] 
                         << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5aU] 
                                      >> 2U));
    bufp->fullWData(oldp+319,(__Vtemp_12),512);
    bufp->fullBit(oldp+335,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4bU] 
                                   >> 1U))));
    bufp->fullBit(oldp+336,((1U & vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4bU])));
    bufp->fullBit(oldp+337,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x70U] 
                                   >> 0xfU))));
    bufp->fullCData(oldp+338,((0xffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x70U] 
                                        >> 7U))),8);
    bufp->fullSData(oldp+339,((0xfffU & ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x70U] 
                                          << 5U) | 
                                         (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x6fU] 
                                          >> 0x1bU)))),12);
    bufp->fullQData(oldp+340,((0xfffffffffffffULL & 
                               (((QData)((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x6fU])) 
                                 << 0x19U) | ((QData)((IData)(
                                                              vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x6eU])) 
                                              >> 7U)))),52);
    bufp->fullCData(oldp+342,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x6eU] 
                                     >> 4U))),3);
    bufp->fullCData(oldp+343,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x6eU] 
                                     >> 1U))),3);
    bufp->fullCData(oldp+344,((7U & ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x6eU] 
                                      << 2U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x6dU] 
                                                >> 0x1eU)))),3);
    bufp->fullCData(oldp+345,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x6dU] 
                                     >> 0x1bU))),3);
    bufp->fullBit(oldp+346,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x6dU] 
                                   >> 0x1aU))));
    __Vtemp_13[0U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5eU] 
                       << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5dU] 
                                 >> 0x1aU));
    __Vtemp_13[1U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5fU] 
                       << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5eU] 
                                 >> 0x1aU));
    __Vtemp_13[2U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x60U] 
                       << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5fU] 
                                 >> 0x1aU));
    __Vtemp_13[3U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x61U] 
                       << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x60U] 
                                 >> 0x1aU));
    __Vtemp_13[4U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x62U] 
                       << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x61U] 
                                 >> 0x1aU));
    __Vtemp_13[5U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x63U] 
                       << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x62U] 
                                 >> 0x1aU));
    __Vtemp_13[6U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x64U] 
                       << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x63U] 
                                 >> 0x1aU));
    __Vtemp_13[7U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x65U] 
                       << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x64U] 
                                 >> 0x1aU));
    __Vtemp_13[8U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x66U] 
                       << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x65U] 
                                 >> 0x1aU));
    __Vtemp_13[9U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x67U] 
                       << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x66U] 
                                 >> 0x1aU));
    __Vtemp_13[0xaU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x68U] 
                         << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x67U] 
                                   >> 0x1aU));
    __Vtemp_13[0xbU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x69U] 
                         << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x68U] 
                                   >> 0x1aU));
    __Vtemp_13[0xcU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x6aU] 
                         << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x69U] 
                                   >> 0x1aU));
    __Vtemp_13[0xdU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x6bU] 
                         << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x6aU] 
                                   >> 0x1aU));
    __Vtemp_13[0xeU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x6cU] 
                         << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x6bU] 
                                   >> 0x1aU));
    __Vtemp_13[0xfU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x6dU] 
                         << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x6cU] 
                                   >> 0x1aU));
    bufp->fullWData(oldp+347,(__Vtemp_13),512);
    bufp->fullBit(oldp+363,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5dU] 
                                   >> 0x19U))));
    bufp->fullBit(oldp+364,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5dU] 
                                   >> 0x18U))));
    bufp->fullBit(oldp+365,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x83U] 
                                   >> 7U))));
    bufp->fullCData(oldp+366,((0xffU & ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x83U] 
                                         << 1U) | (
                                                   vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x82U] 
                                                   >> 0x1fU)))),8);
    bufp->fullSData(oldp+367,((0xfffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x82U] 
                                         >> 0x13U))),12);
    bufp->fullQData(oldp+368,((0xfffffffffffffULL & 
                               (((QData)((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x82U])) 
                                 << 0x21U) | (((QData)((IData)(
                                                               vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x81U])) 
                                               << 1U) 
                                              | ((QData)((IData)(
                                                                 vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x80U])) 
                                                 >> 0x1fU))))),52);
    bufp->fullCData(oldp+370,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x80U] 
                                     >> 0x1cU))),3);
    bufp->fullCData(oldp+371,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x80U] 
                                     >> 0x19U))),3);
    bufp->fullCData(oldp+372,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x80U] 
                                     >> 0x16U))),3);
    bufp->fullCData(oldp+373,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x80U] 
                                     >> 0x13U))),3);
    bufp->fullBit(oldp+374,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x80U] 
                                   >> 0x12U))));
    __Vtemp_14[0U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x71U] 
                       << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x70U] 
                                   >> 0x12U));
    __Vtemp_14[1U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x72U] 
                       << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x71U] 
                                   >> 0x12U));
    __Vtemp_14[2U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x73U] 
                       << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x72U] 
                                   >> 0x12U));
    __Vtemp_14[3U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x74U] 
                       << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x73U] 
                                   >> 0x12U));
    __Vtemp_14[4U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x75U] 
                       << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x74U] 
                                   >> 0x12U));
    __Vtemp_14[5U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x76U] 
                       << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x75U] 
                                   >> 0x12U));
    __Vtemp_14[6U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x77U] 
                       << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x76U] 
                                   >> 0x12U));
    __Vtemp_14[7U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x78U] 
                       << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x77U] 
                                   >> 0x12U));
    __Vtemp_14[8U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x79U] 
                       << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x78U] 
                                   >> 0x12U));
    __Vtemp_14[9U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x7aU] 
                       << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x79U] 
                                   >> 0x12U));
    __Vtemp_14[0xaU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x7bU] 
                         << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x7aU] 
                                     >> 0x12U));
    __Vtemp_14[0xbU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x7cU] 
                         << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x7bU] 
                                     >> 0x12U));
    __Vtemp_14[0xcU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x7dU] 
                         << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x7cU] 
                                     >> 0x12U));
    __Vtemp_14[0xdU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x7eU] 
                         << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x7dU] 
                                     >> 0x12U));
    __Vtemp_14[0xeU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x7fU] 
                         << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x7eU] 
                                     >> 0x12U));
    __Vtemp_14[0xfU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x80U] 
                         << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x7fU] 
                                     >> 0x12U));
    bufp->fullWData(oldp+375,(__Vtemp_14),512);
    bufp->fullBit(oldp+391,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x70U] 
                                   >> 0x11U))));
    bufp->fullBit(oldp+392,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x70U] 
                                   >> 0x10U))));
    bufp->fullBit(oldp+393,((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x95U] 
                             >> 0x1fU)));
    bufp->fullCData(oldp+394,((0xffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x95U] 
                                        >> 0x17U))),8);
    bufp->fullSData(oldp+395,((0xfffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x95U] 
                                         >> 0xbU))),12);
    bufp->fullQData(oldp+396,((0xfffffffffffffULL & 
                               (((QData)((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x95U])) 
                                 << 0x29U) | (((QData)((IData)(
                                                               vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x94U])) 
                                               << 9U) 
                                              | ((QData)((IData)(
                                                                 vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x93U])) 
                                                 >> 0x17U))))),52);
    bufp->fullCData(oldp+398,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x93U] 
                                     >> 0x14U))),3);
    bufp->fullCData(oldp+399,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x93U] 
                                     >> 0x11U))),3);
    bufp->fullCData(oldp+400,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x93U] 
                                     >> 0xeU))),3);
    bufp->fullCData(oldp+401,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x93U] 
                                     >> 0xbU))),3);
    bufp->fullBit(oldp+402,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x93U] 
                                   >> 0xaU))));
    __Vtemp_15[0U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x84U] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x83U] 
                                    >> 0xaU));
    __Vtemp_15[1U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x85U] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x84U] 
                                    >> 0xaU));
    __Vtemp_15[2U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x86U] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x85U] 
                                    >> 0xaU));
    __Vtemp_15[3U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x87U] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x86U] 
                                    >> 0xaU));
    __Vtemp_15[4U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x88U] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x87U] 
                                    >> 0xaU));
    __Vtemp_15[5U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x89U] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x88U] 
                                    >> 0xaU));
    __Vtemp_15[6U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x8aU] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x89U] 
                                    >> 0xaU));
    __Vtemp_15[7U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x8bU] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x8aU] 
                                    >> 0xaU));
    __Vtemp_15[8U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x8cU] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x8bU] 
                                    >> 0xaU));
    __Vtemp_15[9U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x8dU] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x8cU] 
                                    >> 0xaU));
    __Vtemp_15[0xaU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x8eU] 
                         << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x8dU] 
                                      >> 0xaU));
    __Vtemp_15[0xbU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x8fU] 
                         << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x8eU] 
                                      >> 0xaU));
    __Vtemp_15[0xcU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x90U] 
                         << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x8fU] 
                                      >> 0xaU));
    __Vtemp_15[0xdU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x91U] 
                         << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x90U] 
                                      >> 0xaU));
    __Vtemp_15[0xeU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x92U] 
                         << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x91U] 
                                      >> 0xaU));
    __Vtemp_15[0xfU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x93U] 
                         << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x92U] 
                                      >> 0xaU));
    bufp->fullWData(oldp+403,(__Vtemp_15),512);
    bufp->fullBit(oldp+419,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x83U] 
                                   >> 9U))));
    bufp->fullBit(oldp+420,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x83U] 
                                   >> 8U))));
    bufp->fullBit(oldp+421,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa8U] 
                                   >> 0x17U))));
    bufp->fullCData(oldp+422,((0xffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa8U] 
                                        >> 0xfU))),8);
    bufp->fullSData(oldp+423,((0xfffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa8U] 
                                         >> 3U))),12);
    bufp->fullQData(oldp+424,((0xfffffffffffffULL & 
                               (((QData)((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa8U])) 
                                 << 0x31U) | (((QData)((IData)(
                                                               vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa7U])) 
                                               << 0x11U) 
                                              | ((QData)((IData)(
                                                                 vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa6U])) 
                                                 >> 0xfU))))),52);
    bufp->fullCData(oldp+426,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa6U] 
                                     >> 0xcU))),3);
    bufp->fullCData(oldp+427,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa6U] 
                                     >> 9U))),3);
    bufp->fullCData(oldp+428,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa6U] 
                                     >> 6U))),3);
    bufp->fullCData(oldp+429,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa6U] 
                                     >> 3U))),3);
    bufp->fullBit(oldp+430,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa6U] 
                                   >> 2U))));
    __Vtemp_16[0U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x97U] 
                       << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x96U] 
                                    >> 2U));
    __Vtemp_16[1U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x98U] 
                       << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x97U] 
                                    >> 2U));
    __Vtemp_16[2U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x99U] 
                       << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x98U] 
                                    >> 2U));
    __Vtemp_16[3U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x9aU] 
                       << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x99U] 
                                    >> 2U));
    __Vtemp_16[4U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x9bU] 
                       << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x9aU] 
                                    >> 2U));
    __Vtemp_16[5U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x9cU] 
                       << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x9bU] 
                                    >> 2U));
    __Vtemp_16[6U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x9dU] 
                       << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x9cU] 
                                    >> 2U));
    __Vtemp_16[7U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x9eU] 
                       << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x9dU] 
                                    >> 2U));
    __Vtemp_16[8U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x9fU] 
                       << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x9eU] 
                                    >> 2U));
    __Vtemp_16[9U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa0U] 
                       << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x9fU] 
                                    >> 2U));
    __Vtemp_16[0xaU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa1U] 
                         << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa0U] 
                                      >> 2U));
    __Vtemp_16[0xbU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa2U] 
                         << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa1U] 
                                      >> 2U));
    __Vtemp_16[0xcU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa3U] 
                         << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa2U] 
                                      >> 2U));
    __Vtemp_16[0xdU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa4U] 
                         << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa3U] 
                                      >> 2U));
    __Vtemp_16[0xeU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa5U] 
                         << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa4U] 
                                      >> 2U));
    __Vtemp_16[0xfU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa6U] 
                         << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa5U] 
                                      >> 2U));
    bufp->fullWData(oldp+431,(__Vtemp_16),512);
    bufp->fullBit(oldp+447,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x96U] 
                                   >> 1U))));
    bufp->fullBit(oldp+448,((1U & vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x96U])));
    bufp->fullBit(oldp+449,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbbU] 
                                   >> 0xfU))));
    bufp->fullCData(oldp+450,((0xffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbbU] 
                                        >> 7U))),8);
    bufp->fullSData(oldp+451,((0xfffU & ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbbU] 
                                          << 5U) | 
                                         (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbaU] 
                                          >> 0x1bU)))),12);
    bufp->fullQData(oldp+452,((0xfffffffffffffULL & 
                               (((QData)((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbaU])) 
                                 << 0x19U) | ((QData)((IData)(
                                                              vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb9U])) 
                                              >> 7U)))),52);
    bufp->fullCData(oldp+454,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb9U] 
                                     >> 4U))),3);
    bufp->fullCData(oldp+455,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb9U] 
                                     >> 1U))),3);
    bufp->fullCData(oldp+456,((7U & ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb9U] 
                                      << 2U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb8U] 
                                                >> 0x1eU)))),3);
    bufp->fullCData(oldp+457,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb8U] 
                                     >> 0x1bU))),3);
    bufp->fullBit(oldp+458,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb8U] 
                                   >> 0x1aU))));
    __Vtemp_17[0U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa9U] 
                       << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa8U] 
                                 >> 0x1aU));
    __Vtemp_17[1U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xaaU] 
                       << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa9U] 
                                 >> 0x1aU));
    __Vtemp_17[2U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xabU] 
                       << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xaaU] 
                                 >> 0x1aU));
    __Vtemp_17[3U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xacU] 
                       << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xabU] 
                                 >> 0x1aU));
    __Vtemp_17[4U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xadU] 
                       << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xacU] 
                                 >> 0x1aU));
    __Vtemp_17[5U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xaeU] 
                       << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xadU] 
                                 >> 0x1aU));
    __Vtemp_17[6U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xafU] 
                       << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xaeU] 
                                 >> 0x1aU));
    __Vtemp_17[7U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb0U] 
                       << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xafU] 
                                 >> 0x1aU));
    __Vtemp_17[8U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb1U] 
                       << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb0U] 
                                 >> 0x1aU));
    __Vtemp_17[9U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb2U] 
                       << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb1U] 
                                 >> 0x1aU));
    __Vtemp_17[0xaU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb3U] 
                         << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb2U] 
                                   >> 0x1aU));
    __Vtemp_17[0xbU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb4U] 
                         << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb3U] 
                                   >> 0x1aU));
    __Vtemp_17[0xcU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb5U] 
                         << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb4U] 
                                   >> 0x1aU));
    __Vtemp_17[0xdU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb6U] 
                         << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb5U] 
                                   >> 0x1aU));
    __Vtemp_17[0xeU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb7U] 
                         << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb6U] 
                                   >> 0x1aU));
    __Vtemp_17[0xfU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb8U] 
                         << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb7U] 
                                   >> 0x1aU));
    bufp->fullWData(oldp+459,(__Vtemp_17),512);
    bufp->fullBit(oldp+475,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa8U] 
                                   >> 0x19U))));
    bufp->fullBit(oldp+476,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa8U] 
                                   >> 0x18U))));
    bufp->fullBit(oldp+477,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xceU] 
                                   >> 7U))));
    bufp->fullCData(oldp+478,((0xffU & ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xceU] 
                                         << 1U) | (
                                                   vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xcdU] 
                                                   >> 0x1fU)))),8);
    bufp->fullSData(oldp+479,((0xfffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xcdU] 
                                         >> 0x13U))),12);
    bufp->fullQData(oldp+480,((0xfffffffffffffULL & 
                               (((QData)((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xcdU])) 
                                 << 0x21U) | (((QData)((IData)(
                                                               vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xccU])) 
                                               << 1U) 
                                              | ((QData)((IData)(
                                                                 vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xcbU])) 
                                                 >> 0x1fU))))),52);
    bufp->fullCData(oldp+482,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xcbU] 
                                     >> 0x1cU))),3);
    bufp->fullCData(oldp+483,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xcbU] 
                                     >> 0x19U))),3);
    bufp->fullCData(oldp+484,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xcbU] 
                                     >> 0x16U))),3);
    bufp->fullCData(oldp+485,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xcbU] 
                                     >> 0x13U))),3);
    bufp->fullBit(oldp+486,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xcbU] 
                                   >> 0x12U))));
    __Vtemp_18[0U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbcU] 
                       << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbbU] 
                                   >> 0x12U));
    __Vtemp_18[1U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbdU] 
                       << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbcU] 
                                   >> 0x12U));
    __Vtemp_18[2U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbeU] 
                       << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbdU] 
                                   >> 0x12U));
    __Vtemp_18[3U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbfU] 
                       << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbeU] 
                                   >> 0x12U));
    __Vtemp_18[4U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc0U] 
                       << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbfU] 
                                   >> 0x12U));
    __Vtemp_18[5U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc1U] 
                       << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc0U] 
                                   >> 0x12U));
    __Vtemp_18[6U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc2U] 
                       << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc1U] 
                                   >> 0x12U));
    __Vtemp_18[7U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc3U] 
                       << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc2U] 
                                   >> 0x12U));
    __Vtemp_18[8U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc4U] 
                       << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc3U] 
                                   >> 0x12U));
    __Vtemp_18[9U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc5U] 
                       << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc4U] 
                                   >> 0x12U));
    __Vtemp_18[0xaU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc6U] 
                         << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc5U] 
                                     >> 0x12U));
    __Vtemp_18[0xbU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc7U] 
                         << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc6U] 
                                     >> 0x12U));
    __Vtemp_18[0xcU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc8U] 
                         << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc7U] 
                                     >> 0x12U));
    __Vtemp_18[0xdU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc9U] 
                         << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc8U] 
                                     >> 0x12U));
    __Vtemp_18[0xeU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xcaU] 
                         << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc9U] 
                                     >> 0x12U));
    __Vtemp_18[0xfU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xcbU] 
                         << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xcaU] 
                                     >> 0x12U));
    bufp->fullWData(oldp+487,(__Vtemp_18),512);
    bufp->fullBit(oldp+503,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbbU] 
                                   >> 0x11U))));
    bufp->fullBit(oldp+504,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbbU] 
                                   >> 0x10U))));
    bufp->fullBit(oldp+505,((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe0U] 
                             >> 0x1fU)));
    bufp->fullCData(oldp+506,((0xffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe0U] 
                                        >> 0x17U))),8);
    bufp->fullSData(oldp+507,((0xfffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe0U] 
                                         >> 0xbU))),12);
    bufp->fullQData(oldp+508,((0xfffffffffffffULL & 
                               (((QData)((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe0U])) 
                                 << 0x29U) | (((QData)((IData)(
                                                               vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xdfU])) 
                                               << 9U) 
                                              | ((QData)((IData)(
                                                                 vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xdeU])) 
                                                 >> 0x17U))))),52);
    bufp->fullCData(oldp+510,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xdeU] 
                                     >> 0x14U))),3);
    bufp->fullCData(oldp+511,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xdeU] 
                                     >> 0x11U))),3);
    bufp->fullCData(oldp+512,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xdeU] 
                                     >> 0xeU))),3);
    bufp->fullCData(oldp+513,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xdeU] 
                                     >> 0xbU))),3);
    bufp->fullBit(oldp+514,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xdeU] 
                                   >> 0xaU))));
    __Vtemp_19[0U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xcfU] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xceU] 
                                    >> 0xaU));
    __Vtemp_19[1U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd0U] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xcfU] 
                                    >> 0xaU));
    __Vtemp_19[2U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd1U] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd0U] 
                                    >> 0xaU));
    __Vtemp_19[3U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd2U] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd1U] 
                                    >> 0xaU));
    __Vtemp_19[4U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd3U] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd2U] 
                                    >> 0xaU));
    __Vtemp_19[5U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd4U] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd3U] 
                                    >> 0xaU));
    __Vtemp_19[6U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd5U] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd4U] 
                                    >> 0xaU));
    __Vtemp_19[7U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd6U] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd5U] 
                                    >> 0xaU));
    __Vtemp_19[8U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd7U] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd6U] 
                                    >> 0xaU));
    __Vtemp_19[9U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd8U] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd7U] 
                                    >> 0xaU));
    __Vtemp_19[0xaU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd9U] 
                         << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd8U] 
                                      >> 0xaU));
    __Vtemp_19[0xbU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xdaU] 
                         << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd9U] 
                                      >> 0xaU));
    __Vtemp_19[0xcU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xdbU] 
                         << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xdaU] 
                                      >> 0xaU));
    __Vtemp_19[0xdU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xdcU] 
                         << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xdbU] 
                                      >> 0xaU));
    __Vtemp_19[0xeU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xddU] 
                         << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xdcU] 
                                      >> 0xaU));
    __Vtemp_19[0xfU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xdeU] 
                         << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xddU] 
                                      >> 0xaU));
    bufp->fullWData(oldp+515,(__Vtemp_19),512);
    bufp->fullBit(oldp+531,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xceU] 
                                   >> 9U))));
    bufp->fullBit(oldp+532,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xceU] 
                                   >> 8U))));
    bufp->fullBit(oldp+533,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf3U] 
                                   >> 0x17U))));
    bufp->fullCData(oldp+534,((0xffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf3U] 
                                        >> 0xfU))),8);
    bufp->fullSData(oldp+535,((0xfffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf3U] 
                                         >> 3U))),12);
    bufp->fullQData(oldp+536,((0xfffffffffffffULL & 
                               (((QData)((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf3U])) 
                                 << 0x31U) | (((QData)((IData)(
                                                               vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf2U])) 
                                               << 0x11U) 
                                              | ((QData)((IData)(
                                                                 vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf1U])) 
                                                 >> 0xfU))))),52);
    bufp->fullCData(oldp+538,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf1U] 
                                     >> 0xcU))),3);
    bufp->fullCData(oldp+539,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf1U] 
                                     >> 9U))),3);
    bufp->fullCData(oldp+540,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf1U] 
                                     >> 6U))),3);
    bufp->fullCData(oldp+541,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf1U] 
                                     >> 3U))),3);
    bufp->fullBit(oldp+542,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf1U] 
                                   >> 2U))));
    __Vtemp_20[0U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe2U] 
                       << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe1U] 
                                    >> 2U));
    __Vtemp_20[1U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe3U] 
                       << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe2U] 
                                    >> 2U));
    __Vtemp_20[2U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe4U] 
                       << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe3U] 
                                    >> 2U));
    __Vtemp_20[3U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe5U] 
                       << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe4U] 
                                    >> 2U));
    __Vtemp_20[4U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe6U] 
                       << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe5U] 
                                    >> 2U));
    __Vtemp_20[5U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe7U] 
                       << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe6U] 
                                    >> 2U));
    __Vtemp_20[6U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe8U] 
                       << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe7U] 
                                    >> 2U));
    __Vtemp_20[7U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe9U] 
                       << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe8U] 
                                    >> 2U));
    __Vtemp_20[8U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xeaU] 
                       << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe9U] 
                                    >> 2U));
    __Vtemp_20[9U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xebU] 
                       << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xeaU] 
                                    >> 2U));
    __Vtemp_20[0xaU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xecU] 
                         << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xebU] 
                                      >> 2U));
    __Vtemp_20[0xbU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xedU] 
                         << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xecU] 
                                      >> 2U));
    __Vtemp_20[0xcU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xeeU] 
                         << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xedU] 
                                      >> 2U));
    __Vtemp_20[0xdU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xefU] 
                         << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xeeU] 
                                      >> 2U));
    __Vtemp_20[0xeU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf0U] 
                         << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xefU] 
                                      >> 2U));
    __Vtemp_20[0xfU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf1U] 
                         << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf0U] 
                                      >> 2U));
    bufp->fullWData(oldp+543,(__Vtemp_20),512);
    bufp->fullBit(oldp+559,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe1U] 
                                   >> 1U))));
    bufp->fullBit(oldp+560,((1U & vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe1U])));
    bufp->fullBit(oldp+561,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x106U] 
                                   >> 0xfU))));
    bufp->fullCData(oldp+562,((0xffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x106U] 
                                        >> 7U))),8);
    bufp->fullSData(oldp+563,((0xfffU & ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x106U] 
                                          << 5U) | 
                                         (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x105U] 
                                          >> 0x1bU)))),12);
    bufp->fullQData(oldp+564,((0xfffffffffffffULL & 
                               (((QData)((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x105U])) 
                                 << 0x19U) | ((QData)((IData)(
                                                              vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x104U])) 
                                              >> 7U)))),52);
    bufp->fullCData(oldp+566,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x104U] 
                                     >> 4U))),3);
    bufp->fullCData(oldp+567,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x104U] 
                                     >> 1U))),3);
    bufp->fullCData(oldp+568,((7U & ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x104U] 
                                      << 2U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x103U] 
                                                >> 0x1eU)))),3);
    bufp->fullCData(oldp+569,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x103U] 
                                     >> 0x1bU))),3);
    bufp->fullBit(oldp+570,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x103U] 
                                   >> 0x1aU))));
    __Vtemp_21[0U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf4U] 
                       << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf3U] 
                                 >> 0x1aU));
    __Vtemp_21[1U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf5U] 
                       << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf4U] 
                                 >> 0x1aU));
    __Vtemp_21[2U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf6U] 
                       << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf5U] 
                                 >> 0x1aU));
    __Vtemp_21[3U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf7U] 
                       << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf6U] 
                                 >> 0x1aU));
    __Vtemp_21[4U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf8U] 
                       << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf7U] 
                                 >> 0x1aU));
    __Vtemp_21[5U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf9U] 
                       << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf8U] 
                                 >> 0x1aU));
    __Vtemp_21[6U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xfaU] 
                       << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf9U] 
                                 >> 0x1aU));
    __Vtemp_21[7U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xfbU] 
                       << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xfaU] 
                                 >> 0x1aU));
    __Vtemp_21[8U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xfcU] 
                       << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xfbU] 
                                 >> 0x1aU));
    __Vtemp_21[9U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xfdU] 
                       << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xfcU] 
                                 >> 0x1aU));
    __Vtemp_21[0xaU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xfeU] 
                         << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xfdU] 
                                   >> 0x1aU));
    __Vtemp_21[0xbU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xffU] 
                         << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xfeU] 
                                   >> 0x1aU));
    __Vtemp_21[0xcU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x100U] 
                         << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xffU] 
                                   >> 0x1aU));
    __Vtemp_21[0xdU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x101U] 
                         << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x100U] 
                                   >> 0x1aU));
    __Vtemp_21[0xeU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x102U] 
                         << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x101U] 
                                   >> 0x1aU));
    __Vtemp_21[0xfU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x103U] 
                         << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x102U] 
                                   >> 0x1aU));
    bufp->fullWData(oldp+571,(__Vtemp_21),512);
    bufp->fullBit(oldp+587,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf3U] 
                                   >> 0x19U))));
    bufp->fullBit(oldp+588,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf3U] 
                                   >> 0x18U))));
    bufp->fullBit(oldp+589,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x119U] 
                                   >> 7U))));
    bufp->fullCData(oldp+590,((0xffU & ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x119U] 
                                         << 1U) | (
                                                   vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x118U] 
                                                   >> 0x1fU)))),8);
    bufp->fullSData(oldp+591,((0xfffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x118U] 
                                         >> 0x13U))),12);
    bufp->fullQData(oldp+592,((0xfffffffffffffULL & 
                               (((QData)((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x118U])) 
                                 << 0x21U) | (((QData)((IData)(
                                                               vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x117U])) 
                                               << 1U) 
                                              | ((QData)((IData)(
                                                                 vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x116U])) 
                                                 >> 0x1fU))))),52);
    bufp->fullCData(oldp+594,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x116U] 
                                     >> 0x1cU))),3);
    bufp->fullCData(oldp+595,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x116U] 
                                     >> 0x19U))),3);
    bufp->fullCData(oldp+596,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x116U] 
                                     >> 0x16U))),3);
    bufp->fullCData(oldp+597,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x116U] 
                                     >> 0x13U))),3);
    bufp->fullBit(oldp+598,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x116U] 
                                   >> 0x12U))));
    __Vtemp_22[0U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x107U] 
                       << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x106U] 
                                   >> 0x12U));
    __Vtemp_22[1U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x108U] 
                       << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x107U] 
                                   >> 0x12U));
    __Vtemp_22[2U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x109U] 
                       << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x108U] 
                                   >> 0x12U));
    __Vtemp_22[3U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10aU] 
                       << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x109U] 
                                   >> 0x12U));
    __Vtemp_22[4U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10bU] 
                       << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10aU] 
                                   >> 0x12U));
    __Vtemp_22[5U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10cU] 
                       << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10bU] 
                                   >> 0x12U));
    __Vtemp_22[6U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10dU] 
                       << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10cU] 
                                   >> 0x12U));
    __Vtemp_22[7U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10eU] 
                       << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10dU] 
                                   >> 0x12U));
    __Vtemp_22[8U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10fU] 
                       << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10eU] 
                                   >> 0x12U));
    __Vtemp_22[9U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x110U] 
                       << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10fU] 
                                   >> 0x12U));
    __Vtemp_22[0xaU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x111U] 
                         << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x110U] 
                                     >> 0x12U));
    __Vtemp_22[0xbU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x112U] 
                         << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x111U] 
                                     >> 0x12U));
    __Vtemp_22[0xcU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x113U] 
                         << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x112U] 
                                     >> 0x12U));
    __Vtemp_22[0xdU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x114U] 
                         << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x113U] 
                                     >> 0x12U));
    __Vtemp_22[0xeU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x115U] 
                         << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x114U] 
                                     >> 0x12U));
    __Vtemp_22[0xfU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x116U] 
                         << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x115U] 
                                     >> 0x12U));
    bufp->fullWData(oldp+599,(__Vtemp_22),512);
    bufp->fullBit(oldp+615,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x106U] 
                                   >> 0x11U))));
    bufp->fullBit(oldp+616,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x106U] 
                                   >> 0x10U))));
    bufp->fullBit(oldp+617,((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x12bU] 
                             >> 0x1fU)));
    bufp->fullCData(oldp+618,((0xffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x12bU] 
                                        >> 0x17U))),8);
    bufp->fullSData(oldp+619,((0xfffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x12bU] 
                                         >> 0xbU))),12);
    bufp->fullQData(oldp+620,((0xfffffffffffffULL & 
                               (((QData)((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x12bU])) 
                                 << 0x29U) | (((QData)((IData)(
                                                               vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x12aU])) 
                                               << 9U) 
                                              | ((QData)((IData)(
                                                                 vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x129U])) 
                                                 >> 0x17U))))),52);
    bufp->fullCData(oldp+622,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x129U] 
                                     >> 0x14U))),3);
    bufp->fullCData(oldp+623,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x129U] 
                                     >> 0x11U))),3);
    bufp->fullCData(oldp+624,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x129U] 
                                     >> 0xeU))),3);
    bufp->fullCData(oldp+625,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x129U] 
                                     >> 0xbU))),3);
    bufp->fullBit(oldp+626,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x129U] 
                                   >> 0xaU))));
    __Vtemp_23[0U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x11aU] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x119U] 
                                    >> 0xaU));
    __Vtemp_23[1U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x11bU] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x11aU] 
                                    >> 0xaU));
    __Vtemp_23[2U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x11cU] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x11bU] 
                                    >> 0xaU));
    __Vtemp_23[3U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x11dU] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x11cU] 
                                    >> 0xaU));
    __Vtemp_23[4U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x11eU] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x11dU] 
                                    >> 0xaU));
    __Vtemp_23[5U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x11fU] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x11eU] 
                                    >> 0xaU));
    __Vtemp_23[6U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x120U] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x11fU] 
                                    >> 0xaU));
    __Vtemp_23[7U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x121U] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x120U] 
                                    >> 0xaU));
    __Vtemp_23[8U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x122U] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x121U] 
                                    >> 0xaU));
    __Vtemp_23[9U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x123U] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x122U] 
                                    >> 0xaU));
    __Vtemp_23[0xaU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x124U] 
                         << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x123U] 
                                      >> 0xaU));
    __Vtemp_23[0xbU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x125U] 
                         << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x124U] 
                                      >> 0xaU));
    __Vtemp_23[0xcU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x126U] 
                         << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x125U] 
                                      >> 0xaU));
    __Vtemp_23[0xdU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x127U] 
                         << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x126U] 
                                      >> 0xaU));
    __Vtemp_23[0xeU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x128U] 
                         << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x127U] 
                                      >> 0xaU));
    __Vtemp_23[0xfU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x129U] 
                         << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x128U] 
                                      >> 0xaU));
    bufp->fullWData(oldp+627,(__Vtemp_23),512);
    bufp->fullBit(oldp+643,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x119U] 
                                   >> 9U))));
    bufp->fullBit(oldp+644,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x119U] 
                                   >> 8U))));
    bufp->fullSData(oldp+645,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__tracker_free),16);
    bufp->fullCData(oldp+646,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id),4);
    bufp->fullCData(oldp+647,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__lookup_tracker_id),4);
    bufp->fullBit(oldp+648,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__tracker_alloc_valid));
    bufp->fullBit(oldp+649,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__tracker_lookup_valid));
    bufp->fullBit(oldp+650,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ch_a_fire));
    bufp->fullCData(oldp+651,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ar_tracker_id),4);
    bufp->fullBit(oldp+652,(((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_arready) 
                             & (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ar_pending))));
    bufp->fullCData(oldp+653,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id),4);
    bufp->fullBit(oldp+654,(((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_awready) 
                             & (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_pending))));
    bufp->fullCData(oldp+655,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id),4);
    bufp->fullBit(oldp+656,(((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_wready) 
                             & (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_pending))));
    bufp->fullCData(oldp+657,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__b_tracker_id),4);
    bufp->fullBit(oldp+658,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__b_tracker_valid));
    bufp->fullCData(oldp+659,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id),4);
    bufp->fullBit(oldp+660,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_fire));
    bufp->fullBit(oldp+661,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__needs_grant_ack));
    bufp->fullCData(oldp+662,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__e_tracker_id),4);
    bufp->fullBit(oldp+663,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__e_tracker_valid));
    bufp->fullIData(oldp+664,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk1__DOT__i),32);
    bufp->fullIData(oldp+665,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk2__DOT__i),32);
    bufp->fullIData(oldp+666,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk3__DOT__i),32);
    bufp->fullIData(oldp+667,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk4__DOT__i),32);
    bufp->fullIData(oldp+668,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk5__DOT__i),32);
    bufp->fullIData(oldp+669,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk6__DOT__i),32);
    bufp->fullIData(oldp+670,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk7__DOT__i),32);
    bufp->fullIData(oldp+671,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk8__DOT__i),32);
    bufp->fullIData(oldp+672,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk9__DOT__i),32);
    bufp->fullQData(oldp+673,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__unnamedblk1__DOT__cache_line),46);
    bufp->fullQData(oldp+675,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__unnamedblk2__DOT__cache_line),46);
    bufp->fullBit(oldp+677,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__clk));
    bufp->fullBit(oldp+678,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__rstn));
    bufp->fullQData(oldp+679,((0xfffffffffffffULL & 
                               (((0x257fU >= ((IData)(0x20fU) 
                                              + (0x3fffU 
                                                 & ((IData)(0x258U) 
                                                    * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id)))))
                                  ? (((QData)((IData)(
                                                      vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                                      (((IData)(0x242U) 
                                                        + 
                                                        (0x3fffU 
                                                         & ((IData)(0x258U) 
                                                            * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id)))) 
                                                       >> 5U)])) 
                                      << ((0U == (0x1fU 
                                                  & ((IData)(0x20fU) 
                                                     + 
                                                     (0x3fffU 
                                                      & ((IData)(0x258U) 
                                                         * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id))))))
                                           ? 0x20U : 
                                          ((IData)(0x40U) 
                                           - (0x1fU 
                                              & ((IData)(0x20fU) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x258U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id)))))))) 
                                     | (((0U == (0x1fU 
                                                 & ((IData)(0x20fU) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x258U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id))))))
                                          ? 0ULL : 
                                         ((QData)((IData)(
                                                          vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                                          (((IData)(0x22eU) 
                                                            + 
                                                            (0x3fffU 
                                                             & ((IData)(0x258U) 
                                                                * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id)))) 
                                                           >> 5U)])) 
                                          << ((IData)(0x20U) 
                                              - (0x1fU 
                                                 & ((IData)(0x20fU) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x258U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id)))))))) 
                                        | ((QData)((IData)(
                                                           vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                                           (((IData)(0x20fU) 
                                                             + 
                                                             (0x3fffU 
                                                              & ((IData)(0x258U) 
                                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id)))) 
                                                            >> 5U)])) 
                                           >> (0x1fU 
                                               & ((IData)(0x20fU) 
                                                  + 
                                                  (0x3fffU 
                                                   & ((IData)(0x258U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id))))))))
                                  : 0ULL) + vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__base_start_address))),52);
}
