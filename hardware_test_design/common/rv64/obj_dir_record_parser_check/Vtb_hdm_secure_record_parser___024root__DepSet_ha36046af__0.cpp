// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_hdm_secure_record_parser.h for the primary calling header

#include "Vtb_hdm_secure_record_parser__pch.h"
#include "Vtb_hdm_secure_record_parser___024root.h"

VlCoroutine Vtb_hdm_secure_record_parser___024root___eval_initial__TOP__Vtiming__0(Vtb_hdm_secure_record_parser___024root* vlSelf);
VlCoroutine Vtb_hdm_secure_record_parser___024root___eval_initial__TOP__Vtiming__1(Vtb_hdm_secure_record_parser___024root* vlSelf);
VlCoroutine Vtb_hdm_secure_record_parser___024root___eval_initial__TOP__Vtiming__2(Vtb_hdm_secure_record_parser___024root* vlSelf);

void Vtb_hdm_secure_record_parser___024root___eval_initial(Vtb_hdm_secure_record_parser___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_secure_record_parser__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_secure_record_parser___024root___eval_initial\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    Vtb_hdm_secure_record_parser___024root___eval_initial__TOP__Vtiming__0(vlSelf);
    Vtb_hdm_secure_record_parser___024root___eval_initial__TOP__Vtiming__1(vlSelf);
    Vtb_hdm_secure_record_parser___024root___eval_initial__TOP__Vtiming__2(vlSelf);
    vlSelfRef.__Vtrigprevexpr___TOP__tb_hdm_secure_record_parser__DOT__clk__0 
        = vlSelfRef.tb_hdm_secure_record_parser__DOT__clk;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_hdm_secure_record_parser__DOT__rst_n__0 
        = vlSelfRef.tb_hdm_secure_record_parser__DOT__rst_n;
}

