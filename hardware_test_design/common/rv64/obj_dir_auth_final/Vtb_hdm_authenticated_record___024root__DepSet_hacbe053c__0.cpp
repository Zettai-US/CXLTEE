// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_hdm_authenticated_record.h for the primary calling header

#include "Vtb_hdm_authenticated_record__pch.h"
#include "Vtb_hdm_authenticated_record___024root.h"

VlCoroutine Vtb_hdm_authenticated_record___024root___eval_initial__TOP__Vtiming__0(Vtb_hdm_authenticated_record___024root* vlSelf);
VlCoroutine Vtb_hdm_authenticated_record___024root___eval_initial__TOP__Vtiming__1(Vtb_hdm_authenticated_record___024root* vlSelf);
VlCoroutine Vtb_hdm_authenticated_record___024root___eval_initial__TOP__Vtiming__2(Vtb_hdm_authenticated_record___024root* vlSelf);

void Vtb_hdm_authenticated_record___024root___eval_initial(Vtb_hdm_authenticated_record___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_authenticated_record__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_authenticated_record___024root___eval_initial\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    Vtb_hdm_authenticated_record___024root___eval_initial__TOP__Vtiming__0(vlSelf);
    Vtb_hdm_authenticated_record___024root___eval_initial__TOP__Vtiming__1(vlSelf);
    Vtb_hdm_authenticated_record___024root___eval_initial__TOP__Vtiming__2(vlSelf);
    vlSelfRef.__Vtrigprevexpr___TOP__tb_hdm_authenticated_record__DOT__clk__0 
        = vlSelfRef.tb_hdm_authenticated_record__DOT__clk;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_hdm_authenticated_record__DOT__rst_n__0 
        = vlSelfRef.tb_hdm_authenticated_record__DOT__rst_n;
}

