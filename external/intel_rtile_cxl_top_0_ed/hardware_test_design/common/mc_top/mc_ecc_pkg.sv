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


// Copyright 2022 Intel Corporation.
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
// Creation Date : Feb, 2023
// Description   : SBCNT/DBCNT 

package mc_ecc_pkg;

 
//-------------------------
//------ Dev Mem Interfaces
//-------------------------
typedef struct packed {
    logic [7:0]                      SBE;
    logic [7:0]                      DBE;
    logic                            Valid;
} mc_rddata_ecc_t;

localparam  CL_ADDR_MSB = 51;
localparam  CL_ADDR_LSB = 6;
typedef logic [CL_ADDR_MSB:CL_ADDR_LSB]        Cl_Addr_t;

typedef struct packed {
    logic [255:0]   Data1;
    logic [255:0]   Data0;
} DataCL_t;

typedef struct packed {
    mc_rddata_ecc_t                  RdDataECC;
    logic                            RdDataValid;
} mc_devmem_if_t;

typedef struct packed {
    Cl_Addr_t                        DevAddr;
    logic [32:0]                     SBECnt;
    logic [32:0]                     DBECnt;
    logic [32:0]                     PoisonRtnCnt;
    logic                            NewSBE;
    logic                            NewDBE;
    logic                            NewPoisonRtn;
    logic                            NewPartialWr;
} mc_err_cnt_t;

localparam MC_ERR_CNT_WIDTH = $bits(mc_err_cnt_t); //149;
  

endpackage : mc_ecc_pkg
`ifdef QUESTA_INTEL_OEM
`pragma questa_oem_00 "swxC1cyBeM4mGlu/VUqBotiiOh8vVrW+2i0o+JyeZngTDWeWFUU0zpH1ZnXXqxZOPMozjYgJssVVSbEnRKrPZfDV8p+kFMdv3bzUIHvg52FXyczeOKEWkU0DTXynE36voF57lALaZI91uF1sgjq+2Loh9eTeUB22ep31OELbYMZK3Rk5QqgMYZY74zMRYeImZXKZuOJNHrbPHMl9T189w3KAuPybtvYyTZbeGIy/zU8jqeY3Oag6ymU43swsAFdTlNx3TkVETaS6bQbwVxJs7d2N0GGzBhtNaCdcrobr9K+0iu0kPzN+h6bQhFGlwjhyZpgwUBuGklh6RaJj8brvCBZ7sT+b+QqwGgH0wSSWcMa4V9pSYzorSEAYxMz2pVVRWWsF88CifBWRWB4qbPA83j5eLVt7Lov/LE4i4mLE3y62rd4l7M0SNc+KSKrK0tUMMkQ3eEs+3OmUshlHgCfOHchJ/d+BIjxDh0VyEZZPH5Q3mAMojNRR5sKdu9S5kcT6Pjrn7y2qlTRi0hV24uzplxyWa3o2lgGmm6/JBL5ukPdHIy1dggwuvs5fRF6rhfoEF6CEGeqUpwKAHSZNv41++Kdm0Of0aOmDIKvrj9d2W+WWkqj2Jjk3AHA23cADGCWMYU9QVlleDKnjOWPxosaEJ6yKvPYPfxVMsPjqtDKkDaqSuWsOzKeYEHhBOdg+y2gQIyTFTx9AmKSwM0EH4gjkycXLZWZElTw0I7/V8fLOxDgizu7FdrRhybd849rugWmqUAUgKeRt90hs121KhoDOCAzK5Q9t5pxf5wxBH2Z58rZHe2hCya2VEQE8JEOk267XJ/OsatwlxPddMKU63CIl1j2nfR4aTrAZm5qW1xTwPr+yVZvhKuLmUpTjDuxNNTXqhjwiOET2Y2nsr5DEjU268GoWw3xhO6/SAaslG/3P0kZBatr5HE8tQcO6oOEtbr3kgWg22azJ+Jn3Nez0GpFzOlnI5M8Y0MGMzC4ffMMLXwxyYf+eKDhSg6nh5ctut4Tg"
`endif