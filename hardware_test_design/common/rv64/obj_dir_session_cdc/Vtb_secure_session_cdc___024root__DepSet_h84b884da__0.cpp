// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_secure_session_cdc.h for the primary calling header

#include "Vtb_secure_session_cdc__pch.h"
#include "Vtb_secure_session_cdc___024root.h"

VlCoroutine Vtb_secure_session_cdc___024root___eval_initial__TOP__Vtiming__0(Vtb_secure_session_cdc___024root* vlSelf);
VlCoroutine Vtb_secure_session_cdc___024root___eval_initial__TOP__Vtiming__1(Vtb_secure_session_cdc___024root* vlSelf);
VlCoroutine Vtb_secure_session_cdc___024root___eval_initial__TOP__Vtiming__2(Vtb_secure_session_cdc___024root* vlSelf);
VlCoroutine Vtb_secure_session_cdc___024root___eval_initial__TOP__Vtiming__3(Vtb_secure_session_cdc___024root* vlSelf);

void Vtb_secure_session_cdc___024root___eval_initial(Vtb_secure_session_cdc___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_secure_session_cdc__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_secure_session_cdc___024root___eval_initial\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    Vtb_secure_session_cdc___024root___eval_initial__TOP__Vtiming__0(vlSelf);
    Vtb_secure_session_cdc___024root___eval_initial__TOP__Vtiming__1(vlSelf);
    Vtb_secure_session_cdc___024root___eval_initial__TOP__Vtiming__2(vlSelf);
    Vtb_secure_session_cdc___024root___eval_initial__TOP__Vtiming__3(vlSelf);
    vlSelfRef.__Vtrigprevexpr___TOP__tb_secure_session_cdc__DOT__dst_clk__0 
        = vlSelfRef.tb_secure_session_cdc__DOT__dst_clk;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_secure_session_cdc__DOT__src_clk__0 
        = vlSelfRef.tb_secure_session_cdc__DOT__src_clk;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_secure_session_cdc__DOT__src_rst_n__0 
        = vlSelfRef.tb_secure_session_cdc__DOT__src_rst_n;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_secure_session_cdc__DOT__dst_rst_n__0 
        = vlSelfRef.tb_secure_session_cdc__DOT__dst_rst_n;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_secure_session_cdc__DOT__session_update_dst__0 
        = vlSelfRef.tb_secure_session_cdc__DOT__session_update_dst;
    vlSelfRef.__Vtrigprevexpr_h16d0f798__0 = (2U == vlSelfRef.tb_secure_session_cdc__DOT__update_count);
    vlSelfRef.__Vtrigprevexpr___TOP__tb_secure_session_cdc__DOT__session_revoke_dst__0 
        = vlSelfRef.tb_secure_session_cdc__DOT__session_revoke_dst;
}

extern const VlWide<8>/*255:0*/ Vtb_secure_session_cdc__ConstPool__CONST_hd188a5c1_0;
extern const VlWide<8>/*255:0*/ Vtb_secure_session_cdc__ConstPool__CONST_hcc9ee17b_0;
extern const VlWide<8>/*255:0*/ Vtb_secure_session_cdc__ConstPool__CONST_h5b979007_0;
extern const VlWide<8>/*255:0*/ Vtb_secure_session_cdc__ConstPool__CONST_h9f34bdd3_0;
extern const VlWide<8>/*255:0*/ Vtb_secure_session_cdc__ConstPool__CONST_hd2d1d95b_0;
extern const VlWide<8>/*255:0*/ Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0;