VL_INLINE_OPT VlCoroutine Vtb_hdm_authenticated_record___024root___eval_initial__TOP__Vtiming__0(Vtb_hdm_authenticated_record___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_authenticated_record__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_authenticated_record___024root___eval_initial__TOP__Vtiming__0\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Init
    IData/*31:0*/ tb_hdm_authenticated_record__DOT____Vrepeat0;
    tb_hdm_authenticated_record__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_hdm_authenticated_record__DOT__wait_cycles__1__count;
    __Vtask_tb_hdm_authenticated_record__DOT__wait_cycles__1__count = 0;
    QData/*63:0*/ __Vtask_tb_hdm_authenticated_record__DOT__configure_session__2__initial_sequence;
    __Vtask_tb_hdm_authenticated_record__DOT__configure_session__2__initial_sequence = 0;
    std::string __Vtask_tb_hdm_authenticated_record__DOT__check__3__name;
    CData/*0:0*/ __Vtask_tb_hdm_authenticated_record__DOT__check__3__condition;
    __Vtask_tb_hdm_authenticated_record__DOT__check__3__condition = 0;
    QData/*63:0*/ __Vtask_tb_hdm_authenticated_record__DOT__begin_record__4__seq;
    __Vtask_tb_hdm_authenticated_record__DOT__begin_record__4__seq = 0;
    SData/*15:0*/ __Vtask_tb_hdm_authenticated_record__DOT__begin_record__4__length;
    __Vtask_tb_hdm_authenticated_record__DOT__begin_record__4__length = 0;
    VlWide<3>/*95:0*/ __Vtask_tb_hdm_authenticated_record__DOT__begin_record__4__nonce;
    VL_ZERO_W(96, __Vtask_tb_hdm_authenticated_record__DOT__begin_record__4__nonce);
    QData/*63:0*/ __Vtask_tb_hdm_authenticated_record__DOT__send_beat__5__beat_data;
    __Vtask_tb_hdm_authenticated_record__DOT__send_beat__5__beat_data = 0;
    CData/*7:0*/ __Vtask_tb_hdm_authenticated_record__DOT__send_beat__5__beat_keep;
    __Vtask_tb_hdm_authenticated_record__DOT__send_beat__5__beat_keep = 0;
    CData/*0:0*/ __Vtask_tb_hdm_authenticated_record__DOT__send_beat__5__beat_last;
    __Vtask_tb_hdm_authenticated_record__DOT__send_beat__5__beat_last = 0;
    QData/*63:0*/ __Vtask_tb_hdm_authenticated_record__DOT__send_beat__6__beat_data;
    __Vtask_tb_hdm_authenticated_record__DOT__send_beat__6__beat_data = 0;
    CData/*7:0*/ __Vtask_tb_hdm_authenticated_record__DOT__send_beat__6__beat_keep;
    __Vtask_tb_hdm_authenticated_record__DOT__send_beat__6__beat_keep = 0;
    CData/*0:0*/ __Vtask_tb_hdm_authenticated_record__DOT__send_beat__6__beat_last;
    __Vtask_tb_hdm_authenticated_record__DOT__send_beat__6__beat_last = 0;
    IData/*31:0*/ __Vtask_tb_hdm_authenticated_record__DOT__wait_cycles__7__count;
    __Vtask_tb_hdm_authenticated_record__DOT__wait_cycles__7__count = 0;
    std::string __Vtask_tb_hdm_authenticated_record__DOT__check__8__name;
    CData/*0:0*/ __Vtask_tb_hdm_authenticated_record__DOT__check__8__condition;
    __Vtask_tb_hdm_authenticated_record__DOT__check__8__condition = 0;
    CData/*0:0*/ __Vtask_tb_hdm_authenticated_record__DOT__send_auth__9__verdict;
    __Vtask_tb_hdm_authenticated_record__DOT__send_auth__9__verdict = 0;
    IData/*31:0*/ __Vtask_tb_hdm_authenticated_record__DOT__wait_cycles__10__count;
    __Vtask_tb_hdm_authenticated_record__DOT__wait_cycles__10__count = 0;
    std::string __Vtask_tb_hdm_authenticated_record__DOT__check__11__name;
    CData/*0:0*/ __Vtask_tb_hdm_authenticated_record__DOT__check__11__condition;
    __Vtask_tb_hdm_authenticated_record__DOT__check__11__condition = 0;
    std::string __Vtask_tb_hdm_authenticated_record__DOT__check__12__name;
    CData/*0:0*/ __Vtask_tb_hdm_authenticated_record__DOT__check__12__condition;
    __Vtask_tb_hdm_authenticated_record__DOT__check__12__condition = 0;
    IData/*31:0*/ __Vtask_tb_hdm_authenticated_record__DOT__wait_cycles__13__count;
    __Vtask_tb_hdm_authenticated_record__DOT__wait_cycles__13__count = 0;
    std::string __Vtask_tb_hdm_authenticated_record__DOT__check__14__name;
    CData/*0:0*/ __Vtask_tb_hdm_authenticated_record__DOT__check__14__condition;
    __Vtask_tb_hdm_authenticated_record__DOT__check__14__condition = 0;
    std::string __Vtask_tb_hdm_authenticated_record__DOT__check__15__name;
    CData/*0:0*/ __Vtask_tb_hdm_authenticated_record__DOT__check__15__condition;
    __Vtask_tb_hdm_authenticated_record__DOT__check__15__condition = 0;
    std::string __Vtask_tb_hdm_authenticated_record__DOT__check__16__name;
    CData/*0:0*/ __Vtask_tb_hdm_authenticated_record__DOT__check__16__condition;
    __Vtask_tb_hdm_authenticated_record__DOT__check__16__condition = 0;
    std::string __Vtask_tb_hdm_authenticated_record__DOT__check__17__name;
    CData/*0:0*/ __Vtask_tb_hdm_authenticated_record__DOT__check__17__condition;
    __Vtask_tb_hdm_authenticated_record__DOT__check__17__condition = 0;
    std::string __Vtask_tb_hdm_authenticated_record__DOT__check__18__name;
    CData/*0:0*/ __Vtask_tb_hdm_authenticated_record__DOT__check__18__condition;
    __Vtask_tb_hdm_authenticated_record__DOT__check__18__condition = 0;
    QData/*63:0*/ __Vtask_tb_hdm_authenticated_record__DOT__begin_record__19__seq;
    __Vtask_tb_hdm_authenticated_record__DOT__begin_record__19__seq = 0;
    SData/*15:0*/ __Vtask_tb_hdm_authenticated_record__DOT__begin_record__19__length;
    __Vtask_tb_hdm_authenticated_record__DOT__begin_record__19__length = 0;
    VlWide<3>/*95:0*/ __Vtask_tb_hdm_authenticated_record__DOT__begin_record__19__nonce;
    VL_ZERO_W(96, __Vtask_tb_hdm_authenticated_record__DOT__begin_record__19__nonce);
    QData/*63:0*/ __Vtask_tb_hdm_authenticated_record__DOT__send_beat__20__beat_data;
    __Vtask_tb_hdm_authenticated_record__DOT__send_beat__20__beat_data = 0;
    CData/*7:0*/ __Vtask_tb_hdm_authenticated_record__DOT__send_beat__20__beat_keep;
    __Vtask_tb_hdm_authenticated_record__DOT__send_beat__20__beat_keep = 0;
    CData/*0:0*/ __Vtask_tb_hdm_authenticated_record__DOT__send_beat__20__beat_last;
    __Vtask_tb_hdm_authenticated_record__DOT__send_beat__20__beat_last = 0;
    CData/*0:0*/ __Vtask_tb_hdm_authenticated_record__DOT__send_auth__21__verdict;
    __Vtask_tb_hdm_authenticated_record__DOT__send_auth__21__verdict = 0;
    IData/*31:0*/ __Vtask_tb_hdm_authenticated_record__DOT__wait_cycles__22__count;
    __Vtask_tb_hdm_authenticated_record__DOT__wait_cycles__22__count = 0;
    std::string __Vtask_tb_hdm_authenticated_record__DOT__check__23__name;
    CData/*0:0*/ __Vtask_tb_hdm_authenticated_record__DOT__check__23__condition;
    __Vtask_tb_hdm_authenticated_record__DOT__check__23__condition = 0;
    std::string __Vtask_tb_hdm_authenticated_record__DOT__check__24__name;
    CData/*0:0*/ __Vtask_tb_hdm_authenticated_record__DOT__check__24__condition;
    __Vtask_tb_hdm_authenticated_record__DOT__check__24__condition = 0;
    std::string __Vtask_tb_hdm_authenticated_record__DOT__check__25__name;
    CData/*0:0*/ __Vtask_tb_hdm_authenticated_record__DOT__check__25__condition;
    __Vtask_tb_hdm_authenticated_record__DOT__check__25__condition = 0;
    QData/*63:0*/ __Vtask_tb_hdm_authenticated_record__DOT__begin_record__27__seq;
    __Vtask_tb_hdm_authenticated_record__DOT__begin_record__27__seq = 0;
    SData/*15:0*/ __Vtask_tb_hdm_authenticated_record__DOT__begin_record__27__length;
    __Vtask_tb_hdm_authenticated_record__DOT__begin_record__27__length = 0;
    VlWide<3>/*95:0*/ __Vtask_tb_hdm_authenticated_record__DOT__begin_record__27__nonce;
    VL_ZERO_W(96, __Vtask_tb_hdm_authenticated_record__DOT__begin_record__27__nonce);
    QData/*63:0*/ __Vtask_tb_hdm_authenticated_record__DOT__send_beat__28__beat_data;
    __Vtask_tb_hdm_authenticated_record__DOT__send_beat__28__beat_data = 0;
    CData/*7:0*/ __Vtask_tb_hdm_authenticated_record__DOT__send_beat__28__beat_keep;
    __Vtask_tb_hdm_authenticated_record__DOT__send_beat__28__beat_keep = 0;
    CData/*0:0*/ __Vtask_tb_hdm_authenticated_record__DOT__send_beat__28__beat_last;
    __Vtask_tb_hdm_authenticated_record__DOT__send_beat__28__beat_last = 0;
    CData/*0:0*/ __Vtask_tb_hdm_authenticated_record__DOT__send_auth__29__verdict;
    __Vtask_tb_hdm_authenticated_record__DOT__send_auth__29__verdict = 0;
    IData/*31:0*/ __Vtask_tb_hdm_authenticated_record__DOT__wait_cycles__30__count;
    __Vtask_tb_hdm_authenticated_record__DOT__wait_cycles__30__count = 0;
    std::string __Vtask_tb_hdm_authenticated_record__DOT__check__31__name;
    CData/*0:0*/ __Vtask_tb_hdm_authenticated_record__DOT__check__31__condition;
    __Vtask_tb_hdm_authenticated_record__DOT__check__31__condition = 0;
    std::string __Vtask_tb_hdm_authenticated_record__DOT__check__32__name;
    CData/*0:0*/ __Vtask_tb_hdm_authenticated_record__DOT__check__32__condition;
    __Vtask_tb_hdm_authenticated_record__DOT__check__32__condition = 0;
    std::string __Vtask_tb_hdm_authenticated_record__DOT__check__33__name;
    CData/*0:0*/ __Vtask_tb_hdm_authenticated_record__DOT__check__33__condition;
    __Vtask_tb_hdm_authenticated_record__DOT__check__33__condition = 0;
    QData/*63:0*/ __Vtask_tb_hdm_authenticated_record__DOT__begin_record__35__seq;
    __Vtask_tb_hdm_authenticated_record__DOT__begin_record__35__seq = 0;
    SData/*15:0*/ __Vtask_tb_hdm_authenticated_record__DOT__begin_record__35__length;
    __Vtask_tb_hdm_authenticated_record__DOT__begin_record__35__length = 0;
    VlWide<3>/*95:0*/ __Vtask_tb_hdm_authenticated_record__DOT__begin_record__35__nonce;
    VL_ZERO_W(96, __Vtask_tb_hdm_authenticated_record__DOT__begin_record__35__nonce);
    QData/*63:0*/ __Vtask_tb_hdm_authenticated_record__DOT__send_beat__36__beat_data;
    __Vtask_tb_hdm_authenticated_record__DOT__send_beat__36__beat_data = 0;
    CData/*7:0*/ __Vtask_tb_hdm_authenticated_record__DOT__send_beat__36__beat_keep;
    __Vtask_tb_hdm_authenticated_record__DOT__send_beat__36__beat_keep = 0;
    CData/*0:0*/ __Vtask_tb_hdm_authenticated_record__DOT__send_beat__36__beat_last;
    __Vtask_tb_hdm_authenticated_record__DOT__send_beat__36__beat_last = 0;
    CData/*0:0*/ __Vtask_tb_hdm_authenticated_record__DOT__send_auth__37__verdict;
    __Vtask_tb_hdm_authenticated_record__DOT__send_auth__37__verdict = 0;
    IData/*31:0*/ __Vtask_tb_hdm_authenticated_record__DOT__wait_cycles__38__count;
    __Vtask_tb_hdm_authenticated_record__DOT__wait_cycles__38__count = 0;
    std::string __Vtask_tb_hdm_authenticated_record__DOT__check__39__name;
    CData/*0:0*/ __Vtask_tb_hdm_authenticated_record__DOT__check__39__condition;
    __Vtask_tb_hdm_authenticated_record__DOT__check__39__condition = 0;
    std::string __Vtask_tb_hdm_authenticated_record__DOT__check__40__name;
    CData/*0:0*/ __Vtask_tb_hdm_authenticated_record__DOT__check__40__condition;
    __Vtask_tb_hdm_authenticated_record__DOT__check__40__condition = 0;
    std::string __Vtask_tb_hdm_authenticated_record__DOT__check__41__name;
    CData/*0:0*/ __Vtask_tb_hdm_authenticated_record__DOT__check__41__condition;
    __Vtask_tb_hdm_authenticated_record__DOT__check__41__condition = 0;
    QData/*63:0*/ __Vtask_tb_hdm_authenticated_record__DOT__begin_record__43__seq;
    __Vtask_tb_hdm_authenticated_record__DOT__begin_record__43__seq = 0;
    SData/*15:0*/ __Vtask_tb_hdm_authenticated_record__DOT__begin_record__43__length;
    __Vtask_tb_hdm_authenticated_record__DOT__begin_record__43__length = 0;
    VlWide<3>/*95:0*/ __Vtask_tb_hdm_authenticated_record__DOT__begin_record__43__nonce;
    VL_ZERO_W(96, __Vtask_tb_hdm_authenticated_record__DOT__begin_record__43__nonce);
    QData/*63:0*/ __Vtask_tb_hdm_authenticated_record__DOT__send_beat__44__beat_data;
    __Vtask_tb_hdm_authenticated_record__DOT__send_beat__44__beat_data = 0;
    CData/*7:0*/ __Vtask_tb_hdm_authenticated_record__DOT__send_beat__44__beat_keep;
    __Vtask_tb_hdm_authenticated_record__DOT__send_beat__44__beat_keep = 0;
    CData/*0:0*/ __Vtask_tb_hdm_authenticated_record__DOT__send_beat__44__beat_last;
    __Vtask_tb_hdm_authenticated_record__DOT__send_beat__44__beat_last = 0;
    CData/*0:0*/ __Vtask_tb_hdm_authenticated_record__DOT__send_auth__45__verdict;
    __Vtask_tb_hdm_authenticated_record__DOT__send_auth__45__verdict = 0;
    IData/*31:0*/ __Vtask_tb_hdm_authenticated_record__DOT__wait_cycles__46__count;
    __Vtask_tb_hdm_authenticated_record__DOT__wait_cycles__46__count = 0;
    std::string __Vtask_tb_hdm_authenticated_record__DOT__check__47__name;
    CData/*0:0*/ __Vtask_tb_hdm_authenticated_record__DOT__check__47__condition;
    __Vtask_tb_hdm_authenticated_record__DOT__check__47__condition = 0;
    std::string __Vtask_tb_hdm_authenticated_record__DOT__check__48__name;
    CData/*0:0*/ __Vtask_tb_hdm_authenticated_record__DOT__check__48__condition;
    __Vtask_tb_hdm_authenticated_record__DOT__check__48__condition = 0;
    std::string __Vtask_tb_hdm_authenticated_record__DOT__check__49__name;
    CData/*0:0*/ __Vtask_tb_hdm_authenticated_record__DOT__check__49__condition;
    __Vtask_tb_hdm_authenticated_record__DOT__check__49__condition = 0;
    QData/*63:0*/ __Vtask_tb_hdm_authenticated_record__DOT__begin_record__50__seq;
    __Vtask_tb_hdm_authenticated_record__DOT__begin_record__50__seq = 0;
    SData/*15:0*/ __Vtask_tb_hdm_authenticated_record__DOT__begin_record__50__length;
    __Vtask_tb_hdm_authenticated_record__DOT__begin_record__50__length = 0;
    VlWide<3>/*95:0*/ __Vtask_tb_hdm_authenticated_record__DOT__begin_record__50__nonce;
    VL_ZERO_W(96, __Vtask_tb_hdm_authenticated_record__DOT__begin_record__50__nonce);
    QData/*63:0*/ __Vtask_tb_hdm_authenticated_record__DOT__send_beat__51__beat_data;
    __Vtask_tb_hdm_authenticated_record__DOT__send_beat__51__beat_data = 0;
    CData/*7:0*/ __Vtask_tb_hdm_authenticated_record__DOT__send_beat__51__beat_keep;
    __Vtask_tb_hdm_authenticated_record__DOT__send_beat__51__beat_keep = 0;
    CData/*0:0*/ __Vtask_tb_hdm_authenticated_record__DOT__send_beat__51__beat_last;
    __Vtask_tb_hdm_authenticated_record__DOT__send_beat__51__beat_last = 0;
    CData/*0:0*/ __Vtask_tb_hdm_authenticated_record__DOT__send_auth__52__verdict;
    __Vtask_tb_hdm_authenticated_record__DOT__send_auth__52__verdict = 0;
    IData/*31:0*/ __Vtask_tb_hdm_authenticated_record__DOT__wait_cycles__53__count;
    __Vtask_tb_hdm_authenticated_record__DOT__wait_cycles__53__count = 0;
    std::string __Vtask_tb_hdm_authenticated_record__DOT__check__54__name;
    CData/*0:0*/ __Vtask_tb_hdm_authenticated_record__DOT__check__54__condition;
    __Vtask_tb_hdm_authenticated_record__DOT__check__54__condition = 0;
    std::string __Vtask_tb_hdm_authenticated_record__DOT__check__55__name;
    CData/*0:0*/ __Vtask_tb_hdm_authenticated_record__DOT__check__55__condition;
    __Vtask_tb_hdm_authenticated_record__DOT__check__55__condition = 0;
    std::string __Vtask_tb_hdm_authenticated_record__DOT__check__56__name;
    CData/*0:0*/ __Vtask_tb_hdm_authenticated_record__DOT__check__56__condition;
    __Vtask_tb_hdm_authenticated_record__DOT__check__56__condition = 0;
    // Body
    vlSelfRef.tb_hdm_authenticated_record__DOT__session_valid = 0U;
    vlSelfRef.tb_hdm_authenticated_record__DOT__session_id_in = 0ULL;
    vlSelfRef.tb_hdm_authenticated_record__DOT__epoch_in = 0U;
    vlSelfRef.tb_hdm_authenticated_record__DOT__direction_in = 0U;
    vlSelfRef.tb_hdm_authenticated_record__DOT__stream_id_in = 0U;
    vlSelfRef.tb_hdm_authenticated_record__DOT__initial_sequence_in = 0ULL;
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_valid = 0U;
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_session_id = 0ULL;
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_epoch = 0U;
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_direction = 0U;
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_stream_id = 0U;
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_sequence = 0ULL;
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_length = 0U;
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_nonce[0U] = 0U;
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_nonce[1U] = 0U;
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_nonce[2U] = 0U;
    vlSelfRef.tb_hdm_authenticated_record__DOT__data_valid = 0U;
    vlSelfRef.tb_hdm_authenticated_record__DOT__data = 0ULL;
    vlSelfRef.tb_hdm_authenticated_record__DOT__data_keep = 0U;
    vlSelfRef.tb_hdm_authenticated_record__DOT__data_last = 0U;
    vlSelfRef.tb_hdm_authenticated_record__DOT__auth_valid = 0U;
    vlSelfRef.tb_hdm_authenticated_record__DOT__auth_pass = 0U;
    vlSelfRef.tb_hdm_authenticated_record__DOT__out_ready = 1U;
    vlSelfRef.tb_hdm_authenticated_record__DOT__clear_errors = 0U;
    tb_hdm_authenticated_record__DOT____Vrepeat0 = 5U;
    while (VL_LTS_III(32, 0U, tb_hdm_authenticated_record__DOT____Vrepeat0)) {
        co_await vlSelfRef.__VtrigSched_h1ac61723__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_hdm_authenticated_record.clk)", 
                                                             "tb/tb_hdm_authenticated_record.sv", 
                                                             86);
        tb_hdm_authenticated_record__DOT____Vrepeat0 
            = (tb_hdm_authenticated_record__DOT____Vrepeat0 
               - (IData)(1U));
    }
    vlSelfRef.tb_hdm_authenticated_record__DOT__rst_n = 1U;
    __Vtask_tb_hdm_authenticated_record__DOT__wait_cycles__1__count = 3U;
    tb_hdm_authenticated_record__DOT____Vrepeat0 = __Vtask_tb_hdm_authenticated_record__DOT__wait_cycles__1__count;
    while (VL_LTS_III(32, 0U, tb_hdm_authenticated_record__DOT____Vrepeat0)) {
        co_await vlSelfRef.__VtrigSched_h1ac61723__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_hdm_authenticated_record.clk)", 
                                                             "tb/tb_hdm_authenticated_record.sv", 
                                                             86);
        tb_hdm_authenticated_record__DOT____Vrepeat0 
            = (tb_hdm_authenticated_record__DOT____Vrepeat0 
               - (IData)(1U));
    }
    __Vtask_tb_hdm_authenticated_record__DOT__configure_session__2__initial_sequence = 0ULL;
    co_await vlSelfRef.__VtrigSched_h1ac616e4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_authenticated_record.clk)", 
                                                         "tb/tb_hdm_authenticated_record.sv", 
                                                         90);
    vlSelfRef.tb_hdm_authenticated_record__DOT__session_valid = 1U;
    vlSelfRef.tb_hdm_authenticated_record__DOT__session_id_in = 0x123456789abcdefULL;
    vlSelfRef.tb_hdm_authenticated_record__DOT__epoch_in = 7U;
    vlSelfRef.tb_hdm_authenticated_record__DOT__direction_in = 0U;
    vlSelfRef.tb_hdm_authenticated_record__DOT__stream_id_in = 0x42U;
    vlSelfRef.tb_hdm_authenticated_record__DOT__initial_sequence_in 
        = __Vtask_tb_hdm_authenticated_record__DOT__configure_session__2__initial_sequence;
    co_await vlSelfRef.__VtrigSched_h1ac61723__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_authenticated_record.clk)", 
                                                         "tb/tb_hdm_authenticated_record.sv", 
                                                         97);
    while ((0U != (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__state))) {
        co_await vlSelfRef.__VtrigSched_h1ac61723__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_hdm_authenticated_record.clk)", 
                                                             "tb/tb_hdm_authenticated_record.sv", 
                                                             97);
    }
    co_await vlSelfRef.__VtrigSched_h1ac616e4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_authenticated_record.clk)", 
                                                         "tb/tb_hdm_authenticated_record.sv", 
                                                         98);
    vlSelfRef.tb_hdm_authenticated_record__DOT__session_valid = 0U;
    __Vtask_tb_hdm_authenticated_record__DOT__check__3__condition 
        = (0ULL == vlSelfRef.tb_hdm_authenticated_record__DOT__expected_sequence);
    __Vtask_tb_hdm_authenticated_record__DOT__check__3__name = 
        std::string{"session initializes expected sequence"};
    if (__Vtask_tb_hdm_authenticated_record__DOT__check__3__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_authenticated_record__DOT__check__3__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_authenticated_record__DOT__check__3__name));
        vlSelfRef.tb_hdm_authenticated_record__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_authenticated_record__DOT__errors);
    }
    __Vtask_tb_hdm_authenticated_record__DOT__begin_record__4__nonce[0U] = 0U;
    __Vtask_tb_hdm_authenticated_record__DOT__begin_record__4__nonce[1U] = 0U;
    __Vtask_tb_hdm_authenticated_record__DOT__begin_record__4__nonce[2U] = 7U;
    __Vtask_tb_hdm_authenticated_record__DOT__begin_record__4__length = 0x10U;
    __Vtask_tb_hdm_authenticated_record__DOT__begin_record__4__seq = 0ULL;
    co_await vlSelfRef.__VtrigSched_h1ac616e4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_authenticated_record.clk)", 
                                                         "tb/tb_hdm_authenticated_record.sv", 
                                                         107);
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_valid = 1U;
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_session_id = 0x123456789abcdefULL;
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_epoch = 7U;
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_direction = 0U;
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_stream_id = 0x42U;
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_sequence 
        = __Vtask_tb_hdm_authenticated_record__DOT__begin_record__4__seq;
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_length 
        = __Vtask_tb_hdm_authenticated_record__DOT__begin_record__4__length;
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_nonce[0U] 
        = __Vtask_tb_hdm_authenticated_record__DOT__begin_record__4__nonce[0U];
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_nonce[1U] 
        = __Vtask_tb_hdm_authenticated_record__DOT__begin_record__4__nonce[1U];
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_nonce[2U] 
        = __Vtask_tb_hdm_authenticated_record__DOT__begin_record__4__nonce[2U];
    co_await vlSelfRef.__VtrigSched_h1ac61723__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_authenticated_record.clk)", 
                                                         "tb/tb_hdm_authenticated_record.sv", 
                                                         116);
    while ((1U & (~ (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__record_ready)))) {
        co_await vlSelfRef.__VtrigSched_h1ac61723__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_hdm_authenticated_record.clk)", 
                                                             "tb/tb_hdm_authenticated_record.sv", 
                                                             116);
    }
    co_await vlSelfRef.__VtrigSched_h1ac616e4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_authenticated_record.clk)", 
                                                         "tb/tb_hdm_authenticated_record.sv", 
                                                         117);
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_valid = 0U;
    __Vtask_tb_hdm_authenticated_record__DOT__send_beat__5__beat_last = 0U;
    __Vtask_tb_hdm_authenticated_record__DOT__send_beat__5__beat_keep = 0xffU;
    __Vtask_tb_hdm_authenticated_record__DOT__send_beat__5__beat_data = 0x1111222233334444ULL;
    co_await vlSelfRef.__VtrigSched_h1ac616e4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_authenticated_record.clk)", 
                                                         "tb/tb_hdm_authenticated_record.sv", 
                                                         126);
    vlSelfRef.tb_hdm_authenticated_record__DOT__data_valid = 1U;
    vlSelfRef.tb_hdm_authenticated_record__DOT__data 
        = __Vtask_tb_hdm_authenticated_record__DOT__send_beat__5__beat_data;
    vlSelfRef.tb_hdm_authenticated_record__DOT__data_keep 
        = __Vtask_tb_hdm_authenticated_record__DOT__send_beat__5__beat_keep;
    vlSelfRef.tb_hdm_authenticated_record__DOT__data_last 
        = __Vtask_tb_hdm_authenticated_record__DOT__send_beat__5__beat_last;
    co_await vlSelfRef.__VtrigSched_h1ac61723__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_authenticated_record.clk)", 
                                                         "tb/tb_hdm_authenticated_record.sv", 
                                                         131);
    while ((1U & (~ ((1U == (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__state)) 
                     | (4U == (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__state)))))) {
        co_await vlSelfRef.__VtrigSched_h1ac61723__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_hdm_authenticated_record.clk)", 
                                                             "tb/tb_hdm_authenticated_record.sv", 
                                                             131);
    }
    co_await vlSelfRef.__VtrigSched_h1ac616e4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_authenticated_record.clk)", 
                                                         "tb/tb_hdm_authenticated_record.sv", 
                                                         132);
    vlSelfRef.tb_hdm_authenticated_record__DOT__data_valid = 0U;
    vlSelfRef.tb_hdm_authenticated_record__DOT__data_last = 0U;
    __Vtask_tb_hdm_authenticated_record__DOT__send_beat__6__beat_last = 1U;
    __Vtask_tb_hdm_authenticated_record__DOT__send_beat__6__beat_keep = 0xffU;
    __Vtask_tb_hdm_authenticated_record__DOT__send_beat__6__beat_data = 0xaaaabbbbccccddddULL;
    co_await vlSelfRef.__VtrigSched_h1ac616e4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_authenticated_record.clk)", 
                                                         "tb/tb_hdm_authenticated_record.sv", 
                                                         126);
    vlSelfRef.tb_hdm_authenticated_record__DOT__data_valid = 1U;
    vlSelfRef.tb_hdm_authenticated_record__DOT__data 
        = __Vtask_tb_hdm_authenticated_record__DOT__send_beat__6__beat_data;
    vlSelfRef.tb_hdm_authenticated_record__DOT__data_keep 
        = __Vtask_tb_hdm_authenticated_record__DOT__send_beat__6__beat_keep;
    vlSelfRef.tb_hdm_authenticated_record__DOT__data_last 
        = __Vtask_tb_hdm_authenticated_record__DOT__send_beat__6__beat_last;
    co_await vlSelfRef.__VtrigSched_h1ac61723__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_authenticated_record.clk)", 
                                                         "tb/tb_hdm_authenticated_record.sv", 
                                                         131);
    while ((1U & (~ ((1U == (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__state)) 
                     | (4U == (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__state)))))) {
        co_await vlSelfRef.__VtrigSched_h1ac61723__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_hdm_authenticated_record.clk)", 
                                                             "tb/tb_hdm_authenticated_record.sv", 
                                                             131);
    }
    co_await vlSelfRef.__VtrigSched_h1ac616e4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_authenticated_record.clk)", 
                                                         "tb/tb_hdm_authenticated_record.sv", 
                                                         132);
    vlSelfRef.tb_hdm_authenticated_record__DOT__data_valid = 0U;
    vlSelfRef.tb_hdm_authenticated_record__DOT__data_last = 0U;
    __Vtask_tb_hdm_authenticated_record__DOT__wait_cycles__7__count = 3U;
    tb_hdm_authenticated_record__DOT____Vrepeat0 = __Vtask_tb_hdm_authenticated_record__DOT__wait_cycles__7__count;
    while (VL_LTS_III(32, 0U, tb_hdm_authenticated_record__DOT____Vrepeat0)) {
        co_await vlSelfRef.__VtrigSched_h1ac61723__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_hdm_authenticated_record.clk)", 
                                                             "tb/tb_hdm_authenticated_record.sv", 
                                                             86);
        tb_hdm_authenticated_record__DOT____Vrepeat0 
            = (tb_hdm_authenticated_record__DOT____Vrepeat0 
               - (IData)(1U));
    }
    __Vtask_tb_hdm_authenticated_record__DOT__check__8__condition 
        = (0U == vlSelfRef.tb_hdm_authenticated_record__DOT__output_beats);
    __Vtask_tb_hdm_authenticated_record__DOT__check__8__name = 
        std::string{"valid record releases nothing before auth"};
    if (__Vtask_tb_hdm_authenticated_record__DOT__check__8__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_authenticated_record__DOT__check__8__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_authenticated_record__DOT__check__8__name));
        vlSelfRef.tb_hdm_authenticated_record__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_authenticated_record__DOT__errors);
    }
    vlSelfRef.tb_hdm_authenticated_record__DOT__out_ready = 0U;
    __Vtask_tb_hdm_authenticated_record__DOT__send_auth__9__verdict = 1U;
    co_await vlSelfRef.__VtrigSched_h1ac616e4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_authenticated_record.clk)", 
                                                         "tb/tb_hdm_authenticated_record.sv", 
                                                         138);
    vlSelfRef.tb_hdm_authenticated_record__DOT__auth_valid = 1U;
    vlSelfRef.tb_hdm_authenticated_record__DOT__auth_pass 
        = __Vtask_tb_hdm_authenticated_record__DOT__send_auth__9__verdict;
    co_await vlSelfRef.__VtrigSched_h1ac61723__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_authenticated_record.clk)", 
                                                         "tb/tb_hdm_authenticated_record.sv", 
                                                         141);
    while ((1U & (~ ((2U == (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__state)) 
                     | (5U == (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__state)))))) {
        co_await vlSelfRef.__VtrigSched_h1ac61723__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_hdm_authenticated_record.clk)", 
                                                             "tb/tb_hdm_authenticated_record.sv", 
                                                             141);
    }
    co_await vlSelfRef.__VtrigSched_h1ac616e4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_authenticated_record.clk)", 
                                                         "tb/tb_hdm_authenticated_record.sv", 
                                                         142);
    vlSelfRef.tb_hdm_authenticated_record__DOT__auth_valid = 0U;
    __Vtask_tb_hdm_authenticated_record__DOT__wait_cycles__10__count = 2U;
    tb_hdm_authenticated_record__DOT____Vrepeat0 = __Vtask_tb_hdm_authenticated_record__DOT__wait_cycles__10__count;
    while (VL_LTS_III(32, 0U, tb_hdm_authenticated_record__DOT____Vrepeat0)) {
        co_await vlSelfRef.__VtrigSched_h1ac61723__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_hdm_authenticated_record.clk)", 
                                                             "tb/tb_hdm_authenticated_record.sv", 
                                                             86);
        tb_hdm_authenticated_record__DOT____Vrepeat0 
            = (tb_hdm_authenticated_record__DOT____Vrepeat0 
               - (IData)(1U));
    }
    __Vtask_tb_hdm_authenticated_record__DOT__check__11__condition 
        = (0U == vlSelfRef.tb_hdm_authenticated_record__DOT__output_beats);
    __Vtask_tb_hdm_authenticated_record__DOT__check__11__name = 
        std::string{"accepted record respects downstream backpressure"};
    if (__Vtask_tb_hdm_authenticated_record__DOT__check__11__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_authenticated_record__DOT__check__11__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_authenticated_record__DOT__check__11__name));
        vlSelfRef.tb_hdm_authenticated_record__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_authenticated_record__DOT__errors);
    }
    __Vtask_tb_hdm_authenticated_record__DOT__check__12__condition 
        = (1U & (~ (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__record_accepted)));
    __Vtask_tb_hdm_authenticated_record__DOT__check__12__name = 
        std::string{"authenticated record is eligible for release"};
    if (__Vtask_tb_hdm_authenticated_record__DOT__check__12__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_authenticated_record__DOT__check__12__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_authenticated_record__DOT__check__12__name));
        vlSelfRef.tb_hdm_authenticated_record__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_authenticated_record__DOT__errors);
    }
    vlSelfRef.tb_hdm_authenticated_record__DOT__out_ready = 1U;
    __Vtask_tb_hdm_authenticated_record__DOT__wait_cycles__13__count = 4U;
    tb_hdm_authenticated_record__DOT____Vrepeat0 = __Vtask_tb_hdm_authenticated_record__DOT__wait_cycles__13__count;
    while (VL_LTS_III(32, 0U, tb_hdm_authenticated_record__DOT____Vrepeat0)) {
        co_await vlSelfRef.__VtrigSched_h1ac61723__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_hdm_authenticated_record.clk)", 
                                                             "tb/tb_hdm_authenticated_record.sv", 
                                                             86);
        tb_hdm_authenticated_record__DOT____Vrepeat0 
            = (tb_hdm_authenticated_record__DOT____Vrepeat0 
               - (IData)(1U));
    }
    __Vtask_tb_hdm_authenticated_record__DOT__check__14__condition 
        = (2U == vlSelfRef.tb_hdm_authenticated_record__DOT__output_beats);
    __Vtask_tb_hdm_authenticated_record__DOT__check__14__name = 
        std::string{"valid record releases two beats"};
    if (__Vtask_tb_hdm_authenticated_record__DOT__check__14__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_authenticated_record__DOT__check__14__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_authenticated_record__DOT__check__14__name));
        vlSelfRef.tb_hdm_authenticated_record__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_authenticated_record__DOT__errors);
    }
    __Vtask_tb_hdm_authenticated_record__DOT__check__15__condition 
        = (0x1111222233334444ULL == vlSelfRef.tb_hdm_authenticated_record__DOT__captured_data
           [0U]);
    __Vtask_tb_hdm_authenticated_record__DOT__check__15__name = 
        std::string{"valid record preserves first data"};
    if (__Vtask_tb_hdm_authenticated_record__DOT__check__15__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_authenticated_record__DOT__check__15__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_authenticated_record__DOT__check__15__name));
        vlSelfRef.tb_hdm_authenticated_record__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_authenticated_record__DOT__errors);
    }
    __Vtask_tb_hdm_authenticated_record__DOT__check__16__condition 
        = (0xaaaabbbbccccddddULL == vlSelfRef.tb_hdm_authenticated_record__DOT__captured_data
           [1U]);
    __Vtask_tb_hdm_authenticated_record__DOT__check__16__name = 
        std::string{"valid record preserves second data"};
    if (__Vtask_tb_hdm_authenticated_record__DOT__check__16__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_authenticated_record__DOT__check__16__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_authenticated_record__DOT__check__16__name));
        vlSelfRef.tb_hdm_authenticated_record__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_authenticated_record__DOT__errors);
    }
    __Vtask_tb_hdm_authenticated_record__DOT__check__17__condition 
        = ((~ vlSelfRef.tb_hdm_authenticated_record__DOT__captured_last
            [0U]) & vlSelfRef.tb_hdm_authenticated_record__DOT__captured_last
           [1U]);
    __Vtask_tb_hdm_authenticated_record__DOT__check__17__name = 
        std::string{"valid record marks final beat"};
    if (__Vtask_tb_hdm_authenticated_record__DOT__check__17__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_authenticated_record__DOT__check__17__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_authenticated_record__DOT__check__17__name));
        vlSelfRef.tb_hdm_authenticated_record__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_authenticated_record__DOT__errors);
    }
    __Vtask_tb_hdm_authenticated_record__DOT__check__18__condition 
        = (1ULL == vlSelfRef.tb_hdm_authenticated_record__DOT__expected_sequence);
    __Vtask_tb_hdm_authenticated_record__DOT__check__18__name = 
        std::string{"valid record advances sequence"};
    if (__Vtask_tb_hdm_authenticated_record__DOT__check__18__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_authenticated_record__DOT__check__18__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_authenticated_record__DOT__check__18__name));
        vlSelfRef.tb_hdm_authenticated_record__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_authenticated_record__DOT__errors);
    }
    __Vtask_tb_hdm_authenticated_record__DOT__begin_record__19__nonce[0U] = 1U;
    __Vtask_tb_hdm_authenticated_record__DOT__begin_record__19__nonce[1U] = 0U;
    __Vtask_tb_hdm_authenticated_record__DOT__begin_record__19__nonce[2U] = 7U;
    __Vtask_tb_hdm_authenticated_record__DOT__begin_record__19__length = 8U;
    __Vtask_tb_hdm_authenticated_record__DOT__begin_record__19__seq = 1ULL;
    co_await vlSelfRef.__VtrigSched_h1ac616e4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_authenticated_record.clk)", 
                                                         "tb/tb_hdm_authenticated_record.sv", 
                                                         107);
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_valid = 1U;
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_session_id = 0x123456789abcdefULL;
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_epoch = 7U;
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_direction = 0U;
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_stream_id = 0x42U;
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_sequence 
        = __Vtask_tb_hdm_authenticated_record__DOT__begin_record__19__seq;
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_length 
        = __Vtask_tb_hdm_authenticated_record__DOT__begin_record__19__length;
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_nonce[0U] 
        = __Vtask_tb_hdm_authenticated_record__DOT__begin_record__19__nonce[0U];
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_nonce[1U] 
        = __Vtask_tb_hdm_authenticated_record__DOT__begin_record__19__nonce[1U];
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_nonce[2U] 
        = __Vtask_tb_hdm_authenticated_record__DOT__begin_record__19__nonce[2U];
    co_await vlSelfRef.__VtrigSched_h1ac61723__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_authenticated_record.clk)", 
                                                         "tb/tb_hdm_authenticated_record.sv", 
                                                         116);
    while ((1U & (~ (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__record_ready)))) {
        co_await vlSelfRef.__VtrigSched_h1ac61723__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_hdm_authenticated_record.clk)", 
                                                             "tb/tb_hdm_authenticated_record.sv", 
                                                             116);
    }
    co_await vlSelfRef.__VtrigSched_h1ac616e4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_authenticated_record.clk)", 
                                                         "tb/tb_hdm_authenticated_record.sv", 
                                                         117);
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_valid = 0U;
    __Vtask_tb_hdm_authenticated_record__DOT__send_beat__20__beat_last = 1U;
    __Vtask_tb_hdm_authenticated_record__DOT__send_beat__20__beat_keep = 0xffU;
    __Vtask_tb_hdm_authenticated_record__DOT__send_beat__20__beat_data = 0xdeadbeefcafef00dULL;
    co_await vlSelfRef.__VtrigSched_h1ac616e4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_authenticated_record.clk)", 
                                                         "tb/tb_hdm_authenticated_record.sv", 
                                                         126);
    vlSelfRef.tb_hdm_authenticated_record__DOT__data_valid = 1U;
    vlSelfRef.tb_hdm_authenticated_record__DOT__data 
        = __Vtask_tb_hdm_authenticated_record__DOT__send_beat__20__beat_data;
    vlSelfRef.tb_hdm_authenticated_record__DOT__data_keep 
        = __Vtask_tb_hdm_authenticated_record__DOT__send_beat__20__beat_keep;
    vlSelfRef.tb_hdm_authenticated_record__DOT__data_last 
        = __Vtask_tb_hdm_authenticated_record__DOT__send_beat__20__beat_last;
    co_await vlSelfRef.__VtrigSched_h1ac61723__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_authenticated_record.clk)", 
                                                         "tb/tb_hdm_authenticated_record.sv", 
                                                         131);
    while ((1U & (~ ((1U == (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__state)) 
                     | (4U == (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__state)))))) {
        co_await vlSelfRef.__VtrigSched_h1ac61723__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_hdm_authenticated_record.clk)", 
                                                             "tb/tb_hdm_authenticated_record.sv", 
                                                             131);
    }
    co_await vlSelfRef.__VtrigSched_h1ac616e4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_authenticated_record.clk)", 
                                                         "tb/tb_hdm_authenticated_record.sv", 
                                                         132);
    vlSelfRef.tb_hdm_authenticated_record__DOT__data_valid = 0U;
    vlSelfRef.tb_hdm_authenticated_record__DOT__data_last = 0U;
    __Vtask_tb_hdm_authenticated_record__DOT__send_auth__21__verdict = 0U;
    co_await vlSelfRef.__VtrigSched_h1ac616e4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_authenticated_record.clk)", 
                                                         "tb/tb_hdm_authenticated_record.sv", 
                                                         138);
    vlSelfRef.tb_hdm_authenticated_record__DOT__auth_valid = 1U;
    vlSelfRef.tb_hdm_authenticated_record__DOT__auth_pass 
        = __Vtask_tb_hdm_authenticated_record__DOT__send_auth__21__verdict;
    co_await vlSelfRef.__VtrigSched_h1ac61723__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_authenticated_record.clk)", 
                                                         "tb/tb_hdm_authenticated_record.sv", 
                                                         141);
    while ((1U & (~ ((2U == (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__state)) 
                     | (5U == (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__state)))))) {
        co_await vlSelfRef.__VtrigSched_h1ac61723__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_hdm_authenticated_record.clk)", 
                                                             "tb/tb_hdm_authenticated_record.sv", 
                                                             141);
    }
    co_await vlSelfRef.__VtrigSched_h1ac616e4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_authenticated_record.clk)", 
                                                         "tb/tb_hdm_authenticated_record.sv", 
                                                         142);
    vlSelfRef.tb_hdm_authenticated_record__DOT__auth_valid = 0U;
    __Vtask_tb_hdm_authenticated_record__DOT__wait_cycles__22__count = 4U;
    tb_hdm_authenticated_record__DOT____Vrepeat0 = __Vtask_tb_hdm_authenticated_record__DOT__wait_cycles__22__count;
    while (VL_LTS_III(32, 0U, tb_hdm_authenticated_record__DOT____Vrepeat0)) {
        co_await vlSelfRef.__VtrigSched_h1ac61723__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_hdm_authenticated_record.clk)", 
                                                             "tb/tb_hdm_authenticated_record.sv", 
                                                             86);
        tb_hdm_authenticated_record__DOT____Vrepeat0 
            = (tb_hdm_authenticated_record__DOT____Vrepeat0 
               - (IData)(1U));
    }
    __Vtask_tb_hdm_authenticated_record__DOT__check__23__condition 
        = (2U == vlSelfRef.tb_hdm_authenticated_record__DOT__output_beats);
    __Vtask_tb_hdm_authenticated_record__DOT__check__23__name = 
        std::string{"bad tag releases zero beats"};
    if (__Vtask_tb_hdm_authenticated_record__DOT__check__23__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_authenticated_record__DOT__check__23__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_authenticated_record__DOT__check__23__name));
        vlSelfRef.tb_hdm_authenticated_record__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_authenticated_record__DOT__errors);
    }
    __Vtask_tb_hdm_authenticated_record__DOT__check__24__condition 
        = (1U & (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__error_status));
    __Vtask_tb_hdm_authenticated_record__DOT__check__24__name = 
        std::string{"bad tag sets authentication error"};
    if (__Vtask_tb_hdm_authenticated_record__DOT__check__24__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_authenticated_record__DOT__check__24__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_authenticated_record__DOT__check__24__name));
        vlSelfRef.tb_hdm_authenticated_record__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_authenticated_record__DOT__errors);
    }
    __Vtask_tb_hdm_authenticated_record__DOT__check__25__condition 
        = (1ULL == vlSelfRef.tb_hdm_authenticated_record__DOT__expected_sequence);
    __Vtask_tb_hdm_authenticated_record__DOT__check__25__name = 
        std::string{"bad tag does not advance sequence"};
    if (__Vtask_tb_hdm_authenticated_record__DOT__check__25__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_authenticated_record__DOT__check__25__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_authenticated_record__DOT__check__25__name));
        vlSelfRef.tb_hdm_authenticated_record__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_authenticated_record__DOT__errors);
    }
    co_await vlSelfRef.__VtrigSched_h1ac616e4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_authenticated_record.clk)", 
                                                         "tb/tb_hdm_authenticated_record.sv", 
                                                         147);
    vlSelfRef.tb_hdm_authenticated_record__DOT__clear_errors = 1U;
    co_await vlSelfRef.__VtrigSched_h1ac61723__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_authenticated_record.clk)", 
                                                         "tb/tb_hdm_authenticated_record.sv", 
                                                         149);
    co_await vlSelfRef.__VtrigSched_h1ac616e4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_authenticated_record.clk)", 
                                                         "tb/tb_hdm_authenticated_record.sv", 
                                                         150);
    vlSelfRef.tb_hdm_authenticated_record__DOT__clear_errors = 0U;
    __Vtask_tb_hdm_authenticated_record__DOT__begin_record__27__nonce[0U] = 0x63U;
    __Vtask_tb_hdm_authenticated_record__DOT__begin_record__27__nonce[1U] = 0U;
    __Vtask_tb_hdm_authenticated_record__DOT__begin_record__27__nonce[2U] = 7U;
    __Vtask_tb_hdm_authenticated_record__DOT__begin_record__27__length = 8U;
    __Vtask_tb_hdm_authenticated_record__DOT__begin_record__27__seq = 1ULL;
    co_await vlSelfRef.__VtrigSched_h1ac616e4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_authenticated_record.clk)", 
                                                         "tb/tb_hdm_authenticated_record.sv", 
                                                         107);
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_valid = 1U;
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_session_id = 0x123456789abcdefULL;
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_epoch = 7U;
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_direction = 0U;
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_stream_id = 0x42U;
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_sequence 
        = __Vtask_tb_hdm_authenticated_record__DOT__begin_record__27__seq;
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_length 
        = __Vtask_tb_hdm_authenticated_record__DOT__begin_record__27__length;
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_nonce[0U] 
        = __Vtask_tb_hdm_authenticated_record__DOT__begin_record__27__nonce[0U];
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_nonce[1U] 
        = __Vtask_tb_hdm_authenticated_record__DOT__begin_record__27__nonce[1U];
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_nonce[2U] 
        = __Vtask_tb_hdm_authenticated_record__DOT__begin_record__27__nonce[2U];
    co_await vlSelfRef.__VtrigSched_h1ac61723__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_authenticated_record.clk)", 
                                                         "tb/tb_hdm_authenticated_record.sv", 
                                                         116);
    while ((1U & (~ (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__record_ready)))) {
        co_await vlSelfRef.__VtrigSched_h1ac61723__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_hdm_authenticated_record.clk)", 
                                                             "tb/tb_hdm_authenticated_record.sv", 
                                                             116);
    }
    co_await vlSelfRef.__VtrigSched_h1ac616e4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_authenticated_record.clk)", 
                                                         "tb/tb_hdm_authenticated_record.sv", 
                                                         117);
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_valid = 0U;
    __Vtask_tb_hdm_authenticated_record__DOT__send_beat__28__beat_last = 1U;
    __Vtask_tb_hdm_authenticated_record__DOT__send_beat__28__beat_keep = 0xffU;
    __Vtask_tb_hdm_authenticated_record__DOT__send_beat__28__beat_data = 0x123456789abcdefULL;
    co_await vlSelfRef.__VtrigSched_h1ac616e4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_authenticated_record.clk)", 
                                                         "tb/tb_hdm_authenticated_record.sv", 
                                                         126);
    vlSelfRef.tb_hdm_authenticated_record__DOT__data_valid = 1U;
    vlSelfRef.tb_hdm_authenticated_record__DOT__data 
        = __Vtask_tb_hdm_authenticated_record__DOT__send_beat__28__beat_data;
    vlSelfRef.tb_hdm_authenticated_record__DOT__data_keep 
        = __Vtask_tb_hdm_authenticated_record__DOT__send_beat__28__beat_keep;
    vlSelfRef.tb_hdm_authenticated_record__DOT__data_last 
        = __Vtask_tb_hdm_authenticated_record__DOT__send_beat__28__beat_last;
    co_await vlSelfRef.__VtrigSched_h1ac61723__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_authenticated_record.clk)", 
                                                         "tb/tb_hdm_authenticated_record.sv", 
                                                         131);
    while ((1U & (~ ((1U == (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__state)) 
                     | (4U == (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__state)))))) {
        co_await vlSelfRef.__VtrigSched_h1ac61723__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_hdm_authenticated_record.clk)", 
                                                             "tb/tb_hdm_authenticated_record.sv", 
                                                             131);
    }
    co_await vlSelfRef.__VtrigSched_h1ac616e4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_authenticated_record.clk)", 
                                                         "tb/tb_hdm_authenticated_record.sv", 
                                                         132);
    vlSelfRef.tb_hdm_authenticated_record__DOT__data_valid = 0U;
    vlSelfRef.tb_hdm_authenticated_record__DOT__data_last = 0U;
    __Vtask_tb_hdm_authenticated_record__DOT__send_auth__29__verdict = 1U;
    co_await vlSelfRef.__VtrigSched_h1ac616e4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_authenticated_record.clk)", 
                                                         "tb/tb_hdm_authenticated_record.sv", 
                                                         138);
    vlSelfRef.tb_hdm_authenticated_record__DOT__auth_valid = 1U;
    vlSelfRef.tb_hdm_authenticated_record__DOT__auth_pass 
        = __Vtask_tb_hdm_authenticated_record__DOT__send_auth__29__verdict;
    co_await vlSelfRef.__VtrigSched_h1ac61723__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_authenticated_record.clk)", 
                                                         "tb/tb_hdm_authenticated_record.sv", 
                                                         141);
    while ((1U & (~ ((2U == (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__state)) 
                     | (5U == (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__state)))))) {
        co_await vlSelfRef.__VtrigSched_h1ac61723__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_hdm_authenticated_record.clk)", 
                                                             "tb/tb_hdm_authenticated_record.sv", 
                                                             141);
    }
    co_await vlSelfRef.__VtrigSched_h1ac616e4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_authenticated_record.clk)", 
                                                         "tb/tb_hdm_authenticated_record.sv", 
                                                         142);
    vlSelfRef.tb_hdm_authenticated_record__DOT__auth_valid = 0U;
    __Vtask_tb_hdm_authenticated_record__DOT__wait_cycles__30__count = 3U;
    tb_hdm_authenticated_record__DOT____Vrepeat0 = __Vtask_tb_hdm_authenticated_record__DOT__wait_cycles__30__count;
    while (VL_LTS_III(32, 0U, tb_hdm_authenticated_record__DOT____Vrepeat0)) {
        co_await vlSelfRef.__VtrigSched_h1ac61723__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_hdm_authenticated_record.clk)", 
                                                             "tb/tb_hdm_authenticated_record.sv", 
                                                             86);
        tb_hdm_authenticated_record__DOT____Vrepeat0 
            = (tb_hdm_authenticated_record__DOT____Vrepeat0 
               - (IData)(1U));
    }
    __Vtask_tb_hdm_authenticated_record__DOT__check__31__condition 
        = (2U == vlSelfRef.tb_hdm_authenticated_record__DOT__output_beats);
    __Vtask_tb_hdm_authenticated_record__DOT__check__31__name = 
        std::string{"wrong nonce releases zero beats"};
    if (__Vtask_tb_hdm_authenticated_record__DOT__check__31__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_authenticated_record__DOT__check__31__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_authenticated_record__DOT__check__31__name));
        vlSelfRef.tb_hdm_authenticated_record__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_authenticated_record__DOT__errors);
    }
    __Vtask_tb_hdm_authenticated_record__DOT__check__32__condition 
        = (1U & ((IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__error_status) 
                 >> 4U));
    __Vtask_tb_hdm_authenticated_record__DOT__check__32__name = 
        std::string{"wrong nonce sets nonce error"};
    if (__Vtask_tb_hdm_authenticated_record__DOT__check__32__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_authenticated_record__DOT__check__32__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_authenticated_record__DOT__check__32__name));
        vlSelfRef.tb_hdm_authenticated_record__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_authenticated_record__DOT__errors);
    }
    __Vtask_tb_hdm_authenticated_record__DOT__check__33__condition 
        = (1ULL == vlSelfRef.tb_hdm_authenticated_record__DOT__expected_sequence);
    __Vtask_tb_hdm_authenticated_record__DOT__check__33__name = 
        std::string{"wrong nonce does not advance sequence"};
    if (__Vtask_tb_hdm_authenticated_record__DOT__check__33__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_authenticated_record__DOT__check__33__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_authenticated_record__DOT__check__33__name));
        vlSelfRef.tb_hdm_authenticated_record__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_authenticated_record__DOT__errors);
    }
    co_await vlSelfRef.__VtrigSched_h1ac616e4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_authenticated_record.clk)", 
                                                         "tb/tb_hdm_authenticated_record.sv", 
                                                         147);
    vlSelfRef.tb_hdm_authenticated_record__DOT__clear_errors = 1U;
    co_await vlSelfRef.__VtrigSched_h1ac61723__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_authenticated_record.clk)", 
                                                         "tb/tb_hdm_authenticated_record.sv", 
                                                         149);
    co_await vlSelfRef.__VtrigSched_h1ac616e4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_authenticated_record.clk)", 
                                                         "tb/tb_hdm_authenticated_record.sv", 
                                                         150);
    vlSelfRef.tb_hdm_authenticated_record__DOT__clear_errors = 0U;
    __Vtask_tb_hdm_authenticated_record__DOT__begin_record__35__nonce[0U] = 1U;
    __Vtask_tb_hdm_authenticated_record__DOT__begin_record__35__nonce[1U] = 0U;
    __Vtask_tb_hdm_authenticated_record__DOT__begin_record__35__nonce[2U] = 7U;
    __Vtask_tb_hdm_authenticated_record__DOT__begin_record__35__length = 5U;
    __Vtask_tb_hdm_authenticated_record__DOT__begin_record__35__seq = 1ULL;
    co_await vlSelfRef.__VtrigSched_h1ac616e4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_authenticated_record.clk)", 
                                                         "tb/tb_hdm_authenticated_record.sv", 
                                                         107);
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_valid = 1U;
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_session_id = 0x123456789abcdefULL;
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_epoch = 7U;
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_direction = 0U;
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_stream_id = 0x42U;
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_sequence 
        = __Vtask_tb_hdm_authenticated_record__DOT__begin_record__35__seq;
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_length 
        = __Vtask_tb_hdm_authenticated_record__DOT__begin_record__35__length;
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_nonce[0U] 
        = __Vtask_tb_hdm_authenticated_record__DOT__begin_record__35__nonce[0U];
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_nonce[1U] 
        = __Vtask_tb_hdm_authenticated_record__DOT__begin_record__35__nonce[1U];
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_nonce[2U] 
        = __Vtask_tb_hdm_authenticated_record__DOT__begin_record__35__nonce[2U];
    co_await vlSelfRef.__VtrigSched_h1ac61723__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_authenticated_record.clk)", 
                                                         "tb/tb_hdm_authenticated_record.sv", 
                                                         116);
    while ((1U & (~ (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__record_ready)))) {
        co_await vlSelfRef.__VtrigSched_h1ac61723__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_hdm_authenticated_record.clk)", 
                                                             "tb/tb_hdm_authenticated_record.sv", 
                                                             116);
    }
    co_await vlSelfRef.__VtrigSched_h1ac616e4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_authenticated_record.clk)", 
                                                         "tb/tb_hdm_authenticated_record.sv", 
                                                         117);
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_valid = 0U;
    __Vtask_tb_hdm_authenticated_record__DOT__send_beat__36__beat_last = 1U;
    __Vtask_tb_hdm_authenticated_record__DOT__send_beat__36__beat_keep = 0xffU;
    __Vtask_tb_hdm_authenticated_record__DOT__send_beat__36__beat_data = 0xffffeeeeddddccccULL;
    co_await vlSelfRef.__VtrigSched_h1ac616e4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_authenticated_record.clk)", 
                                                         "tb/tb_hdm_authenticated_record.sv", 
                                                         126);
    vlSelfRef.tb_hdm_authenticated_record__DOT__data_valid = 1U;
    vlSelfRef.tb_hdm_authenticated_record__DOT__data 
        = __Vtask_tb_hdm_authenticated_record__DOT__send_beat__36__beat_data;
    vlSelfRef.tb_hdm_authenticated_record__DOT__data_keep 
        = __Vtask_tb_hdm_authenticated_record__DOT__send_beat__36__beat_keep;
    vlSelfRef.tb_hdm_authenticated_record__DOT__data_last 
        = __Vtask_tb_hdm_authenticated_record__DOT__send_beat__36__beat_last;
    co_await vlSelfRef.__VtrigSched_h1ac61723__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_authenticated_record.clk)", 
                                                         "tb/tb_hdm_authenticated_record.sv", 
                                                         131);
    while ((1U & (~ ((1U == (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__state)) 
                     | (4U == (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__state)))))) {
        co_await vlSelfRef.__VtrigSched_h1ac61723__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_hdm_authenticated_record.clk)", 
                                                             "tb/tb_hdm_authenticated_record.sv", 
                                                             131);
    }
    co_await vlSelfRef.__VtrigSched_h1ac616e4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_authenticated_record.clk)", 
                                                         "tb/tb_hdm_authenticated_record.sv", 
                                                         132);
    vlSelfRef.tb_hdm_authenticated_record__DOT__data_valid = 0U;
    vlSelfRef.tb_hdm_authenticated_record__DOT__data_last = 0U;
    __Vtask_tb_hdm_authenticated_record__DOT__send_auth__37__verdict = 1U;
    co_await vlSelfRef.__VtrigSched_h1ac616e4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_authenticated_record.clk)", 
                                                         "tb/tb_hdm_authenticated_record.sv", 
                                                         138);
    vlSelfRef.tb_hdm_authenticated_record__DOT__auth_valid = 1U;
    vlSelfRef.tb_hdm_authenticated_record__DOT__auth_pass 
        = __Vtask_tb_hdm_authenticated_record__DOT__send_auth__37__verdict;
    co_await vlSelfRef.__VtrigSched_h1ac61723__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_authenticated_record.clk)", 
                                                         "tb/tb_hdm_authenticated_record.sv", 
                                                         141);
    while ((1U & (~ ((2U == (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__state)) 
                     | (5U == (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__state)))))) {
        co_await vlSelfRef.__VtrigSched_h1ac61723__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_hdm_authenticated_record.clk)", 
                                                             "tb/tb_hdm_authenticated_record.sv", 
                                                             141);
    }
    co_await vlSelfRef.__VtrigSched_h1ac616e4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_authenticated_record.clk)", 
                                                         "tb/tb_hdm_authenticated_record.sv", 
                                                         142);
    vlSelfRef.tb_hdm_authenticated_record__DOT__auth_valid = 0U;
    __Vtask_tb_hdm_authenticated_record__DOT__wait_cycles__38__count = 3U;
    tb_hdm_authenticated_record__DOT____Vrepeat0 = __Vtask_tb_hdm_authenticated_record__DOT__wait_cycles__38__count;
    while (VL_LTS_III(32, 0U, tb_hdm_authenticated_record__DOT____Vrepeat0)) {
        co_await vlSelfRef.__VtrigSched_h1ac61723__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_hdm_authenticated_record.clk)", 
                                                             "tb/tb_hdm_authenticated_record.sv", 
                                                             86);
        tb_hdm_authenticated_record__DOT____Vrepeat0 
            = (tb_hdm_authenticated_record__DOT____Vrepeat0 
               - (IData)(1U));
    }
    __Vtask_tb_hdm_authenticated_record__DOT__check__39__condition 
        = (2U == vlSelfRef.tb_hdm_authenticated_record__DOT__output_beats);
    __Vtask_tb_hdm_authenticated_record__DOT__check__39__name = 
        std::string{"invalid final keep releases zero beats"};
    if (__Vtask_tb_hdm_authenticated_record__DOT__check__39__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_authenticated_record__DOT__check__39__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_authenticated_record__DOT__check__39__name));
        vlSelfRef.tb_hdm_authenticated_record__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_authenticated_record__DOT__errors);
    }
    __Vtask_tb_hdm_authenticated_record__DOT__check__40__condition 
        = (1U & ((IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__error_status) 
                 >> 2U));
    __Vtask_tb_hdm_authenticated_record__DOT__check__40__name = 
        std::string{"invalid final keep sets length error"};
    if (__Vtask_tb_hdm_authenticated_record__DOT__check__40__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_authenticated_record__DOT__check__40__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_authenticated_record__DOT__check__40__name));
        vlSelfRef.tb_hdm_authenticated_record__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_authenticated_record__DOT__errors);
    }
    __Vtask_tb_hdm_authenticated_record__DOT__check__41__condition 
        = (1ULL == vlSelfRef.tb_hdm_authenticated_record__DOT__expected_sequence);
    __Vtask_tb_hdm_authenticated_record__DOT__check__41__name = 
        std::string{"invalid final keep does not advance sequence"};
    if (__Vtask_tb_hdm_authenticated_record__DOT__check__41__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_authenticated_record__DOT__check__41__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_authenticated_record__DOT__check__41__name));
        vlSelfRef.tb_hdm_authenticated_record__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_authenticated_record__DOT__errors);
    }
    co_await vlSelfRef.__VtrigSched_h1ac616e4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_authenticated_record.clk)", 
                                                         "tb/tb_hdm_authenticated_record.sv", 
                                                         147);
    vlSelfRef.tb_hdm_authenticated_record__DOT__clear_errors = 1U;
    co_await vlSelfRef.__VtrigSched_h1ac61723__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_authenticated_record.clk)", 
                                                         "tb/tb_hdm_authenticated_record.sv", 
                                                         149);
    co_await vlSelfRef.__VtrigSched_h1ac616e4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_authenticated_record.clk)", 
                                                         "tb/tb_hdm_authenticated_record.sv", 
                                                         150);
    vlSelfRef.tb_hdm_authenticated_record__DOT__clear_errors = 0U;
    __Vtask_tb_hdm_authenticated_record__DOT__begin_record__43__nonce[0U] = 1U;
    __Vtask_tb_hdm_authenticated_record__DOT__begin_record__43__nonce[1U] = 0U;
    __Vtask_tb_hdm_authenticated_record__DOT__begin_record__43__nonce[2U] = 7U;
    __Vtask_tb_hdm_authenticated_record__DOT__begin_record__43__length = 5U;
    __Vtask_tb_hdm_authenticated_record__DOT__begin_record__43__seq = 1ULL;
    co_await vlSelfRef.__VtrigSched_h1ac616e4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_authenticated_record.clk)", 
                                                         "tb/tb_hdm_authenticated_record.sv", 
                                                         107);
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_valid = 1U;
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_session_id = 0x123456789abcdefULL;
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_epoch = 7U;
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_direction = 0U;
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_stream_id = 0x42U;
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_sequence 
        = __Vtask_tb_hdm_authenticated_record__DOT__begin_record__43__seq;
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_length 
        = __Vtask_tb_hdm_authenticated_record__DOT__begin_record__43__length;
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_nonce[0U] 
        = __Vtask_tb_hdm_authenticated_record__DOT__begin_record__43__nonce[0U];
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_nonce[1U] 
        = __Vtask_tb_hdm_authenticated_record__DOT__begin_record__43__nonce[1U];
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_nonce[2U] 
        = __Vtask_tb_hdm_authenticated_record__DOT__begin_record__43__nonce[2U];
    co_await vlSelfRef.__VtrigSched_h1ac61723__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_authenticated_record.clk)", 
                                                         "tb/tb_hdm_authenticated_record.sv", 
                                                         116);
    while ((1U & (~ (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__record_ready)))) {
        co_await vlSelfRef.__VtrigSched_h1ac61723__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_hdm_authenticated_record.clk)", 
                                                             "tb/tb_hdm_authenticated_record.sv", 
                                                             116);
    }
    co_await vlSelfRef.__VtrigSched_h1ac616e4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_authenticated_record.clk)", 
                                                         "tb/tb_hdm_authenticated_record.sv", 
                                                         117);
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_valid = 0U;
    __Vtask_tb_hdm_authenticated_record__DOT__send_beat__44__beat_last = 1U;
    __Vtask_tb_hdm_authenticated_record__DOT__send_beat__44__beat_keep = 0x1fU;
    __Vtask_tb_hdm_authenticated_record__DOT__send_beat__44__beat_data = 0xeeddccbbaaULL;
    co_await vlSelfRef.__VtrigSched_h1ac616e4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_authenticated_record.clk)", 
                                                         "tb/tb_hdm_authenticated_record.sv", 
                                                         126);
    vlSelfRef.tb_hdm_authenticated_record__DOT__data_valid = 1U;
    vlSelfRef.tb_hdm_authenticated_record__DOT__data 
        = __Vtask_tb_hdm_authenticated_record__DOT__send_beat__44__beat_data;
    vlSelfRef.tb_hdm_authenticated_record__DOT__data_keep 
        = __Vtask_tb_hdm_authenticated_record__DOT__send_beat__44__beat_keep;
    vlSelfRef.tb_hdm_authenticated_record__DOT__data_last 
        = __Vtask_tb_hdm_authenticated_record__DOT__send_beat__44__beat_last;
    co_await vlSelfRef.__VtrigSched_h1ac61723__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_authenticated_record.clk)", 
                                                         "tb/tb_hdm_authenticated_record.sv", 
                                                         131);
    while ((1U & (~ ((1U == (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__state)) 
                     | (4U == (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__state)))))) {
        co_await vlSelfRef.__VtrigSched_h1ac61723__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_hdm_authenticated_record.clk)", 
                                                             "tb/tb_hdm_authenticated_record.sv", 
                                                             131);
    }
    co_await vlSelfRef.__VtrigSched_h1ac616e4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_authenticated_record.clk)", 
                                                         "tb/tb_hdm_authenticated_record.sv", 
                                                         132);
    vlSelfRef.tb_hdm_authenticated_record__DOT__data_valid = 0U;
    vlSelfRef.tb_hdm_authenticated_record__DOT__data_last = 0U;
    __Vtask_tb_hdm_authenticated_record__DOT__send_auth__45__verdict = 1U;
    co_await vlSelfRef.__VtrigSched_h1ac616e4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_authenticated_record.clk)", 
                                                         "tb/tb_hdm_authenticated_record.sv", 
                                                         138);
    vlSelfRef.tb_hdm_authenticated_record__DOT__auth_valid = 1U;
    vlSelfRef.tb_hdm_authenticated_record__DOT__auth_pass 
        = __Vtask_tb_hdm_authenticated_record__DOT__send_auth__45__verdict;
    co_await vlSelfRef.__VtrigSched_h1ac61723__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_authenticated_record.clk)", 
                                                         "tb/tb_hdm_authenticated_record.sv", 
                                                         141);
    while ((1U & (~ ((2U == (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__state)) 
                     | (5U == (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__state)))))) {
        co_await vlSelfRef.__VtrigSched_h1ac61723__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_hdm_authenticated_record.clk)", 
                                                             "tb/tb_hdm_authenticated_record.sv", 
                                                             141);
    }
    co_await vlSelfRef.__VtrigSched_h1ac616e4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_authenticated_record.clk)", 
                                                         "tb/tb_hdm_authenticated_record.sv", 
                                                         142);
    vlSelfRef.tb_hdm_authenticated_record__DOT__auth_valid = 0U;
    __Vtask_tb_hdm_authenticated_record__DOT__wait_cycles__46__count = 3U;
    tb_hdm_authenticated_record__DOT____Vrepeat0 = __Vtask_tb_hdm_authenticated_record__DOT__wait_cycles__46__count;
    while (VL_LTS_III(32, 0U, tb_hdm_authenticated_record__DOT____Vrepeat0)) {
        co_await vlSelfRef.__VtrigSched_h1ac61723__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_hdm_authenticated_record.clk)", 
                                                             "tb/tb_hdm_authenticated_record.sv", 
                                                             86);
        tb_hdm_authenticated_record__DOT____Vrepeat0 
            = (tb_hdm_authenticated_record__DOT____Vrepeat0 
               - (IData)(1U));
    }
    __Vtask_tb_hdm_authenticated_record__DOT__check__47__condition 
        = (3U == vlSelfRef.tb_hdm_authenticated_record__DOT__output_beats);
    __Vtask_tb_hdm_authenticated_record__DOT__check__47__name = 
        std::string{"partial final beat releases once"};
    if (__Vtask_tb_hdm_authenticated_record__DOT__check__47__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_authenticated_record__DOT__check__47__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_authenticated_record__DOT__check__47__name));
        vlSelfRef.tb_hdm_authenticated_record__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_authenticated_record__DOT__errors);
    }
    __Vtask_tb_hdm_authenticated_record__DOT__check__48__condition 
        = (0x1fU == vlSelfRef.tb_hdm_authenticated_record__DOT__captured_keep
           [2U]);
    __Vtask_tb_hdm_authenticated_record__DOT__check__48__name = 
        std::string{"partial final keep preserved"};
    if (__Vtask_tb_hdm_authenticated_record__DOT__check__48__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_authenticated_record__DOT__check__48__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_authenticated_record__DOT__check__48__name));
        vlSelfRef.tb_hdm_authenticated_record__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_authenticated_record__DOT__errors);
    }
    __Vtask_tb_hdm_authenticated_record__DOT__check__49__condition 
        = (2ULL == vlSelfRef.tb_hdm_authenticated_record__DOT__expected_sequence);
    __Vtask_tb_hdm_authenticated_record__DOT__check__49__name = 
        std::string{"second valid record advances sequence"};
    if (__Vtask_tb_hdm_authenticated_record__DOT__check__49__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_authenticated_record__DOT__check__49__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_authenticated_record__DOT__check__49__name));
        vlSelfRef.tb_hdm_authenticated_record__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_authenticated_record__DOT__errors);
    }
    __Vtask_tb_hdm_authenticated_record__DOT__begin_record__50__nonce[0U] = 0U;
    __Vtask_tb_hdm_authenticated_record__DOT__begin_record__50__nonce[1U] = 0U;
    __Vtask_tb_hdm_authenticated_record__DOT__begin_record__50__nonce[2U] = 7U;
    __Vtask_tb_hdm_authenticated_record__DOT__begin_record__50__length = 8U;
    __Vtask_tb_hdm_authenticated_record__DOT__begin_record__50__seq = 0ULL;
    co_await vlSelfRef.__VtrigSched_h1ac616e4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_authenticated_record.clk)", 
                                                         "tb/tb_hdm_authenticated_record.sv", 
                                                         107);
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_valid = 1U;
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_session_id = 0x123456789abcdefULL;
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_epoch = 7U;
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_direction = 0U;
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_stream_id = 0x42U;
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_sequence 
        = __Vtask_tb_hdm_authenticated_record__DOT__begin_record__50__seq;
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_length 
        = __Vtask_tb_hdm_authenticated_record__DOT__begin_record__50__length;
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_nonce[0U] 
        = __Vtask_tb_hdm_authenticated_record__DOT__begin_record__50__nonce[0U];
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_nonce[1U] 
        = __Vtask_tb_hdm_authenticated_record__DOT__begin_record__50__nonce[1U];
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_nonce[2U] 
        = __Vtask_tb_hdm_authenticated_record__DOT__begin_record__50__nonce[2U];
    co_await vlSelfRef.__VtrigSched_h1ac61723__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_authenticated_record.clk)", 
                                                         "tb/tb_hdm_authenticated_record.sv", 
                                                         116);
    while ((1U & (~ (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__record_ready)))) {
        co_await vlSelfRef.__VtrigSched_h1ac61723__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_hdm_authenticated_record.clk)", 
                                                             "tb/tb_hdm_authenticated_record.sv", 
                                                             116);
    }
    co_await vlSelfRef.__VtrigSched_h1ac616e4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_authenticated_record.clk)", 
                                                         "tb/tb_hdm_authenticated_record.sv", 
                                                         117);
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_valid = 0U;
    __Vtask_tb_hdm_authenticated_record__DOT__send_beat__51__beat_last = 1U;
    __Vtask_tb_hdm_authenticated_record__DOT__send_beat__51__beat_keep = 0xffU;
    __Vtask_tb_hdm_authenticated_record__DOT__send_beat__51__beat_data = 0x9999888877776666ULL;
    co_await vlSelfRef.__VtrigSched_h1ac616e4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_authenticated_record.clk)", 
                                                         "tb/tb_hdm_authenticated_record.sv", 
                                                         126);
    vlSelfRef.tb_hdm_authenticated_record__DOT__data_valid = 1U;
    vlSelfRef.tb_hdm_authenticated_record__DOT__data 
        = __Vtask_tb_hdm_authenticated_record__DOT__send_beat__51__beat_data;
    vlSelfRef.tb_hdm_authenticated_record__DOT__data_keep 
        = __Vtask_tb_hdm_authenticated_record__DOT__send_beat__51__beat_keep;
    vlSelfRef.tb_hdm_authenticated_record__DOT__data_last 
        = __Vtask_tb_hdm_authenticated_record__DOT__send_beat__51__beat_last;
    co_await vlSelfRef.__VtrigSched_h1ac61723__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_authenticated_record.clk)", 
                                                         "tb/tb_hdm_authenticated_record.sv", 
                                                         131);
    while ((1U & (~ ((1U == (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__state)) 
                     | (4U == (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__state)))))) {
        co_await vlSelfRef.__VtrigSched_h1ac61723__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_hdm_authenticated_record.clk)", 
                                                             "tb/tb_hdm_authenticated_record.sv", 
                                                             131);
    }
    co_await vlSelfRef.__VtrigSched_h1ac616e4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_authenticated_record.clk)", 
                                                         "tb/tb_hdm_authenticated_record.sv", 
                                                         132);
    vlSelfRef.tb_hdm_authenticated_record__DOT__data_valid = 0U;
    vlSelfRef.tb_hdm_authenticated_record__DOT__data_last = 0U;
    __Vtask_tb_hdm_authenticated_record__DOT__send_auth__52__verdict = 1U;
    co_await vlSelfRef.__VtrigSched_h1ac616e4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_authenticated_record.clk)", 
                                                         "tb/tb_hdm_authenticated_record.sv", 
                                                         138);
    vlSelfRef.tb_hdm_authenticated_record__DOT__auth_valid = 1U;
    vlSelfRef.tb_hdm_authenticated_record__DOT__auth_pass 
        = __Vtask_tb_hdm_authenticated_record__DOT__send_auth__52__verdict;
    co_await vlSelfRef.__VtrigSched_h1ac61723__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_authenticated_record.clk)", 
                                                         "tb/tb_hdm_authenticated_record.sv", 
                                                         141);
    while ((1U & (~ ((2U == (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__state)) 
                     | (5U == (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__state)))))) {
        co_await vlSelfRef.__VtrigSched_h1ac61723__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_hdm_authenticated_record.clk)", 
                                                             "tb/tb_hdm_authenticated_record.sv", 
                                                             141);
    }
    co_await vlSelfRef.__VtrigSched_h1ac616e4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_authenticated_record.clk)", 
                                                         "tb/tb_hdm_authenticated_record.sv", 
                                                         142);
    vlSelfRef.tb_hdm_authenticated_record__DOT__auth_valid = 0U;
    __Vtask_tb_hdm_authenticated_record__DOT__wait_cycles__53__count = 3U;
    tb_hdm_authenticated_record__DOT____Vrepeat0 = __Vtask_tb_hdm_authenticated_record__DOT__wait_cycles__53__count;
    while (VL_LTS_III(32, 0U, tb_hdm_authenticated_record__DOT____Vrepeat0)) {
        co_await vlSelfRef.__VtrigSched_h1ac61723__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_hdm_authenticated_record.clk)", 
                                                             "tb/tb_hdm_authenticated_record.sv", 
                                                             86);
        tb_hdm_authenticated_record__DOT____Vrepeat0 
            = (tb_hdm_authenticated_record__DOT____Vrepeat0 
               - (IData)(1U));
    }
    __Vtask_tb_hdm_authenticated_record__DOT__check__54__condition 
        = (3U == vlSelfRef.tb_hdm_authenticated_record__DOT__output_beats);
    __Vtask_tb_hdm_authenticated_record__DOT__check__54__name = 
        std::string{"replay releases zero beats"};
    if (__Vtask_tb_hdm_authenticated_record__DOT__check__54__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_authenticated_record__DOT__check__54__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_authenticated_record__DOT__check__54__name));
        vlSelfRef.tb_hdm_authenticated_record__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_authenticated_record__DOT__errors);
    }
    __Vtask_tb_hdm_authenticated_record__DOT__check__55__condition 
        = (1U & ((IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__error_status) 
                 >> 1U));
    __Vtask_tb_hdm_authenticated_record__DOT__check__55__name = 
        std::string{"replay sets sequence error"};
    if (__Vtask_tb_hdm_authenticated_record__DOT__check__55__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_authenticated_record__DOT__check__55__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_authenticated_record__DOT__check__55__name));
        vlSelfRef.tb_hdm_authenticated_record__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_authenticated_record__DOT__errors);
    }
    __Vtask_tb_hdm_authenticated_record__DOT__check__56__condition 
        = (2ULL == vlSelfRef.tb_hdm_authenticated_record__DOT__expected_sequence);
    __Vtask_tb_hdm_authenticated_record__DOT__check__56__name = 
        std::string{"replay leaves sequence unchanged"};
    if (__Vtask_tb_hdm_authenticated_record__DOT__check__56__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_authenticated_record__DOT__check__56__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_authenticated_record__DOT__check__56__name));
        vlSelfRef.tb_hdm_authenticated_record__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_authenticated_record__DOT__errors);
    }
    if ((0U == vlSelfRef.tb_hdm_authenticated_record__DOT__errors)) {
        VL_WRITEF_NX("ALL hdm_authenticated_record TESTS PASSED\n",0);
    } else {
        VL_WRITEF_NX("%0d hdm_authenticated_record TESTS FAILED\n",0,
                     32,vlSelfRef.tb_hdm_authenticated_record__DOT__errors);
    }
    VL_FINISH_MT("tb/tb_hdm_authenticated_record.sv", 255, "");
}

