// (C) 2001-2024 Intel Corporation. All rights reserved.
// Your use of Intel Corporation's design tools, logic functions and other 
// software and tools, and its AMPP partner logic functions, and any output 
// files from any of the foregoing (including device programming or simulation 
// files), and any associated documentation or information are expressly subject 
// to the terms and conditions of the Intel Program License Subscription 
// Agreement, Intel FPGA IP License Agreement, or other applicable 
// license agreement, including, without limitation, that your use is for the 
// sole purpose of programming logic devices manufactured by Intel and sold by 
// Intel or its authorized distributors.  Please refer to the applicable 
// agreement for further details.


// Copyright 2023 Intel Corporation.
//
// THIS SOFTWARE MAY CONTAIN PREPRODUCTION CODE AND IS PROVIDED BY THE
// COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND ANY EXPRESS OR IMPLIED
// WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF
// MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
// DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE
// LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
// CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
// SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR
// BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
// WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE
// OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE,
// EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
//
///////////////////////////////////////////////////////////////////////

package clst_pkg;

// @@copy for common_afu_pkg@@start
    typedef enum logic [3:0] {
        CLSTSTATE_I            = 4'h0,
        CLSTSTATE_S            = 4'h1,
        CLSTSTATE_E            = 4'h2,
        CLSTSTATE_M            = 4'h3,
        CLSTSTATE_IMPRECISE_IS = 4'h4,
        CLSTSTATE_IMPRECISE_IM = 4'h5,
        CLSTSTATE_IMPRECISE_EM = 4'h6,
        CLSTSTATE_UNKNOWN      = 4'h7,
        CLSTSTATE_RSVD_08      = 4'h8,
        CLSTSTATE_RSVD_09      = 4'h9,
        CLSTSTATE_RSVD_10      = 4'hA,
        CLSTSTATE_RSVD_11      = 4'hB,
        CLSTSTATE_RSVD_12      = 4'hC,
        CLSTSTATE_RSVD_13      = 4'hD,
        CLSTSTATE_RSVD_14      = 4'hE,
        CLSTSTATE_ILLEGAL      = 4'hF
    } clst_state_e;

    typedef enum logic [1:0] {
        CLSTSNP_CURR    = 2'd0,
        CLSTSNP_DATA    = 2'd1,
        CLSTSNP_INV     = 2'd2,
        CLSTSNP_ILLEGAL = 2'd3
    } clst_snp_e;

    typedef enum logic {
        CLSTCHGSRC_CAFU = 1'b0,
        CLSTCHGSRC_HOST = 1'b1
    } clst_chg_src_e;

    typedef struct packed {
        logic [2:0]            Rsvd;
        clst_chg_src_e         ChgSrc;
        clst_state_e           HostFinalState;
        clst_state_e           HostOrigState;
        clst_state_e           IPFinalState;
        clst_state_e           IPOrigState;
        logic [51:0]  Addr;
    } clst_attr_t;
// @@copy for common_afu_pkg@@end

endpackage: clst_pkg
`ifdef QUESTA_INTEL_OEM
`pragma questa_oem_00 "qB4EfrSCHCDEC6ssm1QCuidSyIq3PDSoI7CWYk6uTrpXSMorIY8p2LbX8nGKOv5fbPGCFXJ2qIEdsUlzY4RJEgNZr61hA2+IpN4Dt9ctMoMOmwJ98ueOSu5nCqpJH2i01X45iOskL7bROcCcA/qTxUIy7VnygfW1RMQ1eM28Yb7uJxTAhdVR2ckU5e+vHHwodmnBi2iFvkULlT09Qntg+g9N9wPsSQ28HqmNu5chNJbbMT4eYK6aW/5HgKP99Nm34Ku2gMHXi4452YYJw3vVVWniYs9io5xDgiGrqrxsI2JcxU4JlYycgJ6kDkvW8zllFRtSgHJ/qzIqaH9GzCwTZG51JiYSePcWYiWfSYTqvDCD5hnixk0OSQ0G5i8FX7xsxA/ZzLyBaQOD8JUjEnMXEW3QuiafbPI0BiZZeK3QxIr6/WuU+HyeJ8d7w0dbwhK63hGLuHKhtlnk6L+d6lnnloRRnqn8RcjuG3AeB8+JJTdlPH2sOHu3+QVALFffLeBKCV59x5M4jQ6PQQ+Tyx9XlHuH4GwkMStZdd1tTVx3Z1aK1dwHIi22HR9osio6/g8wCz1q8OQ+MAoMtvwsvoqlxeobzndlkZZgntZFnZa3yoyYNBX/BGfirMkgZO65be964zT2KxgYLHJER10ZvlHFM3YZ78pxsezVABf5/mGVJ0eLsnSNPRYblY4XprSipTxhYT0iB0vzsfA3ROrkKpcfOh/B09XDtOyBUoDwyZYQndS0c2rbHSUslUqK2imZTbEWS39JgGGIcH5/YjmIKM3Yq7oFnNX3GCi23GTfxuhVekkNDRyLKYCSywStUg3vUlNn22XcFivDowhjJG/JzKz7C411M7elumwYKwpZaJ2ZgwTA4pCj/EXvDzZN0lrMN+KaOlpNPWqBYO0hLAGZj5zw2DrKuyXYr3IGxP1Uk3o4mt3SXTb14IY943er79T3tOh4oslxDn3t02FMgUN5ODVcTJqX0NkwCA2iVLITyJ3K225MUsStLwVwnovUIziJWyjG"
`endif