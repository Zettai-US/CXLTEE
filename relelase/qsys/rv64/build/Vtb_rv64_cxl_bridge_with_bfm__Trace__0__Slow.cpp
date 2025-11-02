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
    tracep->declBit(c+693,0,"clk",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+694,0,"rstn",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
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
    tracep->declBit(c+697,0,"tl_b_valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+46,0,"tl_b_ready",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+698,0,"tl_b_opcode",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+698,0,"tl_b_param",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+699,0,"tl_b_size",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+700,0,"tl_b_source",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 7,0);
    tracep->declQuad(c+701,0,"tl_b_address",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 51,0);
    tracep->declQuad(c+703,0,"tl_b_mask",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 63,0);
    tracep->declArray(c+705,0,"tl_b_data",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 511,0);
    tracep->declBit(c+47,0,"tl_c_valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+721,0,"tl_c_ready",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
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
    tracep->declBit(c+721,0,"tl_e_ready",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+97,0,"tl_e_sink",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declBit(c+98,0,"axi_awvalid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+99,0,"axi_awready",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+100,0,"axi_awid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declQuad(c+695,0,"axi_awaddr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 51,0);
    tracep->declBus(c+700,0,"axi_awlen",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 7,0);
    tracep->declBus(c+699,0,"axi_awsize",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+722,0,"axi_awburst",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->pushPrefix("axi_awuser", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBit(c+2,0,"target_hdm",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+3,0,"do_not_send_d2hreq",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+4,0,"opcode",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->popPrefix();
    tracep->declBit(c+101,0,"axi_wvalid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+102,0,"axi_wready",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declArray(c+103,0,"axi_wdata",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 511,0);
    tracep->declQuad(c+703,0,"axi_wstrb",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 63,0);
    tracep->declBit(c+721,0,"axi_wlast",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->pushPrefix("axi_wuser", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBit(c+119,0,"poison",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->declBit(c+120,0,"axi_bvalid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+721,0,"axi_bready",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+121,0,"axi_bid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declBus(c+122,0,"axi_bresp",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBit(c+123,0,"axi_arvalid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+124,0,"axi_arready",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+125,0,"axi_arid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declQuad(c+126,0,"axi_araddr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 51,0);
    tracep->declBus(c+700,0,"axi_arlen",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 7,0);
    tracep->declBus(c+699,0,"axi_arsize",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+722,0,"axi_arburst",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->pushPrefix("axi_aruser", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBit(c+128,0,"target_hdm",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+129,0,"do_not_send_d2hreq",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+130,0,"opcode",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->popPrefix();
    tracep->declBit(c+131,0,"axi_rvalid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+721,0,"axi_rready",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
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
    tracep->declBus(c+723,0,"ADDR_WIDTH",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+724,0,"DATA_WIDTH",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+725,0,"SOURCE_WIDTH",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+693,0,"clk",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+694,0,"rstn",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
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
    tracep->declBit(c+697,0,"tl_b_valid",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+46,0,"tl_b_ready",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+698,0,"tl_b_opcode",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+698,0,"tl_b_param",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+699,0,"tl_b_size",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+700,0,"tl_b_source",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 7,0);
    tracep->declQuad(c+701,0,"tl_b_address",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 51,0);
    tracep->declQuad(c+703,0,"tl_b_mask",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 63,0);
    tracep->declArray(c+705,0,"tl_b_data",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 511,0);
    tracep->declBit(c+47,0,"tl_c_valid",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+721,0,"tl_c_ready",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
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
    tracep->declBit(c+721,0,"tl_e_ready",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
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
    tracep->declBus(c+723,0,"ADDR_WIDTH",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+724,0,"DATA_WIDTH",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+726,0,"ID_WIDTH",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+725,0,"TL_SOURCE_WIDTH",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+727,0,"NUM_TRACKERS",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+728,0,"TIMEOUT_CYCLES",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 15,0);
    tracep->declBit(c+693,0,"clk",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+694,0,"rstn",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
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
    tracep->declBit(c+697,0,"tl_b_valid",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+46,0,"tl_b_ready",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+698,0,"tl_b_opcode",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+698,0,"tl_b_param",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+699,0,"tl_b_size",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+700,0,"tl_b_source",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 7,0);
    tracep->declQuad(c+701,0,"tl_b_address",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 51,0);
    tracep->declQuad(c+703,0,"tl_b_mask",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 63,0);
    tracep->declArray(c+705,0,"tl_b_data",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 511,0);
    tracep->declBit(c+47,0,"tl_c_valid",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+721,0,"tl_c_ready",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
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
    tracep->declBit(c+721,0,"tl_e_ready",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+97,0,"tl_e_sink",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declBit(c+98,0,"axi_awvalid",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+99,0,"axi_awready",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+100,0,"axi_awid",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declQuad(c+695,0,"axi_awaddr",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 51,0);
    tracep->declBus(c+700,0,"axi_awlen",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 7,0);
    tracep->declBus(c+699,0,"axi_awsize",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+722,0,"axi_awburst",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->pushPrefix("axi_awuser", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBit(c+2,0,"target_hdm",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+3,0,"do_not_send_d2hreq",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+4,0,"opcode",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->popPrefix();
    tracep->declBit(c+101,0,"axi_wvalid",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+102,0,"axi_wready",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declArray(c+103,0,"axi_wdata",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 511,0);
    tracep->declQuad(c+703,0,"axi_wstrb",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 63,0);
    tracep->declBit(c+721,0,"axi_wlast",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->pushPrefix("axi_wuser", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBit(c+119,0,"poison",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->declBit(c+120,0,"axi_bvalid",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+721,0,"axi_bready",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+121,0,"axi_bid",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declBus(c+122,0,"axi_bresp",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBit(c+123,0,"axi_arvalid",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+124,0,"axi_arready",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+125,0,"axi_arid",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declQuad(c+126,0,"axi_araddr",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 51,0);
    tracep->declBus(c+700,0,"axi_arlen",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 7,0);
    tracep->declBus(c+699,0,"axi_arsize",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+722,0,"axi_arburst",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->pushPrefix("axi_aruser", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBit(c+128,0,"target_hdm",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+129,0,"do_not_send_d2hreq",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+130,0,"opcode",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->popPrefix();
    tracep->declBit(c+131,0,"axi_rvalid",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+721,0,"axi_rready",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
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
    tracep->declBus(c+225,0,"timeout_counter",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 15,0);
    tracep->popPrefix();
    tracep->pushPrefix("[1]", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBit(c+226,0,"valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+227,0,"tl_source",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 7,0);
    tracep->declBus(c+228,0,"axi_id",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declQuad(c+229,0,"address",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 51,0);
    tracep->declBus(c+231,0,"size",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+232,0,"tl_opcode",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+233,0,"tl_param",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+234,0,"state",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+235,0,"is_read",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declArray(c+236,0,"data",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 511,0);
    tracep->declBit(c+252,0,"corrupt",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+253,0,"denied",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+254,0,"timeout_counter",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 15,0);
    tracep->popPrefix();
    tracep->pushPrefix("[2]", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBit(c+255,0,"valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+256,0,"tl_source",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 7,0);
    tracep->declBus(c+257,0,"axi_id",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declQuad(c+258,0,"address",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 51,0);
    tracep->declBus(c+260,0,"size",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+261,0,"tl_opcode",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+262,0,"tl_param",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+263,0,"state",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+264,0,"is_read",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declArray(c+265,0,"data",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 511,0);
    tracep->declBit(c+281,0,"corrupt",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+282,0,"denied",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+283,0,"timeout_counter",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 15,0);
    tracep->popPrefix();
    tracep->pushPrefix("[3]", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBit(c+284,0,"valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+285,0,"tl_source",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 7,0);
    tracep->declBus(c+286,0,"axi_id",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declQuad(c+287,0,"address",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 51,0);
    tracep->declBus(c+289,0,"size",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+290,0,"tl_opcode",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+291,0,"tl_param",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+292,0,"state",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+293,0,"is_read",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declArray(c+294,0,"data",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 511,0);
    tracep->declBit(c+310,0,"corrupt",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+311,0,"denied",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+312,0,"timeout_counter",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 15,0);
    tracep->popPrefix();
    tracep->pushPrefix("[4]", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBit(c+313,0,"valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+314,0,"tl_source",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 7,0);
    tracep->declBus(c+315,0,"axi_id",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declQuad(c+316,0,"address",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 51,0);
    tracep->declBus(c+318,0,"size",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+319,0,"tl_opcode",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+320,0,"tl_param",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+321,0,"state",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+322,0,"is_read",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declArray(c+323,0,"data",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 511,0);
    tracep->declBit(c+339,0,"corrupt",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+340,0,"denied",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+341,0,"timeout_counter",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 15,0);
    tracep->popPrefix();
    tracep->pushPrefix("[5]", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBit(c+342,0,"valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+343,0,"tl_source",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 7,0);
    tracep->declBus(c+344,0,"axi_id",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declQuad(c+345,0,"address",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 51,0);
    tracep->declBus(c+347,0,"size",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+348,0,"tl_opcode",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+349,0,"tl_param",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+350,0,"state",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+351,0,"is_read",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declArray(c+352,0,"data",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 511,0);
    tracep->declBit(c+368,0,"corrupt",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+369,0,"denied",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+370,0,"timeout_counter",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 15,0);
    tracep->popPrefix();
    tracep->pushPrefix("[6]", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBit(c+371,0,"valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+372,0,"tl_source",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 7,0);
    tracep->declBus(c+373,0,"axi_id",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declQuad(c+374,0,"address",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 51,0);
    tracep->declBus(c+376,0,"size",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+377,0,"tl_opcode",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+378,0,"tl_param",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+379,0,"state",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+380,0,"is_read",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declArray(c+381,0,"data",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 511,0);
    tracep->declBit(c+397,0,"corrupt",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+398,0,"denied",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+399,0,"timeout_counter",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 15,0);
    tracep->popPrefix();
    tracep->pushPrefix("[7]", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBit(c+400,0,"valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+401,0,"tl_source",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 7,0);
    tracep->declBus(c+402,0,"axi_id",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declQuad(c+403,0,"address",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 51,0);
    tracep->declBus(c+405,0,"size",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+406,0,"tl_opcode",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+407,0,"tl_param",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+408,0,"state",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+409,0,"is_read",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declArray(c+410,0,"data",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 511,0);
    tracep->declBit(c+426,0,"corrupt",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+427,0,"denied",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+428,0,"timeout_counter",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 15,0);
    tracep->popPrefix();
    tracep->pushPrefix("[8]", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBit(c+429,0,"valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+430,0,"tl_source",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 7,0);
    tracep->declBus(c+431,0,"axi_id",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declQuad(c+432,0,"address",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 51,0);
    tracep->declBus(c+434,0,"size",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+435,0,"tl_opcode",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+436,0,"tl_param",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+437,0,"state",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+438,0,"is_read",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declArray(c+439,0,"data",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 511,0);
    tracep->declBit(c+455,0,"corrupt",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+456,0,"denied",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+457,0,"timeout_counter",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 15,0);
    tracep->popPrefix();
    tracep->pushPrefix("[9]", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBit(c+458,0,"valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+459,0,"tl_source",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 7,0);
    tracep->declBus(c+460,0,"axi_id",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declQuad(c+461,0,"address",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 51,0);
    tracep->declBus(c+463,0,"size",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+464,0,"tl_opcode",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+465,0,"tl_param",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+466,0,"state",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+467,0,"is_read",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declArray(c+468,0,"data",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 511,0);
    tracep->declBit(c+484,0,"corrupt",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+485,0,"denied",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+486,0,"timeout_counter",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 15,0);
    tracep->popPrefix();
    tracep->pushPrefix("[10]", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBit(c+487,0,"valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+488,0,"tl_source",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 7,0);
    tracep->declBus(c+489,0,"axi_id",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declQuad(c+490,0,"address",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 51,0);
    tracep->declBus(c+492,0,"size",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+493,0,"tl_opcode",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+494,0,"tl_param",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+495,0,"state",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+496,0,"is_read",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declArray(c+497,0,"data",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 511,0);
    tracep->declBit(c+513,0,"corrupt",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+514,0,"denied",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+515,0,"timeout_counter",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 15,0);
    tracep->popPrefix();
    tracep->pushPrefix("[11]", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBit(c+516,0,"valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+517,0,"tl_source",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 7,0);
    tracep->declBus(c+518,0,"axi_id",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declQuad(c+519,0,"address",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 51,0);
    tracep->declBus(c+521,0,"size",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+522,0,"tl_opcode",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+523,0,"tl_param",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+524,0,"state",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+525,0,"is_read",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declArray(c+526,0,"data",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 511,0);
    tracep->declBit(c+542,0,"corrupt",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+543,0,"denied",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+544,0,"timeout_counter",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 15,0);
    tracep->popPrefix();
    tracep->pushPrefix("[12]", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBit(c+545,0,"valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+546,0,"tl_source",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 7,0);
    tracep->declBus(c+547,0,"axi_id",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declQuad(c+548,0,"address",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 51,0);
    tracep->declBus(c+550,0,"size",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+551,0,"tl_opcode",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+552,0,"tl_param",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+553,0,"state",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+554,0,"is_read",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declArray(c+555,0,"data",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 511,0);
    tracep->declBit(c+571,0,"corrupt",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+572,0,"denied",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+573,0,"timeout_counter",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 15,0);
    tracep->popPrefix();
    tracep->pushPrefix("[13]", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBit(c+574,0,"valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+575,0,"tl_source",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 7,0);
    tracep->declBus(c+576,0,"axi_id",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declQuad(c+577,0,"address",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 51,0);
    tracep->declBus(c+579,0,"size",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+580,0,"tl_opcode",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+581,0,"tl_param",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+582,0,"state",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+583,0,"is_read",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declArray(c+584,0,"data",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 511,0);
    tracep->declBit(c+600,0,"corrupt",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+601,0,"denied",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+602,0,"timeout_counter",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 15,0);
    tracep->popPrefix();
    tracep->pushPrefix("[14]", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBit(c+603,0,"valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+604,0,"tl_source",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 7,0);
    tracep->declBus(c+605,0,"axi_id",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declQuad(c+606,0,"address",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 51,0);
    tracep->declBus(c+608,0,"size",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+609,0,"tl_opcode",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+610,0,"tl_param",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+611,0,"state",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+612,0,"is_read",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declArray(c+613,0,"data",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 511,0);
    tracep->declBit(c+629,0,"corrupt",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+630,0,"denied",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+631,0,"timeout_counter",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 15,0);
    tracep->popPrefix();
    tracep->pushPrefix("[15]", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBit(c+632,0,"valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+633,0,"tl_source",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 7,0);
    tracep->declBus(c+634,0,"axi_id",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declQuad(c+635,0,"address",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 51,0);
    tracep->declBus(c+637,0,"size",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+638,0,"tl_opcode",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+639,0,"tl_param",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+640,0,"state",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+641,0,"is_read",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declArray(c+642,0,"data",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 511,0);
    tracep->declBit(c+658,0,"corrupt",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+659,0,"denied",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+660,0,"timeout_counter",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 15,0);
    tracep->popPrefix();
    tracep->popPrefix();
    tracep->declBus(c+661,0,"tracker_free",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 15,0);
    tracep->declBus(c+662,0,"alloc_tracker_id",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 3,0);
    tracep->declBus(c+663,0,"lookup_tracker_id",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 3,0);
    tracep->declBit(c+20,0,"tracker_alloc_valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+664,0,"tracker_lookup_valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+665,0,"ch_a_fire",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+123,0,"ar_pending",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+666,0,"ar_tracker_id",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 3,0);
    tracep->declBit(c+667,0,"ar_fire",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+131,0,"r_fire",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+98,0,"aw_pending",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+668,0,"aw_tracker_id",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 3,0);
    tracep->declBit(c+669,0,"aw_fire",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+101,0,"w_pending",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+670,0,"w_tracker_id",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 3,0);
    tracep->declBit(c+671,0,"w_fire",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+120,0,"b_fire",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+672,0,"b_tracker_id",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 3,0);
    tracep->declBit(c+673,0,"b_tracker_valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+71,0,"d_pending",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+674,0,"d_tracker_id",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 3,0);
    tracep->declBit(c+675,0,"d_fire",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+676,0,"needs_grant_ack",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+96,0,"e_fire",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+677,0,"e_tracker_id",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 3,0);
    tracep->declBit(c+678,0,"e_tracker_valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->pushPrefix("unnamedblk1", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBus(c+679,0,"i",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::INT, false,-1, 31,0);
    tracep->popPrefix();
    tracep->pushPrefix("unnamedblk10", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBus(c+680,0,"i",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::INT, false,-1, 31,0);
    tracep->popPrefix();
    tracep->pushPrefix("unnamedblk2", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBus(c+681,0,"i",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::INT, false,-1, 31,0);
    tracep->popPrefix();
    tracep->pushPrefix("unnamedblk3", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBus(c+682,0,"i",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::INT, false,-1, 31,0);
    tracep->popPrefix();
    tracep->pushPrefix("unnamedblk4", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBus(c+683,0,"i",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::INT, false,-1, 31,0);
    tracep->popPrefix();
    tracep->pushPrefix("unnamedblk5", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBus(c+684,0,"i",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::INT, false,-1, 31,0);
    tracep->popPrefix();
    tracep->pushPrefix("unnamedblk6", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBus(c+685,0,"i",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::INT, false,-1, 31,0);
    tracep->popPrefix();
    tracep->pushPrefix("unnamedblk7", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBus(c+686,0,"i",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::INT, false,-1, 31,0);
    tracep->popPrefix();
    tracep->pushPrefix("unnamedblk8", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBus(c+687,0,"i",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::INT, false,-1, 31,0);
    tracep->popPrefix();
    tracep->pushPrefix("unnamedblk9", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBus(c+688,0,"i",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::INT, false,-1, 31,0);
    tracep->popPrefix();
    tracep->popPrefix();
    tracep->pushPrefix("unnamedblk1", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declQuad(c+689,0,"cache_line",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 51,6);
    tracep->popPrefix();
    tracep->pushPrefix("unnamedblk2", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declQuad(c+691,0,"cache_line",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 51,6);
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
    tracep->declBus(c+729,0,"ADDR_WIDTH",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::INT, false,-1, 31,0);
    tracep->declBus(c+730,0,"DATA_WIDTH",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::INT, false,-1, 31,0);
    tracep->declBus(c+731,0,"DATA_BYTES",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::INT, false,-1, 31,0);
    tracep->declBus(c+732,0,"TL_SOURCE_WIDTH",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::INT, false,-1, 31,0);
    tracep->declBus(c+733,0,"AXI_ID_WIDTH",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::INT, false,-1, 31,0);
    tracep->declBus(c+733,0,"TL_SINK_WIDTH",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::INT, false,-1, 31,0);
    tracep->declBus(c+734,0,"NUM_TRACKERS",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::INT, false,-1, 31,0);
    tracep->declBus(c+731,0,"CACHELINE_SIZE",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::INT, false,-1, 31,0);
    tracep->declBus(c+730,0,"CACHELINE_BITS",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::INT, false,-1, 31,0);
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
    bufp->fullBit(oldp+697,(0U));
    bufp->fullCData(oldp+698,(0U),3);
    bufp->fullCData(oldp+699,(6U),3);
    bufp->fullCData(oldp+700,(0U),8);
    bufp->fullQData(oldp+701,(0ULL),52);
    bufp->fullQData(oldp+703,(0xffffffffffffffffULL),64);
    bufp->fullWData(oldp+705,(Vtb_rv64_cxl_bridge_with_bfm__ConstPool__CONST_h93e1b771_0),512);
    bufp->fullBit(oldp+721,(1U));
    bufp->fullCData(oldp+722,(0U),2);
    bufp->fullIData(oldp+723,(0x34U),32);
    bufp->fullIData(oldp+724,(0x200U),32);
    bufp->fullIData(oldp+725,(8U),32);
    bufp->fullIData(oldp+726,(0xcU),32);
    bufp->fullIData(oldp+727,(0x10U),32);
    bufp->fullSData(oldp+728,(0xffffU),16);
    bufp->fullIData(oldp+729,(0x34U),32);
    bufp->fullIData(oldp+730,(0x200U),32);
    bufp->fullIData(oldp+731,(0x40U),32);
    bufp->fullIData(oldp+732,(8U),32);
    bufp->fullIData(oldp+733,(0xcU),32);
    bufp->fullIData(oldp+734,(0x10U),32);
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
    bufp->fullBit(oldp+20,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__tracker_alloc_valid));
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
    bufp->fullCData(oldp+75,(((0x267fU >= ((IData)(0x21cU) 
                                           + (0x3fffU 
                                              & ((IData)(0x268U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))
                               ? (7U & (((0U == (0x1fU 
                                                 & ((IData)(0x21cU) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x268U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                                          ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                                  (((IData)(0x21eU) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x268U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                                   >> 5U)] 
                                                  << 
                                                  ((IData)(0x20U) 
                                                   - 
                                                   (0x1fU 
                                                    & ((IData)(0x21cU) 
                                                       + 
                                                       (0x3fffU 
                                                        & ((IData)(0x268U) 
                                                           * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                                        | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                           (((IData)(0x21cU) 
                                             + (0x3fffU 
                                                & ((IData)(0x268U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                            >> 5U)] 
                                           >> (0x1fU 
                                               & ((IData)(0x21cU) 
                                                  + 
                                                  (0x3fffU 
                                                   & ((IData)(0x268U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))))
                               : 0U)),3);
    bufp->fullCData(oldp+76,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_d_source),8);
    bufp->fullSData(oldp+77,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_d_sink),12);
    if ((0x267fU >= ((IData)(0x12U) + (0x3fffU & ((IData)(0x268U) 
                                                  * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))) {
        __Vtemp_3[0U] = (((0U == (0x1fU & ((IData)(0x12U) 
                                           + (0x3fffU 
                                              & ((IData)(0x268U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                           ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                   ((IData)(1U) + (
                                                   ((IData)(0x12U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x268U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                                   >> 5U))] 
                                   << ((IData)(0x20U) 
                                       - (0x1fU & ((IData)(0x12U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x268U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                         | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                            (((IData)(0x12U) + (0x3fffU 
                                                & ((IData)(0x268U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                             >> 5U)] >> (0x1fU & ((IData)(0x12U) 
                                                  + 
                                                  (0x3fffU 
                                                   & ((IData)(0x268U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
        __Vtemp_3[1U] = (((0U == (0x1fU & ((IData)(0x12U) 
                                           + (0x3fffU 
                                              & ((IData)(0x268U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                           ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                   ((IData)(2U) + (
                                                   ((IData)(0x12U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x268U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                                   >> 5U))] 
                                   << ((IData)(0x20U) 
                                       - (0x1fU & ((IData)(0x12U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x268U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                         | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                            ((IData)(1U) + (((IData)(0x12U) 
                                             + (0x3fffU 
                                                & ((IData)(0x268U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                            >> 5U))] 
                            >> (0x1fU & ((IData)(0x12U) 
                                         + (0x3fffU 
                                            & ((IData)(0x268U) 
                                               * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
        __Vtemp_3[2U] = (((0U == (0x1fU & ((IData)(0x12U) 
                                           + (0x3fffU 
                                              & ((IData)(0x268U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                           ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                   ((IData)(3U) + (
                                                   ((IData)(0x12U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x268U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                                   >> 5U))] 
                                   << ((IData)(0x20U) 
                                       - (0x1fU & ((IData)(0x12U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x268U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                         | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                            ((IData)(2U) + (((IData)(0x12U) 
                                             + (0x3fffU 
                                                & ((IData)(0x268U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                            >> 5U))] 
                            >> (0x1fU & ((IData)(0x12U) 
                                         + (0x3fffU 
                                            & ((IData)(0x268U) 
                                               * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
        __Vtemp_3[3U] = (((0U == (0x1fU & ((IData)(0x12U) 
                                           + (0x3fffU 
                                              & ((IData)(0x268U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                           ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                   ((IData)(4U) + (
                                                   ((IData)(0x12U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x268U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                                   >> 5U))] 
                                   << ((IData)(0x20U) 
                                       - (0x1fU & ((IData)(0x12U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x268U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                         | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                            ((IData)(3U) + (((IData)(0x12U) 
                                             + (0x3fffU 
                                                & ((IData)(0x268U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                            >> 5U))] 
                            >> (0x1fU & ((IData)(0x12U) 
                                         + (0x3fffU 
                                            & ((IData)(0x268U) 
                                               * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
        __Vtemp_3[4U] = (((0U == (0x1fU & ((IData)(0x12U) 
                                           + (0x3fffU 
                                              & ((IData)(0x268U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                           ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                   ((IData)(5U) + (
                                                   ((IData)(0x12U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x268U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                                   >> 5U))] 
                                   << ((IData)(0x20U) 
                                       - (0x1fU & ((IData)(0x12U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x268U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                         | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                            ((IData)(4U) + (((IData)(0x12U) 
                                             + (0x3fffU 
                                                & ((IData)(0x268U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                            >> 5U))] 
                            >> (0x1fU & ((IData)(0x12U) 
                                         + (0x3fffU 
                                            & ((IData)(0x268U) 
                                               * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
        __Vtemp_3[5U] = (((0U == (0x1fU & ((IData)(0x12U) 
                                           + (0x3fffU 
                                              & ((IData)(0x268U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                           ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                   ((IData)(6U) + (
                                                   ((IData)(0x12U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x268U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                                   >> 5U))] 
                                   << ((IData)(0x20U) 
                                       - (0x1fU & ((IData)(0x12U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x268U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                         | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                            ((IData)(5U) + (((IData)(0x12U) 
                                             + (0x3fffU 
                                                & ((IData)(0x268U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                            >> 5U))] 
                            >> (0x1fU & ((IData)(0x12U) 
                                         + (0x3fffU 
                                            & ((IData)(0x268U) 
                                               * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
        __Vtemp_3[6U] = (((0U == (0x1fU & ((IData)(0x12U) 
                                           + (0x3fffU 
                                              & ((IData)(0x268U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                           ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                   ((IData)(7U) + (
                                                   ((IData)(0x12U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x268U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                                   >> 5U))] 
                                   << ((IData)(0x20U) 
                                       - (0x1fU & ((IData)(0x12U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x268U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                         | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                            ((IData)(6U) + (((IData)(0x12U) 
                                             + (0x3fffU 
                                                & ((IData)(0x268U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                            >> 5U))] 
                            >> (0x1fU & ((IData)(0x12U) 
                                         + (0x3fffU 
                                            & ((IData)(0x268U) 
                                               * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
        __Vtemp_3[7U] = (((0U == (0x1fU & ((IData)(0x12U) 
                                           + (0x3fffU 
                                              & ((IData)(0x268U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                           ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                   ((IData)(8U) + (
                                                   ((IData)(0x12U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x268U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                                   >> 5U))] 
                                   << ((IData)(0x20U) 
                                       - (0x1fU & ((IData)(0x12U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x268U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                         | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                            ((IData)(7U) + (((IData)(0x12U) 
                                             + (0x3fffU 
                                                & ((IData)(0x268U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                            >> 5U))] 
                            >> (0x1fU & ((IData)(0x12U) 
                                         + (0x3fffU 
                                            & ((IData)(0x268U) 
                                               * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
        __Vtemp_3[8U] = (((0U == (0x1fU & ((IData)(0x12U) 
                                           + (0x3fffU 
                                              & ((IData)(0x268U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                           ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                   ((IData)(9U) + (
                                                   ((IData)(0x12U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x268U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                                   >> 5U))] 
                                   << ((IData)(0x20U) 
                                       - (0x1fU & ((IData)(0x12U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x268U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                         | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                            ((IData)(8U) + (((IData)(0x12U) 
                                             + (0x3fffU 
                                                & ((IData)(0x268U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                            >> 5U))] 
                            >> (0x1fU & ((IData)(0x12U) 
                                         + (0x3fffU 
                                            & ((IData)(0x268U) 
                                               * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
        __Vtemp_3[9U] = (((0U == (0x1fU & ((IData)(0x12U) 
                                           + (0x3fffU 
                                              & ((IData)(0x268U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                           ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                   ((IData)(0xaU) + 
                                    (((IData)(0x12U) 
                                      + (0x3fffU & 
                                         ((IData)(0x268U) 
                                          * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                     >> 5U))] << ((IData)(0x20U) 
                                                  - 
                                                  (0x1fU 
                                                   & ((IData)(0x12U) 
                                                      + 
                                                      (0x3fffU 
                                                       & ((IData)(0x268U) 
                                                          * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                         | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                            ((IData)(9U) + (((IData)(0x12U) 
                                             + (0x3fffU 
                                                & ((IData)(0x268U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                            >> 5U))] 
                            >> (0x1fU & ((IData)(0x12U) 
                                         + (0x3fffU 
                                            & ((IData)(0x268U) 
                                               * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
        __Vtemp_3[0xaU] = (((0U == (0x1fU & ((IData)(0x12U) 
                                             + (0x3fffU 
                                                & ((IData)(0x268U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                             ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                     ((IData)(0xbU) 
                                      + (((IData)(0x12U) 
                                          + (0x3fffU 
                                             & ((IData)(0x268U) 
                                                * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                         >> 5U))] << 
                                     ((IData)(0x20U) 
                                      - (0x1fU & ((IData)(0x12U) 
                                                  + 
                                                  (0x3fffU 
                                                   & ((IData)(0x268U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                           | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                              ((IData)(0xaU) + (((IData)(0x12U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                                >> 5U))] 
                              >> (0x1fU & ((IData)(0x12U) 
                                           + (0x3fffU 
                                              & ((IData)(0x268U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
        __Vtemp_3[0xbU] = (((0U == (0x1fU & ((IData)(0x12U) 
                                             + (0x3fffU 
                                                & ((IData)(0x268U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                             ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                     ((IData)(0xcU) 
                                      + (((IData)(0x12U) 
                                          + (0x3fffU 
                                             & ((IData)(0x268U) 
                                                * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                         >> 5U))] << 
                                     ((IData)(0x20U) 
                                      - (0x1fU & ((IData)(0x12U) 
                                                  + 
                                                  (0x3fffU 
                                                   & ((IData)(0x268U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                           | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                              ((IData)(0xbU) + (((IData)(0x12U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                                >> 5U))] 
                              >> (0x1fU & ((IData)(0x12U) 
                                           + (0x3fffU 
                                              & ((IData)(0x268U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
        __Vtemp_3[0xcU] = (((0U == (0x1fU & ((IData)(0x12U) 
                                             + (0x3fffU 
                                                & ((IData)(0x268U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                             ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                     ((IData)(0xdU) 
                                      + (((IData)(0x12U) 
                                          + (0x3fffU 
                                             & ((IData)(0x268U) 
                                                * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                         >> 5U))] << 
                                     ((IData)(0x20U) 
                                      - (0x1fU & ((IData)(0x12U) 
                                                  + 
                                                  (0x3fffU 
                                                   & ((IData)(0x268U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                           | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                              ((IData)(0xcU) + (((IData)(0x12U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                                >> 5U))] 
                              >> (0x1fU & ((IData)(0x12U) 
                                           + (0x3fffU 
                                              & ((IData)(0x268U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
        __Vtemp_3[0xdU] = (((0U == (0x1fU & ((IData)(0x12U) 
                                             + (0x3fffU 
                                                & ((IData)(0x268U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                             ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                     ((IData)(0xeU) 
                                      + (((IData)(0x12U) 
                                          + (0x3fffU 
                                             & ((IData)(0x268U) 
                                                * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                         >> 5U))] << 
                                     ((IData)(0x20U) 
                                      - (0x1fU & ((IData)(0x12U) 
                                                  + 
                                                  (0x3fffU 
                                                   & ((IData)(0x268U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                           | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                              ((IData)(0xdU) + (((IData)(0x12U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                                >> 5U))] 
                              >> (0x1fU & ((IData)(0x12U) 
                                           + (0x3fffU 
                                              & ((IData)(0x268U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
        __Vtemp_3[0xeU] = (((0U == (0x1fU & ((IData)(0x12U) 
                                             + (0x3fffU 
                                                & ((IData)(0x268U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                             ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                     ((IData)(0xfU) 
                                      + (((IData)(0x12U) 
                                          + (0x3fffU 
                                             & ((IData)(0x268U) 
                                                * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                         >> 5U))] << 
                                     ((IData)(0x20U) 
                                      - (0x1fU & ((IData)(0x12U) 
                                                  + 
                                                  (0x3fffU 
                                                   & ((IData)(0x268U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                           | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                              ((IData)(0xeU) + (((IData)(0x12U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                                >> 5U))] 
                              >> (0x1fU & ((IData)(0x12U) 
                                           + (0x3fffU 
                                              & ((IData)(0x268U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))));
        __Vtemp_3[0xfU] = (((0U == (0x1fU & ((IData)(0x12U) 
                                             + (0x3fffU 
                                                & ((IData)(0x268U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))
                             ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                     ((IData)(0x10U) 
                                      + (((IData)(0x12U) 
                                          + (0x3fffU 
                                             & ((IData)(0x268U) 
                                                * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                         >> 5U))] << 
                                     ((IData)(0x20U) 
                                      - (0x1fU & ((IData)(0x12U) 
                                                  + 
                                                  (0x3fffU 
                                                   & ((IData)(0x268U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))))))) 
                           | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                              ((IData)(0xfU) + (((IData)(0x12U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                                >> 5U))] 
                              >> (0x1fU & ((IData)(0x12U) 
                                           + (0x3fffU 
                                              & ((IData)(0x268U) 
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
    bufp->fullBit(oldp+95,(((0x267fU >= ((IData)(0x11U) 
                                         + (0x3fffU 
                                            & ((IData)(0x268U) 
                                               * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))) 
                            && (1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                      (((IData)(0x11U) 
                                        + (0x3fffU 
                                           & ((IData)(0x268U) 
                                              * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id)))) 
                                       >> 5U)] >> (0x1fU 
                                                   & ((IData)(0x11U) 
                                                      + 
                                                      (0x3fffU 
                                                       & ((IData)(0x268U) 
                                                          * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id))))))))));
    bufp->fullBit(oldp+96,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_e_valid));
    bufp->fullSData(oldp+97,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__tl_e_sink),12);
    bufp->fullBit(oldp+98,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_pending));
    bufp->fullBit(oldp+99,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_awready));
    bufp->fullSData(oldp+100,(((0x267fU >= ((IData)(0x253U) 
                                            + (0x3fffU 
                                               & ((IData)(0x268U) 
                                                  * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id)))))
                                ? (0xfffU & (((0U == 
                                               (0x1fU 
                                                & ((IData)(0x253U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x268U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id))))))
                                               ? 0U
                                               : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                                  (((IData)(0x25eU) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x268U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id)))) 
                                                   >> 5U)] 
                                                  << 
                                                  ((IData)(0x20U) 
                                                   - 
                                                   (0x1fU 
                                                    & ((IData)(0x253U) 
                                                       + 
                                                       (0x3fffU 
                                                        & ((IData)(0x268U) 
                                                           * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id)))))))) 
                                             | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                                (((IData)(0x253U) 
                                                  + 
                                                  (0x3fffU 
                                                   & ((IData)(0x268U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id)))) 
                                                 >> 5U)] 
                                                >> 
                                                (0x1fU 
                                                 & ((IData)(0x253U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x268U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id))))))))
                                : 0U)),12);
    bufp->fullBit(oldp+101,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_pending));
    bufp->fullBit(oldp+102,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_wready));
    if ((0x267fU >= ((IData)(0x12U) + (0x3fffU & ((IData)(0x268U) 
                                                  * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))) {
        __Vtemp_6[0U] = (((0U == (0x1fU & ((IData)(0x12U) 
                                           + (0x3fffU 
                                              & ((IData)(0x268U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                           ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                   ((IData)(1U) + (
                                                   ((IData)(0x12U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x268U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                                   >> 5U))] 
                                   << ((IData)(0x20U) 
                                       - (0x1fU & ((IData)(0x12U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x268U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                         | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                            (((IData)(0x12U) + (0x3fffU 
                                                & ((IData)(0x268U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                             >> 5U)] >> (0x1fU & ((IData)(0x12U) 
                                                  + 
                                                  (0x3fffU 
                                                   & ((IData)(0x268U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
        __Vtemp_6[1U] = (((0U == (0x1fU & ((IData)(0x12U) 
                                           + (0x3fffU 
                                              & ((IData)(0x268U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                           ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                   ((IData)(2U) + (
                                                   ((IData)(0x12U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x268U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                                   >> 5U))] 
                                   << ((IData)(0x20U) 
                                       - (0x1fU & ((IData)(0x12U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x268U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                         | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                            ((IData)(1U) + (((IData)(0x12U) 
                                             + (0x3fffU 
                                                & ((IData)(0x268U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                            >> 5U))] 
                            >> (0x1fU & ((IData)(0x12U) 
                                         + (0x3fffU 
                                            & ((IData)(0x268U) 
                                               * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
        __Vtemp_6[2U] = (((0U == (0x1fU & ((IData)(0x12U) 
                                           + (0x3fffU 
                                              & ((IData)(0x268U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                           ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                   ((IData)(3U) + (
                                                   ((IData)(0x12U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x268U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                                   >> 5U))] 
                                   << ((IData)(0x20U) 
                                       - (0x1fU & ((IData)(0x12U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x268U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                         | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                            ((IData)(2U) + (((IData)(0x12U) 
                                             + (0x3fffU 
                                                & ((IData)(0x268U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                            >> 5U))] 
                            >> (0x1fU & ((IData)(0x12U) 
                                         + (0x3fffU 
                                            & ((IData)(0x268U) 
                                               * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
        __Vtemp_6[3U] = (((0U == (0x1fU & ((IData)(0x12U) 
                                           + (0x3fffU 
                                              & ((IData)(0x268U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                           ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                   ((IData)(4U) + (
                                                   ((IData)(0x12U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x268U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                                   >> 5U))] 
                                   << ((IData)(0x20U) 
                                       - (0x1fU & ((IData)(0x12U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x268U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                         | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                            ((IData)(3U) + (((IData)(0x12U) 
                                             + (0x3fffU 
                                                & ((IData)(0x268U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                            >> 5U))] 
                            >> (0x1fU & ((IData)(0x12U) 
                                         + (0x3fffU 
                                            & ((IData)(0x268U) 
                                               * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
        __Vtemp_6[4U] = (((0U == (0x1fU & ((IData)(0x12U) 
                                           + (0x3fffU 
                                              & ((IData)(0x268U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                           ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                   ((IData)(5U) + (
                                                   ((IData)(0x12U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x268U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                                   >> 5U))] 
                                   << ((IData)(0x20U) 
                                       - (0x1fU & ((IData)(0x12U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x268U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                         | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                            ((IData)(4U) + (((IData)(0x12U) 
                                             + (0x3fffU 
                                                & ((IData)(0x268U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                            >> 5U))] 
                            >> (0x1fU & ((IData)(0x12U) 
                                         + (0x3fffU 
                                            & ((IData)(0x268U) 
                                               * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
        __Vtemp_6[5U] = (((0U == (0x1fU & ((IData)(0x12U) 
                                           + (0x3fffU 
                                              & ((IData)(0x268U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                           ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                   ((IData)(6U) + (
                                                   ((IData)(0x12U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x268U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                                   >> 5U))] 
                                   << ((IData)(0x20U) 
                                       - (0x1fU & ((IData)(0x12U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x268U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                         | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                            ((IData)(5U) + (((IData)(0x12U) 
                                             + (0x3fffU 
                                                & ((IData)(0x268U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                            >> 5U))] 
                            >> (0x1fU & ((IData)(0x12U) 
                                         + (0x3fffU 
                                            & ((IData)(0x268U) 
                                               * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
        __Vtemp_6[6U] = (((0U == (0x1fU & ((IData)(0x12U) 
                                           + (0x3fffU 
                                              & ((IData)(0x268U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                           ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                   ((IData)(7U) + (
                                                   ((IData)(0x12U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x268U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                                   >> 5U))] 
                                   << ((IData)(0x20U) 
                                       - (0x1fU & ((IData)(0x12U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x268U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                         | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                            ((IData)(6U) + (((IData)(0x12U) 
                                             + (0x3fffU 
                                                & ((IData)(0x268U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                            >> 5U))] 
                            >> (0x1fU & ((IData)(0x12U) 
                                         + (0x3fffU 
                                            & ((IData)(0x268U) 
                                               * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
        __Vtemp_6[7U] = (((0U == (0x1fU & ((IData)(0x12U) 
                                           + (0x3fffU 
                                              & ((IData)(0x268U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                           ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                   ((IData)(8U) + (
                                                   ((IData)(0x12U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x268U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                                   >> 5U))] 
                                   << ((IData)(0x20U) 
                                       - (0x1fU & ((IData)(0x12U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x268U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                         | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                            ((IData)(7U) + (((IData)(0x12U) 
                                             + (0x3fffU 
                                                & ((IData)(0x268U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                            >> 5U))] 
                            >> (0x1fU & ((IData)(0x12U) 
                                         + (0x3fffU 
                                            & ((IData)(0x268U) 
                                               * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
        __Vtemp_6[8U] = (((0U == (0x1fU & ((IData)(0x12U) 
                                           + (0x3fffU 
                                              & ((IData)(0x268U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                           ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                   ((IData)(9U) + (
                                                   ((IData)(0x12U) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x268U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                                   >> 5U))] 
                                   << ((IData)(0x20U) 
                                       - (0x1fU & ((IData)(0x12U) 
                                                   + 
                                                   (0x3fffU 
                                                    & ((IData)(0x268U) 
                                                       * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                         | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                            ((IData)(8U) + (((IData)(0x12U) 
                                             + (0x3fffU 
                                                & ((IData)(0x268U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                            >> 5U))] 
                            >> (0x1fU & ((IData)(0x12U) 
                                         + (0x3fffU 
                                            & ((IData)(0x268U) 
                                               * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
        __Vtemp_6[9U] = (((0U == (0x1fU & ((IData)(0x12U) 
                                           + (0x3fffU 
                                              & ((IData)(0x268U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                           ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                   ((IData)(0xaU) + 
                                    (((IData)(0x12U) 
                                      + (0x3fffU & 
                                         ((IData)(0x268U) 
                                          * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                     >> 5U))] << ((IData)(0x20U) 
                                                  - 
                                                  (0x1fU 
                                                   & ((IData)(0x12U) 
                                                      + 
                                                      (0x3fffU 
                                                       & ((IData)(0x268U) 
                                                          * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                         | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                            ((IData)(9U) + (((IData)(0x12U) 
                                             + (0x3fffU 
                                                & ((IData)(0x268U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                            >> 5U))] 
                            >> (0x1fU & ((IData)(0x12U) 
                                         + (0x3fffU 
                                            & ((IData)(0x268U) 
                                               * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
        __Vtemp_6[0xaU] = (((0U == (0x1fU & ((IData)(0x12U) 
                                             + (0x3fffU 
                                                & ((IData)(0x268U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                             ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                     ((IData)(0xbU) 
                                      + (((IData)(0x12U) 
                                          + (0x3fffU 
                                             & ((IData)(0x268U) 
                                                * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                         >> 5U))] << 
                                     ((IData)(0x20U) 
                                      - (0x1fU & ((IData)(0x12U) 
                                                  + 
                                                  (0x3fffU 
                                                   & ((IData)(0x268U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                           | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                              ((IData)(0xaU) + (((IData)(0x12U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                                >> 5U))] 
                              >> (0x1fU & ((IData)(0x12U) 
                                           + (0x3fffU 
                                              & ((IData)(0x268U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
        __Vtemp_6[0xbU] = (((0U == (0x1fU & ((IData)(0x12U) 
                                             + (0x3fffU 
                                                & ((IData)(0x268U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                             ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                     ((IData)(0xcU) 
                                      + (((IData)(0x12U) 
                                          + (0x3fffU 
                                             & ((IData)(0x268U) 
                                                * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                         >> 5U))] << 
                                     ((IData)(0x20U) 
                                      - (0x1fU & ((IData)(0x12U) 
                                                  + 
                                                  (0x3fffU 
                                                   & ((IData)(0x268U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                           | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                              ((IData)(0xbU) + (((IData)(0x12U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                                >> 5U))] 
                              >> (0x1fU & ((IData)(0x12U) 
                                           + (0x3fffU 
                                              & ((IData)(0x268U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
        __Vtemp_6[0xcU] = (((0U == (0x1fU & ((IData)(0x12U) 
                                             + (0x3fffU 
                                                & ((IData)(0x268U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                             ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                     ((IData)(0xdU) 
                                      + (((IData)(0x12U) 
                                          + (0x3fffU 
                                             & ((IData)(0x268U) 
                                                * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                         >> 5U))] << 
                                     ((IData)(0x20U) 
                                      - (0x1fU & ((IData)(0x12U) 
                                                  + 
                                                  (0x3fffU 
                                                   & ((IData)(0x268U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                           | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                              ((IData)(0xcU) + (((IData)(0x12U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                                >> 5U))] 
                              >> (0x1fU & ((IData)(0x12U) 
                                           + (0x3fffU 
                                              & ((IData)(0x268U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
        __Vtemp_6[0xdU] = (((0U == (0x1fU & ((IData)(0x12U) 
                                             + (0x3fffU 
                                                & ((IData)(0x268U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                             ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                     ((IData)(0xeU) 
                                      + (((IData)(0x12U) 
                                          + (0x3fffU 
                                             & ((IData)(0x268U) 
                                                * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                         >> 5U))] << 
                                     ((IData)(0x20U) 
                                      - (0x1fU & ((IData)(0x12U) 
                                                  + 
                                                  (0x3fffU 
                                                   & ((IData)(0x268U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                           | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                              ((IData)(0xdU) + (((IData)(0x12U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                                >> 5U))] 
                              >> (0x1fU & ((IData)(0x12U) 
                                           + (0x3fffU 
                                              & ((IData)(0x268U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
        __Vtemp_6[0xeU] = (((0U == (0x1fU & ((IData)(0x12U) 
                                             + (0x3fffU 
                                                & ((IData)(0x268U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                             ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                     ((IData)(0xfU) 
                                      + (((IData)(0x12U) 
                                          + (0x3fffU 
                                             & ((IData)(0x268U) 
                                                * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                         >> 5U))] << 
                                     ((IData)(0x20U) 
                                      - (0x1fU & ((IData)(0x12U) 
                                                  + 
                                                  (0x3fffU 
                                                   & ((IData)(0x268U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                           | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                              ((IData)(0xeU) + (((IData)(0x12U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                                >> 5U))] 
                              >> (0x1fU & ((IData)(0x12U) 
                                           + (0x3fffU 
                                              & ((IData)(0x268U) 
                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))));
        __Vtemp_6[0xfU] = (((0U == (0x1fU & ((IData)(0x12U) 
                                             + (0x3fffU 
                                                & ((IData)(0x268U) 
                                                   * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))))
                             ? 0U : (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                     ((IData)(0x10U) 
                                      + (((IData)(0x12U) 
                                          + (0x3fffU 
                                             & ((IData)(0x268U) 
                                                * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                         >> 5U))] << 
                                     ((IData)(0x20U) 
                                      - (0x1fU & ((IData)(0x12U) 
                                                  + 
                                                  (0x3fffU 
                                                   & ((IData)(0x268U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))))))) 
                           | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                              ((IData)(0xfU) + (((IData)(0x12U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                                >> 5U))] 
                              >> (0x1fU & ((IData)(0x12U) 
                                           + (0x3fffU 
                                              & ((IData)(0x268U) 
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
    bufp->fullBit(oldp+119,(((0x267fU >= ((IData)(0x11U) 
                                          + (0x3fffU 
                                             & ((IData)(0x268U) 
                                                * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id))))) 
                             && (1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                       (((IData)(0x11U) 
                                         + (0x3fffU 
                                            & ((IData)(0x268U) 
                                               * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id)))) 
                                        >> 5U)] >> 
                                       (0x1fU & ((IData)(0x11U) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x268U) 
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
    bufp->fullBit(oldp+197,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x13U] 
                                   >> 7U))));
    bufp->fullCData(oldp+198,((0xffU & ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x13U] 
                                         << 1U) | (
                                                   vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x12U] 
                                                   >> 0x1fU)))),8);
    bufp->fullSData(oldp+199,((0xfffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x12U] 
                                         >> 0x13U))),12);
    bufp->fullQData(oldp+200,((0xfffffffffffffULL & 
                               (((QData)((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x12U])) 
                                 << 0x21U) | (((QData)((IData)(
                                                               vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x11U])) 
                                               << 1U) 
                                              | ((QData)((IData)(
                                                                 vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10U])) 
                                                 >> 0x1fU))))),52);
    bufp->fullCData(oldp+202,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10U] 
                                     >> 0x1cU))),3);
    bufp->fullCData(oldp+203,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10U] 
                                     >> 0x19U))),3);
    bufp->fullCData(oldp+204,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10U] 
                                     >> 0x16U))),3);
    bufp->fullCData(oldp+205,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10U] 
                                     >> 0x13U))),3);
    bufp->fullBit(oldp+206,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10U] 
                                   >> 0x12U))));
    __Vtemp_8[0U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[1U] 
                      << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0U] 
                                  >> 0x12U));
    __Vtemp_8[1U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[2U] 
                      << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[1U] 
                                  >> 0x12U));
    __Vtemp_8[2U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[3U] 
                      << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[2U] 
                                  >> 0x12U));
    __Vtemp_8[3U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[4U] 
                      << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[3U] 
                                  >> 0x12U));
    __Vtemp_8[4U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[5U] 
                      << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[4U] 
                                  >> 0x12U));
    __Vtemp_8[5U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[6U] 
                      << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[5U] 
                                  >> 0x12U));
    __Vtemp_8[6U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[7U] 
                      << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[6U] 
                                  >> 0x12U));
    __Vtemp_8[7U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[8U] 
                      << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[7U] 
                                  >> 0x12U));
    __Vtemp_8[8U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[9U] 
                      << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[8U] 
                                  >> 0x12U));
    __Vtemp_8[9U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xaU] 
                      << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[9U] 
                                  >> 0x12U));
    __Vtemp_8[0xaU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbU] 
                        << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xaU] 
                                    >> 0x12U));
    __Vtemp_8[0xbU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xcU] 
                        << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbU] 
                                    >> 0x12U));
    __Vtemp_8[0xcU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xdU] 
                        << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xcU] 
                                    >> 0x12U));
    __Vtemp_8[0xdU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xeU] 
                        << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xdU] 
                                    >> 0x12U));
    __Vtemp_8[0xeU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xfU] 
                        << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xeU] 
                                    >> 0x12U));
    __Vtemp_8[0xfU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10U] 
                        << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xfU] 
                                    >> 0x12U));
    bufp->fullWData(oldp+207,(__Vtemp_8),512);
    bufp->fullBit(oldp+223,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0U] 
                                   >> 0x11U))));
    bufp->fullBit(oldp+224,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0U] 
                                   >> 0x10U))));
    bufp->fullSData(oldp+225,((0xffffU & vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0U])),16);
    bufp->fullBit(oldp+226,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x26U] 
                                   >> 0xfU))));
    bufp->fullCData(oldp+227,((0xffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x26U] 
                                        >> 7U))),8);
    bufp->fullSData(oldp+228,((0xfffU & ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x26U] 
                                          << 5U) | 
                                         (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x25U] 
                                          >> 0x1bU)))),12);
    bufp->fullQData(oldp+229,((0xfffffffffffffULL & 
                               (((QData)((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x25U])) 
                                 << 0x19U) | ((QData)((IData)(
                                                              vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x24U])) 
                                              >> 7U)))),52);
    bufp->fullCData(oldp+231,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x24U] 
                                     >> 4U))),3);
    bufp->fullCData(oldp+232,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x24U] 
                                     >> 1U))),3);
    bufp->fullCData(oldp+233,((7U & ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x24U] 
                                      << 2U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x23U] 
                                                >> 0x1eU)))),3);
    bufp->fullCData(oldp+234,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x23U] 
                                     >> 0x1bU))),3);
    bufp->fullBit(oldp+235,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x23U] 
                                   >> 0x1aU))));
    __Vtemp_9[0U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x14U] 
                      << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x13U] 
                                >> 0x1aU));
    __Vtemp_9[1U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x15U] 
                      << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x14U] 
                                >> 0x1aU));
    __Vtemp_9[2U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x16U] 
                      << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x15U] 
                                >> 0x1aU));
    __Vtemp_9[3U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x17U] 
                      << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x16U] 
                                >> 0x1aU));
    __Vtemp_9[4U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x18U] 
                      << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x17U] 
                                >> 0x1aU));
    __Vtemp_9[5U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x19U] 
                      << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x18U] 
                                >> 0x1aU));
    __Vtemp_9[6U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x1aU] 
                      << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x19U] 
                                >> 0x1aU));
    __Vtemp_9[7U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x1bU] 
                      << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x1aU] 
                                >> 0x1aU));
    __Vtemp_9[8U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x1cU] 
                      << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x1bU] 
                                >> 0x1aU));
    __Vtemp_9[9U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x1dU] 
                      << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x1cU] 
                                >> 0x1aU));
    __Vtemp_9[0xaU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x1eU] 
                        << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x1dU] 
                                  >> 0x1aU));
    __Vtemp_9[0xbU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x1fU] 
                        << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x1eU] 
                                  >> 0x1aU));
    __Vtemp_9[0xcU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x20U] 
                        << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x1fU] 
                                  >> 0x1aU));
    __Vtemp_9[0xdU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x21U] 
                        << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x20U] 
                                  >> 0x1aU));
    __Vtemp_9[0xeU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x22U] 
                        << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x21U] 
                                  >> 0x1aU));
    __Vtemp_9[0xfU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x23U] 
                        << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x22U] 
                                  >> 0x1aU));
    bufp->fullWData(oldp+236,(__Vtemp_9),512);
    bufp->fullBit(oldp+252,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x13U] 
                                   >> 0x19U))));
    bufp->fullBit(oldp+253,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x13U] 
                                   >> 0x18U))));
    bufp->fullSData(oldp+254,((0xffffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x13U] 
                                          >> 8U))),16);
    bufp->fullBit(oldp+255,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x39U] 
                                   >> 0x17U))));
    bufp->fullCData(oldp+256,((0xffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x39U] 
                                        >> 0xfU))),8);
    bufp->fullSData(oldp+257,((0xfffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x39U] 
                                         >> 3U))),12);
    bufp->fullQData(oldp+258,((0xfffffffffffffULL & 
                               (((QData)((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x39U])) 
                                 << 0x31U) | (((QData)((IData)(
                                                               vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x38U])) 
                                               << 0x11U) 
                                              | ((QData)((IData)(
                                                                 vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x37U])) 
                                                 >> 0xfU))))),52);
    bufp->fullCData(oldp+260,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x37U] 
                                     >> 0xcU))),3);
    bufp->fullCData(oldp+261,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x37U] 
                                     >> 9U))),3);
    bufp->fullCData(oldp+262,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x37U] 
                                     >> 6U))),3);
    bufp->fullCData(oldp+263,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x37U] 
                                     >> 3U))),3);
    bufp->fullBit(oldp+264,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x37U] 
                                   >> 2U))));
    __Vtemp_10[0U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x28U] 
                       << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x27U] 
                                    >> 2U));
    __Vtemp_10[1U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x29U] 
                       << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x28U] 
                                    >> 2U));
    __Vtemp_10[2U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x2aU] 
                       << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x29U] 
                                    >> 2U));
    __Vtemp_10[3U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x2bU] 
                       << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x2aU] 
                                    >> 2U));
    __Vtemp_10[4U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x2cU] 
                       << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x2bU] 
                                    >> 2U));
    __Vtemp_10[5U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x2dU] 
                       << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x2cU] 
                                    >> 2U));
    __Vtemp_10[6U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x2eU] 
                       << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x2dU] 
                                    >> 2U));
    __Vtemp_10[7U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x2fU] 
                       << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x2eU] 
                                    >> 2U));
    __Vtemp_10[8U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x30U] 
                       << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x2fU] 
                                    >> 2U));
    __Vtemp_10[9U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x31U] 
                       << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x30U] 
                                    >> 2U));
    __Vtemp_10[0xaU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x32U] 
                         << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x31U] 
                                      >> 2U));
    __Vtemp_10[0xbU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x33U] 
                         << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x32U] 
                                      >> 2U));
    __Vtemp_10[0xcU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x34U] 
                         << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x33U] 
                                      >> 2U));
    __Vtemp_10[0xdU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x35U] 
                         << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x34U] 
                                      >> 2U));
    __Vtemp_10[0xeU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x36U] 
                         << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x35U] 
                                      >> 2U));
    __Vtemp_10[0xfU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x37U] 
                         << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x36U] 
                                      >> 2U));
    bufp->fullWData(oldp+265,(__Vtemp_10),512);
    bufp->fullBit(oldp+281,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x27U] 
                                   >> 1U))));
    bufp->fullBit(oldp+282,((1U & vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x27U])));
    bufp->fullSData(oldp+283,((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x26U] 
                               >> 0x10U)),16);
    bufp->fullBit(oldp+284,((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4cU] 
                             >> 0x1fU)));
    bufp->fullCData(oldp+285,((0xffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4cU] 
                                        >> 0x17U))),8);
    bufp->fullSData(oldp+286,((0xfffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4cU] 
                                         >> 0xbU))),12);
    bufp->fullQData(oldp+287,((0xfffffffffffffULL & 
                               (((QData)((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4cU])) 
                                 << 0x29U) | (((QData)((IData)(
                                                               vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4bU])) 
                                               << 9U) 
                                              | ((QData)((IData)(
                                                                 vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4aU])) 
                                                 >> 0x17U))))),52);
    bufp->fullCData(oldp+289,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4aU] 
                                     >> 0x14U))),3);
    bufp->fullCData(oldp+290,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4aU] 
                                     >> 0x11U))),3);
    bufp->fullCData(oldp+291,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4aU] 
                                     >> 0xeU))),3);
    bufp->fullCData(oldp+292,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4aU] 
                                     >> 0xbU))),3);
    bufp->fullBit(oldp+293,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4aU] 
                                   >> 0xaU))));
    __Vtemp_11[0U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x3bU] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x3aU] 
                                    >> 0xaU));
    __Vtemp_11[1U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x3cU] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x3bU] 
                                    >> 0xaU));
    __Vtemp_11[2U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x3dU] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x3cU] 
                                    >> 0xaU));
    __Vtemp_11[3U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x3eU] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x3dU] 
                                    >> 0xaU));
    __Vtemp_11[4U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x3fU] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x3eU] 
                                    >> 0xaU));
    __Vtemp_11[5U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x40U] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x3fU] 
                                    >> 0xaU));
    __Vtemp_11[6U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x41U] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x40U] 
                                    >> 0xaU));
    __Vtemp_11[7U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x42U] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x41U] 
                                    >> 0xaU));
    __Vtemp_11[8U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x43U] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x42U] 
                                    >> 0xaU));
    __Vtemp_11[9U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x44U] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x43U] 
                                    >> 0xaU));
    __Vtemp_11[0xaU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x45U] 
                         << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x44U] 
                                      >> 0xaU));
    __Vtemp_11[0xbU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x46U] 
                         << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x45U] 
                                      >> 0xaU));
    __Vtemp_11[0xcU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x47U] 
                         << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x46U] 
                                      >> 0xaU));
    __Vtemp_11[0xdU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x48U] 
                         << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x47U] 
                                      >> 0xaU));
    __Vtemp_11[0xeU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x49U] 
                         << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x48U] 
                                      >> 0xaU));
    __Vtemp_11[0xfU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4aU] 
                         << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x49U] 
                                      >> 0xaU));
    bufp->fullWData(oldp+294,(__Vtemp_11),512);
    bufp->fullBit(oldp+310,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x3aU] 
                                   >> 9U))));
    bufp->fullBit(oldp+311,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x3aU] 
                                   >> 8U))));
    bufp->fullSData(oldp+312,((0xffffU & ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x3aU] 
                                           << 8U) | 
                                          (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x39U] 
                                           >> 0x18U)))),16);
    bufp->fullBit(oldp+313,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x60U] 
                                   >> 7U))));
    bufp->fullCData(oldp+314,((0xffU & ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x60U] 
                                         << 1U) | (
                                                   vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5fU] 
                                                   >> 0x1fU)))),8);
    bufp->fullSData(oldp+315,((0xfffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5fU] 
                                         >> 0x13U))),12);
    bufp->fullQData(oldp+316,((0xfffffffffffffULL & 
                               (((QData)((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5fU])) 
                                 << 0x21U) | (((QData)((IData)(
                                                               vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5eU])) 
                                               << 1U) 
                                              | ((QData)((IData)(
                                                                 vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5dU])) 
                                                 >> 0x1fU))))),52);
    bufp->fullCData(oldp+318,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5dU] 
                                     >> 0x1cU))),3);
    bufp->fullCData(oldp+319,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5dU] 
                                     >> 0x19U))),3);
    bufp->fullCData(oldp+320,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5dU] 
                                     >> 0x16U))),3);
    bufp->fullCData(oldp+321,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5dU] 
                                     >> 0x13U))),3);
    bufp->fullBit(oldp+322,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5dU] 
                                   >> 0x12U))));
    __Vtemp_12[0U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4eU] 
                       << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4dU] 
                                   >> 0x12U));
    __Vtemp_12[1U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4fU] 
                       << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4eU] 
                                   >> 0x12U));
    __Vtemp_12[2U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x50U] 
                       << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4fU] 
                                   >> 0x12U));
    __Vtemp_12[3U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x51U] 
                       << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x50U] 
                                   >> 0x12U));
    __Vtemp_12[4U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x52U] 
                       << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x51U] 
                                   >> 0x12U));
    __Vtemp_12[5U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x53U] 
                       << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x52U] 
                                   >> 0x12U));
    __Vtemp_12[6U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x54U] 
                       << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x53U] 
                                   >> 0x12U));
    __Vtemp_12[7U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x55U] 
                       << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x54U] 
                                   >> 0x12U));
    __Vtemp_12[8U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x56U] 
                       << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x55U] 
                                   >> 0x12U));
    __Vtemp_12[9U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x57U] 
                       << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x56U] 
                                   >> 0x12U));
    __Vtemp_12[0xaU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x58U] 
                         << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x57U] 
                                     >> 0x12U));
    __Vtemp_12[0xbU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x59U] 
                         << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x58U] 
                                     >> 0x12U));
    __Vtemp_12[0xcU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5aU] 
                         << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x59U] 
                                     >> 0x12U));
    __Vtemp_12[0xdU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5bU] 
                         << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5aU] 
                                     >> 0x12U));
    __Vtemp_12[0xeU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5cU] 
                         << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5bU] 
                                     >> 0x12U));
    __Vtemp_12[0xfU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5dU] 
                         << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x5cU] 
                                     >> 0x12U));
    bufp->fullWData(oldp+323,(__Vtemp_12),512);
    bufp->fullBit(oldp+339,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4dU] 
                                   >> 0x11U))));
    bufp->fullBit(oldp+340,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4dU] 
                                   >> 0x10U))));
    bufp->fullSData(oldp+341,((0xffffU & vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x4dU])),16);
    bufp->fullBit(oldp+342,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x73U] 
                                   >> 0xfU))));
    bufp->fullCData(oldp+343,((0xffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x73U] 
                                        >> 7U))),8);
    bufp->fullSData(oldp+344,((0xfffU & ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x73U] 
                                          << 5U) | 
                                         (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x72U] 
                                          >> 0x1bU)))),12);
    bufp->fullQData(oldp+345,((0xfffffffffffffULL & 
                               (((QData)((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x72U])) 
                                 << 0x19U) | ((QData)((IData)(
                                                              vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x71U])) 
                                              >> 7U)))),52);
    bufp->fullCData(oldp+347,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x71U] 
                                     >> 4U))),3);
    bufp->fullCData(oldp+348,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x71U] 
                                     >> 1U))),3);
    bufp->fullCData(oldp+349,((7U & ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x71U] 
                                      << 2U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x70U] 
                                                >> 0x1eU)))),3);
    bufp->fullCData(oldp+350,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x70U] 
                                     >> 0x1bU))),3);
    bufp->fullBit(oldp+351,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x70U] 
                                   >> 0x1aU))));
    __Vtemp_13[0U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x61U] 
                       << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x60U] 
                                 >> 0x1aU));
    __Vtemp_13[1U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x62U] 
                       << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x61U] 
                                 >> 0x1aU));
    __Vtemp_13[2U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x63U] 
                       << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x62U] 
                                 >> 0x1aU));
    __Vtemp_13[3U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x64U] 
                       << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x63U] 
                                 >> 0x1aU));
    __Vtemp_13[4U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x65U] 
                       << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x64U] 
                                 >> 0x1aU));
    __Vtemp_13[5U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x66U] 
                       << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x65U] 
                                 >> 0x1aU));
    __Vtemp_13[6U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x67U] 
                       << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x66U] 
                                 >> 0x1aU));
    __Vtemp_13[7U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x68U] 
                       << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x67U] 
                                 >> 0x1aU));
    __Vtemp_13[8U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x69U] 
                       << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x68U] 
                                 >> 0x1aU));
    __Vtemp_13[9U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x6aU] 
                       << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x69U] 
                                 >> 0x1aU));
    __Vtemp_13[0xaU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x6bU] 
                         << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x6aU] 
                                   >> 0x1aU));
    __Vtemp_13[0xbU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x6cU] 
                         << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x6bU] 
                                   >> 0x1aU));
    __Vtemp_13[0xcU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x6dU] 
                         << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x6cU] 
                                   >> 0x1aU));
    __Vtemp_13[0xdU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x6eU] 
                         << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x6dU] 
                                   >> 0x1aU));
    __Vtemp_13[0xeU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x6fU] 
                         << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x6eU] 
                                   >> 0x1aU));
    __Vtemp_13[0xfU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x70U] 
                         << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x6fU] 
                                   >> 0x1aU));
    bufp->fullWData(oldp+352,(__Vtemp_13),512);
    bufp->fullBit(oldp+368,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x60U] 
                                   >> 0x19U))));
    bufp->fullBit(oldp+369,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x60U] 
                                   >> 0x18U))));
    bufp->fullSData(oldp+370,((0xffffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x60U] 
                                          >> 8U))),16);
    bufp->fullBit(oldp+371,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x86U] 
                                   >> 0x17U))));
    bufp->fullCData(oldp+372,((0xffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x86U] 
                                        >> 0xfU))),8);
    bufp->fullSData(oldp+373,((0xfffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x86U] 
                                         >> 3U))),12);
    bufp->fullQData(oldp+374,((0xfffffffffffffULL & 
                               (((QData)((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x86U])) 
                                 << 0x31U) | (((QData)((IData)(
                                                               vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x85U])) 
                                               << 0x11U) 
                                              | ((QData)((IData)(
                                                                 vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x84U])) 
                                                 >> 0xfU))))),52);
    bufp->fullCData(oldp+376,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x84U] 
                                     >> 0xcU))),3);
    bufp->fullCData(oldp+377,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x84U] 
                                     >> 9U))),3);
    bufp->fullCData(oldp+378,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x84U] 
                                     >> 6U))),3);
    bufp->fullCData(oldp+379,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x84U] 
                                     >> 3U))),3);
    bufp->fullBit(oldp+380,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x84U] 
                                   >> 2U))));
    __Vtemp_14[0U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x75U] 
                       << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x74U] 
                                    >> 2U));
    __Vtemp_14[1U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x76U] 
                       << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x75U] 
                                    >> 2U));
    __Vtemp_14[2U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x77U] 
                       << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x76U] 
                                    >> 2U));
    __Vtemp_14[3U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x78U] 
                       << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x77U] 
                                    >> 2U));
    __Vtemp_14[4U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x79U] 
                       << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x78U] 
                                    >> 2U));
    __Vtemp_14[5U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x7aU] 
                       << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x79U] 
                                    >> 2U));
    __Vtemp_14[6U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x7bU] 
                       << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x7aU] 
                                    >> 2U));
    __Vtemp_14[7U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x7cU] 
                       << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x7bU] 
                                    >> 2U));
    __Vtemp_14[8U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x7dU] 
                       << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x7cU] 
                                    >> 2U));
    __Vtemp_14[9U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x7eU] 
                       << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x7dU] 
                                    >> 2U));
    __Vtemp_14[0xaU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x7fU] 
                         << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x7eU] 
                                      >> 2U));
    __Vtemp_14[0xbU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x80U] 
                         << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x7fU] 
                                      >> 2U));
    __Vtemp_14[0xcU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x81U] 
                         << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x80U] 
                                      >> 2U));
    __Vtemp_14[0xdU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x82U] 
                         << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x81U] 
                                      >> 2U));
    __Vtemp_14[0xeU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x83U] 
                         << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x82U] 
                                      >> 2U));
    __Vtemp_14[0xfU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x84U] 
                         << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x83U] 
                                      >> 2U));
    bufp->fullWData(oldp+381,(__Vtemp_14),512);
    bufp->fullBit(oldp+397,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x74U] 
                                   >> 1U))));
    bufp->fullBit(oldp+398,((1U & vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x74U])));
    bufp->fullSData(oldp+399,((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x73U] 
                               >> 0x10U)),16);
    bufp->fullBit(oldp+400,((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x99U] 
                             >> 0x1fU)));
    bufp->fullCData(oldp+401,((0xffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x99U] 
                                        >> 0x17U))),8);
    bufp->fullSData(oldp+402,((0xfffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x99U] 
                                         >> 0xbU))),12);
    bufp->fullQData(oldp+403,((0xfffffffffffffULL & 
                               (((QData)((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x99U])) 
                                 << 0x29U) | (((QData)((IData)(
                                                               vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x98U])) 
                                               << 9U) 
                                              | ((QData)((IData)(
                                                                 vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x97U])) 
                                                 >> 0x17U))))),52);
    bufp->fullCData(oldp+405,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x97U] 
                                     >> 0x14U))),3);
    bufp->fullCData(oldp+406,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x97U] 
                                     >> 0x11U))),3);
    bufp->fullCData(oldp+407,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x97U] 
                                     >> 0xeU))),3);
    bufp->fullCData(oldp+408,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x97U] 
                                     >> 0xbU))),3);
    bufp->fullBit(oldp+409,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x97U] 
                                   >> 0xaU))));
    __Vtemp_15[0U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x88U] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x87U] 
                                    >> 0xaU));
    __Vtemp_15[1U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x89U] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x88U] 
                                    >> 0xaU));
    __Vtemp_15[2U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x8aU] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x89U] 
                                    >> 0xaU));
    __Vtemp_15[3U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x8bU] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x8aU] 
                                    >> 0xaU));
    __Vtemp_15[4U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x8cU] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x8bU] 
                                    >> 0xaU));
    __Vtemp_15[5U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x8dU] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x8cU] 
                                    >> 0xaU));
    __Vtemp_15[6U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x8eU] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x8dU] 
                                    >> 0xaU));
    __Vtemp_15[7U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x8fU] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x8eU] 
                                    >> 0xaU));
    __Vtemp_15[8U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x90U] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x8fU] 
                                    >> 0xaU));
    __Vtemp_15[9U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x91U] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x90U] 
                                    >> 0xaU));
    __Vtemp_15[0xaU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x92U] 
                         << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x91U] 
                                      >> 0xaU));
    __Vtemp_15[0xbU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x93U] 
                         << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x92U] 
                                      >> 0xaU));
    __Vtemp_15[0xcU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x94U] 
                         << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x93U] 
                                      >> 0xaU));
    __Vtemp_15[0xdU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x95U] 
                         << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x94U] 
                                      >> 0xaU));
    __Vtemp_15[0xeU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x96U] 
                         << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x95U] 
                                      >> 0xaU));
    __Vtemp_15[0xfU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x97U] 
                         << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x96U] 
                                      >> 0xaU));
    bufp->fullWData(oldp+410,(__Vtemp_15),512);
    bufp->fullBit(oldp+426,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x87U] 
                                   >> 9U))));
    bufp->fullBit(oldp+427,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x87U] 
                                   >> 8U))));
    bufp->fullSData(oldp+428,((0xffffU & ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x87U] 
                                           << 8U) | 
                                          (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x86U] 
                                           >> 0x18U)))),16);
    bufp->fullBit(oldp+429,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xadU] 
                                   >> 7U))));
    bufp->fullCData(oldp+430,((0xffU & ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xadU] 
                                         << 1U) | (
                                                   vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xacU] 
                                                   >> 0x1fU)))),8);
    bufp->fullSData(oldp+431,((0xfffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xacU] 
                                         >> 0x13U))),12);
    bufp->fullQData(oldp+432,((0xfffffffffffffULL & 
                               (((QData)((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xacU])) 
                                 << 0x21U) | (((QData)((IData)(
                                                               vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xabU])) 
                                               << 1U) 
                                              | ((QData)((IData)(
                                                                 vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xaaU])) 
                                                 >> 0x1fU))))),52);
    bufp->fullCData(oldp+434,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xaaU] 
                                     >> 0x1cU))),3);
    bufp->fullCData(oldp+435,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xaaU] 
                                     >> 0x19U))),3);
    bufp->fullCData(oldp+436,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xaaU] 
                                     >> 0x16U))),3);
    bufp->fullCData(oldp+437,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xaaU] 
                                     >> 0x13U))),3);
    bufp->fullBit(oldp+438,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xaaU] 
                                   >> 0x12U))));
    __Vtemp_16[0U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x9bU] 
                       << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x9aU] 
                                   >> 0x12U));
    __Vtemp_16[1U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x9cU] 
                       << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x9bU] 
                                   >> 0x12U));
    __Vtemp_16[2U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x9dU] 
                       << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x9cU] 
                                   >> 0x12U));
    __Vtemp_16[3U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x9eU] 
                       << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x9dU] 
                                   >> 0x12U));
    __Vtemp_16[4U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x9fU] 
                       << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x9eU] 
                                   >> 0x12U));
    __Vtemp_16[5U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa0U] 
                       << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x9fU] 
                                   >> 0x12U));
    __Vtemp_16[6U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa1U] 
                       << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa0U] 
                                   >> 0x12U));
    __Vtemp_16[7U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa2U] 
                       << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa1U] 
                                   >> 0x12U));
    __Vtemp_16[8U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa3U] 
                       << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa2U] 
                                   >> 0x12U));
    __Vtemp_16[9U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa4U] 
                       << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa3U] 
                                   >> 0x12U));
    __Vtemp_16[0xaU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa5U] 
                         << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa4U] 
                                     >> 0x12U));
    __Vtemp_16[0xbU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa6U] 
                         << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa5U] 
                                     >> 0x12U));
    __Vtemp_16[0xcU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa7U] 
                         << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa6U] 
                                     >> 0x12U));
    __Vtemp_16[0xdU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa8U] 
                         << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa7U] 
                                     >> 0x12U));
    __Vtemp_16[0xeU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa9U] 
                         << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa8U] 
                                     >> 0x12U));
    __Vtemp_16[0xfU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xaaU] 
                         << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xa9U] 
                                     >> 0x12U));
    bufp->fullWData(oldp+439,(__Vtemp_16),512);
    bufp->fullBit(oldp+455,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x9aU] 
                                   >> 0x11U))));
    bufp->fullBit(oldp+456,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x9aU] 
                                   >> 0x10U))));
    bufp->fullSData(oldp+457,((0xffffU & vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x9aU])),16);
    bufp->fullBit(oldp+458,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc0U] 
                                   >> 0xfU))));
    bufp->fullCData(oldp+459,((0xffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc0U] 
                                        >> 7U))),8);
    bufp->fullSData(oldp+460,((0xfffU & ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc0U] 
                                          << 5U) | 
                                         (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbfU] 
                                          >> 0x1bU)))),12);
    bufp->fullQData(oldp+461,((0xfffffffffffffULL & 
                               (((QData)((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbfU])) 
                                 << 0x19U) | ((QData)((IData)(
                                                              vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbeU])) 
                                              >> 7U)))),52);
    bufp->fullCData(oldp+463,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbeU] 
                                     >> 4U))),3);
    bufp->fullCData(oldp+464,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbeU] 
                                     >> 1U))),3);
    bufp->fullCData(oldp+465,((7U & ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbeU] 
                                      << 2U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbdU] 
                                                >> 0x1eU)))),3);
    bufp->fullCData(oldp+466,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbdU] 
                                     >> 0x1bU))),3);
    bufp->fullBit(oldp+467,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbdU] 
                                   >> 0x1aU))));
    __Vtemp_17[0U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xaeU] 
                       << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xadU] 
                                 >> 0x1aU));
    __Vtemp_17[1U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xafU] 
                       << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xaeU] 
                                 >> 0x1aU));
    __Vtemp_17[2U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb0U] 
                       << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xafU] 
                                 >> 0x1aU));
    __Vtemp_17[3U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb1U] 
                       << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb0U] 
                                 >> 0x1aU));
    __Vtemp_17[4U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb2U] 
                       << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb1U] 
                                 >> 0x1aU));
    __Vtemp_17[5U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb3U] 
                       << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb2U] 
                                 >> 0x1aU));
    __Vtemp_17[6U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb4U] 
                       << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb3U] 
                                 >> 0x1aU));
    __Vtemp_17[7U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb5U] 
                       << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb4U] 
                                 >> 0x1aU));
    __Vtemp_17[8U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb6U] 
                       << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb5U] 
                                 >> 0x1aU));
    __Vtemp_17[9U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb7U] 
                       << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb6U] 
                                 >> 0x1aU));
    __Vtemp_17[0xaU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb8U] 
                         << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb7U] 
                                   >> 0x1aU));
    __Vtemp_17[0xbU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb9U] 
                         << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb8U] 
                                   >> 0x1aU));
    __Vtemp_17[0xcU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbaU] 
                         << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xb9U] 
                                   >> 0x1aU));
    __Vtemp_17[0xdU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbbU] 
                         << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbaU] 
                                   >> 0x1aU));
    __Vtemp_17[0xeU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbcU] 
                         << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbbU] 
                                   >> 0x1aU));
    __Vtemp_17[0xfU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbdU] 
                         << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xbcU] 
                                   >> 0x1aU));
    bufp->fullWData(oldp+468,(__Vtemp_17),512);
    bufp->fullBit(oldp+484,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xadU] 
                                   >> 0x19U))));
    bufp->fullBit(oldp+485,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xadU] 
                                   >> 0x18U))));
    bufp->fullSData(oldp+486,((0xffffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xadU] 
                                          >> 8U))),16);
    bufp->fullBit(oldp+487,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd3U] 
                                   >> 0x17U))));
    bufp->fullCData(oldp+488,((0xffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd3U] 
                                        >> 0xfU))),8);
    bufp->fullSData(oldp+489,((0xfffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd3U] 
                                         >> 3U))),12);
    bufp->fullQData(oldp+490,((0xfffffffffffffULL & 
                               (((QData)((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd3U])) 
                                 << 0x31U) | (((QData)((IData)(
                                                               vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd2U])) 
                                               << 0x11U) 
                                              | ((QData)((IData)(
                                                                 vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd1U])) 
                                                 >> 0xfU))))),52);
    bufp->fullCData(oldp+492,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd1U] 
                                     >> 0xcU))),3);
    bufp->fullCData(oldp+493,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd1U] 
                                     >> 9U))),3);
    bufp->fullCData(oldp+494,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd1U] 
                                     >> 6U))),3);
    bufp->fullCData(oldp+495,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd1U] 
                                     >> 3U))),3);
    bufp->fullBit(oldp+496,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd1U] 
                                   >> 2U))));
    __Vtemp_18[0U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc2U] 
                       << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc1U] 
                                    >> 2U));
    __Vtemp_18[1U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc3U] 
                       << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc2U] 
                                    >> 2U));
    __Vtemp_18[2U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc4U] 
                       << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc3U] 
                                    >> 2U));
    __Vtemp_18[3U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc5U] 
                       << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc4U] 
                                    >> 2U));
    __Vtemp_18[4U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc6U] 
                       << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc5U] 
                                    >> 2U));
    __Vtemp_18[5U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc7U] 
                       << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc6U] 
                                    >> 2U));
    __Vtemp_18[6U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc8U] 
                       << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc7U] 
                                    >> 2U));
    __Vtemp_18[7U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc9U] 
                       << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc8U] 
                                    >> 2U));
    __Vtemp_18[8U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xcaU] 
                       << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc9U] 
                                    >> 2U));
    __Vtemp_18[9U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xcbU] 
                       << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xcaU] 
                                    >> 2U));
    __Vtemp_18[0xaU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xccU] 
                         << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xcbU] 
                                      >> 2U));
    __Vtemp_18[0xbU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xcdU] 
                         << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xccU] 
                                      >> 2U));
    __Vtemp_18[0xcU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xceU] 
                         << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xcdU] 
                                      >> 2U));
    __Vtemp_18[0xdU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xcfU] 
                         << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xceU] 
                                      >> 2U));
    __Vtemp_18[0xeU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd0U] 
                         << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xcfU] 
                                      >> 2U));
    __Vtemp_18[0xfU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd1U] 
                         << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd0U] 
                                      >> 2U));
    bufp->fullWData(oldp+497,(__Vtemp_18),512);
    bufp->fullBit(oldp+513,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc1U] 
                                   >> 1U))));
    bufp->fullBit(oldp+514,((1U & vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc1U])));
    bufp->fullSData(oldp+515,((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xc0U] 
                               >> 0x10U)),16);
    bufp->fullBit(oldp+516,((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe6U] 
                             >> 0x1fU)));
    bufp->fullCData(oldp+517,((0xffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe6U] 
                                        >> 0x17U))),8);
    bufp->fullSData(oldp+518,((0xfffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe6U] 
                                         >> 0xbU))),12);
    bufp->fullQData(oldp+519,((0xfffffffffffffULL & 
                               (((QData)((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe6U])) 
                                 << 0x29U) | (((QData)((IData)(
                                                               vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe5U])) 
                                               << 9U) 
                                              | ((QData)((IData)(
                                                                 vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe4U])) 
                                                 >> 0x17U))))),52);
    bufp->fullCData(oldp+521,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe4U] 
                                     >> 0x14U))),3);
    bufp->fullCData(oldp+522,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe4U] 
                                     >> 0x11U))),3);
    bufp->fullCData(oldp+523,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe4U] 
                                     >> 0xeU))),3);
    bufp->fullCData(oldp+524,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe4U] 
                                     >> 0xbU))),3);
    bufp->fullBit(oldp+525,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe4U] 
                                   >> 0xaU))));
    __Vtemp_19[0U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd5U] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd4U] 
                                    >> 0xaU));
    __Vtemp_19[1U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd6U] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd5U] 
                                    >> 0xaU));
    __Vtemp_19[2U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd7U] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd6U] 
                                    >> 0xaU));
    __Vtemp_19[3U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd8U] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd7U] 
                                    >> 0xaU));
    __Vtemp_19[4U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd9U] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd8U] 
                                    >> 0xaU));
    __Vtemp_19[5U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xdaU] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd9U] 
                                    >> 0xaU));
    __Vtemp_19[6U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xdbU] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xdaU] 
                                    >> 0xaU));
    __Vtemp_19[7U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xdcU] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xdbU] 
                                    >> 0xaU));
    __Vtemp_19[8U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xddU] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xdcU] 
                                    >> 0xaU));
    __Vtemp_19[9U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xdeU] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xddU] 
                                    >> 0xaU));
    __Vtemp_19[0xaU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xdfU] 
                         << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xdeU] 
                                      >> 0xaU));
    __Vtemp_19[0xbU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe0U] 
                         << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xdfU] 
                                      >> 0xaU));
    __Vtemp_19[0xcU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe1U] 
                         << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe0U] 
                                      >> 0xaU));
    __Vtemp_19[0xdU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe2U] 
                         << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe1U] 
                                      >> 0xaU));
    __Vtemp_19[0xeU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe3U] 
                         << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe2U] 
                                      >> 0xaU));
    __Vtemp_19[0xfU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe4U] 
                         << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe3U] 
                                      >> 0xaU));
    bufp->fullWData(oldp+526,(__Vtemp_19),512);
    bufp->fullBit(oldp+542,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd4U] 
                                   >> 9U))));
    bufp->fullBit(oldp+543,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd4U] 
                                   >> 8U))));
    bufp->fullSData(oldp+544,((0xffffU & ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd4U] 
                                           << 8U) | 
                                          (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xd3U] 
                                           >> 0x18U)))),16);
    bufp->fullBit(oldp+545,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xfaU] 
                                   >> 7U))));
    bufp->fullCData(oldp+546,((0xffU & ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xfaU] 
                                         << 1U) | (
                                                   vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf9U] 
                                                   >> 0x1fU)))),8);
    bufp->fullSData(oldp+547,((0xfffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf9U] 
                                         >> 0x13U))),12);
    bufp->fullQData(oldp+548,((0xfffffffffffffULL & 
                               (((QData)((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf9U])) 
                                 << 0x21U) | (((QData)((IData)(
                                                               vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf8U])) 
                                               << 1U) 
                                              | ((QData)((IData)(
                                                                 vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf7U])) 
                                                 >> 0x1fU))))),52);
    bufp->fullCData(oldp+550,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf7U] 
                                     >> 0x1cU))),3);
    bufp->fullCData(oldp+551,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf7U] 
                                     >> 0x19U))),3);
    bufp->fullCData(oldp+552,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf7U] 
                                     >> 0x16U))),3);
    bufp->fullCData(oldp+553,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf7U] 
                                     >> 0x13U))),3);
    bufp->fullBit(oldp+554,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf7U] 
                                   >> 0x12U))));
    __Vtemp_20[0U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe8U] 
                       << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe7U] 
                                   >> 0x12U));
    __Vtemp_20[1U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe9U] 
                       << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe8U] 
                                   >> 0x12U));
    __Vtemp_20[2U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xeaU] 
                       << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe9U] 
                                   >> 0x12U));
    __Vtemp_20[3U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xebU] 
                       << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xeaU] 
                                   >> 0x12U));
    __Vtemp_20[4U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xecU] 
                       << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xebU] 
                                   >> 0x12U));
    __Vtemp_20[5U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xedU] 
                       << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xecU] 
                                   >> 0x12U));
    __Vtemp_20[6U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xeeU] 
                       << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xedU] 
                                   >> 0x12U));
    __Vtemp_20[7U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xefU] 
                       << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xeeU] 
                                   >> 0x12U));
    __Vtemp_20[8U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf0U] 
                       << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xefU] 
                                   >> 0x12U));
    __Vtemp_20[9U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf1U] 
                       << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf0U] 
                                   >> 0x12U));
    __Vtemp_20[0xaU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf2U] 
                         << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf1U] 
                                     >> 0x12U));
    __Vtemp_20[0xbU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf3U] 
                         << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf2U] 
                                     >> 0x12U));
    __Vtemp_20[0xcU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf4U] 
                         << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf3U] 
                                     >> 0x12U));
    __Vtemp_20[0xdU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf5U] 
                         << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf4U] 
                                     >> 0x12U));
    __Vtemp_20[0xeU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf6U] 
                         << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf5U] 
                                     >> 0x12U));
    __Vtemp_20[0xfU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf7U] 
                         << 0xeU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xf6U] 
                                     >> 0x12U));
    bufp->fullWData(oldp+555,(__Vtemp_20),512);
    bufp->fullBit(oldp+571,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe7U] 
                                   >> 0x11U))));
    bufp->fullBit(oldp+572,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe7U] 
                                   >> 0x10U))));
    bufp->fullSData(oldp+573,((0xffffU & vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xe7U])),16);
    bufp->fullBit(oldp+574,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10dU] 
                                   >> 0xfU))));
    bufp->fullCData(oldp+575,((0xffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10dU] 
                                        >> 7U))),8);
    bufp->fullSData(oldp+576,((0xfffU & ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10dU] 
                                          << 5U) | 
                                         (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10cU] 
                                          >> 0x1bU)))),12);
    bufp->fullQData(oldp+577,((0xfffffffffffffULL & 
                               (((QData)((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10cU])) 
                                 << 0x19U) | ((QData)((IData)(
                                                              vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10bU])) 
                                              >> 7U)))),52);
    bufp->fullCData(oldp+579,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10bU] 
                                     >> 4U))),3);
    bufp->fullCData(oldp+580,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10bU] 
                                     >> 1U))),3);
    bufp->fullCData(oldp+581,((7U & ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10bU] 
                                      << 2U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10aU] 
                                                >> 0x1eU)))),3);
    bufp->fullCData(oldp+582,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10aU] 
                                     >> 0x1bU))),3);
    bufp->fullBit(oldp+583,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10aU] 
                                   >> 0x1aU))));
    __Vtemp_21[0U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xfbU] 
                       << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xfaU] 
                                 >> 0x1aU));
    __Vtemp_21[1U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xfcU] 
                       << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xfbU] 
                                 >> 0x1aU));
    __Vtemp_21[2U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xfdU] 
                       << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xfcU] 
                                 >> 0x1aU));
    __Vtemp_21[3U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xfeU] 
                       << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xfdU] 
                                 >> 0x1aU));
    __Vtemp_21[4U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xffU] 
                       << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xfeU] 
                                 >> 0x1aU));
    __Vtemp_21[5U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x100U] 
                       << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xffU] 
                                 >> 0x1aU));
    __Vtemp_21[6U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x101U] 
                       << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x100U] 
                                 >> 0x1aU));
    __Vtemp_21[7U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x102U] 
                       << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x101U] 
                                 >> 0x1aU));
    __Vtemp_21[8U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x103U] 
                       << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x102U] 
                                 >> 0x1aU));
    __Vtemp_21[9U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x104U] 
                       << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x103U] 
                                 >> 0x1aU));
    __Vtemp_21[0xaU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x105U] 
                         << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x104U] 
                                   >> 0x1aU));
    __Vtemp_21[0xbU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x106U] 
                         << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x105U] 
                                   >> 0x1aU));
    __Vtemp_21[0xcU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x107U] 
                         << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x106U] 
                                   >> 0x1aU));
    __Vtemp_21[0xdU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x108U] 
                         << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x107U] 
                                   >> 0x1aU));
    __Vtemp_21[0xeU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x109U] 
                         << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x108U] 
                                   >> 0x1aU));
    __Vtemp_21[0xfU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10aU] 
                         << 6U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x109U] 
                                   >> 0x1aU));
    bufp->fullWData(oldp+584,(__Vtemp_21),512);
    bufp->fullBit(oldp+600,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xfaU] 
                                   >> 0x19U))));
    bufp->fullBit(oldp+601,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xfaU] 
                                   >> 0x18U))));
    bufp->fullSData(oldp+602,((0xffffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0xfaU] 
                                          >> 8U))),16);
    bufp->fullBit(oldp+603,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x120U] 
                                   >> 0x17U))));
    bufp->fullCData(oldp+604,((0xffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x120U] 
                                        >> 0xfU))),8);
    bufp->fullSData(oldp+605,((0xfffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x120U] 
                                         >> 3U))),12);
    bufp->fullQData(oldp+606,((0xfffffffffffffULL & 
                               (((QData)((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x120U])) 
                                 << 0x31U) | (((QData)((IData)(
                                                               vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x11fU])) 
                                               << 0x11U) 
                                              | ((QData)((IData)(
                                                                 vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x11eU])) 
                                                 >> 0xfU))))),52);
    bufp->fullCData(oldp+608,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x11eU] 
                                     >> 0xcU))),3);
    bufp->fullCData(oldp+609,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x11eU] 
                                     >> 9U))),3);
    bufp->fullCData(oldp+610,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x11eU] 
                                     >> 6U))),3);
    bufp->fullCData(oldp+611,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x11eU] 
                                     >> 3U))),3);
    bufp->fullBit(oldp+612,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x11eU] 
                                   >> 2U))));
    __Vtemp_22[0U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10fU] 
                       << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10eU] 
                                    >> 2U));
    __Vtemp_22[1U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x110U] 
                       << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10fU] 
                                    >> 2U));
    __Vtemp_22[2U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x111U] 
                       << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x110U] 
                                    >> 2U));
    __Vtemp_22[3U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x112U] 
                       << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x111U] 
                                    >> 2U));
    __Vtemp_22[4U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x113U] 
                       << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x112U] 
                                    >> 2U));
    __Vtemp_22[5U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x114U] 
                       << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x113U] 
                                    >> 2U));
    __Vtemp_22[6U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x115U] 
                       << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x114U] 
                                    >> 2U));
    __Vtemp_22[7U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x116U] 
                       << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x115U] 
                                    >> 2U));
    __Vtemp_22[8U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x117U] 
                       << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x116U] 
                                    >> 2U));
    __Vtemp_22[9U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x118U] 
                       << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x117U] 
                                    >> 2U));
    __Vtemp_22[0xaU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x119U] 
                         << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x118U] 
                                      >> 2U));
    __Vtemp_22[0xbU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x11aU] 
                         << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x119U] 
                                      >> 2U));
    __Vtemp_22[0xcU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x11bU] 
                         << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x11aU] 
                                      >> 2U));
    __Vtemp_22[0xdU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x11cU] 
                         << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x11bU] 
                                      >> 2U));
    __Vtemp_22[0xeU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x11dU] 
                         << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x11cU] 
                                      >> 2U));
    __Vtemp_22[0xfU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x11eU] 
                         << 0x1eU) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x11dU] 
                                      >> 2U));
    bufp->fullWData(oldp+613,(__Vtemp_22),512);
    bufp->fullBit(oldp+629,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10eU] 
                                   >> 1U))));
    bufp->fullBit(oldp+630,((1U & vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10eU])));
    bufp->fullSData(oldp+631,((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x10dU] 
                               >> 0x10U)),16);
    bufp->fullBit(oldp+632,((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x133U] 
                             >> 0x1fU)));
    bufp->fullCData(oldp+633,((0xffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x133U] 
                                        >> 0x17U))),8);
    bufp->fullSData(oldp+634,((0xfffU & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x133U] 
                                         >> 0xbU))),12);
    bufp->fullQData(oldp+635,((0xfffffffffffffULL & 
                               (((QData)((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x133U])) 
                                 << 0x29U) | (((QData)((IData)(
                                                               vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x132U])) 
                                               << 9U) 
                                              | ((QData)((IData)(
                                                                 vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x131U])) 
                                                 >> 0x17U))))),52);
    bufp->fullCData(oldp+637,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x131U] 
                                     >> 0x14U))),3);
    bufp->fullCData(oldp+638,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x131U] 
                                     >> 0x11U))),3);
    bufp->fullCData(oldp+639,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x131U] 
                                     >> 0xeU))),3);
    bufp->fullCData(oldp+640,((7U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x131U] 
                                     >> 0xbU))),3);
    bufp->fullBit(oldp+641,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x131U] 
                                   >> 0xaU))));
    __Vtemp_23[0U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x122U] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x121U] 
                                    >> 0xaU));
    __Vtemp_23[1U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x123U] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x122U] 
                                    >> 0xaU));
    __Vtemp_23[2U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x124U] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x123U] 
                                    >> 0xaU));
    __Vtemp_23[3U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x125U] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x124U] 
                                    >> 0xaU));
    __Vtemp_23[4U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x126U] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x125U] 
                                    >> 0xaU));
    __Vtemp_23[5U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x127U] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x126U] 
                                    >> 0xaU));
    __Vtemp_23[6U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x128U] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x127U] 
                                    >> 0xaU));
    __Vtemp_23[7U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x129U] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x128U] 
                                    >> 0xaU));
    __Vtemp_23[8U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x12aU] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x129U] 
                                    >> 0xaU));
    __Vtemp_23[9U] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x12bU] 
                       << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x12aU] 
                                    >> 0xaU));
    __Vtemp_23[0xaU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x12cU] 
                         << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x12bU] 
                                      >> 0xaU));
    __Vtemp_23[0xbU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x12dU] 
                         << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x12cU] 
                                      >> 0xaU));
    __Vtemp_23[0xcU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x12eU] 
                         << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x12dU] 
                                      >> 0xaU));
    __Vtemp_23[0xdU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x12fU] 
                         << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x12eU] 
                                      >> 0xaU));
    __Vtemp_23[0xeU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x130U] 
                         << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x12fU] 
                                      >> 0xaU));
    __Vtemp_23[0xfU] = ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x131U] 
                         << 0x16U) | (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x130U] 
                                      >> 0xaU));
    bufp->fullWData(oldp+642,(__Vtemp_23),512);
    bufp->fullBit(oldp+658,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x121U] 
                                   >> 9U))));
    bufp->fullBit(oldp+659,((1U & (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x121U] 
                                   >> 8U))));
    bufp->fullSData(oldp+660,((0xffffU & ((vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x121U] 
                                           << 8U) | 
                                          (vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[0x120U] 
                                           >> 0x18U)))),16);
    bufp->fullSData(oldp+661,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__tracker_free),16);
    bufp->fullCData(oldp+662,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__alloc_tracker_id),4);
    bufp->fullCData(oldp+663,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__lookup_tracker_id),4);
    bufp->fullBit(oldp+664,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__tracker_lookup_valid));
    bufp->fullBit(oldp+665,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ch_a_fire));
    bufp->fullCData(oldp+666,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ar_tracker_id),4);
    bufp->fullBit(oldp+667,(((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_arready) 
                             & (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__ar_pending))));
    bufp->fullCData(oldp+668,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id),4);
    bufp->fullBit(oldp+669,(((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_awready) 
                             & (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_pending))));
    bufp->fullCData(oldp+670,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_tracker_id),4);
    bufp->fullBit(oldp+671,(((IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__axi_wready) 
                             & (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__w_pending))));
    bufp->fullCData(oldp+672,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__b_tracker_id),4);
    bufp->fullBit(oldp+673,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__b_tracker_valid));
    bufp->fullCData(oldp+674,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_tracker_id),4);
    bufp->fullBit(oldp+675,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__d_fire));
    bufp->fullBit(oldp+676,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__needs_grant_ack));
    bufp->fullCData(oldp+677,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__e_tracker_id),4);
    bufp->fullBit(oldp+678,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__e_tracker_valid));
    bufp->fullIData(oldp+679,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk1__DOT__i),32);
    bufp->fullIData(oldp+680,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk10__DOT__i),32);
    bufp->fullIData(oldp+681,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk2__DOT__i),32);
    bufp->fullIData(oldp+682,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk3__DOT__i),32);
    bufp->fullIData(oldp+683,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk4__DOT__i),32);
    bufp->fullIData(oldp+684,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk5__DOT__i),32);
    bufp->fullIData(oldp+685,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk6__DOT__i),32);
    bufp->fullIData(oldp+686,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk7__DOT__i),32);
    bufp->fullIData(oldp+687,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk8__DOT__i),32);
    bufp->fullIData(oldp+688,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__unnamedblk9__DOT__i),32);
    bufp->fullQData(oldp+689,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__unnamedblk1__DOT__cache_line),46);
    bufp->fullQData(oldp+691,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__unnamedblk2__DOT__cache_line),46);
    bufp->fullBit(oldp+693,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__clk));
    bufp->fullBit(oldp+694,(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__rstn));
    bufp->fullQData(oldp+695,((0xfffffffffffffULL & 
                               (((0x267fU >= ((IData)(0x21fU) 
                                              + (0x3fffU 
                                                 & ((IData)(0x268U) 
                                                    * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id)))))
                                  ? (((QData)((IData)(
                                                      vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                                      (((IData)(0x252U) 
                                                        + 
                                                        (0x3fffU 
                                                         & ((IData)(0x268U) 
                                                            * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id)))) 
                                                       >> 5U)])) 
                                      << ((0U == (0x1fU 
                                                  & ((IData)(0x21fU) 
                                                     + 
                                                     (0x3fffU 
                                                      & ((IData)(0x268U) 
                                                         * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id))))))
                                           ? 0x20U : 
                                          ((IData)(0x40U) 
                                           - (0x1fU 
                                              & ((IData)(0x21fU) 
                                                 + 
                                                 (0x3fffU 
                                                  & ((IData)(0x268U) 
                                                     * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id)))))))) 
                                     | (((0U == (0x1fU 
                                                 & ((IData)(0x21fU) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x268U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id))))))
                                          ? 0ULL : 
                                         ((QData)((IData)(
                                                          vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                                          (((IData)(0x23eU) 
                                                            + 
                                                            (0x3fffU 
                                                             & ((IData)(0x268U) 
                                                                * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id)))) 
                                                           >> 5U)])) 
                                          << ((IData)(0x20U) 
                                              - (0x1fU 
                                                 & ((IData)(0x21fU) 
                                                    + 
                                                    (0x3fffU 
                                                     & ((IData)(0x268U) 
                                                        * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id)))))))) 
                                        | ((QData)((IData)(
                                                           vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__trackers[
                                                           (((IData)(0x21fU) 
                                                             + 
                                                             (0x3fffU 
                                                              & ((IData)(0x268U) 
                                                                 * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id)))) 
                                                            >> 5U)])) 
                                           >> (0x1fU 
                                               & ((IData)(0x21fU) 
                                                  + 
                                                  (0x3fffU 
                                                   & ((IData)(0x268U) 
                                                      * (IData)(vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__dut__DOT__aw_tracker_id))))))))
                                  : 0ULL) + vlSelf->tb_rv64_cxl_bridge_with_bfm__DOT__base_start_address))),52);
}