VL_INLINE_OPT VlCoroutine Vtb_hdm_authenticated_record___024root___eval_initial__TOP__Vtiming__1(Vtb_hdm_authenticated_record___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_authenticated_record__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_authenticated_record___024root___eval_initial__TOP__Vtiming__1\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    co_await vlSelfRef.__VdlySched.delay(0x5f5e100ULL, 
                                         nullptr, "tb/tb_hdm_authenticated_record.sv", 
                                         259);
    VL_WRITEF_NX("TIMEOUT\n",0);
    VL_FINISH_MT("tb/tb_hdm_authenticated_record.sv", 261, "");
}

VL_INLINE_OPT VlCoroutine Vtb_hdm_authenticated_record___024root___eval_initial__TOP__Vtiming__2(Vtb_hdm_authenticated_record___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_authenticated_record__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_authenticated_record___024root___eval_initial__TOP__Vtiming__2\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    while (1U) {
        co_await vlSelfRef.__VdlySched.delay(0x7d0ULL, 
                                             nullptr, 
                                             "tb/tb_hdm_authenticated_record.sv", 
                                             11);
        vlSelfRef.tb_hdm_authenticated_record__DOT__clk 
            = (1U & (~ (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__clk)));
    }
}

void Vtb_hdm_authenticated_record___024root___act_comb__TOP__0(Vtb_hdm_authenticated_record___024root* vlSelf);