VL_INLINE_OPT VlCoroutine Vtb_hdm_secure_record_parser___024root___eval_initial__TOP__Vtiming__0(Vtb_hdm_secure_record_parser___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_secure_record_parser__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_secure_record_parser___024root___eval_initial__TOP__Vtiming__0\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Init
    IData/*31:0*/ tb_hdm_secure_record_parser__DOT____Vrepeat0;
    tb_hdm_secure_record_parser__DOT____Vrepeat0 = 0;
    IData/*31:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__wait_cycles__1__count;
    __Vtask_tb_hdm_secure_record_parser__DOT__wait_cycles__1__count = 0;
    IData/*31:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__send_header__2__magic;
    __Vtask_tb_hdm_secure_record_parser__DOT__send_header__2__magic = 0;
    IData/*31:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__send_header__2__payload_length;
    __Vtask_tb_hdm_secure_record_parser__DOT__send_header__2__payload_length = 0;
    QData/*63:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__send_word__3__word;
    __Vtask_tb_hdm_secure_record_parser__DOT__send_word__3__word = 0;
    QData/*63:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__send_word__4__word;
    __Vtask_tb_hdm_secure_record_parser__DOT__send_word__4__word = 0;
    QData/*63:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__send_word__5__word;
    __Vtask_tb_hdm_secure_record_parser__DOT__send_word__5__word = 0;
    QData/*63:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__send_word__6__word;
    __Vtask_tb_hdm_secure_record_parser__DOT__send_word__6__word = 0;
    QData/*63:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__send_word__7__word;
    __Vtask_tb_hdm_secure_record_parser__DOT__send_word__7__word = 0;
    QData/*63:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__send_word__8__word;
    __Vtask_tb_hdm_secure_record_parser__DOT__send_word__8__word = 0;
    QData/*63:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__send_word__9__word;
    __Vtask_tb_hdm_secure_record_parser__DOT__send_word__9__word = 0;
    QData/*63:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__send_word__10__word;
    __Vtask_tb_hdm_secure_record_parser__DOT__send_word__10__word = 0;
    IData/*31:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__wait_cycles__11__count;
    __Vtask_tb_hdm_secure_record_parser__DOT__wait_cycles__11__count = 0;
    std::string __Vtask_tb_hdm_secure_record_parser__DOT__check__12__name;
    CData/*0:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__check__12__condition;
    __Vtask_tb_hdm_secure_record_parser__DOT__check__12__condition = 0;
    std::string __Vtask_tb_hdm_secure_record_parser__DOT__check__13__name;
    CData/*0:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__check__13__condition;
    __Vtask_tb_hdm_secure_record_parser__DOT__check__13__condition = 0;
    std::string __Vtask_tb_hdm_secure_record_parser__DOT__check__14__name;
    CData/*0:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__check__14__condition;
    __Vtask_tb_hdm_secure_record_parser__DOT__check__14__condition = 0;
    std::string __Vtask_tb_hdm_secure_record_parser__DOT__check__15__name;
    CData/*0:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__check__15__condition;
    __Vtask_tb_hdm_secure_record_parser__DOT__check__15__condition = 0;
    std::string __Vtask_tb_hdm_secure_record_parser__DOT__check__16__name;
    CData/*0:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__check__16__condition;
    __Vtask_tb_hdm_secure_record_parser__DOT__check__16__condition = 0;
    std::string __Vtask_tb_hdm_secure_record_parser__DOT__check__17__name;
    CData/*0:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__check__17__condition;
    __Vtask_tb_hdm_secure_record_parser__DOT__check__17__condition = 0;
    std::string __Vtask_tb_hdm_secure_record_parser__DOT__check__18__name;
    CData/*0:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__check__18__condition;
    __Vtask_tb_hdm_secure_record_parser__DOT__check__18__condition = 0;
    std::string __Vtask_tb_hdm_secure_record_parser__DOT__check__19__name;
    CData/*0:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__check__19__condition;
    __Vtask_tb_hdm_secure_record_parser__DOT__check__19__condition = 0;
    std::string __Vtask_tb_hdm_secure_record_parser__DOT__check__20__name;
    CData/*0:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__check__20__condition;
    __Vtask_tb_hdm_secure_record_parser__DOT__check__20__condition = 0;
    std::string __Vtask_tb_hdm_secure_record_parser__DOT__check__21__name;
    CData/*0:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__check__21__condition;
    __Vtask_tb_hdm_secure_record_parser__DOT__check__21__condition = 0;
    std::string __Vtask_tb_hdm_secure_record_parser__DOT__check__22__name;
    CData/*0:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__check__22__condition;
    __Vtask_tb_hdm_secure_record_parser__DOT__check__22__condition = 0;
    IData/*31:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__wait_cycles__23__count;
    __Vtask_tb_hdm_secure_record_parser__DOT__wait_cycles__23__count = 0;
    std::string __Vtask_tb_hdm_secure_record_parser__DOT__check__24__name;
    CData/*0:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__check__24__condition;
    __Vtask_tb_hdm_secure_record_parser__DOT__check__24__condition = 0;
    std::string __Vtask_tb_hdm_secure_record_parser__DOT__check__25__name;
    CData/*0:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__check__25__condition;
    __Vtask_tb_hdm_secure_record_parser__DOT__check__25__condition = 0;
    std::string __Vtask_tb_hdm_secure_record_parser__DOT__check__26__name;
    CData/*0:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__check__26__condition;
    __Vtask_tb_hdm_secure_record_parser__DOT__check__26__condition = 0;
    QData/*63:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__send_word__27__word;
    __Vtask_tb_hdm_secure_record_parser__DOT__send_word__27__word = 0;
    IData/*31:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__wait_cycles__28__count;
    __Vtask_tb_hdm_secure_record_parser__DOT__wait_cycles__28__count = 0;
    std::string __Vtask_tb_hdm_secure_record_parser__DOT__check__29__name;
    CData/*0:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__check__29__condition;
    __Vtask_tb_hdm_secure_record_parser__DOT__check__29__condition = 0;
    std::string __Vtask_tb_hdm_secure_record_parser__DOT__check__30__name;
    CData/*0:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__check__30__condition;
    __Vtask_tb_hdm_secure_record_parser__DOT__check__30__condition = 0;
    std::string __Vtask_tb_hdm_secure_record_parser__DOT__check__31__name;
    CData/*0:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__check__31__condition;
    __Vtask_tb_hdm_secure_record_parser__DOT__check__31__condition = 0;
    QData/*63:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__send_word__32__word;
    __Vtask_tb_hdm_secure_record_parser__DOT__send_word__32__word = 0;
    QData/*63:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__send_word__33__word;
    __Vtask_tb_hdm_secure_record_parser__DOT__send_word__33__word = 0;
    IData/*31:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__wait_cycles__34__count;
    __Vtask_tb_hdm_secure_record_parser__DOT__wait_cycles__34__count = 0;
    std::string __Vtask_tb_hdm_secure_record_parser__DOT__check__35__name;
    CData/*0:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__check__35__condition;
    __Vtask_tb_hdm_secure_record_parser__DOT__check__35__condition = 0;
    std::string __Vtask_tb_hdm_secure_record_parser__DOT__check__36__name;
    CData/*0:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__check__36__condition;
    __Vtask_tb_hdm_secure_record_parser__DOT__check__36__condition = 0;
    std::string __Vtask_tb_hdm_secure_record_parser__DOT__check__37__name;
    CData/*0:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__check__37__condition;
    __Vtask_tb_hdm_secure_record_parser__DOT__check__37__condition = 0;
    IData/*31:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__wait_cycles__38__count;
    __Vtask_tb_hdm_secure_record_parser__DOT__wait_cycles__38__count = 0;
    std::string __Vtask_tb_hdm_secure_record_parser__DOT__check__39__name;
    CData/*0:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__check__39__condition;
    __Vtask_tb_hdm_secure_record_parser__DOT__check__39__condition = 0;
    IData/*31:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__send_header__40__magic;
    __Vtask_tb_hdm_secure_record_parser__DOT__send_header__40__magic = 0;
    IData/*31:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__send_header__40__payload_length;
    __Vtask_tb_hdm_secure_record_parser__DOT__send_header__40__payload_length = 0;
    QData/*63:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__send_word__41__word;
    __Vtask_tb_hdm_secure_record_parser__DOT__send_word__41__word = 0;
    QData/*63:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__send_word__42__word;
    __Vtask_tb_hdm_secure_record_parser__DOT__send_word__42__word = 0;
    QData/*63:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__send_word__43__word;
    __Vtask_tb_hdm_secure_record_parser__DOT__send_word__43__word = 0;
    QData/*63:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__send_word__44__word;
    __Vtask_tb_hdm_secure_record_parser__DOT__send_word__44__word = 0;
    QData/*63:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__send_word__45__word;
    __Vtask_tb_hdm_secure_record_parser__DOT__send_word__45__word = 0;
    QData/*63:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__send_word__46__word;
    __Vtask_tb_hdm_secure_record_parser__DOT__send_word__46__word = 0;
    QData/*63:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__send_word__47__word;
    __Vtask_tb_hdm_secure_record_parser__DOT__send_word__47__word = 0;
    QData/*63:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__send_word__48__word;
    __Vtask_tb_hdm_secure_record_parser__DOT__send_word__48__word = 0;
    IData/*31:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__wait_cycles__49__count;
    __Vtask_tb_hdm_secure_record_parser__DOT__wait_cycles__49__count = 0;
    std::string __Vtask_tb_hdm_secure_record_parser__DOT__check__50__name;
    CData/*0:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__check__50__condition;
    __Vtask_tb_hdm_secure_record_parser__DOT__check__50__condition = 0;
    std::string __Vtask_tb_hdm_secure_record_parser__DOT__check__51__name;
    CData/*0:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__check__51__condition;
    __Vtask_tb_hdm_secure_record_parser__DOT__check__51__condition = 0;
    std::string __Vtask_tb_hdm_secure_record_parser__DOT__check__52__name;
    CData/*0:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__check__52__condition;
    __Vtask_tb_hdm_secure_record_parser__DOT__check__52__condition = 0;
    std::string __Vtask_tb_hdm_secure_record_parser__DOT__check__53__name;
    CData/*0:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__check__53__condition;
    __Vtask_tb_hdm_secure_record_parser__DOT__check__53__condition = 0;
    IData/*31:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__wait_cycles__55__count;
    __Vtask_tb_hdm_secure_record_parser__DOT__wait_cycles__55__count = 0;
    std::string __Vtask_tb_hdm_secure_record_parser__DOT__check__56__name;
    CData/*0:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__check__56__condition;
    __Vtask_tb_hdm_secure_record_parser__DOT__check__56__condition = 0;
    IData/*31:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__send_header__57__magic;
    __Vtask_tb_hdm_secure_record_parser__DOT__send_header__57__magic = 0;
    IData/*31:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__send_header__57__payload_length;
    __Vtask_tb_hdm_secure_record_parser__DOT__send_header__57__payload_length = 0;
    QData/*63:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__send_word__58__word;
    __Vtask_tb_hdm_secure_record_parser__DOT__send_word__58__word = 0;
    QData/*63:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__send_word__59__word;
    __Vtask_tb_hdm_secure_record_parser__DOT__send_word__59__word = 0;
    QData/*63:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__send_word__60__word;
    __Vtask_tb_hdm_secure_record_parser__DOT__send_word__60__word = 0;
    QData/*63:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__send_word__61__word;
    __Vtask_tb_hdm_secure_record_parser__DOT__send_word__61__word = 0;
    QData/*63:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__send_word__62__word;
    __Vtask_tb_hdm_secure_record_parser__DOT__send_word__62__word = 0;
    QData/*63:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__send_word__63__word;
    __Vtask_tb_hdm_secure_record_parser__DOT__send_word__63__word = 0;
    QData/*63:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__send_word__64__word;
    __Vtask_tb_hdm_secure_record_parser__DOT__send_word__64__word = 0;
    QData/*63:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__send_word__65__word;
    __Vtask_tb_hdm_secure_record_parser__DOT__send_word__65__word = 0;
    IData/*31:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__wait_cycles__66__count;
    __Vtask_tb_hdm_secure_record_parser__DOT__wait_cycles__66__count = 0;
    std::string __Vtask_tb_hdm_secure_record_parser__DOT__check__67__name;
    CData/*0:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__check__67__condition;
    __Vtask_tb_hdm_secure_record_parser__DOT__check__67__condition = 0;
    std::string __Vtask_tb_hdm_secure_record_parser__DOT__check__68__name;
    CData/*0:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__check__68__condition;
    __Vtask_tb_hdm_secure_record_parser__DOT__check__68__condition = 0;
    std::string __Vtask_tb_hdm_secure_record_parser__DOT__check__69__name;
    CData/*0:0*/ __Vtask_tb_hdm_secure_record_parser__DOT__check__69__condition;
    __Vtask_tb_hdm_secure_record_parser__DOT__check__69__condition = 0;
    // Body
    vlSelfRef.tb_hdm_secure_record_parser__DOT__clear_error = 0U;
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid = 0U;
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_data = 0ULL;
    vlSelfRef.tb_hdm_secure_record_parser__DOT__record_ready = 0U;
    vlSelfRef.tb_hdm_secure_record_parser__DOT__cipher_ready = 0U;
    vlSelfRef.tb_hdm_secure_record_parser__DOT__tag_ready = 0U;
    tb_hdm_secure_record_parser__DOT____Vrepeat0 = 5U;
    while (VL_LTS_III(32, 0U, tb_hdm_secure_record_parser__DOT____Vrepeat0)) {
        co_await vlSelfRef.__VtrigSched_hb49d1c23__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_hdm_secure_record_parser.clk)", 
                                                             "tb/tb_hdm_secure_record_parser.sv", 
                                                             74);
        tb_hdm_secure_record_parser__DOT____Vrepeat0 
            = (tb_hdm_secure_record_parser__DOT____Vrepeat0 
               - (IData)(1U));
    }
    vlSelfRef.tb_hdm_secure_record_parser__DOT__rst_n = 1U;
    __Vtask_tb_hdm_secure_record_parser__DOT__wait_cycles__1__count = 3U;
    tb_hdm_secure_record_parser__DOT____Vrepeat0 = __Vtask_tb_hdm_secure_record_parser__DOT__wait_cycles__1__count;
    while (VL_LTS_III(32, 0U, tb_hdm_secure_record_parser__DOT____Vrepeat0)) {
        co_await vlSelfRef.__VtrigSched_hb49d1c23__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_hdm_secure_record_parser.clk)", 
                                                             "tb/tb_hdm_secure_record_parser.sv", 
                                                             74);
        tb_hdm_secure_record_parser__DOT____Vrepeat0 
            = (tb_hdm_secure_record_parser__DOT____Vrepeat0 
               - (IData)(1U));
    }
    __Vtask_tb_hdm_secure_record_parser__DOT__send_header__2__payload_length = 0x40U;
    __Vtask_tb_hdm_secure_record_parser__DOT__send_header__2__magic = 0x43584c54U;
    __Vtask_tb_hdm_secure_record_parser__DOT__send_word__3__word 
        = (0x80100000000ULL | (QData)((IData)(__Vtask_tb_hdm_secure_record_parser__DOT__send_header__2__magic)));
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         78);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid = 1U;
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_data 
        = __Vtask_tb_hdm_secure_record_parser__DOT__send_word__3__word;
    while ((1U & (~ (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__in_ready)))) {
        co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                             "tb/tb_hdm_secure_record_parser.sv", 
                                                             81);
    }
    co_await vlSelfRef.__VtrigSched_hb49d1c23__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         82);
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         83);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid = 0U;
    __Vtask_tb_hdm_secure_record_parser__DOT__send_word__4__word = 0x1122334455667788ULL;
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         78);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid = 1U;
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_data 
        = __Vtask_tb_hdm_secure_record_parser__DOT__send_word__4__word;
    while ((1U & (~ (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__in_ready)))) {
        co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                             "tb/tb_hdm_secure_record_parser.sv", 
                                                             81);
    }
    co_await vlSelfRef.__VtrigSched_hb49d1c23__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         82);
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         83);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid = 0U;
    __Vtask_tb_hdm_secure_record_parser__DOT__send_word__5__word = 0x5400000009ULL;
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         78);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid = 1U;
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_data 
        = __Vtask_tb_hdm_secure_record_parser__DOT__send_word__5__word;
    while ((1U & (~ (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__in_ready)))) {
        co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                             "tb/tb_hdm_secure_record_parser.sv", 
                                                             81);
    }
    co_await vlSelfRef.__VtrigSched_hb49d1c23__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         82);
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         83);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid = 0U;
    __Vtask_tb_hdm_secure_record_parser__DOT__send_word__6__word = 5ULL;
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         78);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid = 1U;
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_data 
        = __Vtask_tb_hdm_secure_record_parser__DOT__send_word__6__word;
    while ((1U & (~ (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__in_ready)))) {
        co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                             "tb/tb_hdm_secure_record_parser.sv", 
                                                             81);
    }
    co_await vlSelfRef.__VtrigSched_hb49d1c23__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         82);
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         83);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid = 0U;
    __Vtask_tb_hdm_secure_record_parser__DOT__send_word__7__word 
        = (QData)((IData)(__Vtask_tb_hdm_secure_record_parser__DOT__send_header__2__payload_length));
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         78);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid = 1U;
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_data 
        = __Vtask_tb_hdm_secure_record_parser__DOT__send_word__7__word;
    while ((1U & (~ (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__in_ready)))) {
        co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                             "tb/tb_hdm_secure_record_parser.sv", 
                                                             81);
    }
    co_await vlSelfRef.__VtrigSched_hb49d1c23__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         82);
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         83);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid = 0U;
    __Vtask_tb_hdm_secure_record_parser__DOT__send_word__8__word = 5ULL;
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         78);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid = 1U;
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_data 
        = __Vtask_tb_hdm_secure_record_parser__DOT__send_word__8__word;
    while ((1U & (~ (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__in_ready)))) {
        co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                             "tb/tb_hdm_secure_record_parser.sv", 
                                                             81);
    }
    co_await vlSelfRef.__VtrigSched_hb49d1c23__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         82);
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         83);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid = 0U;
    __Vtask_tb_hdm_secure_record_parser__DOT__send_word__9__word = 9ULL;
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         78);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid = 1U;
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_data 
        = __Vtask_tb_hdm_secure_record_parser__DOT__send_word__9__word;
    while ((1U & (~ (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__in_ready)))) {
        co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                             "tb/tb_hdm_secure_record_parser.sv", 
                                                             81);
    }
    co_await vlSelfRef.__VtrigSched_hb49d1c23__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         82);
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         83);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid = 0U;
    __Vtask_tb_hdm_secure_record_parser__DOT__send_word__10__word = 0ULL;
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         78);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid = 1U;
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_data 
        = __Vtask_tb_hdm_secure_record_parser__DOT__send_word__10__word;
    while ((1U & (~ (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__in_ready)))) {
        co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                             "tb/tb_hdm_secure_record_parser.sv", 
                                                             81);
    }
    co_await vlSelfRef.__VtrigSched_hb49d1c23__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         82);
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         83);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid = 0U;
    __Vtask_tb_hdm_secure_record_parser__DOT__wait_cycles__11__count = 2U;
    tb_hdm_secure_record_parser__DOT____Vrepeat0 = __Vtask_tb_hdm_secure_record_parser__DOT__wait_cycles__11__count;
    while (VL_LTS_III(32, 0U, tb_hdm_secure_record_parser__DOT____Vrepeat0)) {
        co_await vlSelfRef.__VtrigSched_hb49d1c23__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_hdm_secure_record_parser.clk)", 
                                                             "tb/tb_hdm_secure_record_parser.sv", 
                                                             74);
        tb_hdm_secure_record_parser__DOT____Vrepeat0 
            = (tb_hdm_secure_record_parser__DOT____Vrepeat0 
               - (IData)(1U));
    }
    __Vtask_tb_hdm_secure_record_parser__DOT__check__12__condition 
        = (1U == (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__state));
    __Vtask_tb_hdm_secure_record_parser__DOT__check__12__name = 
        std::string{"metadata held while consumer stalled"};
    if (__Vtask_tb_hdm_secure_record_parser__DOT__check__12__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_secure_record_parser__DOT__check__12__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_secure_record_parser__DOT__check__12__name));
        vlSelfRef.tb_hdm_secure_record_parser__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_secure_record_parser__DOT__errors);
    }
    __Vtask_tb_hdm_secure_record_parser__DOT__check__13__condition 
        = (0x1122334455667788ULL == vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__header_word
           [1U]);
    __Vtask_tb_hdm_secure_record_parser__DOT__check__13__name = 
        std::string{"session id parsed"};
    if (__Vtask_tb_hdm_secure_record_parser__DOT__check__13__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_secure_record_parser__DOT__check__13__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_secure_record_parser__DOT__check__13__name));
        vlSelfRef.tb_hdm_secure_record_parser__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_secure_record_parser__DOT__errors);
    }
    __Vtask_tb_hdm_secure_record_parser__DOT__check__14__condition 
        = (9U == (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__header_word
                         [2U]));
    __Vtask_tb_hdm_secure_record_parser__DOT__check__14__name = 
        std::string{"epoch parsed"};
    if (__Vtask_tb_hdm_secure_record_parser__DOT__check__14__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_secure_record_parser__DOT__check__14__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_secure_record_parser__DOT__check__14__name));
        vlSelfRef.tb_hdm_secure_record_parser__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_secure_record_parser__DOT__errors);
    }
    __Vtask_tb_hdm_secure_record_parser__DOT__check__15__condition 
        = (1U & (~ (IData)((vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__header_word
                            [2U] >> 0x20U))));
    __Vtask_tb_hdm_secure_record_parser__DOT__check__15__name = 
        std::string{"direction parsed"};
    if (__Vtask_tb_hdm_secure_record_parser__DOT__check__15__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_secure_record_parser__DOT__check__15__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_secure_record_parser__DOT__check__15__name));
        vlSelfRef.tb_hdm_secure_record_parser__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_secure_record_parser__DOT__errors);
    }
    __Vtask_tb_hdm_secure_record_parser__DOT__check__16__condition 
        = (0x2aU == (0xffffU & (IData)((vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__header_word
                                        [2U] >> 0x21U))));
    __Vtask_tb_hdm_secure_record_parser__DOT__check__16__name = 
        std::string{"stream id parsed"};
    if (__Vtask_tb_hdm_secure_record_parser__DOT__check__16__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_secure_record_parser__DOT__check__16__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_secure_record_parser__DOT__check__16__name));
        vlSelfRef.tb_hdm_secure_record_parser__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_secure_record_parser__DOT__errors);
    }
    __Vtask_tb_hdm_secure_record_parser__DOT__check__17__condition 
        = (5ULL == vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__header_word
           [3U]);
    __Vtask_tb_hdm_secure_record_parser__DOT__check__17__name = 
        std::string{"sequence parsed"};
    if (__Vtask_tb_hdm_secure_record_parser__DOT__check__17__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_secure_record_parser__DOT__check__17__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_secure_record_parser__DOT__check__17__name));
        vlSelfRef.tb_hdm_secure_record_parser__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_secure_record_parser__DOT__errors);
    }
    __Vtask_tb_hdm_secure_record_parser__DOT__check__18__condition 
        = (0x40U == (0xffffU & (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__header_word
                                       [4U])));
    __Vtask_tb_hdm_secure_record_parser__DOT__check__18__name = 
        std::string{"length parsed"};
    if (__Vtask_tb_hdm_secure_record_parser__DOT__check__18__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_secure_record_parser__DOT__check__18__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_secure_record_parser__DOT__check__18__name));
        vlSelfRef.tb_hdm_secure_record_parser__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_secure_record_parser__DOT__errors);
    }
    __Vtask_tb_hdm_secure_record_parser__DOT__check__19__condition 
        = (0U == (((5U ^ (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__header_word
                                 [5U])) | (IData)((
                                                   vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__header_word
                                                   [5U] 
                                                   >> 0x20U))) 
                  | (9U ^ (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__header_word
                                  [6U]))));
    __Vtask_tb_hdm_secure_record_parser__DOT__check__19__name = 
        std::string{"nonce parsed"};
    if (__Vtask_tb_hdm_secure_record_parser__DOT__check__19__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_secure_record_parser__DOT__check__19__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_secure_record_parser__DOT__check__19__name));
        vlSelfRef.tb_hdm_secure_record_parser__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_secure_record_parser__DOT__errors);
    }
    __Vtask_tb_hdm_secure_record_parser__DOT__check__20__condition 
        = (0x80143584c54ULL == vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__header_word
           [0U]);
    __Vtask_tb_hdm_secure_record_parser__DOT__check__20__name = 
        std::string{"AAD preserves first header word"};
    if (__Vtask_tb_hdm_secure_record_parser__DOT__check__20__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_secure_record_parser__DOT__check__20__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_secure_record_parser__DOT__check__20__name));
        vlSelfRef.tb_hdm_secure_record_parser__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_secure_record_parser__DOT__errors);
    }
    __Vtask_tb_hdm_secure_record_parser__DOT__check__21__condition 
        = (0ULL == vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__header_word
           [7U]);
    __Vtask_tb_hdm_secure_record_parser__DOT__check__21__name = 
        std::string{"AAD preserves final header word"};
    if (__Vtask_tb_hdm_secure_record_parser__DOT__check__21__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_secure_record_parser__DOT__check__21__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_secure_record_parser__DOT__check__21__name));
        vlSelfRef.tb_hdm_secure_record_parser__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_secure_record_parser__DOT__errors);
    }
    __Vtask_tb_hdm_secure_record_parser__DOT__check__22__condition 
        = (1U & (~ (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__in_ready)));
    __Vtask_tb_hdm_secure_record_parser__DOT__check__22__name = 
        std::string{"input blocked until metadata accepted"};
    if (__Vtask_tb_hdm_secure_record_parser__DOT__check__22__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_secure_record_parser__DOT__check__22__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_secure_record_parser__DOT__check__22__name));
        vlSelfRef.tb_hdm_secure_record_parser__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_secure_record_parser__DOT__errors);
    }
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         137);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__record_ready = 1U;
    co_await vlSelfRef.__VtrigSched_hb49d1c23__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         139);
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         140);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__record_ready = 0U;
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         144);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid = 1U;
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_data = 0xaaaabbbbccccddddULL;
    __Vtask_tb_hdm_secure_record_parser__DOT__wait_cycles__23__count = 2U;
    tb_hdm_secure_record_parser__DOT____Vrepeat0 = __Vtask_tb_hdm_secure_record_parser__DOT__wait_cycles__23__count;
    while (VL_LTS_III(32, 0U, tb_hdm_secure_record_parser__DOT____Vrepeat0)) {
        co_await vlSelfRef.__VtrigSched_hb49d1c23__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_hdm_secure_record_parser.clk)", 
                                                             "tb/tb_hdm_secure_record_parser.sv", 
                                                             74);
        tb_hdm_secure_record_parser__DOT____Vrepeat0 
            = (tb_hdm_secure_record_parser__DOT____Vrepeat0 
               - (IData)(1U));
    }
    __Vtask_tb_hdm_secure_record_parser__DOT__check__24__condition 
        = (1U & (~ (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__in_ready)));
    __Vtask_tb_hdm_secure_record_parser__DOT__check__24__name = 
        std::string{"cipher backpressure reaches ingress"};
    if (__Vtask_tb_hdm_secure_record_parser__DOT__check__24__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_secure_record_parser__DOT__check__24__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_secure_record_parser__DOT__check__24__name));
        vlSelfRef.tb_hdm_secure_record_parser__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_secure_record_parser__DOT__errors);
    }
    __Vtask_tb_hdm_secure_record_parser__DOT__check__25__condition 
        = vlSelfRef.tb_hdm_secure_record_parser__DOT__cipher_valid;
    __Vtask_tb_hdm_secure_record_parser__DOT__check__25__name = 
        std::string{"stalled ciphertext is presented"};
    if (__Vtask_tb_hdm_secure_record_parser__DOT__check__25__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_secure_record_parser__DOT__check__25__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_secure_record_parser__DOT__check__25__name));
        vlSelfRef.tb_hdm_secure_record_parser__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_secure_record_parser__DOT__errors);
    }
    __Vtask_tb_hdm_secure_record_parser__DOT__check__26__condition 
        = (1U & (~ ((2U == (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__state)) 
                    & (1U == (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__cipher_words_remaining)))));
    __Vtask_tb_hdm_secure_record_parser__DOT__check__26__name = 
        std::string{"first ciphertext beat is not last"};
    if (__Vtask_tb_hdm_secure_record_parser__DOT__check__26__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_secure_record_parser__DOT__check__26__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_secure_record_parser__DOT__check__26__name));
        vlSelfRef.tb_hdm_secure_record_parser__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_secure_record_parser__DOT__errors);
    }
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         151);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__cipher_ready = 1U;
    co_await vlSelfRef.__VtrigSched_hb49d1c23__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         153);
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         154);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid = 0U;
    __Vtask_tb_hdm_secure_record_parser__DOT__send_word__27__word = 0x1111222233334401ULL;
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         78);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid = 1U;
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_data 
        = __Vtask_tb_hdm_secure_record_parser__DOT__send_word__27__word;
    while ((1U & (~ (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__in_ready)))) {
        co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                             "tb/tb_hdm_secure_record_parser.sv", 
                                                             81);
    }
    co_await vlSelfRef.__VtrigSched_hb49d1c23__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         82);
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         83);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid = 0U;
    __Vtask_tb_hdm_secure_record_parser__DOT__send_word__27__word = 0x1111222233334402ULL;
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         78);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid = 1U;
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_data 
        = __Vtask_tb_hdm_secure_record_parser__DOT__send_word__27__word;
    while ((1U & (~ (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__in_ready)))) {
        co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                             "tb/tb_hdm_secure_record_parser.sv", 
                                                             81);
    }
    co_await vlSelfRef.__VtrigSched_hb49d1c23__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         82);
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         83);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid = 0U;
    __Vtask_tb_hdm_secure_record_parser__DOT__send_word__27__word = 0x1111222233334403ULL;
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         78);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid = 1U;
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_data 
        = __Vtask_tb_hdm_secure_record_parser__DOT__send_word__27__word;
    while ((1U & (~ (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__in_ready)))) {
        co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                             "tb/tb_hdm_secure_record_parser.sv", 
                                                             81);
    }
    co_await vlSelfRef.__VtrigSched_hb49d1c23__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         82);
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         83);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid = 0U;
    __Vtask_tb_hdm_secure_record_parser__DOT__send_word__27__word = 0x1111222233334404ULL;
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         78);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid = 1U;
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_data 
        = __Vtask_tb_hdm_secure_record_parser__DOT__send_word__27__word;
    while ((1U & (~ (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__in_ready)))) {
        co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                             "tb/tb_hdm_secure_record_parser.sv", 
                                                             81);
    }
    co_await vlSelfRef.__VtrigSched_hb49d1c23__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         82);
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         83);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid = 0U;
    __Vtask_tb_hdm_secure_record_parser__DOT__send_word__27__word = 0x1111222233334405ULL;
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         78);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid = 1U;
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_data 
        = __Vtask_tb_hdm_secure_record_parser__DOT__send_word__27__word;
    while ((1U & (~ (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__in_ready)))) {
        co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                             "tb/tb_hdm_secure_record_parser.sv", 
                                                             81);
    }
    co_await vlSelfRef.__VtrigSched_hb49d1c23__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         82);
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         83);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid = 0U;
    __Vtask_tb_hdm_secure_record_parser__DOT__send_word__27__word = 0x1111222233334406ULL;
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         78);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid = 1U;
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_data 
        = __Vtask_tb_hdm_secure_record_parser__DOT__send_word__27__word;
    while ((1U & (~ (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__in_ready)))) {
        co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                             "tb/tb_hdm_secure_record_parser.sv", 
                                                             81);
    }
    co_await vlSelfRef.__VtrigSched_hb49d1c23__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         82);
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         83);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid = 0U;
    __Vtask_tb_hdm_secure_record_parser__DOT__send_word__27__word = 0x1111222233334407ULL;
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         78);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid = 1U;
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_data 
        = __Vtask_tb_hdm_secure_record_parser__DOT__send_word__27__word;
    while ((1U & (~ (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__in_ready)))) {
        co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                             "tb/tb_hdm_secure_record_parser.sv", 
                                                             81);
    }
    co_await vlSelfRef.__VtrigSched_hb49d1c23__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         82);
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         83);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid = 0U;
    __Vtask_tb_hdm_secure_record_parser__DOT__wait_cycles__28__count = 1U;
    tb_hdm_secure_record_parser__DOT____Vrepeat0 = __Vtask_tb_hdm_secure_record_parser__DOT__wait_cycles__28__count;
    while (VL_LTS_III(32, 0U, tb_hdm_secure_record_parser__DOT____Vrepeat0)) {
        co_await vlSelfRef.__VtrigSched_hb49d1c23__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_hdm_secure_record_parser.clk)", 
                                                             "tb/tb_hdm_secure_record_parser.sv", 
                                                             74);
        tb_hdm_secure_record_parser__DOT____Vrepeat0 
            = (tb_hdm_secure_record_parser__DOT____Vrepeat0 
               - (IData)(1U));
    }
    __Vtask_tb_hdm_secure_record_parser__DOT__check__29__condition 
        = (8U == vlSelfRef.tb_hdm_secure_record_parser__DOT__cipher_beats);
    __Vtask_tb_hdm_secure_record_parser__DOT__check__29__name = 
        std::string{"eight ciphertext beats transferred"};
    if (__Vtask_tb_hdm_secure_record_parser__DOT__check__29__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_secure_record_parser__DOT__check__29__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_secure_record_parser__DOT__check__29__name));
        vlSelfRef.tb_hdm_secure_record_parser__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_secure_record_parser__DOT__errors);
    }
    __Vtask_tb_hdm_secure_record_parser__DOT__check__30__condition 
        = ((0xaaaabbbbccccddddULL == vlSelfRef.tb_hdm_secure_record_parser__DOT__captured_cipher
            [0U]) & (0x1111222233334407ULL == vlSelfRef.tb_hdm_secure_record_parser__DOT__captured_cipher
                     [7U]));
    __Vtask_tb_hdm_secure_record_parser__DOT__check__30__name = 
        std::string{"ciphertext data preserved"};
    if (__Vtask_tb_hdm_secure_record_parser__DOT__check__30__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_secure_record_parser__DOT__check__30__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_secure_record_parser__DOT__check__30__name));
        vlSelfRef.tb_hdm_secure_record_parser__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_secure_record_parser__DOT__errors);
    }
    __Vtask_tb_hdm_secure_record_parser__DOT__check__31__condition 
        = ((~ vlSelfRef.tb_hdm_secure_record_parser__DOT__captured_last
            [0U]) & vlSelfRef.tb_hdm_secure_record_parser__DOT__captured_last
           [7U]);
    __Vtask_tb_hdm_secure_record_parser__DOT__check__31__name = 
        std::string{"ciphertext last framing preserved"};
    if (__Vtask_tb_hdm_secure_record_parser__DOT__check__31__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_secure_record_parser__DOT__check__31__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_secure_record_parser__DOT__check__31__name));
        vlSelfRef.tb_hdm_secure_record_parser__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_secure_record_parser__DOT__errors);
    }
    vlSelfRef.tb_hdm_secure_record_parser__DOT__tag_ready = 0U;
    __Vtask_tb_hdm_secure_record_parser__DOT__send_word__32__word = 0x123456789abcdefULL;
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         78);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid = 1U;
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_data 
        = __Vtask_tb_hdm_secure_record_parser__DOT__send_word__32__word;
    while ((1U & (~ (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__in_ready)))) {
        co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                             "tb/tb_hdm_secure_record_parser.sv", 
                                                             81);
    }
    co_await vlSelfRef.__VtrigSched_hb49d1c23__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         82);
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         83);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid = 0U;
    __Vtask_tb_hdm_secure_record_parser__DOT__send_word__33__word = 0xfedcba9876543210ULL;
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         78);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid = 1U;
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_data 
        = __Vtask_tb_hdm_secure_record_parser__DOT__send_word__33__word;
    while ((1U & (~ (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__in_ready)))) {
        co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                             "tb/tb_hdm_secure_record_parser.sv", 
                                                             81);
    }
    co_await vlSelfRef.__VtrigSched_hb49d1c23__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         82);
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         83);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid = 0U;
    __Vtask_tb_hdm_secure_record_parser__DOT__wait_cycles__34__count = 2U;
    tb_hdm_secure_record_parser__DOT____Vrepeat0 = __Vtask_tb_hdm_secure_record_parser__DOT__wait_cycles__34__count;
    while (VL_LTS_III(32, 0U, tb_hdm_secure_record_parser__DOT____Vrepeat0)) {
        co_await vlSelfRef.__VtrigSched_hb49d1c23__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_hdm_secure_record_parser.clk)", 
                                                             "tb/tb_hdm_secure_record_parser.sv", 
                                                             74);
        tb_hdm_secure_record_parser__DOT____Vrepeat0 
            = (tb_hdm_secure_record_parser__DOT____Vrepeat0 
               - (IData)(1U));
    }
    __Vtask_tb_hdm_secure_record_parser__DOT__check__35__condition 
        = (5U == (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__state));
    __Vtask_tb_hdm_secure_record_parser__DOT__check__35__name = 
        std::string{"tag held while consumer stalled"};
    if (__Vtask_tb_hdm_secure_record_parser__DOT__check__35__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_secure_record_parser__DOT__check__35__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_secure_record_parser__DOT__check__35__name));
        vlSelfRef.tb_hdm_secure_record_parser__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_secure_record_parser__DOT__errors);
    }
    __Vtask_tb_hdm_secure_record_parser__DOT__check__36__condition 
        = (0U == ((((0x89abcdefU ^ vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__captured_tag[0U]) 
                    | (0x1234567U ^ vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__captured_tag[1U])) 
                   | (0x76543210U ^ vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__captured_tag[2U])) 
                  | (0xfedcba98U ^ vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__captured_tag[3U])));
    __Vtask_tb_hdm_secure_record_parser__DOT__check__36__name = 
        std::string{"tag words assembled"};
    if (__Vtask_tb_hdm_secure_record_parser__DOT__check__36__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_secure_record_parser__DOT__check__36__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_secure_record_parser__DOT__check__36__name));
        vlSelfRef.tb_hdm_secure_record_parser__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_secure_record_parser__DOT__errors);
    }
    __Vtask_tb_hdm_secure_record_parser__DOT__check__37__condition 
        = (1U & (~ (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__in_ready)));
    __Vtask_tb_hdm_secure_record_parser__DOT__check__37__name = 
        std::string{"new record blocked until tag accepted"};
    if (__Vtask_tb_hdm_secure_record_parser__DOT__check__37__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_secure_record_parser__DOT__check__37__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_secure_record_parser__DOT__check__37__name));
        vlSelfRef.tb_hdm_secure_record_parser__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_secure_record_parser__DOT__errors);
    }
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         175);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__tag_ready = 1U;
    co_await vlSelfRef.__VtrigSched_hb49d1c23__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         177);
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         178);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__tag_ready = 0U;
    __Vtask_tb_hdm_secure_record_parser__DOT__wait_cycles__38__count = 1U;
    tb_hdm_secure_record_parser__DOT____Vrepeat0 = __Vtask_tb_hdm_secure_record_parser__DOT__wait_cycles__38__count;
    while (VL_LTS_III(32, 0U, tb_hdm_secure_record_parser__DOT____Vrepeat0)) {
        co_await vlSelfRef.__VtrigSched_hb49d1c23__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_hdm_secure_record_parser.clk)", 
                                                             "tb/tb_hdm_secure_record_parser.sv", 
                                                             74);
        tb_hdm_secure_record_parser__DOT____Vrepeat0 
            = (tb_hdm_secure_record_parser__DOT____Vrepeat0 
               - (IData)(1U));
    }
    __Vtask_tb_hdm_secure_record_parser__DOT__check__39__condition 
        = vlSelfRef.tb_hdm_secure_record_parser__DOT__in_ready;
    __Vtask_tb_hdm_secure_record_parser__DOT__check__39__name = 
        std::string{"parser returns to header state"};
    if (__Vtask_tb_hdm_secure_record_parser__DOT__check__39__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_secure_record_parser__DOT__check__39__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_secure_record_parser__DOT__check__39__name));
        vlSelfRef.tb_hdm_secure_record_parser__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_secure_record_parser__DOT__errors);
    }
    __Vtask_tb_hdm_secure_record_parser__DOT__send_header__40__payload_length = 0x40U;
    __Vtask_tb_hdm_secure_record_parser__DOT__send_header__40__magic = 0xdeadbeefU;
    __Vtask_tb_hdm_secure_record_parser__DOT__send_word__41__word 
        = (0x80100000000ULL | (QData)((IData)(__Vtask_tb_hdm_secure_record_parser__DOT__send_header__40__magic)));
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         78);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid = 1U;
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_data 
        = __Vtask_tb_hdm_secure_record_parser__DOT__send_word__41__word;
    while ((1U & (~ (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__in_ready)))) {
        co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                             "tb/tb_hdm_secure_record_parser.sv", 
                                                             81);
    }
    co_await vlSelfRef.__VtrigSched_hb49d1c23__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         82);
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         83);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid = 0U;
    __Vtask_tb_hdm_secure_record_parser__DOT__send_word__42__word = 0x1122334455667788ULL;
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         78);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid = 1U;
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_data 
        = __Vtask_tb_hdm_secure_record_parser__DOT__send_word__42__word;
    while ((1U & (~ (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__in_ready)))) {
        co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                             "tb/tb_hdm_secure_record_parser.sv", 
                                                             81);
    }
    co_await vlSelfRef.__VtrigSched_hb49d1c23__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         82);
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         83);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid = 0U;
    __Vtask_tb_hdm_secure_record_parser__DOT__send_word__43__word = 0x5400000009ULL;
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         78);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid = 1U;
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_data 
        = __Vtask_tb_hdm_secure_record_parser__DOT__send_word__43__word;
    while ((1U & (~ (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__in_ready)))) {
        co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                             "tb/tb_hdm_secure_record_parser.sv", 
                                                             81);
    }
    co_await vlSelfRef.__VtrigSched_hb49d1c23__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         82);
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         83);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid = 0U;
    __Vtask_tb_hdm_secure_record_parser__DOT__send_word__44__word = 5ULL;
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         78);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid = 1U;
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_data 
        = __Vtask_tb_hdm_secure_record_parser__DOT__send_word__44__word;
    while ((1U & (~ (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__in_ready)))) {
        co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                             "tb/tb_hdm_secure_record_parser.sv", 
                                                             81);
    }
    co_await vlSelfRef.__VtrigSched_hb49d1c23__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         82);
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         83);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid = 0U;
    __Vtask_tb_hdm_secure_record_parser__DOT__send_word__45__word 
        = (QData)((IData)(__Vtask_tb_hdm_secure_record_parser__DOT__send_header__40__payload_length));
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         78);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid = 1U;
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_data 
        = __Vtask_tb_hdm_secure_record_parser__DOT__send_word__45__word;
    while ((1U & (~ (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__in_ready)))) {
        co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                             "tb/tb_hdm_secure_record_parser.sv", 
                                                             81);
    }
    co_await vlSelfRef.__VtrigSched_hb49d1c23__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         82);
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         83);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid = 0U;
    __Vtask_tb_hdm_secure_record_parser__DOT__send_word__46__word = 5ULL;
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         78);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid = 1U;
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_data 
        = __Vtask_tb_hdm_secure_record_parser__DOT__send_word__46__word;
    while ((1U & (~ (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__in_ready)))) {
        co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                             "tb/tb_hdm_secure_record_parser.sv", 
                                                             81);
    }
    co_await vlSelfRef.__VtrigSched_hb49d1c23__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         82);
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         83);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid = 0U;
    __Vtask_tb_hdm_secure_record_parser__DOT__send_word__47__word = 9ULL;
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         78);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid = 1U;
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_data 
        = __Vtask_tb_hdm_secure_record_parser__DOT__send_word__47__word;
    while ((1U & (~ (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__in_ready)))) {
        co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                             "tb/tb_hdm_secure_record_parser.sv", 
                                                             81);
    }
    co_await vlSelfRef.__VtrigSched_hb49d1c23__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         82);
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         83);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid = 0U;
    __Vtask_tb_hdm_secure_record_parser__DOT__send_word__48__word = 0ULL;
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         78);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid = 1U;
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_data 
        = __Vtask_tb_hdm_secure_record_parser__DOT__send_word__48__word;
    while ((1U & (~ (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__in_ready)))) {
        co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                             "tb/tb_hdm_secure_record_parser.sv", 
                                                             81);
    }
    co_await vlSelfRef.__VtrigSched_hb49d1c23__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         82);
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         83);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid = 0U;
    __Vtask_tb_hdm_secure_record_parser__DOT__wait_cycles__49__count = 2U;
    tb_hdm_secure_record_parser__DOT____Vrepeat0 = __Vtask_tb_hdm_secure_record_parser__DOT__wait_cycles__49__count;
    while (VL_LTS_III(32, 0U, tb_hdm_secure_record_parser__DOT____Vrepeat0)) {
        co_await vlSelfRef.__VtrigSched_hb49d1c23__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_hdm_secure_record_parser.clk)", 
                                                             "tb/tb_hdm_secure_record_parser.sv", 
                                                             74);
        tb_hdm_secure_record_parser__DOT____Vrepeat0 
            = (tb_hdm_secure_record_parser__DOT____Vrepeat0 
               - (IData)(1U));
    }
    __Vtask_tb_hdm_secure_record_parser__DOT__check__50__condition 
        = (6U == (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__state));
    __Vtask_tb_hdm_secure_record_parser__DOT__check__50__name = 
        std::string{"bad magic sets fatal error"};
    if (__Vtask_tb_hdm_secure_record_parser__DOT__check__50__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_secure_record_parser__DOT__check__50__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_secure_record_parser__DOT__check__50__name));
        vlSelfRef.tb_hdm_secure_record_parser__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_secure_record_parser__DOT__errors);
    }
    __Vtask_tb_hdm_secure_record_parser__DOT__check__51__condition 
        = (1U & (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__error_status));
    __Vtask_tb_hdm_secure_record_parser__DOT__check__51__name = 
        std::string{"bad magic sets header error"};
    if (__Vtask_tb_hdm_secure_record_parser__DOT__check__51__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_secure_record_parser__DOT__check__51__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_secure_record_parser__DOT__check__51__name));
        vlSelfRef.tb_hdm_secure_record_parser__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_secure_record_parser__DOT__errors);
    }
    __Vtask_tb_hdm_secure_record_parser__DOT__check__52__condition 
        = (1U & (~ (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__in_ready)));
    __Vtask_tb_hdm_secure_record_parser__DOT__check__52__name = 
        std::string{"fatal parser accepts no more input"};
    if (__Vtask_tb_hdm_secure_record_parser__DOT__check__52__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_secure_record_parser__DOT__check__52__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_secure_record_parser__DOT__check__52__name));
        vlSelfRef.tb_hdm_secure_record_parser__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_secure_record_parser__DOT__errors);
    }
    __Vtask_tb_hdm_secure_record_parser__DOT__check__53__condition 
        = (1U != (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__state));
    __Vtask_tb_hdm_secure_record_parser__DOT__check__53__name = 
        std::string{"bad header emits no metadata"};
    if (__Vtask_tb_hdm_secure_record_parser__DOT__check__53__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_secure_record_parser__DOT__check__53__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_secure_record_parser__DOT__check__53__name));
        vlSelfRef.tb_hdm_secure_record_parser__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_secure_record_parser__DOT__errors);
    }
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         102);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__clear_error = 1U;
    co_await vlSelfRef.__VtrigSched_hb49d1c23__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         104);
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         105);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__clear_error = 0U;
    __Vtask_tb_hdm_secure_record_parser__DOT__wait_cycles__55__count = 1U;
    tb_hdm_secure_record_parser__DOT____Vrepeat0 = __Vtask_tb_hdm_secure_record_parser__DOT__wait_cycles__55__count;
    while (VL_LTS_III(32, 0U, tb_hdm_secure_record_parser__DOT____Vrepeat0)) {
        co_await vlSelfRef.__VtrigSched_hb49d1c23__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_hdm_secure_record_parser.clk)", 
                                                             "tb/tb_hdm_secure_record_parser.sv", 
                                                             74);
        tb_hdm_secure_record_parser__DOT____Vrepeat0 
            = (tb_hdm_secure_record_parser__DOT____Vrepeat0 
               - (IData)(1U));
    }
    __Vtask_tb_hdm_secure_record_parser__DOT__check__56__condition 
        = ((6U != (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__state)) 
           & (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__in_ready));
    __Vtask_tb_hdm_secure_record_parser__DOT__check__56__name = 
        std::string{"explicit clear rearms parser"};
    if (__Vtask_tb_hdm_secure_record_parser__DOT__check__56__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_secure_record_parser__DOT__check__56__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_secure_record_parser__DOT__check__56__name));
        vlSelfRef.tb_hdm_secure_record_parser__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_secure_record_parser__DOT__errors);
    }
    __Vtask_tb_hdm_secure_record_parser__DOT__send_header__57__payload_length = 0x10U;
    __Vtask_tb_hdm_secure_record_parser__DOT__send_header__57__magic = 0x43584c54U;
    __Vtask_tb_hdm_secure_record_parser__DOT__send_word__58__word 
        = (0x80100000000ULL | (QData)((IData)(__Vtask_tb_hdm_secure_record_parser__DOT__send_header__57__magic)));
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         78);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid = 1U;
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_data 
        = __Vtask_tb_hdm_secure_record_parser__DOT__send_word__58__word;
    while ((1U & (~ (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__in_ready)))) {
        co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                             "tb/tb_hdm_secure_record_parser.sv", 
                                                             81);
    }
    co_await vlSelfRef.__VtrigSched_hb49d1c23__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         82);
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         83);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid = 0U;
    __Vtask_tb_hdm_secure_record_parser__DOT__send_word__59__word = 0x1122334455667788ULL;
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         78);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid = 1U;
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_data 
        = __Vtask_tb_hdm_secure_record_parser__DOT__send_word__59__word;
    while ((1U & (~ (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__in_ready)))) {
        co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                             "tb/tb_hdm_secure_record_parser.sv", 
                                                             81);
    }
    co_await vlSelfRef.__VtrigSched_hb49d1c23__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         82);
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         83);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid = 0U;
    __Vtask_tb_hdm_secure_record_parser__DOT__send_word__60__word = 0x5400000009ULL;
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         78);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid = 1U;
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_data 
        = __Vtask_tb_hdm_secure_record_parser__DOT__send_word__60__word;
    while ((1U & (~ (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__in_ready)))) {
        co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                             "tb/tb_hdm_secure_record_parser.sv", 
                                                             81);
    }
    co_await vlSelfRef.__VtrigSched_hb49d1c23__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         82);
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         83);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid = 0U;
    __Vtask_tb_hdm_secure_record_parser__DOT__send_word__61__word = 5ULL;
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         78);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid = 1U;
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_data 
        = __Vtask_tb_hdm_secure_record_parser__DOT__send_word__61__word;
    while ((1U & (~ (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__in_ready)))) {
        co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                             "tb/tb_hdm_secure_record_parser.sv", 
                                                             81);
    }
    co_await vlSelfRef.__VtrigSched_hb49d1c23__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         82);
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         83);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid = 0U;
    __Vtask_tb_hdm_secure_record_parser__DOT__send_word__62__word 
        = (QData)((IData)(__Vtask_tb_hdm_secure_record_parser__DOT__send_header__57__payload_length));
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         78);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid = 1U;
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_data 
        = __Vtask_tb_hdm_secure_record_parser__DOT__send_word__62__word;
    while ((1U & (~ (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__in_ready)))) {
        co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                             "tb/tb_hdm_secure_record_parser.sv", 
                                                             81);
    }
    co_await vlSelfRef.__VtrigSched_hb49d1c23__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         82);
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         83);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid = 0U;
    __Vtask_tb_hdm_secure_record_parser__DOT__send_word__63__word = 5ULL;
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         78);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid = 1U;
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_data 
        = __Vtask_tb_hdm_secure_record_parser__DOT__send_word__63__word;
    while ((1U & (~ (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__in_ready)))) {
        co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                             "tb/tb_hdm_secure_record_parser.sv", 
                                                             81);
    }
    co_await vlSelfRef.__VtrigSched_hb49d1c23__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         82);
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         83);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid = 0U;
    __Vtask_tb_hdm_secure_record_parser__DOT__send_word__64__word = 9ULL;
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         78);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid = 1U;
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_data 
        = __Vtask_tb_hdm_secure_record_parser__DOT__send_word__64__word;
    while ((1U & (~ (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__in_ready)))) {
        co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                             "tb/tb_hdm_secure_record_parser.sv", 
                                                             81);
    }
    co_await vlSelfRef.__VtrigSched_hb49d1c23__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         82);
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         83);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid = 0U;
    __Vtask_tb_hdm_secure_record_parser__DOT__send_word__65__word = 0ULL;
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         78);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid = 1U;
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_data 
        = __Vtask_tb_hdm_secure_record_parser__DOT__send_word__65__word;
    while ((1U & (~ (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__in_ready)))) {
        co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                             "tb/tb_hdm_secure_record_parser.sv", 
                                                             81);
    }
    co_await vlSelfRef.__VtrigSched_hb49d1c23__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         82);
    co_await vlSelfRef.__VtrigSched_hb49d1be4__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_hdm_secure_record_parser.clk)", 
                                                         "tb/tb_hdm_secure_record_parser.sv", 
                                                         83);
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid = 0U;
    __Vtask_tb_hdm_secure_record_parser__DOT__wait_cycles__66__count = 2U;
    tb_hdm_secure_record_parser__DOT____Vrepeat0 = __Vtask_tb_hdm_secure_record_parser__DOT__wait_cycles__66__count;
    while (VL_LTS_III(32, 0U, tb_hdm_secure_record_parser__DOT____Vrepeat0)) {
        co_await vlSelfRef.__VtrigSched_hb49d1c23__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_hdm_secure_record_parser.clk)", 
                                                             "tb/tb_hdm_secure_record_parser.sv", 
                                                             74);
        tb_hdm_secure_record_parser__DOT____Vrepeat0 
            = (tb_hdm_secure_record_parser__DOT____Vrepeat0 
               - (IData)(1U));
    }
    __Vtask_tb_hdm_secure_record_parser__DOT__check__67__condition 
        = (6U == (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__state));
    __Vtask_tb_hdm_secure_record_parser__DOT__check__67__name = 
        std::string{"misaligned length fails closed"};
    if (__Vtask_tb_hdm_secure_record_parser__DOT__check__67__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_secure_record_parser__DOT__check__67__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_secure_record_parser__DOT__check__67__name));
        vlSelfRef.tb_hdm_secure_record_parser__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_secure_record_parser__DOT__errors);
    }
    __Vtask_tb_hdm_secure_record_parser__DOT__check__68__condition 
        = (1U & ((IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__error_status) 
                 >> 1U));
    __Vtask_tb_hdm_secure_record_parser__DOT__check__68__name = 
        std::string{"misaligned length sets length error"};
    if (__Vtask_tb_hdm_secure_record_parser__DOT__check__68__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_secure_record_parser__DOT__check__68__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_secure_record_parser__DOT__check__68__name));
        vlSelfRef.tb_hdm_secure_record_parser__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_secure_record_parser__DOT__errors);
    }
    __Vtask_tb_hdm_secure_record_parser__DOT__check__69__condition 
        = (8U == vlSelfRef.tb_hdm_secure_record_parser__DOT__cipher_beats);
    __Vtask_tb_hdm_secure_record_parser__DOT__check__69__name = 
        std::string{"invalid length emits no additional ciphertext"};
    if (__Vtask_tb_hdm_secure_record_parser__DOT__check__69__condition) {
        VL_WRITEF_NX("PASS: %@\n",0,-1,&(__Vtask_tb_hdm_secure_record_parser__DOT__check__69__name));
    } else {
        VL_WRITEF_NX("FAIL: %@\n",0,-1,&(__Vtask_tb_hdm_secure_record_parser__DOT__check__69__name));
        vlSelfRef.tb_hdm_secure_record_parser__DOT__errors 
            = ((IData)(1U) + vlSelfRef.tb_hdm_secure_record_parser__DOT__errors);
    }
    if ((0U == vlSelfRef.tb_hdm_secure_record_parser__DOT__errors)) {
        VL_WRITEF_NX("ALL hdm_secure_record_parser TESTS PASSED\n",0);
    } else {
        VL_WRITEF_NX("%0d hdm_secure_record_parser TESTS FAILED\n",0,
                     32,vlSelfRef.tb_hdm_secure_record_parser__DOT__errors);
    }
    VL_FINISH_MT("tb/tb_hdm_secure_record_parser.sv", 205, "");
}