VL_INLINE_OPT VlCoroutine Vtb_secure_session_cdc___024root___eval_initial__TOP__Vtiming__0(Vtb_secure_session_cdc___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_secure_session_cdc__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_secure_session_cdc___024root___eval_initial__TOP__Vtiming__0\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Init
    std::string __Vtask_tb_secure_session_cdc__DOT__check__0__name;
    CData/*0:0*/ __Vtask_tb_secure_session_cdc__DOT__check__0__condition;
    __Vtask_tb_secure_session_cdc__DOT__check__0__condition = 0;
    std::string __Vtask_tb_secure_session_cdc__DOT__check__1__name;
    CData/*0:0*/ __Vtask_tb_secure_session_cdc__DOT__check__1__condition;
    __Vtask_tb_secure_session_cdc__DOT__check__1__condition = 0;
    std::string __Vtask_tb_secure_session_cdc__DOT__check__3__name;
    CData/*0:0*/ __Vtask_tb_secure_session_cdc__DOT__check__3__condition;
    __Vtask_tb_secure_session_cdc__DOT__check__3__condition = 0;
    std::string __Vtask_tb_secure_session_cdc__DOT__check__4__name;
    CData/*0:0*/ __Vtask_tb_secure_session_cdc__DOT__check__4__condition;
    __Vtask_tb_secure_session_cdc__DOT__check__4__condition = 0;
    std::string __Vtask_tb_secure_session_cdc__DOT__check__5__name;
    CData/*0:0*/ __Vtask_tb_secure_session_cdc__DOT__check__5__condition;
    __Vtask_tb_secure_session_cdc__DOT__check__5__condition = 0;
    std::string __Vtask_tb_secure_session_cdc__DOT__check__6__name;
    CData/*0:0*/ __Vtask_tb_secure_session_cdc__DOT__check__6__condition;
    __Vtask_tb_secure_session_cdc__DOT__check__6__condition = 0;
    std::string __Vtask_tb_secure_session_cdc__DOT__check__7__name;
    CData/*0:0*/ __Vtask_tb_secure_session_cdc__DOT__check__7__condition;
    __Vtask_tb_secure_session_cdc__DOT__check__7__condition = 0;
    std::string __Vtask_tb_secure_session_cdc__DOT__check__8__name;
    CData/*0:0*/ __Vtask_tb_secure_session_cdc__DOT__check__8__condition;
    __Vtask_tb_secure_session_cdc__DOT__check__8__condition = 0;
    std::string __Vtask_tb_secure_session_cdc__DOT__check__9__name;
    CData/*0:0*/ __Vtask_tb_secure_session_cdc__DOT__check__9__condition;
    __Vtask_tb_secure_session_cdc__DOT__check__9__condition = 0;
    std::string __Vtask_tb_secure_session_cdc__DOT__check__10__name;
    CData/*0:0*/ __Vtask_tb_secure_session_cdc__DOT__check__10__condition;
    __Vtask_tb_secure_session_cdc__DOT__check__10__condition = 0;
    std::string __Vtask_tb_secure_session_cdc__DOT__check__11__name;
    CData/*0:0*/ __Vtask_tb_secure_session_cdc__DOT__check__11__condition;
    __Vtask_tb_secure_session_cdc__DOT__check__11__condition = 0;
    IData/*31:0*/ __Vtask_tb_secure_session_cdc__DOT__wait_source_ready__12__timeout;
    __Vtask_tb_secure_session_cdc__DOT__wait_source_ready__12__timeout = 0;
    std::string __Vtask_tb_secure_session_cdc__DOT__check__13__name;
    CData/*0:0*/ __Vtask_tb_secure_session_cdc__DOT__check__13__condition;
    __Vtask_tb_secure_session_cdc__DOT__check__13__condition = 0;
    std::string __Vtask_tb_secure_session_cdc__DOT__check__14__name;
    CData/*0:0*/ __Vtask_tb_secure_session_cdc__DOT__check__14__condition;
    __Vtask_tb_secure_session_cdc__DOT__check__14__condition = 0;
    IData/*31:0*/ __Vtask_tb_secure_session_cdc__DOT__wait_source_ready__16__timeout;
    __Vtask_tb_secure_session_cdc__DOT__wait_source_ready__16__timeout = 0;
    std::string __Vtask_tb_secure_session_cdc__DOT__check__17__name;
    CData/*0:0*/ __Vtask_tb_secure_session_cdc__DOT__check__17__condition;
    __Vtask_tb_secure_session_cdc__DOT__check__17__condition = 0;
    std::string __Vtask_tb_secure_session_cdc__DOT__check__18__name;
    CData/*0:0*/ __Vtask_tb_secure_session_cdc__DOT__check__18__condition;
    __Vtask_tb_secure_session_cdc__DOT__check__18__condition = 0;
    std::string __Vtask_tb_secure_session_cdc__DOT__check__19__name;
    CData/*0:0*/ __Vtask_tb_secure_session_cdc__DOT__check__19__condition;
    __Vtask_tb_secure_session_cdc__DOT__check__19__condition = 0;
    std::string __Vtask_tb_secure_session_cdc__DOT__check__20__name;
    CData/*0:0*/ __Vtask_tb_secure_session_cdc__DOT__check__20__condition;
    __Vtask_tb_secure_session_cdc__DOT__check__20__condition = 0;
    std::string __Vtask_tb_secure_session_cdc__DOT__check__21__name;
    CData/*0:0*/ __Vtask_tb_secure_session_cdc__DOT__check__21__condition;
    __Vtask_tb_secure_session_cdc__DOT__check__21__condition = 0;
    std::string __Vtask_tb_secure_session_cdc__DOT__check__23__name;
    CData/*0:0*/ __Vtask_tb_secure_session_cdc__DOT__check__23__condition;
    __Vtask_tb_secure_session_cdc__DOT__check__23__condition = 0;
    std::string __Vtask_tb_secure_session_cdc__DOT__check__24__name;
    CData/*0:0*/ __Vtask_tb_secure_session_cdc__DOT__check__24__condition;
    __Vtask_tb_secure_session_cdc__DOT__check__24__condition = 0;
    std::string __Vtask_tb_secure_session_cdc__DOT__check__25__name;
    CData/*0:0*/ __Vtask_tb_secure_session_cdc__DOT__check__25__condition;
    __Vtask_tb_secure_session_cdc__DOT__check__25__condition = 0;
    std::string __Vtask_tb_secure_session_cdc__DOT__check__26__name;
    CData/*0:0*/ __Vtask_tb_secure_session_cdc__DOT__check__26__condition;
    __Vtask_tb_secure_session_cdc__DOT__check__26__condition = 0;
    IData/*31:0*/ __Vtask_tb_secure_session_cdc__DOT__wait_source_ready__27__timeout;
    __Vtask_tb_secure_session_cdc__DOT__wait_source_ready__27__timeout = 0;
    std::string __Vtask_tb_secure_session_cdc__DOT__check__28__name;
    CData/*0:0*/ __Vtask_tb_secure_session_cdc__DOT__check__28__condition;
    __Vtask_tb_secure_session_cdc__DOT__check__28__condition = 0;
    std::string __Vtask_tb_secure_session_cdc__DOT__check__29__name;
    CData/*0:0*/ __Vtask_tb_secure_session_cdc__DOT__check__29__condition;
    __Vtask_tb_secure_session_cdc__DOT__check__29__condition = 0;
    // Body
    vlSelfRef.tb_secure_session_cdc__DOT__src_rst_n = 0U;
    vlSelfRef.tb_secure_session_cdc__DOT__dst_rst_n = 0U;
    vlSelfRef.tb_secure_session_cdc__DOT__src_commit = 0U;
    vlSelfRef.tb_secure_session_cdc__DOT__src_revoke = 0U;
    vlSelfRef.tb_secure_session_cdc__DOT__session_id_src = 0x1111222233334444ULL;
    vlSelfRef.tb_secure_session_cdc__DOT__epoch_src = 0x1020304U;
    vlSelfRef.tb_secure_session_cdc__DOT__direction_src = 0U;
    vlSelfRef.tb_secure_session_cdc__DOT__stream_id_src = 0x1234U;
    vlSelfRef.tb_secure_session_cdc__DOT__initial_sequence_src = 9ULL;
    vlSelfRef.tb_secure_session_cdc__DOT__k1_key_src[0U] 
        = Vtb_secure_session_cdc__ConstPool__CONST_hd188a5c1_0[0U];
    vlSelfRef.tb_secure_session_cdc__DOT__k1_key_src[1U] 
        = Vtb_secure_session_cdc__ConstPool__CONST_hd188a5c1_0[1U];
    vlSelfRef.tb_secure_session_cdc__DOT__k1_key_src[2U] 
        = Vtb_secure_session_cdc__ConstPool__CONST_hd188a5c1_0[2U];
    vlSelfRef.tb_secure_session_cdc__DOT__k1_key_src[3U] 
        = Vtb_secure_session_cdc__ConstPool__CONST_hd188a5c1_0[3U];
    vlSelfRef.tb_secure_session_cdc__DOT__k1_key_src[4U] 
        = Vtb_secure_session_cdc__ConstPool__CONST_hd188a5c1_0[4U];
    vlSelfRef.tb_secure_session_cdc__DOT__k1_key_src[5U] 
        = Vtb_secure_session_cdc__ConstPool__CONST_hd188a5c1_0[5U];
    vlSelfRef.tb_secure_session_cdc__DOT__k1_key_src[6U] 
        = Vtb_secure_session_cdc__ConstPool__CONST_hd188a5c1_0[6U];
    vlSelfRef.tb_secure_session_cdc__DOT__k1_key_src[7U] 
        = Vtb_secure_session_cdc__ConstPool__CONST_hd188a5c1_0[7U];
    vlSelfRef.tb_secure_session_cdc__DOT__k2_key_src[0U] 
        = Vtb_secure_session_cdc__ConstPool__CONST_hcc9ee17b_0[0U];
    vlSelfRef.tb_secure_session_cdc__DOT__k2_key_src[1U] 
        = Vtb_secure_session_cdc__ConstPool__CONST_hcc9ee17b_0[1U];
    vlSelfRef.tb_secure_session_cdc__DOT__k2_key_src[2U] 
        = Vtb_secure_session_cdc__ConstPool__CONST_hcc9ee17b_0[2U];
    vlSelfRef.tb_secure_session_cdc__DOT__k2_key_src[3U] 
        = Vtb_secure_session_cdc__ConstPool__CONST_hcc9ee17b_0[3U];
    vlSelfRef.tb_secure_session_cdc__DOT__k2_key_src[4U] 
        = Vtb_secure_session_cdc__ConstPool__CONST_hcc9ee17b_0[4U];
    vlSelfRef.tb_secure_session_cdc__DOT__k2_key_src[5U] 
        = Vtb_secure_session_cdc__ConstPool__CONST_hcc9ee17b_0[5U];
    vlSelfRef.tb_secure_session_cdc__DOT__k2_key_src[6U] 
        = Vtb_secure_session_cdc__ConstPool__CONST_hcc9ee17b_0[6U];
    vlSelfRef.tb_secure_session_cdc__DOT__k2_key_src[7U] 
        = Vtb_secure_session_cdc__ConstPool__CONST_hcc9ee17b_0[7U];
    co_await vlSelfRef.__VtrigSched_h681593ad__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_secure_session_cdc.src_clk)", 
                                                         "tb/tb_secure_session_cdc.sv", 
                                                         82);
    co_await vlSelfRef.__VtrigSched_h681593ad__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_secure_session_cdc.src_clk)", 
                                                         "tb/tb_secure_session_cdc.sv", 
                                                         82);
    co_await vlSelfRef.__VtrigSched_h681593ad__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_secure_session_cdc.src_clk)", 
                                                         "tb/tb_secure_session_cdc.sv", 
                                                         82);
    co_await vlSelfRef.__VtrigSched_h681593ad__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_secure_session_cdc.src_clk)", 
                                                         "tb/tb_secure_session_cdc.sv", 
                                                         82);
    vlSelfRef.tb_secure_session_cdc__DOT__src_rst_n = 1U;
    vlSelfRef.tb_secure_session_cdc__DOT__dst_rst_n = 1U;
    co_await vlSelfRef.__VtrigSched_h681593ad__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_secure_session_cdc.src_clk)", 
                                                         "tb/tb_secure_session_cdc.sv", 
                                                         85);
    co_await vlSelfRef.__VtrigSched_h681593ad__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_secure_session_cdc.src_clk)", 
                                                         "tb/tb_secure_session_cdc.sv", 
                                                         85);
    co_await vlSelfRef.__VtrigSched_h681593ad__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_secure_session_cdc.src_clk)", 
                                                         "tb/tb_secure_session_cdc.sv", 
                                                         85);
    __Vtask_tb_secure_session_cdc__DOT__check__0__condition 
        = vlSelfRef.tb_secure_session_cdc__DOT__src_ready;
    __Vtask_tb_secure_session_cdc__DOT__check__0__name = 
        std::string{"source starts ready"};
    if (__Vtask_tb_secure_session_cdc__DOT__check__0__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_secure_session_cdc__DOT__check__0__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_secure_session_cdc__DOT__check__0__name));
        vlSelfRef.tb_secure_session_cdc__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_secure_session_cdc__DOT__errors);
    }
    __Vtask_tb_secure_session_cdc__DOT__check__1__condition 
        = (1U & (~ (IData)(vlSelfRef.tb_secure_session_cdc__DOT__session_valid_dst)));
    __Vtask_tb_secure_session_cdc__DOT__check__1__name = 
        std::string{"destination starts revoked"};
    if (__Vtask_tb_secure_session_cdc__DOT__check__1__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_secure_session_cdc__DOT__check__1__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_secure_session_cdc__DOT__check__1__name));
        vlSelfRef.tb_secure_session_cdc__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_secure_session_cdc__DOT__errors);
    }
    co_await vlSelfRef.__VtrigSched_h6815936e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_secure_session_cdc.src_clk)", 
                                                         "tb/tb_secure_session_cdc.sv", 
                                                         45);
    while ((1U & (~ (IData)(vlSelfRef.tb_secure_session_cdc__DOT__src_ready)))) {
        co_await vlSelfRef.__VtrigSched_h6815936e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_secure_session_cdc.src_clk)", 
                                                             "tb/tb_secure_session_cdc.sv", 
                                                             46);
    }
    vlSelfRef.tb_secure_session_cdc__DOT__src_commit = 1U;
    co_await vlSelfRef.__VtrigSched_h681593ad__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_secure_session_cdc.src_clk)", 
                                                         "tb/tb_secure_session_cdc.sv", 
                                                         48);
    co_await vlSelfRef.__VtrigSched_h6815936e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_secure_session_cdc.src_clk)", 
                                                         "tb/tb_secure_session_cdc.sv", 
                                                         49);
    vlSelfRef.tb_secure_session_cdc__DOT__src_commit = 0U;
    __Vtask_tb_secure_session_cdc__DOT__check__3__condition 
        = (1U & (~ (IData)(vlSelfRef.tb_secure_session_cdc__DOT__src_ready)));
    __Vtask_tb_secure_session_cdc__DOT__check__3__name = 
        std::string{"commit makes source busy"};
    if (__Vtask_tb_secure_session_cdc__DOT__check__3__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_secure_session_cdc__DOT__check__3__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_secure_session_cdc__DOT__check__3__name));
        vlSelfRef.tb_secure_session_cdc__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_secure_session_cdc__DOT__errors);
    }
    vlSelfRef.tb_secure_session_cdc__DOT__session_id_src = 0xdeadbeefdeadbeefULL;
    vlSelfRef.tb_secure_session_cdc__DOT__epoch_src = 0xffffffffU;
    vlSelfRef.tb_secure_session_cdc__DOT__direction_src = 1U;
    vlSelfRef.tb_secure_session_cdc__DOT__stream_id_src = 0xeeeeU;
    vlSelfRef.tb_secure_session_cdc__DOT__initial_sequence_src = 0xffffffffffffffffULL;
    vlSelfRef.tb_secure_session_cdc__DOT__k1_key_src[0U] 
        = Vtb_secure_session_cdc__ConstPool__CONST_h5b979007_0[0U];
    vlSelfRef.tb_secure_session_cdc__DOT__k1_key_src[1U] 
        = Vtb_secure_session_cdc__ConstPool__CONST_h5b979007_0[1U];
    vlSelfRef.tb_secure_session_cdc__DOT__k1_key_src[2U] 
        = Vtb_secure_session_cdc__ConstPool__CONST_h5b979007_0[2U];
    vlSelfRef.tb_secure_session_cdc__DOT__k1_key_src[3U] 
        = Vtb_secure_session_cdc__ConstPool__CONST_h5b979007_0[3U];
    vlSelfRef.tb_secure_session_cdc__DOT__k1_key_src[4U] 
        = Vtb_secure_session_cdc__ConstPool__CONST_h5b979007_0[4U];
    vlSelfRef.tb_secure_session_cdc__DOT__k1_key_src[5U] 
        = Vtb_secure_session_cdc__ConstPool__CONST_h5b979007_0[5U];
    vlSelfRef.tb_secure_session_cdc__DOT__k1_key_src[6U] 
        = Vtb_secure_session_cdc__ConstPool__CONST_h5b979007_0[6U];
    vlSelfRef.tb_secure_session_cdc__DOT__k1_key_src[7U] 
        = Vtb_secure_session_cdc__ConstPool__CONST_h5b979007_0[7U];
    vlSelfRef.tb_secure_session_cdc__DOT__k2_key_src[0U] 
        = Vtb_secure_session_cdc__ConstPool__CONST_h5b979007_0[0U];
    vlSelfRef.tb_secure_session_cdc__DOT__k2_key_src[1U] 
        = Vtb_secure_session_cdc__ConstPool__CONST_h5b979007_0[1U];
    vlSelfRef.tb_secure_session_cdc__DOT__k2_key_src[2U] 
        = Vtb_secure_session_cdc__ConstPool__CONST_h5b979007_0[2U];
    vlSelfRef.tb_secure_session_cdc__DOT__k2_key_src[3U] 
        = Vtb_secure_session_cdc__ConstPool__CONST_h5b979007_0[3U];
    vlSelfRef.tb_secure_session_cdc__DOT__k2_key_src[4U] 
        = Vtb_secure_session_cdc__ConstPool__CONST_h5b979007_0[4U];
    vlSelfRef.tb_secure_session_cdc__DOT__k2_key_src[5U] 
        = Vtb_secure_session_cdc__ConstPool__CONST_h5b979007_0[5U];
    vlSelfRef.tb_secure_session_cdc__DOT__k2_key_src[6U] 
        = Vtb_secure_session_cdc__ConstPool__CONST_h5b979007_0[6U];
    vlSelfRef.tb_secure_session_cdc__DOT__k2_key_src[7U] 
        = Vtb_secure_session_cdc__ConstPool__CONST_h5b979007_0[7U];
    while ((1U & (~ (IData)(vlSelfRef.tb_secure_session_cdc__DOT__session_update_dst)))) {
        co_await vlSelfRef.__VtrigSched_hbbfbb5cc__0.trigger(1U, 
                                                             nullptr, 
                                                             "@([changed] tb_secure_session_cdc.session_update_dst)", 
                                                             "tb/tb_secure_session_cdc.sv", 
                                                             102);
    }
    co_await vlSelfRef.__VtrigSched_h736c0895__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_secure_session_cdc.dst_clk)", 
                                                         "tb/tb_secure_session_cdc.sv", 
                                                         103);
    __Vtask_tb_secure_session_cdc__DOT__check__4__condition 
        = vlSelfRef.tb_secure_session_cdc__DOT__session_valid_dst;
    __Vtask_tb_secure_session_cdc__DOT__check__4__name = 
        std::string{"commit activates destination session"};
    if (__Vtask_tb_secure_session_cdc__DOT__check__4__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_secure_session_cdc__DOT__check__4__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_secure_session_cdc__DOT__check__4__name));
        vlSelfRef.tb_secure_session_cdc__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_secure_session_cdc__DOT__errors);
    }
    __Vtask_tb_secure_session_cdc__DOT__check__5__condition 
        = (0x1111222233334444ULL == vlSelfRef.tb_secure_session_cdc__DOT__session_id_dst);
    __Vtask_tb_secure_session_cdc__DOT__check__5__name = 
        std::string{"session id snapshot is atomic"};
    if (__Vtask_tb_secure_session_cdc__DOT__check__5__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_secure_session_cdc__DOT__check__5__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_secure_session_cdc__DOT__check__5__name));
        vlSelfRef.tb_secure_session_cdc__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_secure_session_cdc__DOT__errors);
    }
    __Vtask_tb_secure_session_cdc__DOT__check__6__condition 
        = (0x1020304U == vlSelfRef.tb_secure_session_cdc__DOT__epoch_dst);
    __Vtask_tb_secure_session_cdc__DOT__check__6__name = 
        std::string{"epoch snapshot is atomic"};
    if (__Vtask_tb_secure_session_cdc__DOT__check__6__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_secure_session_cdc__DOT__check__6__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_secure_session_cdc__DOT__check__6__name));
        vlSelfRef.tb_secure_session_cdc__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_secure_session_cdc__DOT__errors);
    }
    __Vtask_tb_secure_session_cdc__DOT__check__7__condition 
        = (1U & (~ (IData)(vlSelfRef.tb_secure_session_cdc__DOT__direction_dst)));
    __Vtask_tb_secure_session_cdc__DOT__check__7__name = 
        std::string{"direction snapshot is atomic"};
    if (__Vtask_tb_secure_session_cdc__DOT__check__7__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_secure_session_cdc__DOT__check__7__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_secure_session_cdc__DOT__check__7__name));
        vlSelfRef.tb_secure_session_cdc__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_secure_session_cdc__DOT__errors);
    }
    __Vtask_tb_secure_session_cdc__DOT__check__8__condition 
        = (0x1234U == (IData)(vlSelfRef.tb_secure_session_cdc__DOT__stream_id_dst));
    __Vtask_tb_secure_session_cdc__DOT__check__8__name = 
        std::string{"stream snapshot is atomic"};
    if (__Vtask_tb_secure_session_cdc__DOT__check__8__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_secure_session_cdc__DOT__check__8__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_secure_session_cdc__DOT__check__8__name));
        vlSelfRef.tb_secure_session_cdc__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_secure_session_cdc__DOT__errors);
    }
    __Vtask_tb_secure_session_cdc__DOT__check__9__condition 
        = (9ULL == vlSelfRef.tb_secure_session_cdc__DOT__initial_sequence_dst);
    __Vtask_tb_secure_session_cdc__DOT__check__9__name = 
        std::string{"sequence snapshot is atomic"};
    if (__Vtask_tb_secure_session_cdc__DOT__check__9__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_secure_session_cdc__DOT__check__9__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_secure_session_cdc__DOT__check__9__name));
        vlSelfRef.tb_secure_session_cdc__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_secure_session_cdc__DOT__errors);
    }
    __Vtask_tb_secure_session_cdc__DOT__check__10__condition 
        = (0U == ((((((((Vtb_secure_session_cdc__ConstPool__CONST_hd188a5c1_0[0U] 
                         ^ vlSelfRef.tb_secure_session_cdc__DOT__k1_key_dst[0U]) 
                        | (Vtb_secure_session_cdc__ConstPool__CONST_hd188a5c1_0[1U] 
                           ^ vlSelfRef.tb_secure_session_cdc__DOT__k1_key_dst[1U])) 
                       | (Vtb_secure_session_cdc__ConstPool__CONST_hd188a5c1_0[2U] 
                          ^ vlSelfRef.tb_secure_session_cdc__DOT__k1_key_dst[2U])) 
                      | (Vtb_secure_session_cdc__ConstPool__CONST_hd188a5c1_0[3U] 
                         ^ vlSelfRef.tb_secure_session_cdc__DOT__k1_key_dst[3U])) 
                     | (Vtb_secure_session_cdc__ConstPool__CONST_hd188a5c1_0[4U] 
                        ^ vlSelfRef.tb_secure_session_cdc__DOT__k1_key_dst[4U])) 
                    | (Vtb_secure_session_cdc__ConstPool__CONST_hd188a5c1_0[5U] 
                       ^ vlSelfRef.tb_secure_session_cdc__DOT__k1_key_dst[5U])) 
                   | (Vtb_secure_session_cdc__ConstPool__CONST_hd188a5c1_0[6U] 
                      ^ vlSelfRef.tb_secure_session_cdc__DOT__k1_key_dst[6U])) 
                  | (Vtb_secure_session_cdc__ConstPool__CONST_hd188a5c1_0[7U] 
                     ^ vlSelfRef.tb_secure_session_cdc__DOT__k1_key_dst[7U])));
    __Vtask_tb_secure_session_cdc__DOT__check__10__name = 
        std::string{"K1 snapshot is atomic"};
    if (__Vtask_tb_secure_session_cdc__DOT__check__10__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_secure_session_cdc__DOT__check__10__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_secure_session_cdc__DOT__check__10__name));
        vlSelfRef.tb_secure_session_cdc__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_secure_session_cdc__DOT__errors);
    }
    __Vtask_tb_secure_session_cdc__DOT__check__11__condition 
        = (0U == ((((((((Vtb_secure_session_cdc__ConstPool__CONST_hcc9ee17b_0[0U] 
                         ^ vlSelfRef.tb_secure_session_cdc__DOT__k2_key_dst[0U]) 
                        | (Vtb_secure_session_cdc__ConstPool__CONST_hcc9ee17b_0[1U] 
                           ^ vlSelfRef.tb_secure_session_cdc__DOT__k2_key_dst[1U])) 
                       | (Vtb_secure_session_cdc__ConstPool__CONST_hcc9ee17b_0[2U] 
                          ^ vlSelfRef.tb_secure_session_cdc__DOT__k2_key_dst[2U])) 
                      | (Vtb_secure_session_cdc__ConstPool__CONST_hcc9ee17b_0[3U] 
                         ^ vlSelfRef.tb_secure_session_cdc__DOT__k2_key_dst[3U])) 
                     | (Vtb_secure_session_cdc__ConstPool__CONST_hcc9ee17b_0[4U] 
                        ^ vlSelfRef.tb_secure_session_cdc__DOT__k2_key_dst[4U])) 
                    | (Vtb_secure_session_cdc__ConstPool__CONST_hcc9ee17b_0[5U] 
                       ^ vlSelfRef.tb_secure_session_cdc__DOT__k2_key_dst[5U])) 
                   | (Vtb_secure_session_cdc__ConstPool__CONST_hcc9ee17b_0[6U] 
                      ^ vlSelfRef.tb_secure_session_cdc__DOT__k2_key_dst[6U])) 
                  | (Vtb_secure_session_cdc__ConstPool__CONST_hcc9ee17b_0[7U] 
                     ^ vlSelfRef.tb_secure_session_cdc__DOT__k2_key_dst[7U])));
    __Vtask_tb_secure_session_cdc__DOT__check__11__name = 
        std::string{"K2 snapshot is atomic"};
    if (__Vtask_tb_secure_session_cdc__DOT__check__11__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_secure_session_cdc__DOT__check__11__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_secure_session_cdc__DOT__check__11__name));
        vlSelfRef.tb_secure_session_cdc__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_secure_session_cdc__DOT__errors);
    }
    __Vtask_tb_secure_session_cdc__DOT__wait_source_ready__12__timeout = 0U;
    while (((~ (IData)(vlSelfRef.tb_secure_session_cdc__DOT__src_ready)) 
            & VL_GTS_III(32, 0x1eU, __Vtask_tb_secure_session_cdc__DOT__wait_source_ready__12__timeout))) {
        co_await vlSelfRef.__VtrigSched_h681593ad__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_secure_session_cdc.src_clk)", 
                                                             "tb/tb_secure_session_cdc.sv", 
                                                             65);
        __Vtask_tb_secure_session_cdc__DOT__wait_source_ready__12__timeout 
            = ((IData)(1U) + __Vtask_tb_secure_session_cdc__DOT__wait_source_ready__12__timeout);
    }
    __Vtask_tb_secure_session_cdc__DOT__check__13__condition 
        = VL_GTS_III(32, 0x1eU, __Vtask_tb_secure_session_cdc__DOT__wait_source_ready__12__timeout);
    __Vtask_tb_secure_session_cdc__DOT__check__13__name = 
        std::string{"source handshake completes"};
    if (__Vtask_tb_secure_session_cdc__DOT__check__13__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_secure_session_cdc__DOT__check__13__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_secure_session_cdc__DOT__check__13__name));
        vlSelfRef.tb_secure_session_cdc__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_secure_session_cdc__DOT__errors);
    }
    __Vtask_tb_secure_session_cdc__DOT__check__14__condition 
        = (1U == vlSelfRef.tb_secure_session_cdc__DOT__update_count);
    __Vtask_tb_secure_session_cdc__DOT__check__14__name = 
        std::string{"one commit produces one update pulse"};
    if (__Vtask_tb_secure_session_cdc__DOT__check__14__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_secure_session_cdc__DOT__check__14__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_secure_session_cdc__DOT__check__14__name));
        vlSelfRef.tb_secure_session_cdc__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_secure_session_cdc__DOT__errors);
    }
    vlSelfRef.tb_secure_session_cdc__DOT__session_id_src = 0x5555666677778888ULL;
    vlSelfRef.tb_secure_session_cdc__DOT__epoch_src = 0x5060708U;
    vlSelfRef.tb_secure_session_cdc__DOT__direction_src = 1U;
    vlSelfRef.tb_secure_session_cdc__DOT__stream_id_src = 0xbeefU;
    vlSelfRef.tb_secure_session_cdc__DOT__initial_sequence_src = 0x64ULL;
    vlSelfRef.tb_secure_session_cdc__DOT__k1_key_src[0U] 
        = Vtb_secure_session_cdc__ConstPool__CONST_h9f34bdd3_0[0U];
    vlSelfRef.tb_secure_session_cdc__DOT__k1_key_src[1U] 
        = Vtb_secure_session_cdc__ConstPool__CONST_h9f34bdd3_0[1U];
    vlSelfRef.tb_secure_session_cdc__DOT__k1_key_src[2U] 
        = Vtb_secure_session_cdc__ConstPool__CONST_h9f34bdd3_0[2U];
    vlSelfRef.tb_secure_session_cdc__DOT__k1_key_src[3U] 
        = Vtb_secure_session_cdc__ConstPool__CONST_h9f34bdd3_0[3U];
    vlSelfRef.tb_secure_session_cdc__DOT__k1_key_src[4U] 
        = Vtb_secure_session_cdc__ConstPool__CONST_h9f34bdd3_0[4U];
    vlSelfRef.tb_secure_session_cdc__DOT__k1_key_src[5U] 
        = Vtb_secure_session_cdc__ConstPool__CONST_h9f34bdd3_0[5U];
    vlSelfRef.tb_secure_session_cdc__DOT__k1_key_src[6U] 
        = Vtb_secure_session_cdc__ConstPool__CONST_h9f34bdd3_0[6U];
    vlSelfRef.tb_secure_session_cdc__DOT__k1_key_src[7U] 
        = Vtb_secure_session_cdc__ConstPool__CONST_h9f34bdd3_0[7U];
    vlSelfRef.tb_secure_session_cdc__DOT__k2_key_src[0U] 
        = Vtb_secure_session_cdc__ConstPool__CONST_hd2d1d95b_0[0U];
    vlSelfRef.tb_secure_session_cdc__DOT__k2_key_src[1U] 
        = Vtb_secure_session_cdc__ConstPool__CONST_hd2d1d95b_0[1U];
    vlSelfRef.tb_secure_session_cdc__DOT__k2_key_src[2U] 
        = Vtb_secure_session_cdc__ConstPool__CONST_hd2d1d95b_0[2U];
    vlSelfRef.tb_secure_session_cdc__DOT__k2_key_src[3U] 
        = Vtb_secure_session_cdc__ConstPool__CONST_hd2d1d95b_0[3U];
    vlSelfRef.tb_secure_session_cdc__DOT__k2_key_src[4U] 
        = Vtb_secure_session_cdc__ConstPool__CONST_hd2d1d95b_0[4U];
    vlSelfRef.tb_secure_session_cdc__DOT__k2_key_src[5U] 
        = Vtb_secure_session_cdc__ConstPool__CONST_hd2d1d95b_0[5U];
    vlSelfRef.tb_secure_session_cdc__DOT__k2_key_src[6U] 
        = Vtb_secure_session_cdc__ConstPool__CONST_hd2d1d95b_0[6U];
    vlSelfRef.tb_secure_session_cdc__DOT__k2_key_src[7U] 
        = Vtb_secure_session_cdc__ConstPool__CONST_hd2d1d95b_0[7U];
    co_await vlSelfRef.__VtrigSched_h6815936e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_secure_session_cdc.src_clk)", 
                                                         "tb/tb_secure_session_cdc.sv", 
                                                         45);
    while ((1U & (~ (IData)(vlSelfRef.tb_secure_session_cdc__DOT__src_ready)))) {
        co_await vlSelfRef.__VtrigSched_h6815936e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_secure_session_cdc.src_clk)", 
                                                             "tb/tb_secure_session_cdc.sv", 
                                                             46);
    }
    vlSelfRef.tb_secure_session_cdc__DOT__src_commit = 1U;
    co_await vlSelfRef.__VtrigSched_h681593ad__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_secure_session_cdc.src_clk)", 
                                                         "tb/tb_secure_session_cdc.sv", 
                                                         48);
    co_await vlSelfRef.__VtrigSched_h6815936e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_secure_session_cdc.src_clk)", 
                                                         "tb/tb_secure_session_cdc.sv", 
                                                         49);
    vlSelfRef.tb_secure_session_cdc__DOT__src_commit = 0U;
    while ((2U != vlSelfRef.tb_secure_session_cdc__DOT__update_count)) {
        co_await vlSelfRef.__VtrigSched_h8e772f69__0.trigger(1U, 
                                                             nullptr, 
                                                             "@([changed] (32'sh2 == tb_secure_session_cdc.update_count))", 
                                                             "tb/tb_secure_session_cdc.sv", 
                                                             126);
    }
    __Vtask_tb_secure_session_cdc__DOT__wait_source_ready__16__timeout = 0U;
    while (((~ (IData)(vlSelfRef.tb_secure_session_cdc__DOT__src_ready)) 
            & VL_GTS_III(32, 0x1eU, __Vtask_tb_secure_session_cdc__DOT__wait_source_ready__16__timeout))) {
        co_await vlSelfRef.__VtrigSched_h681593ad__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_secure_session_cdc.src_clk)", 
                                                             "tb/tb_secure_session_cdc.sv", 
                                                             65);
        __Vtask_tb_secure_session_cdc__DOT__wait_source_ready__16__timeout 
            = ((IData)(1U) + __Vtask_tb_secure_session_cdc__DOT__wait_source_ready__16__timeout);
    }
    __Vtask_tb_secure_session_cdc__DOT__check__17__condition 
        = VL_GTS_III(32, 0x1eU, __Vtask_tb_secure_session_cdc__DOT__wait_source_ready__16__timeout);
    __Vtask_tb_secure_session_cdc__DOT__check__17__name = 
        std::string{"source handshake completes"};
    if (__Vtask_tb_secure_session_cdc__DOT__check__17__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_secure_session_cdc__DOT__check__17__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_secure_session_cdc__DOT__check__17__name));
        vlSelfRef.tb_secure_session_cdc__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_secure_session_cdc__DOT__errors);
    }
    __Vtask_tb_secure_session_cdc__DOT__check__18__condition 
        = (0x5555666677778888ULL == vlSelfRef.tb_secure_session_cdc__DOT__session_id_dst);
    __Vtask_tb_secure_session_cdc__DOT__check__18__name = 
        std::string{"rotation replaces session id"};
    if (__Vtask_tb_secure_session_cdc__DOT__check__18__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_secure_session_cdc__DOT__check__18__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_secure_session_cdc__DOT__check__18__name));
        vlSelfRef.tb_secure_session_cdc__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_secure_session_cdc__DOT__errors);
    }
    __Vtask_tb_secure_session_cdc__DOT__check__19__condition 
        = (0x5060708U == vlSelfRef.tb_secure_session_cdc__DOT__epoch_dst);
    __Vtask_tb_secure_session_cdc__DOT__check__19__name = 
        std::string{"rotation replaces epoch"};
    if (__Vtask_tb_secure_session_cdc__DOT__check__19__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_secure_session_cdc__DOT__check__19__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_secure_session_cdc__DOT__check__19__name));
        vlSelfRef.tb_secure_session_cdc__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_secure_session_cdc__DOT__errors);
    }
    __Vtask_tb_secure_session_cdc__DOT__check__20__condition 
        = (0x64ULL == vlSelfRef.tb_secure_session_cdc__DOT__initial_sequence_dst);
    __Vtask_tb_secure_session_cdc__DOT__check__20__name = 
        std::string{"rotation replaces initial sequence"};
    if (__Vtask_tb_secure_session_cdc__DOT__check__20__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_secure_session_cdc__DOT__check__20__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_secure_session_cdc__DOT__check__20__name));
        vlSelfRef.tb_secure_session_cdc__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_secure_session_cdc__DOT__errors);
    }
    __Vtask_tb_secure_session_cdc__DOT__check__21__condition 
        = ((0U == ((((((((Vtb_secure_session_cdc__ConstPool__CONST_h9f34bdd3_0[0U] 
                          ^ vlSelfRef.tb_secure_session_cdc__DOT__k1_key_dst[0U]) 
                         | (Vtb_secure_session_cdc__ConstPool__CONST_h9f34bdd3_0[1U] 
                            ^ vlSelfRef.tb_secure_session_cdc__DOT__k1_key_dst[1U])) 
                        | (Vtb_secure_session_cdc__ConstPool__CONST_h9f34bdd3_0[2U] 
                           ^ vlSelfRef.tb_secure_session_cdc__DOT__k1_key_dst[2U])) 
                       | (Vtb_secure_session_cdc__ConstPool__CONST_h9f34bdd3_0[3U] 
                          ^ vlSelfRef.tb_secure_session_cdc__DOT__k1_key_dst[3U])) 
                      | (Vtb_secure_session_cdc__ConstPool__CONST_h9f34bdd3_0[4U] 
                         ^ vlSelfRef.tb_secure_session_cdc__DOT__k1_key_dst[4U])) 
                     | (Vtb_secure_session_cdc__ConstPool__CONST_h9f34bdd3_0[5U] 
                        ^ vlSelfRef.tb_secure_session_cdc__DOT__k1_key_dst[5U])) 
                    | (Vtb_secure_session_cdc__ConstPool__CONST_h9f34bdd3_0[6U] 
                       ^ vlSelfRef.tb_secure_session_cdc__DOT__k1_key_dst[6U])) 
                   | (Vtb_secure_session_cdc__ConstPool__CONST_h9f34bdd3_0[7U] 
                      ^ vlSelfRef.tb_secure_session_cdc__DOT__k1_key_dst[7U]))) 
           & (0U == ((((((((Vtb_secure_session_cdc__ConstPool__CONST_hd2d1d95b_0[0U] 
                            ^ vlSelfRef.tb_secure_session_cdc__DOT__k2_key_dst[0U]) 
                           | (Vtb_secure_session_cdc__ConstPool__CONST_hd2d1d95b_0[1U] 
                              ^ vlSelfRef.tb_secure_session_cdc__DOT__k2_key_dst[1U])) 
                          | (Vtb_secure_session_cdc__ConstPool__CONST_hd2d1d95b_0[2U] 
                             ^ vlSelfRef.tb_secure_session_cdc__DOT__k2_key_dst[2U])) 
                         | (Vtb_secure_session_cdc__ConstPool__CONST_hd2d1d95b_0[3U] 
                            ^ vlSelfRef.tb_secure_session_cdc__DOT__k2_key_dst[3U])) 
                        | (Vtb_secure_session_cdc__ConstPool__CONST_hd2d1d95b_0[4U] 
                           ^ vlSelfRef.tb_secure_session_cdc__DOT__k2_key_dst[4U])) 
                       | (Vtb_secure_session_cdc__ConstPool__CONST_hd2d1d95b_0[5U] 
                          ^ vlSelfRef.tb_secure_session_cdc__DOT__k2_key_dst[5U])) 
                      | (Vtb_secure_session_cdc__ConstPool__CONST_hd2d1d95b_0[6U] 
                         ^ vlSelfRef.tb_secure_session_cdc__DOT__k2_key_dst[6U])) 
                     | (Vtb_secure_session_cdc__ConstPool__CONST_hd2d1d95b_0[7U] 
                        ^ vlSelfRef.tb_secure_session_cdc__DOT__k2_key_dst[7U]))));
    __Vtask_tb_secure_session_cdc__DOT__check__21__name = 
        std::string{"rotation replaces both keys"};
    if (__Vtask_tb_secure_session_cdc__DOT__check__21__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_secure_session_cdc__DOT__check__21__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_secure_session_cdc__DOT__check__21__name));
        vlSelfRef.tb_secure_session_cdc__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_secure_session_cdc__DOT__errors);
    }
    co_await vlSelfRef.__VtrigSched_h6815936e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_secure_session_cdc.src_clk)", 
                                                         "tb/tb_secure_session_cdc.sv", 
                                                         54);
    while ((1U & (~ (IData)(vlSelfRef.tb_secure_session_cdc__DOT__src_ready)))) {
        co_await vlSelfRef.__VtrigSched_h6815936e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_secure_session_cdc.src_clk)", 
                                                             "tb/tb_secure_session_cdc.sv", 
                                                             55);
    }
    vlSelfRef.tb_secure_session_cdc__DOT__src_revoke = 1U;
    co_await vlSelfRef.__VtrigSched_h681593ad__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_secure_session_cdc.src_clk)", 
                                                         "tb/tb_secure_session_cdc.sv", 
                                                         57);
    co_await vlSelfRef.__VtrigSched_h6815936e__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_secure_session_cdc.src_clk)", 
                                                         "tb/tb_secure_session_cdc.sv", 
                                                         58);
    vlSelfRef.tb_secure_session_cdc__DOT__src_revoke = 0U;
    while ((1U & (~ (IData)(vlSelfRef.tb_secure_session_cdc__DOT__session_revoke_dst)))) {
        co_await vlSelfRef.__VtrigSched_hc9c2990b__0.trigger(1U, 
                                                             nullptr, 
                                                             "@([changed] tb_secure_session_cdc.session_revoke_dst)", 
                                                             "tb/tb_secure_session_cdc.sv", 
                                                             134);
    }
    co_await vlSelfRef.__VtrigSched_h736c0895__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_secure_session_cdc.dst_clk)", 
                                                         "tb/tb_secure_session_cdc.sv", 
                                                         135);
    __Vtask_tb_secure_session_cdc__DOT__check__23__condition 
        = (1U & (~ (IData)(vlSelfRef.tb_secure_session_cdc__DOT__session_valid_dst)));
    __Vtask_tb_secure_session_cdc__DOT__check__23__name = 
        std::string{"revoke invalidates destination session"};
    if (__Vtask_tb_secure_session_cdc__DOT__check__23__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_secure_session_cdc__DOT__check__23__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_secure_session_cdc__DOT__check__23__name));
        vlSelfRef.tb_secure_session_cdc__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_secure_session_cdc__DOT__errors);
    }
    __Vtask_tb_secure_session_cdc__DOT__check__24__condition 
        = (0U == ((((((((Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[0U] 
                         ^ vlSelfRef.tb_secure_session_cdc__DOT__k1_key_dst[0U]) 
                        | (Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[1U] 
                           ^ vlSelfRef.tb_secure_session_cdc__DOT__k1_key_dst[1U])) 
                       | (Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[2U] 
                          ^ vlSelfRef.tb_secure_session_cdc__DOT__k1_key_dst[2U])) 
                      | (Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[3U] 
                         ^ vlSelfRef.tb_secure_session_cdc__DOT__k1_key_dst[3U])) 
                     | (Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[4U] 
                        ^ vlSelfRef.tb_secure_session_cdc__DOT__k1_key_dst[4U])) 
                    | (Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[5U] 
                       ^ vlSelfRef.tb_secure_session_cdc__DOT__k1_key_dst[5U])) 
                   | (Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[6U] 
                      ^ vlSelfRef.tb_secure_session_cdc__DOT__k1_key_dst[6U])) 
                  | (Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[7U] 
                     ^ vlSelfRef.tb_secure_session_cdc__DOT__k1_key_dst[7U])));
    __Vtask_tb_secure_session_cdc__DOT__check__24__name = 
        std::string{"revoke zeroizes K1"};
    if (__Vtask_tb_secure_session_cdc__DOT__check__24__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_secure_session_cdc__DOT__check__24__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_secure_session_cdc__DOT__check__24__name));
        vlSelfRef.tb_secure_session_cdc__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_secure_session_cdc__DOT__errors);
    }
    __Vtask_tb_secure_session_cdc__DOT__check__25__condition 
        = (0U == ((((((((Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[0U] 
                         ^ vlSelfRef.tb_secure_session_cdc__DOT__k2_key_dst[0U]) 
                        | (Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[1U] 
                           ^ vlSelfRef.tb_secure_session_cdc__DOT__k2_key_dst[1U])) 
                       | (Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[2U] 
                          ^ vlSelfRef.tb_secure_session_cdc__DOT__k2_key_dst[2U])) 
                      | (Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[3U] 
                         ^ vlSelfRef.tb_secure_session_cdc__DOT__k2_key_dst[3U])) 
                     | (Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[4U] 
                        ^ vlSelfRef.tb_secure_session_cdc__DOT__k2_key_dst[4U])) 
                    | (Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[5U] 
                       ^ vlSelfRef.tb_secure_session_cdc__DOT__k2_key_dst[5U])) 
                   | (Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[6U] 
                      ^ vlSelfRef.tb_secure_session_cdc__DOT__k2_key_dst[6U])) 
                  | (Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[7U] 
                     ^ vlSelfRef.tb_secure_session_cdc__DOT__k2_key_dst[7U])));
    __Vtask_tb_secure_session_cdc__DOT__check__25__name = 
        std::string{"revoke zeroizes K2"};
    if (__Vtask_tb_secure_session_cdc__DOT__check__25__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_secure_session_cdc__DOT__check__25__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_secure_session_cdc__DOT__check__25__name));
        vlSelfRef.tb_secure_session_cdc__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_secure_session_cdc__DOT__errors);
    }
    __Vtask_tb_secure_session_cdc__DOT__check__26__condition 
        = (((((0ULL == vlSelfRef.tb_secure_session_cdc__DOT__session_id_dst) 
              & (0U == vlSelfRef.tb_secure_session_cdc__DOT__epoch_dst)) 
             & (~ (IData)(vlSelfRef.tb_secure_session_cdc__DOT__direction_dst))) 
            & (0U == (IData)(vlSelfRef.tb_secure_session_cdc__DOT__stream_id_dst))) 
           & (0ULL == vlSelfRef.tb_secure_session_cdc__DOT__initial_sequence_dst));
    __Vtask_tb_secure_session_cdc__DOT__check__26__name = 
        std::string{"revoke zeroizes metadata"};
    if (__Vtask_tb_secure_session_cdc__DOT__check__26__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_secure_session_cdc__DOT__check__26__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_secure_session_cdc__DOT__check__26__name));
        vlSelfRef.tb_secure_session_cdc__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_secure_session_cdc__DOT__errors);
    }
    __Vtask_tb_secure_session_cdc__DOT__wait_source_ready__27__timeout = 0U;
    while (((~ (IData)(vlSelfRef.tb_secure_session_cdc__DOT__src_ready)) 
            & VL_GTS_III(32, 0x1eU, __Vtask_tb_secure_session_cdc__DOT__wait_source_ready__27__timeout))) {
        co_await vlSelfRef.__VtrigSched_h681593ad__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_secure_session_cdc.src_clk)", 
                                                             "tb/tb_secure_session_cdc.sv", 
                                                             65);
        __Vtask_tb_secure_session_cdc__DOT__wait_source_ready__27__timeout 
            = ((IData)(1U) + __Vtask_tb_secure_session_cdc__DOT__wait_source_ready__27__timeout);
    }
    __Vtask_tb_secure_session_cdc__DOT__check__28__condition 
        = VL_GTS_III(32, 0x1eU, __Vtask_tb_secure_session_cdc__DOT__wait_source_ready__27__timeout);
    __Vtask_tb_secure_session_cdc__DOT__check__28__name = 
        std::string{"source handshake completes"};
    if (__Vtask_tb_secure_session_cdc__DOT__check__28__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_secure_session_cdc__DOT__check__28__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_secure_session_cdc__DOT__check__28__name));
        vlSelfRef.tb_secure_session_cdc__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_secure_session_cdc__DOT__errors);
    }
    __Vtask_tb_secure_session_cdc__DOT__check__29__condition 
        = (1U == vlSelfRef.tb_secure_session_cdc__DOT__revoke_count);
    __Vtask_tb_secure_session_cdc__DOT__check__29__name = 
        std::string{"one revoke produces one revoke pulse"};
    if (__Vtask_tb_secure_session_cdc__DOT__check__29__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_secure_session_cdc__DOT__check__29__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_secure_session_cdc__DOT__check__29__name));
        vlSelfRef.tb_secure_session_cdc__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_secure_session_cdc__DOT__errors);
    }
    if ((0U == vlSelfRef.tb_secure_session_cdc__DOT__errors)) {
        VL_WRITEF_NX("ALL secure_session_cdc TESTS PASSED\n",0);
    } else {
        VL_WRITEF_NX("%0d secure_session_cdc TESTS FAILED\n",0,
                     32,vlSelfRef.tb_secure_session_cdc__DOT__errors);
    }
    VL_FINISH_MT("tb/tb_secure_session_cdc.sv", 146, "");
}

