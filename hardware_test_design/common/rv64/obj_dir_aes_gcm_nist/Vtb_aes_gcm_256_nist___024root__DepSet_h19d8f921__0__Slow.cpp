// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_aes_gcm_256_nist.h for the primary calling header

#include "Vtb_aes_gcm_256_nist__pch.h"
#include "Vtb_aes_gcm_256_nist___024root.h"

VL_ATTR_COLD void Vtb_aes_gcm_256_nist___024root___eval_static__TOP(Vtb_aes_gcm_256_nist___024root* vlSelf);

VL_ATTR_COLD void Vtb_aes_gcm_256_nist___024root___eval_static(Vtb_aes_gcm_256_nist___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_aes_gcm_256_nist__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_aes_gcm_256_nist___024root___eval_static\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    Vtb_aes_gcm_256_nist___024root___eval_static__TOP(vlSelf);
}

VL_ATTR_COLD void Vtb_aes_gcm_256_nist___024root___eval_static__TOP(Vtb_aes_gcm_256_nist___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_aes_gcm_256_nist__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_aes_gcm_256_nist___024root___eval_static__TOP\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.tb_aes_gcm_256_nist__DOT__clk = 0U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__rst_n = 0U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__errors = 0U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__data_output_count = 0U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__auth_result_count = 0U;
}