VL_INLINE_OPT VlCoroutine Vtb_hdm_secure_record_parser___024root___eval_initial__TOP__Vtiming__1(Vtb_hdm_secure_record_parser___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_secure_record_parser__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_secure_record_parser___024root___eval_initial__TOP__Vtiming__1\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    co_await vlSelfRef.__VdlySched.delay(0x5f5e100ULL, 
                                         nullptr, "tb/tb_hdm_secure_record_parser.sv", 
                                         209);
    VL_WRITEF_NX("TIMEOUT\n",0);
    VL_FINISH_MT("tb/tb_hdm_secure_record_parser.sv", 211, "");
}

VL_INLINE_OPT VlCoroutine Vtb_hdm_secure_record_parser___024root___eval_initial__TOP__Vtiming__2(Vtb_hdm_secure_record_parser___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_secure_record_parser__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_secure_record_parser___024root___eval_initial__TOP__Vtiming__2\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    while (1U) {
        co_await vlSelfRef.__VdlySched.delay(0x7d0ULL, 
                                             nullptr, 
                                             "tb/tb_hdm_secure_record_parser.sv", 
                                             13);
        vlSelfRef.tb_hdm_secure_record_parser__DOT__clk 
            = (1U & (~ (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__clk)));
    }
}

void Vtb_hdm_secure_record_parser___024root___act_comb__TOP__0(Vtb_hdm_secure_record_parser___024root* vlSelf);