VL_INLINE_OPT VlCoroutine Vtb_secure_session_cdc___024root___eval_initial__TOP__Vtiming__1(Vtb_secure_session_cdc___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_secure_session_cdc__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_secure_session_cdc___024root___eval_initial__TOP__Vtiming__1\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    co_await vlSelfRef.__VdlySched.delay(0x1312d00ULL, 
                                         nullptr, "tb/tb_secure_session_cdc.sv", 
                                         149);
    VL_WRITEF_NX("TIMEOUT\n",0);
    VL_FINISH_MT("tb/tb_secure_session_cdc.sv", 149, "");
}

VL_INLINE_OPT VlCoroutine Vtb_secure_session_cdc___024root___eval_initial__TOP__Vtiming__2(Vtb_secure_session_cdc___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_secure_session_cdc__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_secure_session_cdc___024root___eval_initial__TOP__Vtiming__2\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    while (1U) {
        co_await vlSelfRef.__VdlySched.delay(0xbb8ULL, 
                                             nullptr, 
                                             "tb/tb_secure_session_cdc.sv", 
                                             7);
        vlSelfRef.tb_secure_session_cdc__DOT__dst_clk 
            = (1U & (~ (IData)(vlSelfRef.tb_secure_session_cdc__DOT__dst_clk)));
    }
}