VL_ATTR_COLD void Vtb_aes_gcm_256_nist___024root___eval_initial__TOP(Vtb_aes_gcm_256_nist___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_aes_gcm_256_nist__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_aes_gcm_256_nist___024root___eval_initial__TOP\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0U] = 0x63U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[1U] = 0x7cU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[2U] = 0x77U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[3U] = 0x7bU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[4U] = 0xf2U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[5U] = 0x6bU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[6U] = 0x6fU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[7U] = 0xc5U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[8U] = 0x30U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[9U] = 1U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xaU] = 0x67U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xbU] = 0x2bU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xcU] = 0xfeU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xdU] = 0xd7U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xeU] = 0xabU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xfU] = 0x76U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x10U] = 0xcaU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x11U] = 0x82U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x12U] = 0xc9U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x13U] = 0x7dU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x14U] = 0xfaU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x15U] = 0x59U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x16U] = 0x47U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x17U] = 0xf0U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x18U] = 0xadU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x19U] = 0xd4U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x1aU] = 0xa2U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x1bU] = 0xafU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x1cU] = 0x9cU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x1dU] = 0xa4U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x1eU] = 0x72U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x1fU] = 0xc0U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x20U] = 0xb7U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x21U] = 0xfdU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x22U] = 0x93U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x23U] = 0x26U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x24U] = 0x36U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x25U] = 0x3fU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x26U] = 0xf7U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x27U] = 0xccU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x28U] = 0x34U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x29U] = 0xa5U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x2aU] = 0xe5U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x2bU] = 0xf1U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x2cU] = 0x71U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x2dU] = 0xd8U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x2eU] = 0x31U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x2fU] = 0x15U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x30U] = 4U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x31U] = 0xc7U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x32U] = 0x23U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x33U] = 0xc3U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x34U] = 0x18U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x35U] = 0x96U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x36U] = 5U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x37U] = 0x9aU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x38U] = 7U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x39U] = 0x12U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x3aU] = 0x80U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x3bU] = 0xe2U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x3cU] = 0xebU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x3dU] = 0x27U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x3eU] = 0xb2U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x3fU] = 0x75U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x40U] = 9U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x41U] = 0x83U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x42U] = 0x2cU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x43U] = 0x1aU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x44U] = 0x1bU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x45U] = 0x6eU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x46U] = 0x5aU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x47U] = 0xa0U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x48U] = 0x52U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x49U] = 0x3bU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x4aU] = 0xd6U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x4bU] = 0xb3U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x4cU] = 0x29U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x4dU] = 0xe3U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x4eU] = 0x2fU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x4fU] = 0x84U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x50U] = 0x53U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x51U] = 0xd1U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x52U] = 0U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x53U] = 0xedU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x54U] = 0x20U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x55U] = 0xfcU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x56U] = 0xb1U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x57U] = 0x5bU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x58U] = 0x6aU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x59U] = 0xcbU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x5aU] = 0xbeU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x5bU] = 0x39U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x5cU] = 0x4aU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x5dU] = 0x4cU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x5eU] = 0x58U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x5fU] = 0xcfU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x60U] = 0xd0U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x61U] = 0xefU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x62U] = 0xaaU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x63U] = 0xfbU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x64U] = 0x43U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x65U] = 0x4dU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x66U] = 0x33U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x67U] = 0x85U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x68U] = 0x45U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x69U] = 0xf9U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x6aU] = 2U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x6bU] = 0x7fU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x6cU] = 0x50U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x6dU] = 0x3cU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x6eU] = 0x9fU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x6fU] = 0xa8U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x70U] = 0x51U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x71U] = 0xa3U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x72U] = 0x40U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x73U] = 0x8fU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x74U] = 0x92U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x75U] = 0x9dU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x76U] = 0x38U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x77U] = 0xf5U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x78U] = 0xbcU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x79U] = 0xb6U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x7aU] = 0xdaU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x7bU] = 0x21U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x7cU] = 0x10U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x7dU] = 0xffU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x7eU] = 0xf3U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x7fU] = 0xd2U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x80U] = 0xcdU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x81U] = 0xcU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x82U] = 0x13U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x83U] = 0xecU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x84U] = 0x5fU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x85U] = 0x97U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x86U] = 0x44U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x87U] = 0x17U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x88U] = 0xc4U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x89U] = 0xa7U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x8aU] = 0x7eU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x8bU] = 0x3dU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x8cU] = 0x64U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x8dU] = 0x5dU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x8eU] = 0x19U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x8fU] = 0x73U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x90U] = 0x60U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x91U] = 0x81U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x92U] = 0x4fU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x93U] = 0xdcU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x94U] = 0x22U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x95U] = 0x2aU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x96U] = 0x90U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x97U] = 0x88U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x98U] = 0x46U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x99U] = 0xeeU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x9aU] = 0xb8U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x9bU] = 0x14U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x9cU] = 0xdeU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x9dU] = 0x5eU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x9eU] = 0xbU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0x9fU] = 0xdbU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xa0U] = 0xe0U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xa1U] = 0x32U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xa2U] = 0x3aU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xa3U] = 0xaU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xa4U] = 0x49U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xa5U] = 6U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xa6U] = 0x24U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xa7U] = 0x5cU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xa8U] = 0xc2U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xa9U] = 0xd3U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xaaU] = 0xacU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xabU] = 0x62U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xacU] = 0x91U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xadU] = 0x95U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xaeU] = 0xe4U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xafU] = 0x79U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xb0U] = 0xe7U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xb1U] = 0xc8U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xb2U] = 0x37U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xb3U] = 0x6dU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xb4U] = 0x8dU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xb5U] = 0xd5U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xb6U] = 0x4eU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xb7U] = 0xa9U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xb8U] = 0x6cU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xb9U] = 0x56U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xbaU] = 0xf4U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xbbU] = 0xeaU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xbcU] = 0x65U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xbdU] = 0x7aU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xbeU] = 0xaeU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xbfU] = 8U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xc0U] = 0xbaU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xc1U] = 0x78U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xc2U] = 0x25U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xc3U] = 0x2eU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xc4U] = 0x1cU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xc5U] = 0xa6U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xc6U] = 0xb4U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xc7U] = 0xc6U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xc8U] = 0xe8U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xc9U] = 0xddU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xcaU] = 0x74U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xcbU] = 0x1fU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xccU] = 0x4bU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xcdU] = 0xbdU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xceU] = 0x8bU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xcfU] = 0x8aU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xd0U] = 0x70U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xd1U] = 0x3eU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xd2U] = 0xb5U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xd3U] = 0x66U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xd4U] = 0x48U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xd5U] = 3U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xd6U] = 0xf6U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xd7U] = 0xeU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xd8U] = 0x61U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xd9U] = 0x35U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xdaU] = 0x57U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xdbU] = 0xb9U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xdcU] = 0x86U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xddU] = 0xc1U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xdeU] = 0x1dU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xdfU] = 0x9eU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xe0U] = 0xe1U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xe1U] = 0xf8U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xe2U] = 0x98U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xe3U] = 0x11U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xe4U] = 0x69U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xe5U] = 0xd9U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xe6U] = 0x8eU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xe7U] = 0x94U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xe8U] = 0x9bU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xe9U] = 0x1eU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xeaU] = 0x87U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xebU] = 0xe9U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xecU] = 0xceU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xedU] = 0x55U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xeeU] = 0x28U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xefU] = 0xdfU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xf0U] = 0x8cU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xf1U] = 0xa1U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xf2U] = 0x89U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xf3U] = 0xdU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xf4U] = 0xbfU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xf5U] = 0xe6U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xf6U] = 0x42U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xf7U] = 0x68U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xf8U] = 0x41U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xf9U] = 0x99U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xfaU] = 0x2dU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xfbU] = 0xfU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xfcU] = 0xb0U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xfdU] = 0x54U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xfeU] = 0xbbU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[0xffU] = 0x16U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__rcon[0U] = 1U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__rcon[1U] = 2U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__rcon[2U] = 4U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__rcon[3U] = 8U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__rcon[4U] = 0x10U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__rcon[5U] = 0x20U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__rcon[6U] = 0x40U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__rcon[7U] = 0x80U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__rcon[8U] = 0x1bU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__rcon[9U] = 0x36U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__rcon[0xaU] = 0x6cU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__rcon[0xbU] = 0xd8U;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__rcon[0xcU] = 0xabU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__rcon[0xdU] = 0x4dU;
    vlSelfRef.tb_aes_gcm_256_nist__DOT__dut__DOT__rcon[0xeU] = 0x9aU;
}