void Vtb_hdm_secure_record_parser___024root___eval_act(Vtb_hdm_secure_record_parser___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_secure_record_parser__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_secure_record_parser___024root___eval_act\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((5ULL & vlSelfRef.__VactTriggered.word(0U))) {
        Vtb_hdm_secure_record_parser___024root___act_comb__TOP__0(vlSelf);
    }
}

VL_INLINE_OPT void Vtb_hdm_secure_record_parser___024root___act_comb__TOP__0(Vtb_hdm_secure_record_parser___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_secure_record_parser__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_secure_record_parser___024root___act_comb__TOP__0\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.tb_hdm_secure_record_parser__DOT__cipher_valid 
        = ((2U == (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__state)) 
           & (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid));
    vlSelfRef.tb_hdm_secure_record_parser__DOT__in_ready 
        = ((0U == (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__state)) 
           | (((2U == (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__state)) 
               & (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__cipher_ready)) 
              | ((3U == (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__state)) 
                 | (4U == (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__state)))));
    vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__record_fire 
        = ((1U == (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__state)) 
           & (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__record_ready));
    vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__tag_fire 
        = ((5U == (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__state)) 
           & (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__tag_ready));
    vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__in_fire 
        = ((IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__in_valid) 
           & ((0U == (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__state)) 
              | (((2U == (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__state)) 
                  & (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__cipher_ready)) 
                 | ((3U == (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__state)) 
                    | (4U == (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__state))))));
}