VL_INLINE_OPT VlCoroutine Vtb_secure_session_cdc___024root___eval_initial__TOP__Vtiming__3(Vtb_secure_session_cdc___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_secure_session_cdc__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_secure_session_cdc___024root___eval_initial__TOP__Vtiming__3\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    while (1U) {
        co_await vlSelfRef.__VdlySched.delay(0x1388ULL, 
                                             nullptr, 
                                             "tb/tb_secure_session_cdc.sv", 
                                             6);
        vlSelfRef.tb_secure_session_cdc__DOT__src_clk 
            = (1U & (~ (IData)(vlSelfRef.tb_secure_session_cdc__DOT__src_clk)));
    }
}

void Vtb_secure_session_cdc___024root___eval_act(Vtb_secure_session_cdc___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_secure_session_cdc__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_secure_session_cdc___024root___eval_act\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
}

void Vtb_secure_session_cdc___024root___nba_sequent__TOP__0(Vtb_secure_session_cdc___024root* vlSelf);
void Vtb_secure_session_cdc___024root___nba_sequent__TOP__2(Vtb_secure_session_cdc___024root* vlSelf);
void Vtb_secure_session_cdc___024root___nba_sequent__TOP__3(Vtb_secure_session_cdc___024root* vlSelf);
void Vtb_secure_session_cdc___024root___nba_sequent__TOP__4(Vtb_secure_session_cdc___024root* vlSelf);