void Vtb_hdm_authenticated_record___024root___eval_act(Vtb_hdm_authenticated_record___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_authenticated_record__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_authenticated_record___024root___eval_act\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((5ULL & vlSelfRef.__VactTriggered.word(0U))) {
        Vtb_hdm_authenticated_record___024root___act_comb__TOP__0(vlSelf);
    }
}

VL_INLINE_OPT void Vtb_hdm_authenticated_record___024root___act_comb__TOP__0(Vtb_hdm_authenticated_record___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_authenticated_record__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_authenticated_record___024root___act_comb__TOP__0\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__metadata_length_ok 
        = ((0U != (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__record_length)) 
           & VL_GTES_III(32, 0x40U, (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__record_length)));
    vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__session_fire 
        = ((IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__session_valid) 
           & (0U == (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__state)));
    vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__data_fire 
        = ((IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__data_valid) 
           & ((1U == (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__state)) 
              | (4U == (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__state))));
    vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__auth_fire 
        = ((IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__auth_valid) 
           & ((2U == (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__state)) 
              | (5U == (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__state))));
    vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__out_fire 
        = ((3U == (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__state)) 
           & (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__out_ready));
    vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__metadata_sequence_ok 
        = (vlSelfRef.tb_hdm_authenticated_record__DOT__expected_sequence 
           == vlSelfRef.tb_hdm_authenticated_record__DOT__record_sequence);
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_ready 
        = ((0U == (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__state)) 
           & ((~ (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__session_valid)) 
              & (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__session_active)));
    vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__metadata_nonce_ok 
        = (0U == (((vlSelfRef.tb_hdm_authenticated_record__DOT__record_nonce[0U] 
                    ^ (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__record_sequence)) 
                   | (vlSelfRef.tb_hdm_authenticated_record__DOT__record_nonce[1U] 
                      ^ (IData)((vlSelfRef.tb_hdm_authenticated_record__DOT__record_sequence 
                                 >> 0x20U)))) | (vlSelfRef.tb_hdm_authenticated_record__DOT__record_nonce[2U] 
                                                 ^ vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__active_epoch)));
    vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__record_fire 
        = ((IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__record_valid) 
           & ((0U == (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__state)) 
              & ((~ (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__session_valid)) 
                 & (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__session_active))));
    vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__metadata_session_ok 
        = ((vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__active_session_id 
            == vlSelfRef.tb_hdm_authenticated_record__DOT__record_session_id) 
           & ((vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__active_epoch 
               == vlSelfRef.tb_hdm_authenticated_record__DOT__record_epoch) 
              & (((IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__active_direction) 
                  == (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__record_direction)) 
                 & ((IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__active_stream_id) 
                    == (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__record_stream_id)))));
}