void Vtb_hdm_secure_record_parser___024root___nba_sequent__TOP__0(Vtb_hdm_secure_record_parser___024root* vlSelf);
void Vtb_hdm_secure_record_parser___024root___nba_sequent__TOP__1(Vtb_hdm_secure_record_parser___024root* vlSelf);

void Vtb_hdm_secure_record_parser___024root___eval_nba(Vtb_hdm_secure_record_parser___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_secure_record_parser__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_secure_record_parser___024root___eval_nba\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        Vtb_hdm_secure_record_parser___024root___nba_sequent__TOP__0(vlSelf);
    }
    if ((2ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        Vtb_hdm_secure_record_parser___024root___nba_sequent__TOP__1(vlSelf);
    }
    if ((7ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        Vtb_hdm_secure_record_parser___024root___act_comb__TOP__0(vlSelf);
    }
}

VL_INLINE_OPT void Vtb_hdm_secure_record_parser___024root___nba_sequent__TOP__0(Vtb_hdm_secure_record_parser___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_secure_record_parser__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_secure_record_parser___024root___nba_sequent__TOP__0\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Init
    QData/*63:0*/ __VdlyVal__tb_hdm_secure_record_parser__DOT__captured_cipher__v0;
    __VdlyVal__tb_hdm_secure_record_parser__DOT__captured_cipher__v0 = 0;
    CData/*2:0*/ __VdlyDim0__tb_hdm_secure_record_parser__DOT__captured_cipher__v0;
    __VdlyDim0__tb_hdm_secure_record_parser__DOT__captured_cipher__v0 = 0;
    CData/*0:0*/ __VdlyVal__tb_hdm_secure_record_parser__DOT__captured_last__v0;
    __VdlyVal__tb_hdm_secure_record_parser__DOT__captured_last__v0 = 0;
    CData/*2:0*/ __VdlyDim0__tb_hdm_secure_record_parser__DOT__captured_last__v0;
    __VdlyDim0__tb_hdm_secure_record_parser__DOT__captured_last__v0 = 0;
    CData/*0:0*/ __VdlySet__tb_hdm_secure_record_parser__DOT__captured_cipher__v0;
    __VdlySet__tb_hdm_secure_record_parser__DOT__captured_cipher__v0 = 0;
    // Body
    __VdlySet__tb_hdm_secure_record_parser__DOT__captured_cipher__v0 = 0U;
    if (vlSelfRef.tb_hdm_secure_record_parser__DOT__rst_n) {
        if (((IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__cipher_valid) 
             & (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__cipher_ready))) {
            __VdlyVal__tb_hdm_secure_record_parser__DOT__captured_cipher__v0 
                = vlSelfRef.tb_hdm_secure_record_parser__DOT__in_data;
            __VdlyDim0__tb_hdm_secure_record_parser__DOT__captured_cipher__v0 
                = (7U & vlSelfRef.tb_hdm_secure_record_parser__DOT__cipher_beats);
            __VdlySet__tb_hdm_secure_record_parser__DOT__captured_cipher__v0 = 1U;
            __VdlyVal__tb_hdm_secure_record_parser__DOT__captured_last__v0 
                = ((2U == (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__state)) 
                   & (1U == (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__cipher_words_remaining)));
            __VdlyDim0__tb_hdm_secure_record_parser__DOT__captured_last__v0 
                = (7U & vlSelfRef.tb_hdm_secure_record_parser__DOT__cipher_beats);
            vlSelfRef.tb_hdm_secure_record_parser__DOT__cipher_beats 
                = ((IData)(1U) + vlSelfRef.tb_hdm_secure_record_parser__DOT__cipher_beats);
        }
    } else {
        vlSelfRef.tb_hdm_secure_record_parser__DOT__cipher_beats = 0U;
    }
    if (__VdlySet__tb_hdm_secure_record_parser__DOT__captured_cipher__v0) {
        vlSelfRef.tb_hdm_secure_record_parser__DOT__captured_last[__VdlyDim0__tb_hdm_secure_record_parser__DOT__captured_last__v0] 
            = __VdlyVal__tb_hdm_secure_record_parser__DOT__captured_last__v0;
        vlSelfRef.tb_hdm_secure_record_parser__DOT__captured_cipher[__VdlyDim0__tb_hdm_secure_record_parser__DOT__captured_cipher__v0] 
            = __VdlyVal__tb_hdm_secure_record_parser__DOT__captured_cipher__v0;
    }
}

VL_INLINE_OPT void Vtb_hdm_secure_record_parser___024root___nba_sequent__TOP__1(Vtb_hdm_secure_record_parser___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_secure_record_parser__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_secure_record_parser___024root___nba_sequent__TOP__1\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Init
    CData/*2:0*/ __Vdly__tb_hdm_secure_record_parser__DOT__dut__DOT__state;
    __Vdly__tb_hdm_secure_record_parser__DOT__dut__DOT__state = 0;
    CData/*2:0*/ __Vdly__tb_hdm_secure_record_parser__DOT__dut__DOT__header_index;
    __Vdly__tb_hdm_secure_record_parser__DOT__dut__DOT__header_index = 0;
    SData/*15:0*/ __Vdly__tb_hdm_secure_record_parser__DOT__dut__DOT__cipher_words_remaining;
    __Vdly__tb_hdm_secure_record_parser__DOT__dut__DOT__cipher_words_remaining = 0;
    QData/*63:0*/ __VdlyVal__tb_hdm_secure_record_parser__DOT__dut__DOT__header_word__v8;
    __VdlyVal__tb_hdm_secure_record_parser__DOT__dut__DOT__header_word__v8 = 0;
    CData/*2:0*/ __VdlyDim0__tb_hdm_secure_record_parser__DOT__dut__DOT__header_word__v8;
    __VdlyDim0__tb_hdm_secure_record_parser__DOT__dut__DOT__header_word__v8 = 0;
    CData/*0:0*/ __VdlySet__tb_hdm_secure_record_parser__DOT__dut__DOT__header_word__v0;
    __VdlySet__tb_hdm_secure_record_parser__DOT__dut__DOT__header_word__v0 = 0;
    CData/*0:0*/ __VdlySet__tb_hdm_secure_record_parser__DOT__dut__DOT__header_word__v8;
    __VdlySet__tb_hdm_secure_record_parser__DOT__dut__DOT__header_word__v8 = 0;
    CData/*0:0*/ __VdlySet__tb_hdm_secure_record_parser__DOT__dut__DOT__header_word__v9;
    __VdlySet__tb_hdm_secure_record_parser__DOT__dut__DOT__header_word__v9 = 0;
    // Body
    __Vdly__tb_hdm_secure_record_parser__DOT__dut__DOT__cipher_words_remaining 
        = vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__cipher_words_remaining;
    __Vdly__tb_hdm_secure_record_parser__DOT__dut__DOT__header_index 
        = vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__header_index;
    __VdlySet__tb_hdm_secure_record_parser__DOT__dut__DOT__header_word__v0 = 0U;
    __VdlySet__tb_hdm_secure_record_parser__DOT__dut__DOT__header_word__v8 = 0U;
    __VdlySet__tb_hdm_secure_record_parser__DOT__dut__DOT__header_word__v9 = 0U;
    __Vdly__tb_hdm_secure_record_parser__DOT__dut__DOT__state 
        = vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__state;
    if (vlSelfRef.tb_hdm_secure_record_parser__DOT__rst_n) {
        if (vlSelfRef.tb_hdm_secure_record_parser__DOT__clear_error) {
            __Vdly__tb_hdm_secure_record_parser__DOT__dut__DOT__state = 0U;
            __Vdly__tb_hdm_secure_record_parser__DOT__dut__DOT__header_index = 0U;
            __Vdly__tb_hdm_secure_record_parser__DOT__dut__DOT__cipher_words_remaining = 0U;
            vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__captured_tag[0U] = 0U;
            vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__captured_tag[1U] = 0U;
            vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__captured_tag[2U] = 0U;
            vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__captured_tag[3U] = 0U;
            vlSelfRef.tb_hdm_secure_record_parser__DOT__error_status = 0U;
            __VdlySet__tb_hdm_secure_record_parser__DOT__dut__DOT__header_word__v0 = 1U;
        } else if ((4U & (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__state))) {
            if ((2U & (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__state))) {
                if ((1U & (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__state))) {
                    vlSelfRef.tb_hdm_secure_record_parser__DOT__error_status 
                        = (4U | (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__error_status));
                    __Vdly__tb_hdm_secure_record_parser__DOT__dut__DOT__state = 6U;
                } else {
                    __Vdly__tb_hdm_secure_record_parser__DOT__dut__DOT__state = 6U;
                }
            } else if ((1U & (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__state))) {
                if (vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__tag_fire) {
                    vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__captured_tag[0U] = 0U;
                    vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__captured_tag[1U] = 0U;
                    vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__captured_tag[2U] = 0U;
                    vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__captured_tag[3U] = 0U;
                    __Vdly__tb_hdm_secure_record_parser__DOT__dut__DOT__state = 0U;
                }
            } else if (vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__in_fire) {
                vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__captured_tag[2U] 
                    = (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__in_data);
                vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__captured_tag[3U] 
                    = (IData)((vlSelfRef.tb_hdm_secure_record_parser__DOT__in_data 
                               >> 0x20U));
                __Vdly__tb_hdm_secure_record_parser__DOT__dut__DOT__state = 5U;
            }
        } else if ((2U & (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__state))) {
            if ((1U & (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__state))) {
                if (vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__in_fire) {
                    vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__captured_tag[0U] 
                        = (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__in_data);
                    vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__captured_tag[1U] 
                        = (IData)((vlSelfRef.tb_hdm_secure_record_parser__DOT__in_data 
                                   >> 0x20U));
                    __Vdly__tb_hdm_secure_record_parser__DOT__dut__DOT__state = 4U;
                }
            } else if (((IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__cipher_valid) 
                        & (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__cipher_ready))) {
                if ((1U == (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__cipher_words_remaining))) {
                    __Vdly__tb_hdm_secure_record_parser__DOT__dut__DOT__cipher_words_remaining = 0U;
                    __Vdly__tb_hdm_secure_record_parser__DOT__dut__DOT__state = 3U;
                } else {
                    __Vdly__tb_hdm_secure_record_parser__DOT__dut__DOT__cipher_words_remaining 
                        = (0xffffU & ((IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__cipher_words_remaining) 
                                      - (IData)(1U)));
                }
            }
        } else if ((1U & (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__state))) {
            if (vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__record_fire) {
                __Vdly__tb_hdm_secure_record_parser__DOT__dut__DOT__state = 2U;
            }
        } else if (vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__in_fire) {
            __VdlyVal__tb_hdm_secure_record_parser__DOT__dut__DOT__header_word__v8 
                = vlSelfRef.tb_hdm_secure_record_parser__DOT__in_data;
            __VdlyDim0__tb_hdm_secure_record_parser__DOT__dut__DOT__header_word__v8 
                = vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__header_index;
            __VdlySet__tb_hdm_secure_record_parser__DOT__dut__DOT__header_word__v8 = 1U;
            if ((7U == (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__header_index))) {
                __Vdly__tb_hdm_secure_record_parser__DOT__dut__DOT__header_index = 0U;
                if ((1U & (((~ (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__header_fields_valid)) 
                            | (0ULL != vlSelfRef.tb_hdm_secure_record_parser__DOT__in_data)) 
                           | (~ (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__length_valid))))) {
                    if ((1U & ((~ (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__header_fields_valid)) 
                               | (0ULL != vlSelfRef.tb_hdm_secure_record_parser__DOT__in_data)))) {
                        vlSelfRef.tb_hdm_secure_record_parser__DOT__error_status 
                            = (1U | (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__error_status));
                    }
                    __Vdly__tb_hdm_secure_record_parser__DOT__dut__DOT__state = 6U;
                    if ((1U & (~ (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__length_valid)))) {
                        vlSelfRef.tb_hdm_secure_record_parser__DOT__error_status 
                            = (2U | (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__error_status));
                    }
                } else {
                    __Vdly__tb_hdm_secure_record_parser__DOT__dut__DOT__cipher_words_remaining 
                        = (0xffffU & (IData)((vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__header_word
                                              [4U] 
                                              >> 3U)));
                    __Vdly__tb_hdm_secure_record_parser__DOT__dut__DOT__state = 1U;
                }
            } else {
                __Vdly__tb_hdm_secure_record_parser__DOT__dut__DOT__header_index 
                    = (7U & ((IData)(1U) + (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__header_index)));
            }
        }
    } else {
        __Vdly__tb_hdm_secure_record_parser__DOT__dut__DOT__state = 0U;
        __Vdly__tb_hdm_secure_record_parser__DOT__dut__DOT__header_index = 0U;
        __Vdly__tb_hdm_secure_record_parser__DOT__dut__DOT__cipher_words_remaining = 0U;
        vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__captured_tag[0U] = 0U;
        vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__captured_tag[1U] = 0U;
        vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__captured_tag[2U] = 0U;
        vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__captured_tag[3U] = 0U;
        vlSelfRef.tb_hdm_secure_record_parser__DOT__error_status = 0U;
        __VdlySet__tb_hdm_secure_record_parser__DOT__dut__DOT__header_word__v9 = 1U;
    }
    vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__header_index 
        = __Vdly__tb_hdm_secure_record_parser__DOT__dut__DOT__header_index;
    vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__cipher_words_remaining 
        = __Vdly__tb_hdm_secure_record_parser__DOT__dut__DOT__cipher_words_remaining;
    if (__VdlySet__tb_hdm_secure_record_parser__DOT__dut__DOT__header_word__v0) {
        vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__header_word[0U] = 0ULL;
        vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__header_word[1U] = 0ULL;
        vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__header_word[2U] = 0ULL;
        vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__header_word[3U] = 0ULL;
        vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__header_word[4U] = 0ULL;
        vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__header_word[5U] = 0ULL;
        vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__header_word[6U] = 0ULL;
        vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__header_word[7U] = 0ULL;
    }
    if (__VdlySet__tb_hdm_secure_record_parser__DOT__dut__DOT__header_word__v8) {
        vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__header_word[__VdlyDim0__tb_hdm_secure_record_parser__DOT__dut__DOT__header_word__v8] 
            = __VdlyVal__tb_hdm_secure_record_parser__DOT__dut__DOT__header_word__v8;
    }
    if (__VdlySet__tb_hdm_secure_record_parser__DOT__dut__DOT__header_word__v9) {
        vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__header_word[0U] = 0ULL;
        vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__header_word[1U] = 0ULL;
        vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__header_word[2U] = 0ULL;
        vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__header_word[3U] = 0ULL;
        vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__header_word[4U] = 0ULL;
        vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__header_word[5U] = 0ULL;
        vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__header_word[6U] = 0ULL;
        vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__header_word[7U] = 0ULL;
    }
    vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__state 
        = __Vdly__tb_hdm_secure_record_parser__DOT__dut__DOT__state;
    vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__header_fields_valid 
        = ((0x43584c54U == (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__header_word
                                   [0U])) & ((1U == 
                                              (0xffU 
                                               & (IData)(
                                                         (vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__header_word
                                                          [0U] 
                                                          >> 0x20U)))) 
                                             & ((8U 
                                                 == 
                                                 (0xffU 
                                                  & (IData)(
                                                            (vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__header_word
                                                             [0U] 
                                                             >> 0x28U)))) 
                                                & ((0U 
                                                    == 
                                                    (0xffffU 
                                                     & (IData)(
                                                               (vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__header_word
                                                                [0U] 
                                                                >> 0x30U)))) 
                                                   & ((0U 
                                                       == 
                                                       (0x7fffU 
                                                        & (IData)(
                                                                  (vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__header_word
                                                                   [2U] 
                                                                   >> 0x31U)))) 
                                                      & ((0U 
                                                          == (IData)(
                                                                     (vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__header_word
                                                                      [4U] 
                                                                      >> 0x20U))) 
                                                         & (0U 
                                                            == (IData)(
                                                                       (vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__header_word
                                                                        [6U] 
                                                                        >> 0x20U)))))))));
    vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__length_valid 
        = ((0U != (IData)(vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__header_word
                          [4U])) & ((0x40U >= (IData)(
                                                      vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__header_word
                                                      [4U])) 
                                    & (0U == (0x3fU 
                                              & (IData)(
                                                        vlSelfRef.tb_hdm_secure_record_parser__DOT__dut__DOT__header_word
                                                        [4U])))));
}

void Vtb_hdm_secure_record_parser___024root___timing_resume(Vtb_hdm_secure_record_parser___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_secure_record_parser__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_secure_record_parser___024root___timing_resume\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1ULL & vlSelfRef.__VactTriggered.word(0U))) {
        vlSelfRef.__VtrigSched_hb49d1c23__0.resume(
                                                   "@(posedge tb_hdm_secure_record_parser.clk)");
    }
    if ((4ULL & vlSelfRef.__VactTriggered.word(0U))) {
        vlSelfRef.__VtrigSched_hb49d1be4__0.resume(
                                                   "@(negedge tb_hdm_secure_record_parser.clk)");
    }
    if ((8ULL & vlSelfRef.__VactTriggered.word(0U))) {
        vlSelfRef.__VdlySched.resume();
    }
}