VL_ATTR_COLD void Vtb_aes_gcm_256_nist___024root___eval_final(Vtb_aes_gcm_256_nist___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_aes_gcm_256_nist__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_aes_gcm_256_nist___024root___eval_final\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
}

VL_ATTR_COLD void Vtb_aes_gcm_256_nist___024root___eval_settle(Vtb_aes_gcm_256_nist___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_aes_gcm_256_nist__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_aes_gcm_256_nist___024root___eval_settle\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_aes_gcm_256_nist___024root___dump_triggers__act(Vtb_aes_gcm_256_nist___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_aes_gcm_256_nist__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_aes_gcm_256_nist___024root___dump_triggers__act\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1U & (~ vlSelfRef.__VactTriggered.any()))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelfRef.__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 0 is active: @(posedge tb_aes_gcm_256_nist.clk)\n");
    }
    if ((2ULL & vlSelfRef.__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 1 is active: @(posedge tb_aes_gcm_256_nist.clk or negedge tb_aes_gcm_256_nist.rst_n)\n");
    }
    if ((4ULL & vlSelfRef.__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 2 is active: @(negedge tb_aes_gcm_256_nist.clk)\n");
    }
    if ((8ULL & vlSelfRef.__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 3 is active: @([true] __VdlySched.awaitingCurrentTime())\n");
    }
}
#endif  // VL_DEBUG

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_aes_gcm_256_nist___024root___dump_triggers__nba(Vtb_aes_gcm_256_nist___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_aes_gcm_256_nist__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_aes_gcm_256_nist___024root___dump_triggers__nba\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1U & (~ vlSelfRef.__VnbaTriggered.any()))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 0 is active: @(posedge tb_aes_gcm_256_nist.clk)\n");
    }
    if ((2ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 1 is active: @(posedge tb_aes_gcm_256_nist.clk or negedge tb_aes_gcm_256_nist.rst_n)\n");
    }
    if ((4ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 2 is active: @(negedge tb_aes_gcm_256_nist.clk)\n");
    }
    if ((8ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 3 is active: @([true] __VdlySched.awaitingCurrentTime())\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD void Vtb_aes_gcm_256_nist___024root___ctor_var_reset(Vtb_aes_gcm_256_nist___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_aes_gcm_256_nist__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_aes_gcm_256_nist___024root___ctor_var_reset\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelf->tb_aes_gcm_256_nist__DOT__clk = VL_RAND_RESET_I(1);
    vlSelf->tb_aes_gcm_256_nist__DOT__rst_n = VL_RAND_RESET_I(1);
    vlSelf->tb_aes_gcm_256_nist__DOT__start = VL_RAND_RESET_I(1);
    vlSelf->tb_aes_gcm_256_nist__DOT__encrypt = VL_RAND_RESET_I(1);
    vlSelf->tb_aes_gcm_256_nist__DOT__ready = VL_RAND_RESET_I(1);
    vlSelf->tb_aes_gcm_256_nist__DOT__done = VL_RAND_RESET_I(1);
    vlSelf->tb_aes_gcm_256_nist__DOT__auth_fail = VL_RAND_RESET_I(1);
    vlSelf->tb_aes_gcm_256_nist__DOT__auth_valid = VL_RAND_RESET_I(1);
    VL_RAND_RESET_W(256, vlSelf->tb_aes_gcm_256_nist__DOT__key);
    vlSelf->tb_aes_gcm_256_nist__DOT__key_valid = VL_RAND_RESET_I(1);
    VL_RAND_RESET_W(96, vlSelf->tb_aes_gcm_256_nist__DOT__iv);
    VL_RAND_RESET_W(512, vlSelf->tb_aes_gcm_256_nist__DOT__data_in);
    vlSelf->tb_aes_gcm_256_nist__DOT__data_valid = VL_RAND_RESET_I(1);
    vlSelf->tb_aes_gcm_256_nist__DOT__data_last = VL_RAND_RESET_I(1);
    vlSelf->tb_aes_gcm_256_nist__DOT__data_blocks = VL_RAND_RESET_I(3);
    VL_RAND_RESET_W(512, vlSelf->tb_aes_gcm_256_nist__DOT__data_out);
    vlSelf->tb_aes_gcm_256_nist__DOT__data_out_valid = VL_RAND_RESET_I(1);
    VL_RAND_RESET_W(128, vlSelf->tb_aes_gcm_256_nist__DOT__aad);
    vlSelf->tb_aes_gcm_256_nist__DOT__aad_valid = VL_RAND_RESET_I(1);
    vlSelf->tb_aes_gcm_256_nist__DOT__aad_last = VL_RAND_RESET_I(1);
    VL_RAND_RESET_W(128, vlSelf->tb_aes_gcm_256_nist__DOT__tag_out);
    VL_RAND_RESET_W(128, vlSelf->tb_aes_gcm_256_nist__DOT__tag_in);
    vlSelf->tb_aes_gcm_256_nist__DOT__tag_valid = VL_RAND_RESET_I(1);
    vlSelf->tb_aes_gcm_256_nist__DOT__errors = 0;
    vlSelf->tb_aes_gcm_256_nist__DOT__data_output_count = 0;
    vlSelf->tb_aes_gcm_256_nist__DOT__auth_result_count = 0;
    VL_RAND_RESET_W(512, vlSelf->tb_aes_gcm_256_nist__DOT__captured_output);
    VL_RAND_RESET_W(128, vlSelf->tb_aes_gcm_256_nist__DOT__captured_tag);
    vlSelf->tb_aes_gcm_256_nist__DOT__captured_auth_fail = VL_RAND_RESET_I(1);
    for (int __Vi0 = 0; __Vi0 < 256; ++__Vi0) {
        vlSelf->tb_aes_gcm_256_nist__DOT__dut__DOT__sbox[__Vi0] = VL_RAND_RESET_I(8);
    }
    for (int __Vi0 = 0; __Vi0 < 15; ++__Vi0) {
        vlSelf->tb_aes_gcm_256_nist__DOT__dut__DOT__rcon[__Vi0] = VL_RAND_RESET_I(8);
    }
    vlSelf->tb_aes_gcm_256_nist__DOT__dut__DOT__state = VL_RAND_RESET_I(4);
    for (int __Vi0 = 0; __Vi0 < 15; ++__Vi0) {
        VL_RAND_RESET_W(128, vlSelf->tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys[__Vi0]);
    }
    vlSelf->tb_aes_gcm_256_nist__DOT__dut__DOT__key_round = VL_RAND_RESET_I(4);
    vlSelf->tb_aes_gcm_256_nist__DOT__dut__DOT__key_expanded = VL_RAND_RESET_I(1);
    VL_RAND_RESET_W(128, vlSelf->tb_aes_gcm_256_nist__DOT__dut__DOT__counter);
    VL_RAND_RESET_W(128, vlSelf->tb_aes_gcm_256_nist__DOT__dut__DOT__ghash_state);
    VL_RAND_RESET_W(128, vlSelf->tb_aes_gcm_256_nist__DOT__dut__DOT__hash_subkey);
    vlSelf->tb_aes_gcm_256_nist__DOT__dut__DOT__aad_len = VL_RAND_RESET_Q(64);
    vlSelf->tb_aes_gcm_256_nist__DOT__dut__DOT__cipher_len = VL_RAND_RESET_Q(64);
    vlSelf->tb_aes_gcm_256_nist__DOT__dut__DOT__round_cnt = VL_RAND_RESET_I(4);
    vlSelf->tb_aes_gcm_256_nist__DOT__dut__DOT__mode_encrypt = VL_RAND_RESET_I(1);
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        VL_RAND_RESET_W(128, vlSelf->tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state[__Vi0]);
    }
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        VL_RAND_RESET_W(128, vlSelf->tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out[__Vi0]);
    }
    VL_RAND_RESET_W(512, vlSelf->tb_aes_gcm_256_nist__DOT__dut__DOT__data_reg);
    vlSelf->tb_aes_gcm_256_nist__DOT__dut__DOT__is_last_block = VL_RAND_RESET_I(1);
    vlSelf->tb_aes_gcm_256_nist__DOT__dut__DOT__data_blocks_reg = VL_RAND_RESET_I(3);
    vlSelf->tb_aes_gcm_256_nist__DOT__dut__DOT__unnamedblk12__DOT__w0 = VL_RAND_RESET_I(32);
    vlSelf->tb_aes_gcm_256_nist__DOT__dut__DOT__unnamedblk12__DOT__w1 = VL_RAND_RESET_I(32);
    vlSelf->tb_aes_gcm_256_nist__DOT__dut__DOT__unnamedblk12__DOT__w2 = VL_RAND_RESET_I(32);
    vlSelf->tb_aes_gcm_256_nist__DOT__dut__DOT__unnamedblk12__DOT__w3 = VL_RAND_RESET_I(32);
    vlSelf->tb_aes_gcm_256_nist__DOT__dut__DOT__unnamedblk12__DOT__w4 = VL_RAND_RESET_I(32);
    vlSelf->tb_aes_gcm_256_nist__DOT__dut__DOT__unnamedblk12__DOT__w5 = VL_RAND_RESET_I(32);
    vlSelf->tb_aes_gcm_256_nist__DOT__dut__DOT__unnamedblk12__DOT__w6 = VL_RAND_RESET_I(32);
    vlSelf->tb_aes_gcm_256_nist__DOT__dut__DOT__unnamedblk12__DOT__w7 = VL_RAND_RESET_I(32);
    vlSelf->tb_aes_gcm_256_nist__DOT__dut__DOT__unnamedblk12__DOT__new_w0 = VL_RAND_RESET_I(32);
    vlSelf->tb_aes_gcm_256_nist__DOT__dut__DOT__unnamedblk12__DOT__new_w1 = VL_RAND_RESET_I(32);
    vlSelf->tb_aes_gcm_256_nist__DOT__dut__DOT__unnamedblk12__DOT__new_w2 = VL_RAND_RESET_I(32);
    vlSelf->tb_aes_gcm_256_nist__DOT__dut__DOT__unnamedblk12__DOT__new_w3 = VL_RAND_RESET_I(32);
    vlSelf->tb_aes_gcm_256_nist__DOT__dut__DOT__unnamedblk12__DOT__temp_word = VL_RAND_RESET_I(32);
    vlSelf->tb_aes_gcm_256_nist__DOT__dut__DOT__unnamedblk12__DOT__unnamedblk13__DOT__sub_w3 = VL_RAND_RESET_I(32);
    VL_RAND_RESET_W(512, vlSelf->tb_aes_gcm_256_nist__DOT__dut__DOT__unnamedblk18__DOT__keystream);
    VL_RAND_RESET_W(512, vlSelf->tb_aes_gcm_256_nist__DOT__dut__DOT__unnamedblk18__DOT__ciphertext);
    VL_RAND_RESET_W(512, vlSelf->tb_aes_gcm_256_nist__DOT__dut__DOT__unnamedblk21__DOT__keystream);
    VL_RAND_RESET_W(512, vlSelf->tb_aes_gcm_256_nist__DOT__dut__DOT__unnamedblk21__DOT__plaintext);
    VL_RAND_RESET_W(128, vlSelf->tb_aes_gcm_256_nist__DOT__dut__DOT__unnamedblk22__DOT__len_block);
    VL_RAND_RESET_W(128, vlSelf->tb_aes_gcm_256_nist__DOT__dut__DOT____Vlvbound_h28787bdf__0);
    VL_RAND_RESET_W(128, vlSelf->tb_aes_gcm_256_nist__DOT__dut__DOT____Vlvbound_h4bf16d47__0);
    VL_RAND_RESET_W(128, vlSelf->__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys__v0);
    vlSelf->__Vdly__tb_aes_gcm_256_nist__DOT__dut__DOT__key_round = VL_RAND_RESET_I(4);
    vlSelf->__Vdly__tb_aes_gcm_256_nist__DOT__dut__DOT__key_expanded = VL_RAND_RESET_I(1);
    VL_RAND_RESET_W(128, vlSelf->__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys__v1);
    VL_RAND_RESET_W(128, vlSelf->__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys__v2);
    vlSelf->__VdlyDim0__tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys__v2 = VL_RAND_RESET_I(4);
    VL_RAND_RESET_W(128, vlSelf->__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys__v3);
    vlSelf->__VdlyDim0__tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys__v3 = VL_RAND_RESET_I(4);
    vlSelf->__Vdly__tb_aes_gcm_256_nist__DOT__data_out_valid = VL_RAND_RESET_I(1);
    vlSelf->__Vdly__tb_aes_gcm_256_nist__DOT__dut__DOT__state = VL_RAND_RESET_I(4);
    VL_RAND_RESET_W(128, vlSelf->__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v0);
    vlSelf->__Vdly__tb_aes_gcm_256_nist__DOT__dut__DOT__round_cnt = VL_RAND_RESET_I(4);
    VL_RAND_RESET_W(128, vlSelf->__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v0);
    VL_RAND_RESET_W(128, vlSelf->__Vdly__tb_aes_gcm_256_nist__DOT__dut__DOT__ghash_state);
    VL_RAND_RESET_W(128, vlSelf->__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v1);
    VL_RAND_RESET_W(128, vlSelf->__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v2);
    VL_RAND_RESET_W(128, vlSelf->__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v3);
    VL_RAND_RESET_W(128, vlSelf->__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v4);
    VL_RAND_RESET_W(128, vlSelf->__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v5);
    VL_RAND_RESET_W(128, vlSelf->__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v1);
    VL_RAND_RESET_W(128, vlSelf->__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v2);
    VL_RAND_RESET_W(128, vlSelf->__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v3);
    VL_RAND_RESET_W(128, vlSelf->__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v4);
    VL_RAND_RESET_W(128, vlSelf->__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v6);
    VL_RAND_RESET_W(128, vlSelf->__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v7);
    VL_RAND_RESET_W(128, vlSelf->__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v8);
    VL_RAND_RESET_W(128, vlSelf->__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v9);
    VL_RAND_RESET_W(128, vlSelf->__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v5);
    VL_RAND_RESET_W(128, vlSelf->__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v6);
    VL_RAND_RESET_W(128, vlSelf->__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v7);
    VL_RAND_RESET_W(128, vlSelf->__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v8);
    vlSelf->__Vdly__tb_aes_gcm_256_nist__DOT__dut__DOT__cipher_len = VL_RAND_RESET_Q(64);
    VL_RAND_RESET_W(128, vlSelf->__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v10);
    VL_RAND_RESET_W(128, vlSelf->__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v11);
    VL_RAND_RESET_W(128, vlSelf->__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v12);
    VL_RAND_RESET_W(128, vlSelf->__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v13);
    VL_RAND_RESET_W(128, vlSelf->__Vdly__tb_aes_gcm_256_nist__DOT__dut__DOT__counter);
    VL_RAND_RESET_W(128, vlSelf->__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v14);
    VL_RAND_RESET_W(128, vlSelf->__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v15);
    VL_RAND_RESET_W(128, vlSelf->__VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v16);
    vlSelf->__VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys__v0 = 0;
    vlSelf->__VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys__v1 = 0;
    vlSelf->__VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys__v2 = 0;
    vlSelf->__VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys__v3 = 0;
    vlSelf->__VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys__v4 = 0;
    vlSelf->__VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v0 = 0;
    vlSelf->__VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v0 = 0;
    vlSelf->__VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v1 = 0;
    vlSelf->__VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v2 = 0;
    vlSelf->__VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v3 = 0;
    vlSelf->__VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v4 = 0;
    vlSelf->__VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v5 = 0;
    vlSelf->__VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v1 = 0;
    vlSelf->__VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v2 = 0;
    vlSelf->__VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v3 = 0;
    vlSelf->__VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v4 = 0;
    vlSelf->__VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v6 = 0;
    vlSelf->__VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v7 = 0;
    vlSelf->__VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v8 = 0;
    vlSelf->__VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v9 = 0;
    vlSelf->__VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v5 = 0;
    vlSelf->__VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v6 = 0;
    vlSelf->__VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v7 = 0;
    vlSelf->__VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v8 = 0;
    vlSelf->__VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v10 = 0;
    vlSelf->__VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v14 = 0;
    vlSelf->__VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v15 = 0;
    vlSelf->__VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v16 = 0;
    vlSelf->__VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v17 = 0;
    vlSelf->__Vtrigprevexpr___TOP__tb_aes_gcm_256_nist__DOT__clk__0 = VL_RAND_RESET_I(1);
    vlSelf->__Vtrigprevexpr___TOP__tb_aes_gcm_256_nist__DOT__rst_n__0 = VL_RAND_RESET_I(1);
}