void Vtb_hdm_authenticated_record___024root___nba_sequent__TOP__0(Vtb_hdm_authenticated_record___024root* vlSelf);
void Vtb_hdm_authenticated_record___024root___nba_sequent__TOP__1(Vtb_hdm_authenticated_record___024root* vlSelf);
void Vtb_hdm_authenticated_record___024root___nba_comb__TOP__0(Vtb_hdm_authenticated_record___024root* vlSelf);
void Vtb_hdm_authenticated_record___024root___nba_comb__TOP__1(Vtb_hdm_authenticated_record___024root* vlSelf);

void Vtb_hdm_authenticated_record___024root___eval_nba(Vtb_hdm_authenticated_record___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_authenticated_record__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_authenticated_record___024root___eval_nba\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        Vtb_hdm_authenticated_record___024root___nba_sequent__TOP__0(vlSelf);
    }
    if ((2ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        Vtb_hdm_authenticated_record___024root___nba_sequent__TOP__1(vlSelf);
    }
    if ((5ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        Vtb_hdm_authenticated_record___024root___nba_comb__TOP__0(vlSelf);
    }
    if ((7ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        Vtb_hdm_authenticated_record___024root___nba_comb__TOP__1(vlSelf);
    }
}

VL_INLINE_OPT void Vtb_hdm_authenticated_record___024root___nba_sequent__TOP__0(Vtb_hdm_authenticated_record___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_authenticated_record__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_authenticated_record___024root___nba_sequent__TOP__0\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Init
    QData/*63:0*/ __VdlyVal__tb_hdm_authenticated_record__DOT__captured_data__v0;
    __VdlyVal__tb_hdm_authenticated_record__DOT__captured_data__v0 = 0;
    CData/*2:0*/ __VdlyDim0__tb_hdm_authenticated_record__DOT__captured_data__v0;
    __VdlyDim0__tb_hdm_authenticated_record__DOT__captured_data__v0 = 0;
    CData/*7:0*/ __VdlyVal__tb_hdm_authenticated_record__DOT__captured_keep__v0;
    __VdlyVal__tb_hdm_authenticated_record__DOT__captured_keep__v0 = 0;
    CData/*2:0*/ __VdlyDim0__tb_hdm_authenticated_record__DOT__captured_keep__v0;
    __VdlyDim0__tb_hdm_authenticated_record__DOT__captured_keep__v0 = 0;
    CData/*0:0*/ __VdlyVal__tb_hdm_authenticated_record__DOT__captured_last__v0;
    __VdlyVal__tb_hdm_authenticated_record__DOT__captured_last__v0 = 0;
    CData/*2:0*/ __VdlyDim0__tb_hdm_authenticated_record__DOT__captured_last__v0;
    __VdlyDim0__tb_hdm_authenticated_record__DOT__captured_last__v0 = 0;
    CData/*0:0*/ __VdlySet__tb_hdm_authenticated_record__DOT__captured_data__v0;
    __VdlySet__tb_hdm_authenticated_record__DOT__captured_data__v0 = 0;
    // Body
    __VdlySet__tb_hdm_authenticated_record__DOT__captured_data__v0 = 0U;
    if (vlSelfRef.tb_hdm_authenticated_record__DOT__rst_n) {
        if (((3U == (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__state)) 
             & (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__out_ready))) {
            __VdlyVal__tb_hdm_authenticated_record__DOT__captured_data__v0 
                = vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__record_data
                [(7U & (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__release_index))];
            __VdlyDim0__tb_hdm_authenticated_record__DOT__captured_data__v0 
                = (7U & vlSelfRef.tb_hdm_authenticated_record__DOT__output_beats);
            __VdlySet__tb_hdm_authenticated_record__DOT__captured_data__v0 = 1U;
            __VdlyVal__tb_hdm_authenticated_record__DOT__captured_keep__v0 
                = vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__record_keep
                [(7U & (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__release_index))];
            __VdlyDim0__tb_hdm_authenticated_record__DOT__captured_keep__v0 
                = (7U & vlSelfRef.tb_hdm_authenticated_record__DOT__output_beats);
            __VdlyVal__tb_hdm_authenticated_record__DOT__captured_last__v0 
                = ((3U == (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__state)) 
                   & ((IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__release_index) 
                      == (0xffffU & ((IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__expected_beats) 
                                     - (IData)(1U)))));
            __VdlyDim0__tb_hdm_authenticated_record__DOT__captured_last__v0 
                = (7U & vlSelfRef.tb_hdm_authenticated_record__DOT__output_beats);
            vlSelfRef.tb_hdm_authenticated_record__DOT__output_beats 
                = ((IData)(1U) + vlSelfRef.tb_hdm_authenticated_record__DOT__output_beats);
        }
    } else {
        vlSelfRef.tb_hdm_authenticated_record__DOT__output_beats = 0U;
    }
    if (__VdlySet__tb_hdm_authenticated_record__DOT__captured_data__v0) {
        vlSelfRef.tb_hdm_authenticated_record__DOT__captured_last[__VdlyDim0__tb_hdm_authenticated_record__DOT__captured_last__v0] 
            = __VdlyVal__tb_hdm_authenticated_record__DOT__captured_last__v0;
        vlSelfRef.tb_hdm_authenticated_record__DOT__captured_keep[__VdlyDim0__tb_hdm_authenticated_record__DOT__captured_keep__v0] 
            = __VdlyVal__tb_hdm_authenticated_record__DOT__captured_keep__v0;
        vlSelfRef.tb_hdm_authenticated_record__DOT__captured_data[__VdlyDim0__tb_hdm_authenticated_record__DOT__captured_data__v0] 
            = __VdlyVal__tb_hdm_authenticated_record__DOT__captured_data__v0;
    }
}

VL_INLINE_OPT void Vtb_hdm_authenticated_record___024root___nba_sequent__TOP__1(Vtb_hdm_authenticated_record___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_authenticated_record__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_authenticated_record___024root___nba_sequent__TOP__1\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Init
    SData/*15:0*/ __Vfunc_tb_hdm_authenticated_record__DOT__dut__DOT__beats_for_length__57__Vfuncout;
    __Vfunc_tb_hdm_authenticated_record__DOT__dut__DOT__beats_for_length__57__Vfuncout = 0;
    SData/*15:0*/ __Vfunc_tb_hdm_authenticated_record__DOT__dut__DOT__beats_for_length__57__length;
    __Vfunc_tb_hdm_authenticated_record__DOT__dut__DOT__beats_for_length__57__length = 0;
    IData/*16:0*/ __Vfunc_tb_hdm_authenticated_record__DOT__dut__DOT__beats_for_length__57__extended_length;
    __Vfunc_tb_hdm_authenticated_record__DOT__dut__DOT__beats_for_length__57__extended_length = 0;
    CData/*7:0*/ __Vfunc_tb_hdm_authenticated_record__DOT__dut__DOT__keep_for_length__58__Vfuncout;
    __Vfunc_tb_hdm_authenticated_record__DOT__dut__DOT__keep_for_length__58__Vfuncout = 0;
    SData/*15:0*/ __Vfunc_tb_hdm_authenticated_record__DOT__dut__DOT__keep_for_length__58__length;
    __Vfunc_tb_hdm_authenticated_record__DOT__dut__DOT__keep_for_length__58__length = 0;
    QData/*63:0*/ __Vdly__tb_hdm_authenticated_record__DOT__expected_sequence;
    __Vdly__tb_hdm_authenticated_record__DOT__expected_sequence = 0;
    CData/*2:0*/ __Vdly__tb_hdm_authenticated_record__DOT__dut__DOT__state;
    __Vdly__tb_hdm_authenticated_record__DOT__dut__DOT__state = 0;
    CData/*2:0*/ __VdlyDim0__tb_hdm_authenticated_record__DOT__dut__DOT__record_data__v0;
    __VdlyDim0__tb_hdm_authenticated_record__DOT__dut__DOT__record_data__v0 = 0;
    CData/*2:0*/ __VdlyDim0__tb_hdm_authenticated_record__DOT__dut__DOT__record_keep__v0;
    __VdlyDim0__tb_hdm_authenticated_record__DOT__dut__DOT__record_keep__v0 = 0;
    CData/*2:0*/ __VdlyDim0__tb_hdm_authenticated_record__DOT__dut__DOT__record_data__v1;
    __VdlyDim0__tb_hdm_authenticated_record__DOT__dut__DOT__record_data__v1 = 0;
    CData/*2:0*/ __VdlyDim0__tb_hdm_authenticated_record__DOT__dut__DOT__record_keep__v1;
    __VdlyDim0__tb_hdm_authenticated_record__DOT__dut__DOT__record_keep__v1 = 0;
    QData/*63:0*/ __VdlyVal__tb_hdm_authenticated_record__DOT__dut__DOT__record_data__v2;
    __VdlyVal__tb_hdm_authenticated_record__DOT__dut__DOT__record_data__v2 = 0;
    CData/*2:0*/ __VdlyDim0__tb_hdm_authenticated_record__DOT__dut__DOT__record_data__v2;
    __VdlyDim0__tb_hdm_authenticated_record__DOT__dut__DOT__record_data__v2 = 0;
    CData/*7:0*/ __VdlyVal__tb_hdm_authenticated_record__DOT__dut__DOT__record_keep__v2;
    __VdlyVal__tb_hdm_authenticated_record__DOT__dut__DOT__record_keep__v2 = 0;
    CData/*2:0*/ __VdlyDim0__tb_hdm_authenticated_record__DOT__dut__DOT__record_keep__v2;
    __VdlyDim0__tb_hdm_authenticated_record__DOT__dut__DOT__record_keep__v2 = 0;
    CData/*0:0*/ __VdlySet__tb_hdm_authenticated_record__DOT__dut__DOT__record_data__v0;
    __VdlySet__tb_hdm_authenticated_record__DOT__dut__DOT__record_data__v0 = 0;
    CData/*0:0*/ __VdlySet__tb_hdm_authenticated_record__DOT__dut__DOT__record_data__v1;
    __VdlySet__tb_hdm_authenticated_record__DOT__dut__DOT__record_data__v1 = 0;
    CData/*0:0*/ __VdlySet__tb_hdm_authenticated_record__DOT__dut__DOT__record_data__v2;
    __VdlySet__tb_hdm_authenticated_record__DOT__dut__DOT__record_data__v2 = 0;
    CData/*0:0*/ __VdlySet__tb_hdm_authenticated_record__DOT__dut__DOT__record_keep__v2;
    __VdlySet__tb_hdm_authenticated_record__DOT__dut__DOT__record_keep__v2 = 0;
    CData/*0:0*/ __VdlySet__tb_hdm_authenticated_record__DOT__dut__DOT__record_data__v3;
    __VdlySet__tb_hdm_authenticated_record__DOT__dut__DOT__record_data__v3 = 0;
    // Body
    __Vdly__tb_hdm_authenticated_record__DOT__expected_sequence 
        = vlSelfRef.tb_hdm_authenticated_record__DOT__expected_sequence;
    __VdlySet__tb_hdm_authenticated_record__DOT__dut__DOT__record_keep__v2 = 0U;
    __VdlySet__tb_hdm_authenticated_record__DOT__dut__DOT__record_data__v2 = 0U;
    __VdlySet__tb_hdm_authenticated_record__DOT__dut__DOT__record_data__v0 = 0U;
    __VdlySet__tb_hdm_authenticated_record__DOT__dut__DOT__record_data__v1 = 0U;
    __VdlySet__tb_hdm_authenticated_record__DOT__dut__DOT__record_data__v3 = 0U;
    __Vdly__tb_hdm_authenticated_record__DOT__dut__DOT__state 
        = vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__state;
    if (vlSelfRef.tb_hdm_authenticated_record__DOT__rst_n) {
        if (vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__session_fire) {
            vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__active_direction 
                = vlSelfRef.tb_hdm_authenticated_record__DOT__direction_in;
            vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__session_active = 1U;
            vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__active_session_id 
                = vlSelfRef.tb_hdm_authenticated_record__DOT__session_id_in;
            vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__active_stream_id 
                = vlSelfRef.tb_hdm_authenticated_record__DOT__stream_id_in;
            vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__active_epoch 
                = vlSelfRef.tb_hdm_authenticated_record__DOT__epoch_in;
            __Vdly__tb_hdm_authenticated_record__DOT__expected_sequence 
                = vlSelfRef.tb_hdm_authenticated_record__DOT__initial_sequence_in;
        }
        vlSelfRef.tb_hdm_authenticated_record__DOT__record_accepted = 0U;
        if (vlSelfRef.tb_hdm_authenticated_record__DOT__clear_errors) {
            vlSelfRef.tb_hdm_authenticated_record__DOT__error_status = 0U;
        }
        if ((4U & (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__state))) {
            if ((2U & (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__state))) {
                if ((1U & (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__state))) {
                    __Vdly__tb_hdm_authenticated_record__DOT__dut__DOT__state = 0U;
                } else {
                    __VdlyDim0__tb_hdm_authenticated_record__DOT__dut__DOT__record_data__v0 
                        = (7U & (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__scrub_index));
                    __VdlySet__tb_hdm_authenticated_record__DOT__dut__DOT__record_data__v0 = 1U;
                    __VdlyDim0__tb_hdm_authenticated_record__DOT__dut__DOT__record_keep__v0 
                        = (7U & (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__scrub_index));
                    if (((0xffffU & ((IData)(1U) + (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__scrub_index))) 
                         >= (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__scrub_count))) {
                        __Vdly__tb_hdm_authenticated_record__DOT__dut__DOT__state = 0U;
                    } else {
                        vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__scrub_index 
                            = (0xffffU & ((IData)(1U) 
                                          + (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__scrub_index)));
                    }
                }
            } else if ((1U & (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__state))) {
                if (vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__auth_fire) {
                    if ((0U == (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__scrub_count))) {
                        __Vdly__tb_hdm_authenticated_record__DOT__dut__DOT__state = 0U;
                    } else {
                        vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__scrub_index = 0U;
                        __Vdly__tb_hdm_authenticated_record__DOT__dut__DOT__state = 6U;
                    }
                }
            } else if (((IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__data_fire) 
                        & (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__data_last))) {
                __Vdly__tb_hdm_authenticated_record__DOT__dut__DOT__state = 5U;
            }
        } else if ((2U & (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__state))) {
            if ((1U & (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__state))) {
                if (vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__out_fire) {
                    __VdlyDim0__tb_hdm_authenticated_record__DOT__dut__DOT__record_data__v1 
                        = (7U & (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__release_index));
                    __VdlySet__tb_hdm_authenticated_record__DOT__dut__DOT__record_data__v1 = 1U;
                    __VdlyDim0__tb_hdm_authenticated_record__DOT__dut__DOT__record_keep__v1 
                        = (7U & (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__release_index));
                    if (((IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__release_index) 
                         == (0xffffU & ((IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__expected_beats) 
                                        - (IData)(1U))))) {
                        __Vdly__tb_hdm_authenticated_record__DOT__expected_sequence 
                            = (1ULL + vlSelfRef.tb_hdm_authenticated_record__DOT__expected_sequence);
                        __Vdly__tb_hdm_authenticated_record__DOT__dut__DOT__state = 0U;
                    } else {
                        vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__release_index 
                            = (0xffffU & ((IData)(1U) 
                                          + (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__release_index)));
                    }
                }
            } else if (vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__auth_fire) {
                if (vlSelfRef.tb_hdm_authenticated_record__DOT__auth_pass) {
                    vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__release_index = 0U;
                    vlSelfRef.tb_hdm_authenticated_record__DOT__record_accepted = 1U;
                    __Vdly__tb_hdm_authenticated_record__DOT__dut__DOT__state = 3U;
                } else {
                    vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__scrub_index = 0U;
                    vlSelfRef.tb_hdm_authenticated_record__DOT__error_status 
                        = (1U | (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__error_status));
                    vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__scrub_count 
                        = vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__captured_beats;
                    __Vdly__tb_hdm_authenticated_record__DOT__dut__DOT__state = 6U;
                }
            }
        } else if ((1U & (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__state))) {
            if (vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__data_fire) {
                if ((((IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__data_last) 
                      != ((IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__captured_beats) 
                          == (0xffffU & ((IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__expected_beats) 
                                         - (IData)(1U))))) 
                     | ((IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__data_keep) 
                        != (((IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__captured_beats) 
                             == (0xffffU & ((IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__expected_beats) 
                                            - (IData)(1U))))
                             ? (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__expected_final_keep)
                             : 0xffU)))) {
                    vlSelfRef.tb_hdm_authenticated_record__DOT__error_status 
                        = (4U | (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__error_status));
                    vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__scrub_count 
                        = vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__captured_beats;
                    __Vdly__tb_hdm_authenticated_record__DOT__dut__DOT__state 
                        = ((IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__data_last)
                            ? 5U : 4U);
                } else {
                    __VdlyVal__tb_hdm_authenticated_record__DOT__dut__DOT__record_data__v2 
                        = vlSelfRef.tb_hdm_authenticated_record__DOT__data;
                    __VdlyDim0__tb_hdm_authenticated_record__DOT__dut__DOT__record_data__v2 
                        = (7U & (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__captured_beats));
                    __VdlySet__tb_hdm_authenticated_record__DOT__dut__DOT__record_data__v2 = 1U;
                    if (vlSelfRef.tb_hdm_authenticated_record__DOT__data_last) {
                        __Vdly__tb_hdm_authenticated_record__DOT__dut__DOT__state = 2U;
                    }
                    __VdlyVal__tb_hdm_authenticated_record__DOT__dut__DOT__record_keep__v2 
                        = vlSelfRef.tb_hdm_authenticated_record__DOT__data_keep;
                    __VdlyDim0__tb_hdm_authenticated_record__DOT__dut__DOT__record_keep__v2 
                        = (7U & (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__captured_beats));
                    __VdlySet__tb_hdm_authenticated_record__DOT__dut__DOT__record_keep__v2 = 1U;
                    vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__captured_beats 
                        = (0xffffU & ((IData)(1U) + (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__captured_beats)));
                }
            }
        } else {
            vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__captured_beats = 0U;
            vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__scrub_index = 0U;
            vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__release_index = 0U;
            vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__scrub_count = 0U;
            if (vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__record_fire) {
                if (((IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__metadata_session_ok) 
                     & ((IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__metadata_sequence_ok) 
                        & ((IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__metadata_length_ok) 
                           & (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__metadata_nonce_ok))))) {
                    __Vfunc_tb_hdm_authenticated_record__DOT__dut__DOT__beats_for_length__57__length 
                        = vlSelfRef.tb_hdm_authenticated_record__DOT__record_length;
                    __Vfunc_tb_hdm_authenticated_record__DOT__dut__DOT__keep_for_length__58__length 
                        = vlSelfRef.tb_hdm_authenticated_record__DOT__record_length;
                    __Vfunc_tb_hdm_authenticated_record__DOT__dut__DOT__beats_for_length__57__extended_length 
                        = (0x1ffffU & ((IData)(7U) 
                                       + (IData)(__Vfunc_tb_hdm_authenticated_record__DOT__dut__DOT__beats_for_length__57__length)));
                    __Vfunc_tb_hdm_authenticated_record__DOT__dut__DOT__keep_for_length__58__Vfuncout 
                        = ((4U & (IData)(__Vfunc_tb_hdm_authenticated_record__DOT__dut__DOT__keep_for_length__58__length))
                            ? ((2U & (IData)(__Vfunc_tb_hdm_authenticated_record__DOT__dut__DOT__keep_for_length__58__length))
                                ? ((1U & (IData)(__Vfunc_tb_hdm_authenticated_record__DOT__dut__DOT__keep_for_length__58__length))
                                    ? 0x7fU : 0x3fU)
                                : ((1U & (IData)(__Vfunc_tb_hdm_authenticated_record__DOT__dut__DOT__keep_for_length__58__length))
                                    ? 0x1fU : 0xfU))
                            : ((2U & (IData)(__Vfunc_tb_hdm_authenticated_record__DOT__dut__DOT__keep_for_length__58__length))
                                ? ((1U & (IData)(__Vfunc_tb_hdm_authenticated_record__DOT__dut__DOT__keep_for_length__58__length))
                                    ? 7U : 3U) : ((1U 
                                                   & (IData)(__Vfunc_tb_hdm_authenticated_record__DOT__dut__DOT__keep_for_length__58__length))
                                                   ? 1U
                                                   : 0xffU)));
                    __Vfunc_tb_hdm_authenticated_record__DOT__dut__DOT__beats_for_length__57__Vfuncout 
                        = (0xffffU & VL_SHIFTR_III(17,17,32, __Vfunc_tb_hdm_authenticated_record__DOT__dut__DOT__beats_for_length__57__extended_length, 3U));
                    vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__expected_final_keep 
                        = __Vfunc_tb_hdm_authenticated_record__DOT__dut__DOT__keep_for_length__58__Vfuncout;
                    __Vdly__tb_hdm_authenticated_record__DOT__dut__DOT__state = 1U;
                    vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__expected_beats 
                        = __Vfunc_tb_hdm_authenticated_record__DOT__dut__DOT__beats_for_length__57__Vfuncout;
                } else {
                    if ((1U & (~ (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__metadata_session_ok)))) {
                        vlSelfRef.tb_hdm_authenticated_record__DOT__error_status 
                            = (8U | (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__error_status));
                    }
                    __Vdly__tb_hdm_authenticated_record__DOT__dut__DOT__state = 4U;
                    if ((1U & (~ (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__metadata_sequence_ok)))) {
                        vlSelfRef.tb_hdm_authenticated_record__DOT__error_status 
                            = (2U | (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__error_status));
                    }
                    if ((1U & (~ (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__metadata_length_ok)))) {
                        vlSelfRef.tb_hdm_authenticated_record__DOT__error_status 
                            = (4U | (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__error_status));
                    }
                    if ((1U & (~ (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__metadata_nonce_ok)))) {
                        vlSelfRef.tb_hdm_authenticated_record__DOT__error_status 
                            = (0x10U | (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__error_status));
                    }
                }
            }
        }
    } else {
        vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__active_direction = 0U;
        vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__session_active = 0U;
        vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__active_session_id = 0ULL;
        vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__active_stream_id = 0U;
        vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__active_epoch = 0U;
        __Vdly__tb_hdm_authenticated_record__DOT__expected_sequence = 0ULL;
        vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__captured_beats = 0U;
        vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__scrub_index = 0U;
        __Vdly__tb_hdm_authenticated_record__DOT__dut__DOT__state = 0U;
        vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__expected_beats = 0U;
        vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__release_index = 0U;
        vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__scrub_count = 0U;
        vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__expected_final_keep = 0U;
        vlSelfRef.tb_hdm_authenticated_record__DOT__error_status = 0U;
        vlSelfRef.tb_hdm_authenticated_record__DOT__record_accepted = 0U;
        __VdlySet__tb_hdm_authenticated_record__DOT__dut__DOT__record_data__v3 = 1U;
    }
    vlSelfRef.tb_hdm_authenticated_record__DOT__expected_sequence 
        = __Vdly__tb_hdm_authenticated_record__DOT__expected_sequence;
    if (__VdlySet__tb_hdm_authenticated_record__DOT__dut__DOT__record_data__v0) {
        vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__record_keep[__VdlyDim0__tb_hdm_authenticated_record__DOT__dut__DOT__record_keep__v0] = 0U;
        vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__record_data[__VdlyDim0__tb_hdm_authenticated_record__DOT__dut__DOT__record_data__v0] = 0ULL;
    }
    if (__VdlySet__tb_hdm_authenticated_record__DOT__dut__DOT__record_data__v1) {
        vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__record_keep[__VdlyDim0__tb_hdm_authenticated_record__DOT__dut__DOT__record_keep__v1] = 0U;
        vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__record_data[__VdlyDim0__tb_hdm_authenticated_record__DOT__dut__DOT__record_data__v1] = 0ULL;
    }
    if (__VdlySet__tb_hdm_authenticated_record__DOT__dut__DOT__record_keep__v2) {
        vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__record_keep[__VdlyDim0__tb_hdm_authenticated_record__DOT__dut__DOT__record_keep__v2] 
            = __VdlyVal__tb_hdm_authenticated_record__DOT__dut__DOT__record_keep__v2;
    }
    if (__VdlySet__tb_hdm_authenticated_record__DOT__dut__DOT__record_data__v2) {
        vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__record_data[__VdlyDim0__tb_hdm_authenticated_record__DOT__dut__DOT__record_data__v2] 
            = __VdlyVal__tb_hdm_authenticated_record__DOT__dut__DOT__record_data__v2;
    }
    if (__VdlySet__tb_hdm_authenticated_record__DOT__dut__DOT__record_data__v3) {
        vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__record_keep[0U] = 0U;
        vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__record_keep[1U] = 0U;
        vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__record_keep[2U] = 0U;
        vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__record_keep[3U] = 0U;
        vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__record_keep[4U] = 0U;
        vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__record_keep[5U] = 0U;
        vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__record_keep[6U] = 0U;
        vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__record_keep[7U] = 0U;
        vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__record_data[0U] = 0ULL;
        vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__record_data[1U] = 0ULL;
        vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__record_data[2U] = 0ULL;
        vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__record_data[3U] = 0ULL;
        vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__record_data[4U] = 0ULL;
        vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__record_data[5U] = 0ULL;
        vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__record_data[6U] = 0ULL;
        vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__record_data[7U] = 0ULL;
    }
    vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__state 
        = __Vdly__tb_hdm_authenticated_record__DOT__dut__DOT__state;
}

VL_INLINE_OPT void Vtb_hdm_authenticated_record___024root___nba_comb__TOP__0(Vtb_hdm_authenticated_record___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_authenticated_record__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_authenticated_record___024root___nba_comb__TOP__0\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__metadata_length_ok 
        = ((0U != (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__record_length)) 
           & VL_GTES_III(32, 0x40U, (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__record_length)));
}

VL_INLINE_OPT void Vtb_hdm_authenticated_record___024root___nba_comb__TOP__1(Vtb_hdm_authenticated_record___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_authenticated_record__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_authenticated_record___024root___nba_comb__TOP__1\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__metadata_nonce_ok 
        = (0U == (((vlSelfRef.tb_hdm_authenticated_record__DOT__record_nonce[0U] 
                    ^ (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__record_sequence)) 
                   | (vlSelfRef.tb_hdm_authenticated_record__DOT__record_nonce[1U] 
                      ^ (IData)((vlSelfRef.tb_hdm_authenticated_record__DOT__record_sequence 
                                 >> 0x20U)))) | (vlSelfRef.tb_hdm_authenticated_record__DOT__record_nonce[2U] 
                                                 ^ vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__active_epoch)));
    vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__metadata_session_ok 
        = ((vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__active_session_id 
            == vlSelfRef.tb_hdm_authenticated_record__DOT__record_session_id) 
           & ((vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__active_epoch 
               == vlSelfRef.tb_hdm_authenticated_record__DOT__record_epoch) 
              & (((IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__active_direction) 
                  == (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__record_direction)) 
                 & ((IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__active_stream_id) 
                    == (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__record_stream_id)))));
    vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__metadata_sequence_ok 
        = (vlSelfRef.tb_hdm_authenticated_record__DOT__expected_sequence 
           == vlSelfRef.tb_hdm_authenticated_record__DOT__record_sequence);
    vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__session_fire 
        = ((IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__session_valid) 
           & (0U == (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__state)));
    vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__data_fire 
        = ((IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__data_valid) 
           & ((1U == (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__state)) 
              | (4U == (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__state))));
    vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__auth_fire 
        = ((IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__auth_valid) 
           & ((2U == (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__state)) 
              | (5U == (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__state))));
    vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__out_fire 
        = ((3U == (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__state)) 
           & (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__out_ready));
    vlSelfRef.tb_hdm_authenticated_record__DOT__record_ready 
        = ((0U == (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__state)) 
           & ((~ (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__session_valid)) 
              & (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__session_active)));
    vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__record_fire 
        = ((IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__record_valid) 
           & ((0U == (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__state)) 
              & ((~ (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__session_valid)) 
                 & (IData)(vlSelfRef.tb_hdm_authenticated_record__DOT__dut__DOT__session_active))));
}

void Vtb_hdm_authenticated_record___024root___timing_resume(Vtb_hdm_authenticated_record___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_authenticated_record__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_authenticated_record___024root___timing_resume\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1ULL & vlSelfRef.__VactTriggered.word(0U))) {
        vlSelfRef.__VtrigSched_h1ac61723__0.resume(
                                                   "@(posedge tb_hdm_authenticated_record.clk)");
    }
    if ((4ULL & vlSelfRef.__VactTriggered.word(0U))) {
        vlSelfRef.__VtrigSched_h1ac616e4__0.resume(
                                                   "@(negedge tb_hdm_authenticated_record.clk)");
    }
    if ((8ULL & vlSelfRef.__VactTriggered.word(0U))) {
        vlSelfRef.__VdlySched.resume();
    }
}