void Vtb_hdm_secure_record_parser___024root___timing_commit(Vtb_hdm_secure_record_parser___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_secure_record_parser__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_secure_record_parser___024root___timing_commit\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((! (1ULL & vlSelfRef.__VactTriggered.word(0U)))) {
        vlSelfRef.__VtrigSched_hb49d1c23__0.commit(
                                                   "@(posedge tb_hdm_secure_record_parser.clk)");
    }
    if ((! (4ULL & vlSelfRef.__VactTriggered.word(0U)))) {
        vlSelfRef.__VtrigSched_hb49d1be4__0.commit(
                                                   "@(negedge tb_hdm_secure_record_parser.clk)");
    }
}

void Vtb_hdm_secure_record_parser___024root___eval_triggers__act(Vtb_hdm_secure_record_parser___024root* vlSelf);

bool Vtb_hdm_secure_record_parser___024root___eval_phase__act(Vtb_hdm_secure_record_parser___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_secure_record_parser__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_secure_record_parser___024root___eval_phase__act\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Init
    VlTriggerVec<4> __VpreTriggered;
    CData/*0:0*/ __VactExecute;
    // Body
    Vtb_hdm_secure_record_parser___024root___eval_triggers__act(vlSelf);
    Vtb_hdm_secure_record_parser___024root___timing_commit(vlSelf);
    __VactExecute = vlSelfRef.__VactTriggered.any();
    if (__VactExecute) {
        __VpreTriggered.andNot(vlSelfRef.__VactTriggered, vlSelfRef.__VnbaTriggered);
        vlSelfRef.__VnbaTriggered.thisOr(vlSelfRef.__VactTriggered);
        Vtb_hdm_secure_record_parser___024root___timing_resume(vlSelf);
        Vtb_hdm_secure_record_parser___024root___eval_act(vlSelf);
    }
    return (__VactExecute);
}

