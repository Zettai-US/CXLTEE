// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vtb_aes_gcm_256_nist.h for the primary calling header

#ifndef VERILATED_VTB_AES_GCM_256_NIST___024ROOT_H_
#define VERILATED_VTB_AES_GCM_256_NIST___024ROOT_H_  // guard

#include "verilated.h"
#include "verilated_timing.h"


class Vtb_aes_gcm_256_nist__Syms;

class alignas(VL_CACHE_LINE_BYTES) Vtb_aes_gcm_256_nist___024root final : public VerilatedModule {
  public:

    // DESIGN SPECIFIC STATE
    // Anonymous structures to workaround compiler member-count bugs
    struct {
        CData/*0:0*/ tb_aes_gcm_256_nist__DOT__clk;
        CData/*0:0*/ tb_aes_gcm_256_nist__DOT__rst_n;
        CData/*0:0*/ tb_aes_gcm_256_nist__DOT__start;
        CData/*0:0*/ tb_aes_gcm_256_nist__DOT__encrypt;
        CData/*0:0*/ tb_aes_gcm_256_nist__DOT__ready;
        CData/*0:0*/ tb_aes_gcm_256_nist__DOT__done;
        CData/*0:0*/ tb_aes_gcm_256_nist__DOT__auth_fail;
        CData/*0:0*/ tb_aes_gcm_256_nist__DOT__auth_valid;
        CData/*0:0*/ tb_aes_gcm_256_nist__DOT__key_valid;
        CData/*0:0*/ tb_aes_gcm_256_nist__DOT__data_valid;
        CData/*0:0*/ tb_aes_gcm_256_nist__DOT__data_last;
        CData/*2:0*/ tb_aes_gcm_256_nist__DOT__data_blocks;
        CData/*0:0*/ tb_aes_gcm_256_nist__DOT__data_out_valid;
        CData/*0:0*/ tb_aes_gcm_256_nist__DOT__aad_valid;
        CData/*0:0*/ tb_aes_gcm_256_nist__DOT__aad_last;
        CData/*0:0*/ tb_aes_gcm_256_nist__DOT__tag_valid;
        CData/*0:0*/ tb_aes_gcm_256_nist__DOT__captured_auth_fail;
        CData/*3:0*/ tb_aes_gcm_256_nist__DOT__dut__DOT__state;
        CData/*3:0*/ tb_aes_gcm_256_nist__DOT__dut__DOT__key_round;
        CData/*0:0*/ tb_aes_gcm_256_nist__DOT__dut__DOT__key_expanded;
        CData/*3:0*/ tb_aes_gcm_256_nist__DOT__dut__DOT__round_cnt;
        CData/*0:0*/ tb_aes_gcm_256_nist__DOT__dut__DOT__mode_encrypt;
        CData/*0:0*/ tb_aes_gcm_256_nist__DOT__dut__DOT__is_last_block;
        CData/*2:0*/ tb_aes_gcm_256_nist__DOT__dut__DOT__data_blocks_reg;
        CData/*3:0*/ __Vdly__tb_aes_gcm_256_nist__DOT__dut__DOT__key_round;
        CData/*0:0*/ __Vdly__tb_aes_gcm_256_nist__DOT__dut__DOT__key_expanded;
        CData/*3:0*/ __VdlyDim0__tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys__v2;
        CData/*3:0*/ __VdlyDim0__tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys__v3;
        CData/*0:0*/ __Vdly__tb_aes_gcm_256_nist__DOT__data_out_valid;
        CData/*3:0*/ __Vdly__tb_aes_gcm_256_nist__DOT__dut__DOT__state;
        CData/*3:0*/ __Vdly__tb_aes_gcm_256_nist__DOT__dut__DOT__round_cnt;
        CData/*0:0*/ __VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys__v0;
        CData/*0:0*/ __VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys__v1;
        CData/*0:0*/ __VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys__v2;
        CData/*0:0*/ __VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys__v3;
        CData/*0:0*/ __VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys__v4;
        CData/*0:0*/ __VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v0;
        CData/*0:0*/ __VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v0;
        CData/*0:0*/ __VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v1;
        CData/*0:0*/ __VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v2;
        CData/*0:0*/ __VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v3;
        CData/*0:0*/ __VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v4;
        CData/*0:0*/ __VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v5;
        CData/*0:0*/ __VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v1;
        CData/*0:0*/ __VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v2;
        CData/*0:0*/ __VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v3;
        CData/*0:0*/ __VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v4;
        CData/*0:0*/ __VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v6;
        CData/*0:0*/ __VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v7;
        CData/*0:0*/ __VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v8;
        CData/*0:0*/ __VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v9;
        CData/*0:0*/ __VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v5;
        CData/*0:0*/ __VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v6;
        CData/*0:0*/ __VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v7;
        CData/*0:0*/ __VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v8;
        CData/*0:0*/ __VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v10;
        CData/*0:0*/ __VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v14;
        CData/*0:0*/ __VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v15;
        CData/*0:0*/ __VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v16;
        CData/*0:0*/ __VdlySet__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v17;
        CData/*0:0*/ __Vtrigprevexpr___TOP__tb_aes_gcm_256_nist__DOT__clk__0;
        CData/*0:0*/ __Vtrigprevexpr___TOP__tb_aes_gcm_256_nist__DOT__rst_n__0;
        CData/*0:0*/ __VactContinue;
        VlWide<8>/*255:0*/ tb_aes_gcm_256_nist__DOT__key;
    };
    struct {
        VlWide<3>/*95:0*/ tb_aes_gcm_256_nist__DOT__iv;
        VlWide<16>/*511:0*/ tb_aes_gcm_256_nist__DOT__data_in;
        VlWide<16>/*511:0*/ tb_aes_gcm_256_nist__DOT__data_out;
        VlWide<4>/*127:0*/ tb_aes_gcm_256_nist__DOT__aad;
        VlWide<4>/*127:0*/ tb_aes_gcm_256_nist__DOT__tag_out;
        VlWide<4>/*127:0*/ tb_aes_gcm_256_nist__DOT__tag_in;
        IData/*31:0*/ tb_aes_gcm_256_nist__DOT__errors;
        IData/*31:0*/ tb_aes_gcm_256_nist__DOT__data_output_count;
        IData/*31:0*/ tb_aes_gcm_256_nist__DOT__auth_result_count;
        VlWide<16>/*511:0*/ tb_aes_gcm_256_nist__DOT__captured_output;
        VlWide<4>/*127:0*/ tb_aes_gcm_256_nist__DOT__captured_tag;
        VlWide<4>/*127:0*/ tb_aes_gcm_256_nist__DOT__dut__DOT__counter;
        VlWide<4>/*127:0*/ tb_aes_gcm_256_nist__DOT__dut__DOT__ghash_state;
        VlWide<4>/*127:0*/ tb_aes_gcm_256_nist__DOT__dut__DOT__hash_subkey;
        VlWide<16>/*511:0*/ tb_aes_gcm_256_nist__DOT__dut__DOT__data_reg;
        IData/*31:0*/ tb_aes_gcm_256_nist__DOT__dut__DOT__unnamedblk12__DOT__w0;
        IData/*31:0*/ tb_aes_gcm_256_nist__DOT__dut__DOT__unnamedblk12__DOT__w1;
        IData/*31:0*/ tb_aes_gcm_256_nist__DOT__dut__DOT__unnamedblk12__DOT__w2;
        IData/*31:0*/ tb_aes_gcm_256_nist__DOT__dut__DOT__unnamedblk12__DOT__w3;
        IData/*31:0*/ tb_aes_gcm_256_nist__DOT__dut__DOT__unnamedblk12__DOT__w4;
        IData/*31:0*/ tb_aes_gcm_256_nist__DOT__dut__DOT__unnamedblk12__DOT__w5;
        IData/*31:0*/ tb_aes_gcm_256_nist__DOT__dut__DOT__unnamedblk12__DOT__w6;
        IData/*31:0*/ tb_aes_gcm_256_nist__DOT__dut__DOT__unnamedblk12__DOT__w7;
        IData/*31:0*/ tb_aes_gcm_256_nist__DOT__dut__DOT__unnamedblk12__DOT__new_w0;
        IData/*31:0*/ tb_aes_gcm_256_nist__DOT__dut__DOT__unnamedblk12__DOT__new_w1;
        IData/*31:0*/ tb_aes_gcm_256_nist__DOT__dut__DOT__unnamedblk12__DOT__new_w2;
        IData/*31:0*/ tb_aes_gcm_256_nist__DOT__dut__DOT__unnamedblk12__DOT__new_w3;
        IData/*31:0*/ tb_aes_gcm_256_nist__DOT__dut__DOT__unnamedblk12__DOT__temp_word;
        IData/*31:0*/ tb_aes_gcm_256_nist__DOT__dut__DOT__unnamedblk12__DOT__unnamedblk13__DOT__sub_w3;
        VlWide<16>/*511:0*/ tb_aes_gcm_256_nist__DOT__dut__DOT__unnamedblk18__DOT__keystream;
        VlWide<16>/*511:0*/ tb_aes_gcm_256_nist__DOT__dut__DOT__unnamedblk18__DOT__ciphertext;
        VlWide<16>/*511:0*/ tb_aes_gcm_256_nist__DOT__dut__DOT__unnamedblk21__DOT__keystream;
        VlWide<16>/*511:0*/ tb_aes_gcm_256_nist__DOT__dut__DOT__unnamedblk21__DOT__plaintext;
        VlWide<4>/*127:0*/ tb_aes_gcm_256_nist__DOT__dut__DOT__unnamedblk22__DOT__len_block;
        VlWide<4>/*127:0*/ tb_aes_gcm_256_nist__DOT__dut__DOT____Vlvbound_h28787bdf__0;
        VlWide<4>/*127:0*/ tb_aes_gcm_256_nist__DOT__dut__DOT____Vlvbound_h4bf16d47__0;
        VlWide<4>/*127:0*/ __VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys__v0;
        VlWide<4>/*127:0*/ __VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys__v1;
        VlWide<4>/*127:0*/ __VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys__v2;
        VlWide<4>/*127:0*/ __VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys__v3;
        VlWide<4>/*127:0*/ __VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v0;
        VlWide<4>/*127:0*/ __VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v0;
        VlWide<4>/*127:0*/ __Vdly__tb_aes_gcm_256_nist__DOT__dut__DOT__ghash_state;
        VlWide<4>/*127:0*/ __VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v1;
        VlWide<4>/*127:0*/ __VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v2;
        VlWide<4>/*127:0*/ __VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v3;
        VlWide<4>/*127:0*/ __VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v4;
        VlWide<4>/*127:0*/ __VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v5;
        VlWide<4>/*127:0*/ __VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v1;
        VlWide<4>/*127:0*/ __VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v2;
        VlWide<4>/*127:0*/ __VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v3;
        VlWide<4>/*127:0*/ __VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v4;
        VlWide<4>/*127:0*/ __VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v6;
        VlWide<4>/*127:0*/ __VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v7;
        VlWide<4>/*127:0*/ __VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v8;
        VlWide<4>/*127:0*/ __VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v9;
        VlWide<4>/*127:0*/ __VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v5;
        VlWide<4>/*127:0*/ __VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v6;
        VlWide<4>/*127:0*/ __VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v7;
        VlWide<4>/*127:0*/ __VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out__v8;
        VlWide<4>/*127:0*/ __VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v10;
        VlWide<4>/*127:0*/ __VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v11;
        VlWide<4>/*127:0*/ __VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v12;
        VlWide<4>/*127:0*/ __VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v13;
    };
    struct {
        VlWide<4>/*127:0*/ __Vdly__tb_aes_gcm_256_nist__DOT__dut__DOT__counter;
        VlWide<4>/*127:0*/ __VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v14;
        VlWide<4>/*127:0*/ __VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v15;
        VlWide<4>/*127:0*/ __VdlyVal__tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state__v16;
        IData/*31:0*/ __VactIterCount;
        QData/*63:0*/ tb_aes_gcm_256_nist__DOT__dut__DOT__aad_len;
        QData/*63:0*/ tb_aes_gcm_256_nist__DOT__dut__DOT__cipher_len;
        QData/*63:0*/ __Vdly__tb_aes_gcm_256_nist__DOT__dut__DOT__cipher_len;
        VlUnpacked<CData/*7:0*/, 256> tb_aes_gcm_256_nist__DOT__dut__DOT__sbox;
        VlUnpacked<CData/*7:0*/, 15> tb_aes_gcm_256_nist__DOT__dut__DOT__rcon;
        VlUnpacked<VlWide<4>/*127:0*/, 15> tb_aes_gcm_256_nist__DOT__dut__DOT__round_keys;
        VlUnpacked<VlWide<4>/*127:0*/, 4> tb_aes_gcm_256_nist__DOT__dut__DOT__aes_state;
        VlUnpacked<VlWide<4>/*127:0*/, 4> tb_aes_gcm_256_nist__DOT__dut__DOT__aes_out;
    };
    VlDelayScheduler __VdlySched;
    VlTriggerScheduler __VtrigSched_hf267854e__0;
    VlTriggerScheduler __VtrigSched_hf267860d__0;
    VlTriggerVec<4> __VactTriggered;
    VlTriggerVec<4> __VnbaTriggered;

    // INTERNAL VARIABLES
    Vtb_aes_gcm_256_nist__Syms* const vlSymsp;

    // CONSTRUCTORS
    Vtb_aes_gcm_256_nist___024root(Vtb_aes_gcm_256_nist__Syms* symsp, const char* v__name);
    ~Vtb_aes_gcm_256_nist___024root();
    VL_UNCOPYABLE(Vtb_aes_gcm_256_nist___024root);

    // INTERNAL METHODS
    void __Vconfigure(bool first);
};


#endif  // guard