void Vtb_hdm_authenticated_record___024root___timing_commit(Vtb_hdm_authenticated_record___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_authenticated_record__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_authenticated_record___024root___timing_commit\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((! (1ULL & vlSelfRef.__VactTriggered.word(0U)))) {
        vlSelfRef.__VtrigSched_h1ac61723__0.commit(
                                                   "@(posedge tb_hdm_authenticated_record.clk)");
    }
    if ((! (4ULL & vlSelfRef.__VactTriggered.word(0U)))) {
        vlSelfRef.__VtrigSched_h1ac616e4__0.commit(
                                                   "@(negedge tb_hdm_authenticated_record.clk)");
    }
}

void Vtb_hdm_authenticated_record___024root___eval_triggers__act(Vtb_hdm_authenticated_record___024root* vlSelf);

bool Vtb_hdm_authenticated_record___024root___eval_phase__act(Vtb_hdm_authenticated_record___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_authenticated_record__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_authenticated_record___024root___eval_phase__act\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Init
    VlTriggerVec<4> __VpreTriggered;
    CData/*0:0*/ __VactExecute;
    // Body
    Vtb_hdm_authenticated_record___024root___eval_triggers__act(vlSelf);
    Vtb_hdm_authenticated_record___024root___timing_commit(vlSelf);
    __VactExecute = vlSelfRef.__VactTriggered.any();
    if (__VactExecute) {
        __VpreTriggered.andNot(vlSelfRef.__VactTriggered, vlSelfRef.__VnbaTriggered);
        vlSelfRef.__VnbaTriggered.thisOr(vlSelfRef.__VactTriggered);
        Vtb_hdm_authenticated_record___024root___timing_resume(vlSelf);
        Vtb_hdm_authenticated_record___024root___eval_act(vlSelf);
    }
    return (__VactExecute);
}