bool Vtb_hdm_secure_record_parser___024root___eval_phase__nba(Vtb_hdm_secure_record_parser___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_secure_record_parser__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_secure_record_parser___024root___eval_phase__nba\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
    // Init
    CData/*0:0*/ __VnbaExecute;
    // Body
    __VnbaExecute = vlSelfRef.__VnbaTriggered.any();
    if (__VnbaExecute) {
        Vtb_hdm_secure_record_parser___024root___eval_nba(vlSelf);
        vlSelfRef.__VnbaTriggered.clear();
    }
    return (__VnbaExecute);
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_hdm_secure_record_parser___024root___dump_triggers__nba(Vtb_hdm_secure_record_parser___024root* vlSelf);
#endif  // VL_DEBUG
#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_hdm_secure_record_parser___024root___dump_triggers__act(Vtb_hdm_secure_record_parser___024root* vlSelf);
#endif  // VL_DEBUG

void Vtb_hdm_secure_record_parser___024root___eval(Vtb_hdm_secure_record_parser___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_secure_record_parser__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_secure_record_parser___024root___eval\n"); );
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
            Vtb_hdm_secure_record_parser___024root___dump_triggers__nba(vlSelf);
#endif
            VL_FATAL_MT("tb/tb_hdm_secure_record_parser.sv", 3, "", "NBA region did not converge.");
        }
        __VnbaIterCount = ((IData)(1U) + __VnbaIterCount);
        __VnbaContinue = 0U;
        vlSelfRef.__VactIterCount = 0U;
        vlSelfRef.__VactContinue = 1U;
        while (vlSelfRef.__VactContinue) {
            if (VL_UNLIKELY((0x64U < vlSelfRef.__VactIterCount))) {
#ifdef VL_DEBUG
                Vtb_hdm_secure_record_parser___024root___dump_triggers__act(vlSelf);
#endif
                VL_FATAL_MT("tb/tb_hdm_secure_record_parser.sv", 3, "", "Active region did not converge.");
            }
            vlSelfRef.__VactIterCount = ((IData)(1U) 
                                         + vlSelfRef.__VactIterCount);
            vlSelfRef.__VactContinue = 0U;
            if (Vtb_hdm_secure_record_parser___024root___eval_phase__act(vlSelf)) {
                vlSelfRef.__VactContinue = 1U;
            }
        }
        if (Vtb_hdm_secure_record_parser___024root___eval_phase__nba(vlSelf)) {
            __VnbaContinue = 1U;
        }
    }
}

#ifdef VL_DEBUG
void Vtb_hdm_secure_record_parser___024root___eval_debug_assertions(Vtb_hdm_secure_record_parser___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vtb_hdm_secure_record_parser__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_hdm_secure_record_parser___024root___eval_debug_assertions\n"); );
    auto &vlSelfRef = std::ref(*vlSelf).get();
}
#endif  // VL_DEBUG