void Vtb_secure_session_cdc___024root___eval_nba(Vtb_secure_session_cdc___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_secure_session_cdc__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_secure_session_cdc___024root___eval_nba\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((2ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        Vtb_secure_session_cdc___024root___nba_sequent__TOP__0(vlSelf);
    }
    if ((1ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        Vtb_secure_session_cdc___024root___nba_sequent__TOP__2(vlSelf);
    }
    if ((4ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        Vtb_secure_session_cdc___024root___nba_sequent__TOP__3(vlSelf);
    }
    if ((2ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        Vtb_secure_session_cdc___024root___nba_sequent__TOP__4(vlSelf);
    }
}

VL_INLINE_OPT void Vtb_secure_session_cdc___024root___nba_sequent__TOP__0(Vtb_secure_session_cdc___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_secure_session_cdc__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_secure_session_cdc___024root___nba_sequent__TOP__0\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__Vdly__tb_secure_session_cdc__DOT__dut__DOT__req_toggle_src 
        = vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__req_toggle_src;
    if (vlSelfRef.tb_secure_session_cdc__DOT__src_rst_n) {
        if (((IData)(vlSelfRef.tb_secure_session_cdc__DOT__src_ready) 
             & ((IData)(vlSelfRef.tb_secure_session_cdc__DOT__src_commit) 
                | (IData)(vlSelfRef.tb_secure_session_cdc__DOT__src_revoke)))) {
            vlSelfRef.__Vdly__tb_secure_session_cdc__DOT__dut__DOT__req_toggle_src 
                = (1U & (~ (IData)(vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__req_toggle_src)));
        }
    } else {
        vlSelfRef.__Vdly__tb_secure_session_cdc__DOT__dut__DOT__req_toggle_src = 0U;
    }
    vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__ack_sync_src 
        = ((IData)(vlSelfRef.tb_secure_session_cdc__DOT__src_rst_n) 
           && (IData)(vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__ack_meta_src));
    vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__ack_meta_src 
        = ((IData)(vlSelfRef.tb_secure_session_cdc__DOT__src_rst_n) 
           && (IData)(vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__ack_toggle_dst));
}

VL_INLINE_OPT void Vtb_secure_session_cdc___024root___nba_sequent__TOP__2(Vtb_secure_session_cdc___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_secure_session_cdc__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_secure_session_cdc___024root___nba_sequent__TOP__2\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if (vlSelfRef.tb_secure_session_cdc__DOT__dst_rst_n) {
        if (vlSelfRef.tb_secure_session_cdc__DOT__session_revoke_dst) {
            vlSelfRef.tb_secure_session_cdc__DOT__revoke_count 
                = ((IData)(1U) + vlSelfRef.tb_secure_session_cdc__DOT__revoke_count);
        }
        if (vlSelfRef.tb_secure_session_cdc__DOT__session_update_dst) {
            vlSelfRef.tb_secure_session_cdc__DOT__update_count 
                = ((IData)(1U) + vlSelfRef.tb_secure_session_cdc__DOT__update_count);
        }
    } else {
        vlSelfRef.tb_secure_session_cdc__DOT__revoke_count = 0U;
        vlSelfRef.tb_secure_session_cdc__DOT__update_count = 0U;
    }
}

VL_INLINE_OPT void Vtb_secure_session_cdc___024root___nba_sequent__TOP__3(Vtb_secure_session_cdc___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_secure_session_cdc__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_secure_session_cdc___024root___nba_sequent__TOP__3\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if (vlSelfRef.tb_secure_session_cdc__DOT__dst_rst_n) {
        vlSelfRef.tb_secure_session_cdc__DOT__session_update_dst = 0U;
        vlSelfRef.tb_secure_session_cdc__DOT__session_revoke_dst = 0U;
        if (((IData)(vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__req_sync_dst) 
             != (IData)(vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__req_seen_dst))) {
            vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__req_seen_dst 
                = vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__req_sync_dst;
            vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__ack_toggle_dst 
                = vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__req_sync_dst;
            if (vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__revoke_hold) {
                vlSelfRef.tb_secure_session_cdc__DOT__session_valid_dst = 0U;
                vlSelfRef.tb_secure_session_cdc__DOT__session_revoke_dst = 1U;
                vlSelfRef.tb_secure_session_cdc__DOT__session_id_dst = 0ULL;
                vlSelfRef.tb_secure_session_cdc__DOT__epoch_dst = 0U;
                vlSelfRef.tb_secure_session_cdc__DOT__direction_dst = 0U;
                vlSelfRef.tb_secure_session_cdc__DOT__stream_id_dst = 0U;
                vlSelfRef.tb_secure_session_cdc__DOT__initial_sequence_dst = 0ULL;
                vlSelfRef.tb_secure_session_cdc__DOT__k1_key_dst[0U] 
                    = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[0U];
                vlSelfRef.tb_secure_session_cdc__DOT__k1_key_dst[1U] 
                    = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[1U];
                vlSelfRef.tb_secure_session_cdc__DOT__k1_key_dst[2U] 
                    = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[2U];
                vlSelfRef.tb_secure_session_cdc__DOT__k1_key_dst[3U] 
                    = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[3U];
                vlSelfRef.tb_secure_session_cdc__DOT__k1_key_dst[4U] 
                    = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[4U];
                vlSelfRef.tb_secure_session_cdc__DOT__k1_key_dst[5U] 
                    = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[5U];
                vlSelfRef.tb_secure_session_cdc__DOT__k1_key_dst[6U] 
                    = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[6U];
                vlSelfRef.tb_secure_session_cdc__DOT__k1_key_dst[7U] 
                    = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[7U];
                vlSelfRef.tb_secure_session_cdc__DOT__k2_key_dst[0U] 
                    = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[0U];
                vlSelfRef.tb_secure_session_cdc__DOT__k2_key_dst[1U] 
                    = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[1U];
                vlSelfRef.tb_secure_session_cdc__DOT__k2_key_dst[2U] 
                    = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[2U];
                vlSelfRef.tb_secure_session_cdc__DOT__k2_key_dst[3U] 
                    = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[3U];
                vlSelfRef.tb_secure_session_cdc__DOT__k2_key_dst[4U] 
                    = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[4U];
                vlSelfRef.tb_secure_session_cdc__DOT__k2_key_dst[5U] 
                    = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[5U];
                vlSelfRef.tb_secure_session_cdc__DOT__k2_key_dst[6U] 
                    = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[6U];
                vlSelfRef.tb_secure_session_cdc__DOT__k2_key_dst[7U] 
                    = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[7U];
            } else {
                vlSelfRef.tb_secure_session_cdc__DOT__session_valid_dst = 1U;
                vlSelfRef.tb_secure_session_cdc__DOT__session_update_dst = 1U;
                vlSelfRef.tb_secure_session_cdc__DOT__session_id_dst 
                    = vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__session_id_hold;
                vlSelfRef.tb_secure_session_cdc__DOT__epoch_dst 
                    = vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__epoch_hold;
                vlSelfRef.tb_secure_session_cdc__DOT__direction_dst 
                    = vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__direction_hold;
                vlSelfRef.tb_secure_session_cdc__DOT__stream_id_dst 
                    = vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__stream_id_hold;
                vlSelfRef.tb_secure_session_cdc__DOT__initial_sequence_dst 
                    = vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__initial_sequence_hold;
                vlSelfRef.tb_secure_session_cdc__DOT__k1_key_dst[0U] 
                    = vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k1_key_hold[0U];
                vlSelfRef.tb_secure_session_cdc__DOT__k1_key_dst[1U] 
                    = vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k1_key_hold[1U];
                vlSelfRef.tb_secure_session_cdc__DOT__k1_key_dst[2U] 
                    = vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k1_key_hold[2U];
                vlSelfRef.tb_secure_session_cdc__DOT__k1_key_dst[3U] 
                    = vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k1_key_hold[3U];
                vlSelfRef.tb_secure_session_cdc__DOT__k1_key_dst[4U] 
                    = vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k1_key_hold[4U];
                vlSelfRef.tb_secure_session_cdc__DOT__k1_key_dst[5U] 
                    = vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k1_key_hold[5U];
                vlSelfRef.tb_secure_session_cdc__DOT__k1_key_dst[6U] 
                    = vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k1_key_hold[6U];
                vlSelfRef.tb_secure_session_cdc__DOT__k1_key_dst[7U] 
                    = vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k1_key_hold[7U];
                vlSelfRef.tb_secure_session_cdc__DOT__k2_key_dst[0U] 
                    = vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k2_key_hold[0U];
                vlSelfRef.tb_secure_session_cdc__DOT__k2_key_dst[1U] 
                    = vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k2_key_hold[1U];
                vlSelfRef.tb_secure_session_cdc__DOT__k2_key_dst[2U] 
                    = vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k2_key_hold[2U];
                vlSelfRef.tb_secure_session_cdc__DOT__k2_key_dst[3U] 
                    = vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k2_key_hold[3U];
                vlSelfRef.tb_secure_session_cdc__DOT__k2_key_dst[4U] 
                    = vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k2_key_hold[4U];
                vlSelfRef.tb_secure_session_cdc__DOT__k2_key_dst[5U] 
                    = vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k2_key_hold[5U];
                vlSelfRef.tb_secure_session_cdc__DOT__k2_key_dst[6U] 
                    = vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k2_key_hold[6U];
                vlSelfRef.tb_secure_session_cdc__DOT__k2_key_dst[7U] 
                    = vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k2_key_hold[7U];
            }
        }
    } else {
        vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__req_seen_dst = 0U;
        vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__ack_toggle_dst = 0U;
        vlSelfRef.tb_secure_session_cdc__DOT__session_valid_dst = 0U;
        vlSelfRef.tb_secure_session_cdc__DOT__session_update_dst = 0U;
        vlSelfRef.tb_secure_session_cdc__DOT__session_revoke_dst = 0U;
        vlSelfRef.tb_secure_session_cdc__DOT__session_id_dst = 0ULL;
        vlSelfRef.tb_secure_session_cdc__DOT__epoch_dst = 0U;
        vlSelfRef.tb_secure_session_cdc__DOT__direction_dst = 0U;
        vlSelfRef.tb_secure_session_cdc__DOT__stream_id_dst = 0U;
        vlSelfRef.tb_secure_session_cdc__DOT__initial_sequence_dst = 0ULL;
        vlSelfRef.tb_secure_session_cdc__DOT__k1_key_dst[0U] 
            = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[0U];
        vlSelfRef.tb_secure_session_cdc__DOT__k1_key_dst[1U] 
            = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[1U];
        vlSelfRef.tb_secure_session_cdc__DOT__k1_key_dst[2U] 
            = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[2U];
        vlSelfRef.tb_secure_session_cdc__DOT__k1_key_dst[3U] 
            = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[3U];
        vlSelfRef.tb_secure_session_cdc__DOT__k1_key_dst[4U] 
            = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[4U];
        vlSelfRef.tb_secure_session_cdc__DOT__k1_key_dst[5U] 
            = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[5U];
        vlSelfRef.tb_secure_session_cdc__DOT__k1_key_dst[6U] 
            = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[6U];
        vlSelfRef.tb_secure_session_cdc__DOT__k1_key_dst[7U] 
            = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[7U];
        vlSelfRef.tb_secure_session_cdc__DOT__k2_key_dst[0U] 
            = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[0U];
        vlSelfRef.tb_secure_session_cdc__DOT__k2_key_dst[1U] 
            = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[1U];
        vlSelfRef.tb_secure_session_cdc__DOT__k2_key_dst[2U] 
            = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[2U];
        vlSelfRef.tb_secure_session_cdc__DOT__k2_key_dst[3U] 
            = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[3U];
        vlSelfRef.tb_secure_session_cdc__DOT__k2_key_dst[4U] 
            = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[4U];
        vlSelfRef.tb_secure_session_cdc__DOT__k2_key_dst[5U] 
            = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[5U];
        vlSelfRef.tb_secure_session_cdc__DOT__k2_key_dst[6U] 
            = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[6U];
        vlSelfRef.tb_secure_session_cdc__DOT__k2_key_dst[7U] 
            = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[7U];
    }
    vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__req_sync_dst 
        = ((IData)(vlSelfRef.tb_secure_session_cdc__DOT__dst_rst_n) 
           && (IData)(vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__req_meta_dst));
    vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__req_meta_dst 
        = ((IData)(vlSelfRef.tb_secure_session_cdc__DOT__dst_rst_n) 
           && (IData)(vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__req_toggle_src));
}

VL_INLINE_OPT void Vtb_secure_session_cdc___024root___nba_sequent__TOP__4(Vtb_secure_session_cdc___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_secure_session_cdc__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_secure_session_cdc___024root___nba_sequent__TOP__4\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__req_toggle_src 
        = vlSelfRef.__Vdly__tb_secure_session_cdc__DOT__dut__DOT__req_toggle_src;
    if (vlSelfRef.tb_secure_session_cdc__DOT__src_rst_n) {
        if ((((IData)(vlSelfRef.tb_secure_session_cdc__DOT__src_ready) 
              & (~ (IData)(vlSelfRef.tb_secure_session_cdc__DOT__src_commit))) 
             & (~ (IData)(vlSelfRef.tb_secure_session_cdc__DOT__src_revoke)))) {
            vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__revoke_hold = 0U;
            vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__session_id_hold = 0ULL;
            vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__epoch_hold = 0U;
            vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__direction_hold = 0U;
            vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__stream_id_hold = 0U;
            vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__initial_sequence_hold = 0ULL;
            vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k1_key_hold[0U] 
                = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[0U];
            vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k1_key_hold[1U] 
                = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[1U];
            vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k1_key_hold[2U] 
                = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[2U];
            vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k1_key_hold[3U] 
                = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[3U];
            vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k1_key_hold[4U] 
                = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[4U];
            vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k1_key_hold[5U] 
                = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[5U];
            vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k1_key_hold[6U] 
                = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[6U];
            vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k1_key_hold[7U] 
                = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[7U];
            vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k2_key_hold[0U] 
                = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[0U];
            vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k2_key_hold[1U] 
                = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[1U];
            vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k2_key_hold[2U] 
                = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[2U];
            vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k2_key_hold[3U] 
                = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[3U];
            vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k2_key_hold[4U] 
                = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[4U];
            vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k2_key_hold[5U] 
                = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[5U];
            vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k2_key_hold[6U] 
                = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[6U];
            vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k2_key_hold[7U] 
                = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[7U];
        }
        if (((IData)(vlSelfRef.tb_secure_session_cdc__DOT__src_ready) 
             & ((IData)(vlSelfRef.tb_secure_session_cdc__DOT__src_commit) 
                | (IData)(vlSelfRef.tb_secure_session_cdc__DOT__src_revoke)))) {
            if (vlSelfRef.tb_secure_session_cdc__DOT__src_revoke) {
                vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__revoke_hold = 1U;
                vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__session_id_hold = 0ULL;
                vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__epoch_hold = 0U;
                vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__stream_id_hold = 0U;
                vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__initial_sequence_hold = 0ULL;
                vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k1_key_hold[0U] 
                    = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[0U];
                vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k1_key_hold[1U] 
                    = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[1U];
                vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k1_key_hold[2U] 
                    = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[2U];
                vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k1_key_hold[3U] 
                    = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[3U];
                vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k1_key_hold[4U] 
                    = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[4U];
                vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k1_key_hold[5U] 
                    = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[5U];
                vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k1_key_hold[6U] 
                    = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[6U];
                vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k1_key_hold[7U] 
                    = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[7U];
                vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k2_key_hold[0U] 
                    = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[0U];
                vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k2_key_hold[1U] 
                    = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[1U];
                vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k2_key_hold[2U] 
                    = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[2U];
                vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k2_key_hold[3U] 
                    = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[3U];
                vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k2_key_hold[4U] 
                    = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[4U];
                vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k2_key_hold[5U] 
                    = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[5U];
                vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k2_key_hold[6U] 
                    = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[6U];
                vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k2_key_hold[7U] 
                    = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[7U];
            } else {
                vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__revoke_hold = 0U;
                vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__session_id_hold 
                    = vlSelfRef.tb_secure_session_cdc__DOT__session_id_src;
                vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__epoch_hold 
                    = vlSelfRef.tb_secure_session_cdc__DOT__epoch_src;
                vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__stream_id_hold 
                    = vlSelfRef.tb_secure_session_cdc__DOT__stream_id_src;
                vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__initial_sequence_hold 
                    = vlSelfRef.tb_secure_session_cdc__DOT__initial_sequence_src;
                vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k1_key_hold[0U] 
                    = vlSelfRef.tb_secure_session_cdc__DOT__k1_key_src[0U];
                vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k1_key_hold[1U] 
                    = vlSelfRef.tb_secure_session_cdc__DOT__k1_key_src[1U];
                vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k1_key_hold[2U] 
                    = vlSelfRef.tb_secure_session_cdc__DOT__k1_key_src[2U];
                vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k1_key_hold[3U] 
                    = vlSelfRef.tb_secure_session_cdc__DOT__k1_key_src[3U];
                vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k1_key_hold[4U] 
                    = vlSelfRef.tb_secure_session_cdc__DOT__k1_key_src[4U];
                vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k1_key_hold[5U] 
                    = vlSelfRef.tb_secure_session_cdc__DOT__k1_key_src[5U];
                vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k1_key_hold[6U] 
                    = vlSelfRef.tb_secure_session_cdc__DOT__k1_key_src[6U];
                vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k1_key_hold[7U] 
                    = vlSelfRef.tb_secure_session_cdc__DOT__k1_key_src[7U];
                vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k2_key_hold[0U] 
                    = vlSelfRef.tb_secure_session_cdc__DOT__k2_key_src[0U];
                vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k2_key_hold[1U] 
                    = vlSelfRef.tb_secure_session_cdc__DOT__k2_key_src[1U];
                vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k2_key_hold[2U] 
                    = vlSelfRef.tb_secure_session_cdc__DOT__k2_key_src[2U];
                vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k2_key_hold[3U] 
                    = vlSelfRef.tb_secure_session_cdc__DOT__k2_key_src[3U];
                vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k2_key_hold[4U] 
                    = vlSelfRef.tb_secure_session_cdc__DOT__k2_key_src[4U];
                vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k2_key_hold[5U] 
                    = vlSelfRef.tb_secure_session_cdc__DOT__k2_key_src[5U];
                vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k2_key_hold[6U] 
                    = vlSelfRef.tb_secure_session_cdc__DOT__k2_key_src[6U];
                vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k2_key_hold[7U] 
                    = vlSelfRef.tb_secure_session_cdc__DOT__k2_key_src[7U];
            }
            vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__direction_hold 
                = ((1U & (~ (IData)(vlSelfRef.tb_secure_session_cdc__DOT__src_revoke))) 
                   && (IData)(vlSelfRef.tb_secure_session_cdc__DOT__direction_src));
        }
    } else {
        vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__revoke_hold = 0U;
        vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__session_id_hold = 0ULL;
        vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__epoch_hold = 0U;
        vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__direction_hold = 0U;
        vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__stream_id_hold = 0U;
        vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__initial_sequence_hold = 0ULL;
        vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k1_key_hold[0U] 
            = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[0U];
        vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k1_key_hold[1U] 
            = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[1U];
        vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k1_key_hold[2U] 
            = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[2U];
        vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k1_key_hold[3U] 
            = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[3U];
        vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k1_key_hold[4U] 
            = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[4U];
        vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k1_key_hold[5U] 
            = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[5U];
        vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k1_key_hold[6U] 
            = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[6U];
        vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k1_key_hold[7U] 
            = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[7U];
        vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k2_key_hold[0U] 
            = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[0U];
        vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k2_key_hold[1U] 
            = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[1U];
        vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k2_key_hold[2U] 
            = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[2U];
        vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k2_key_hold[3U] 
            = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[3U];
        vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k2_key_hold[4U] 
            = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[4U];
        vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k2_key_hold[5U] 
            = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[5U];
        vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k2_key_hold[6U] 
            = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[6U];
        vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__k2_key_hold[7U] 
            = Vtb_secure_session_cdc__ConstPool__CONST_h9e67c271_0[7U];
    }
    vlSelfRef.tb_secure_session_cdc__DOT__src_ready 
        = ((IData)(vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__ack_sync_src) 
           == (IData)(vlSelfRef.tb_secure_session_cdc__DOT__dut__DOT__req_toggle_src));
}

void Vtb_secure_session_cdc___024root___timing_resume(Vtb_secure_session_cdc___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_secure_session_cdc__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_secure_session_cdc___024root___timing_resume\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((8ULL & vlSelfRef.__VactTriggered.word(0U))) {
        vlSelfRef.__VtrigSched_h681593ad__0.resume(
                                                   "@(posedge tb_secure_session_cdc.src_clk)");
    }
    if ((0x10ULL & vlSelfRef.__VactTriggered.word(0U))) {
        vlSelfRef.__VtrigSched_h6815936e__0.resume(
                                                   "@(negedge tb_secure_session_cdc.src_clk)");
    }
    if ((0x20ULL & vlSelfRef.__VactTriggered.word(0U))) {
        vlSelfRef.__VtrigSched_hbbfbb5cc__0.resume(
                                                   "@([changed] tb_secure_session_cdc.session_update_dst)");
    }
    if ((0x40ULL & vlSelfRef.__VactTriggered.word(0U))) {
        vlSelfRef.__VtrigSched_h736c0895__0.resume(
                                                   "@(negedge tb_secure_session_cdc.dst_clk)");
    }
    if ((0x80ULL & vlSelfRef.__VactTriggered.word(0U))) {
        vlSelfRef.__VtrigSched_h8e772f69__0.resume(
                                                   "@([changed] (32'sh2 == tb_secure_session_cdc.update_count))");
    }
    if ((0x100ULL & vlSelfRef.__VactTriggered.word(0U))) {
        vlSelfRef.__VtrigSched_hc9c2990b__0.resume(
                                                   "@([changed] tb_secure_session_cdc.session_revoke_dst)");
    }
    if ((0x200ULL & vlSelfRef.__VactTriggered.word(0U))) {
        vlSelfRef.__VdlySched.resume();
    }
}

void Vtb_secure_session_cdc___024root___timing_commit(Vtb_secure_session_cdc___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_secure_session_cdc__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_secure_session_cdc___024root___timing_commit\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((! (8ULL & vlSelfRef.__VactTriggered.word(0U)))) {
        vlSelfRef.__VtrigSched_h681593ad__0.commit(
                                                   "@(posedge tb_secure_session_cdc.src_clk)");
    }
    if ((! (0x10ULL & vlSelfRef.__VactTriggered.word(0U)))) {
        vlSelfRef.__VtrigSched_h6815936e__0.commit(
                                                   "@(negedge tb_secure_session_cdc.src_clk)");
    }
    if ((! (0x20ULL & vlSelfRef.__VactTriggered.word(0U)))) {
        vlSelfRef.__VtrigSched_hbbfbb5cc__0.commit(
                                                   "@([changed] tb_secure_session_cdc.session_update_dst)");
    }
    if ((! (0x40ULL & vlSelfRef.__VactTriggered.word(0U)))) {
        vlSelfRef.__VtrigSched_h736c0895__0.commit(
                                                   "@(negedge tb_secure_session_cdc.dst_clk)");
    }
    if ((! (0x80ULL & vlSelfRef.__VactTriggered.word(0U)))) {
        vlSelfRef.__VtrigSched_h8e772f69__0.commit(
                                                   "@([changed] (32'sh2 == tb_secure_session_cdc.update_count))");
    }
    if ((! (0x100ULL & vlSelfRef.__VactTriggered.word(0U)))) {
        vlSelfRef.__VtrigSched_hc9c2990b__0.commit(
                                                   "@([changed] tb_secure_session_cdc.session_revoke_dst)");
    }
}

void Vtb_secure_session_cdc___024root___eval_triggers__act(Vtb_secure_session_cdc___024root* vlSelf);

bool Vtb_secure_session_cdc___024root___eval_phase__act(Vtb_secure_session_cdc___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_secure_session_cdc__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_secure_session_cdc___024root___eval_phase__act\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Init
    VlTriggerVec<10> __VpreTriggered;
    CData/*0:0*/ __VactExecute;
    // Body
    Vtb_secure_session_cdc___024root___eval_triggers__act(vlSelf);
    Vtb_secure_session_cdc___024root___timing_commit(vlSelf);
    __VactExecute = vlSelfRef.__VactTriggered.any();
    if (__VactExecute) {
        __VpreTriggered.andNot(vlSelfRef.__VactTriggered, vlSelfRef.__VnbaTriggered);
        vlSelfRef.__VnbaTriggered.thisOr(vlSelfRef.__VactTriggered);
        Vtb_secure_session_cdc___024root___timing_resume(vlSelf);
        Vtb_secure_session_cdc___024root___eval_act(vlSelf);
    }
    return (__VactExecute);
}

bool Vtb_secure_session_cdc___024root___eval_phase__nba(Vtb_secure_session_cdc___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_secure_session_cdc__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_secure_session_cdc___024root___eval_phase__nba\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Init
    CData/*0:0*/ __VnbaExecute;
    // Body
    __VnbaExecute = vlSelfRef.__VnbaTriggered.any();
    if (__VnbaExecute) {
        Vtb_secure_session_cdc___024root___eval_nba(vlSelf);
        vlSelfRef.__VnbaTriggered.clear();
    }
    return (__VnbaExecute);
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_secure_session_cdc___024root___dump_triggers__nba(Vtb_secure_session_cdc___024root* vlSelf);
#endif  // VL_DEBUG
#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_secure_session_cdc___024root___dump_triggers__act(Vtb_secure_session_cdc___024root* vlSelf);
#endif  // VL_DEBUG

void Vtb_secure_session_cdc___024root___eval(Vtb_secure_session_cdc___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_secure_session_cdc__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_secure_session_cdc___024root___eval\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Init
    IData/*31:0*/ __VnbaIterCount;
    CData/*0:0*/ __VnbaContinue;
    // Body
    __VnbaIterCount = 0U;
    __VnbaContinue = 1U;
    while (__VnbaContinue) {
        if (VL_UNLIKELY((0x64U < __VnbaIterCount))) {
#ifdef VL_DEBUG
            Vtb_secure_session_cdc___024root___dump_triggers__nba(vlSelf);
#endif
            VL_FATAL_MT("tb/tb_secure_session_cdc.sv", 3, "", "NBA region did not converge.");
        }
        __VnbaIterCount = ((IData)(1U) + __VnbaIterCount);
        __VnbaContinue = 0U;
        vlSelfRef.__VactIterCount = 0U;
        vlSelfRef.__VactContinue = 1U;
        while (vlSelfRef.__VactContinue) {
            if (VL_UNLIKELY((0x64U < vlSelfRef.__VactIterCount))) {
#ifdef VL_DEBUG
                Vtb_secure_session_cdc___024root___dump_triggers__act(vlSelf);
#endif
                VL_FATAL_MT("tb/tb_secure_session_cdc.sv", 3, "", "Active region did not converge.");
            }
            vlSelfRef.__VactIterCount = ((IData)(1U) 
                                         + vlSelfRef.__VactIterCount);
            vlSelfRef.__VactContinue = 0U;
            if (Vtb_secure_session_cdc___024root___eval_phase__act(vlSelf)) {
                vlSelfRef.__VactContinue = 1U;
            }
        }
        if (Vtb_secure_session_cdc___024root___eval_phase__nba(vlSelf)) {
            __VnbaContinue = 1U;
        }
    }
}

#ifdef VL_DEBUG
void Vtb_secure_session_cdc___024root___eval_debug_assertions(Vtb_secure_session_cdc___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_secure_session_cdc__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_secure_session_cdc___024root___eval_debug_assertions\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
}
#endif  // VL_DEBUG