bool Vtb_hdm_authenticated_record___024root___eval_phase__nba(Vtb_hdm_authenticated_record___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_authenticated_record__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_authenticated_record___024root___eval_phase__nba\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Init
    CData/*0:0*/ __VnbaExecute;
    // Body
    __VnbaExecute = vlSelfRef.__VnbaTriggered.any();
    if (__VnbaExecute) {
        Vtb_hdm_authenticated_record___024root___eval_nba(vlSelf);
        vlSelfRef.__VnbaTriggered.clear();
    }
    return (__VnbaExecute);
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_hdm_authenticated_record___024root___dump_triggers__nba(Vtb_hdm_authenticated_record___024root* vlSelf);
#endif  // VL_DEBUG
#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_hdm_authenticated_record___024root___dump_triggers__act(Vtb_hdm_authenticated_record___024root* vlSelf);
#endif  // VL_DEBUG

void Vtb_hdm_authenticated_record___024root___eval(Vtb_hdm_authenticated_record___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_authenticated_record__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_authenticated_record___024root___eval\n"); );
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
            Vtb_hdm_authenticated_record___024root___dump_triggers__nba(vlSelf);
#endif
            VL_FATAL_MT("tb/tb_hdm_authenticated_record.sv", 3, "", "NBA region did not converge.");
        }
        __VnbaIterCount = ((IData)(1U) + __VnbaIterCount);
        __VnbaContinue = 0U;
        vlSelfRef.__VactIterCount = 0U;
        vlSelfRef.__VactContinue = 1U;
        while (vlSelfRef.__VactContinue) {
            if (VL_UNLIKELY((0x64U < vlSelfRef.__VactIterCount))) {
#ifdef VL_DEBUG
                Vtb_hdm_authenticated_record___024root___dump_triggers__act(vlSelf);
#endif
                VL_FATAL_MT("tb/tb_hdm_authenticated_record.sv", 3, "", "Active region did not converge.");
            }
            vlSelfRef.__VactIterCount = ((IData)(1U) 
                                         + vlSelfRef.__VactIterCount);
            vlSelfRef.__VactContinue = 0U;
            if (Vtb_hdm_authenticated_record___024root___eval_phase__act(vlSelf)) {
                vlSelfRef.__VactContinue = 1U;
            }
        }
        if (Vtb_hdm_authenticated_record___024root___eval_phase__nba(vlSelf)) {
            __VnbaContinue = 1U;
        }
    }
}

#ifdef VL_DEBUG
void Vtb_hdm_authenticated_record___024root___eval_debug_assertions(Vtb_hdm_authenticated_record___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_authenticated_record__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_authenticated_record___024root___eval_debug_assertions\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
}
#endif  // VL_DEBUG
