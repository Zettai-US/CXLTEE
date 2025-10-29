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
 /* structs for bit widths
  
    APRIL 14 2023 - these are set based on Darren's current CXL IP HAS draft ch3.3 values
 */

package ed_mc_axi_if_pkg;
  import cafu_common_pkg::*;  // import to use protocol specific enumuration structs
  import ed_cxlip_top_pkg::*;

// ================================================================================================
 /* structs for bit widths
  
    APRIL 14 2023 - these are set based on Darren's current CXL IP HAS draft ch3.3 values
 */
// @@copy for common_afu_pkg@@start
  localparam MC_AXI_WAC_REGION_BW  =  4; // awregion
  localparam MC_AXI_WAC_ADDR_BW    = 52; // awaddr  - using bits 51:6 of 64-bits, also grabbing the lower 6 bits?
  localparam MC_AXI_WAC_USER_BW    =  1; // awuser
  localparam MC_AXI_WAC_ID_BW      =  8; // awid    - feb2024 - changed from 12
  localparam MC_AXI_WAC_BLEN_BW    = 10; // awlen
  
  localparam MC_AXI_WDC_DATA_BW = 512; // wwdata
  localparam MC_AXI_WDC_USER_BW =  1;  // wuser  // currently only poison
  
  localparam MC_AXI_WDC_STRB_BW = MC_AXI_WDC_DATA_BW / 8; // wstrb
  
  localparam MC_AXI_WRC_ID_BW   =  8; // bid   - feb2024 - changed from 12
  localparam MC_AXI_WRC_USER_BW =  1; // buser
  
  localparam MC_AXI_RAC_REGION_BW  =  4; // arregion
  localparam MC_AXI_RAC_ID_BW      =  8; // arid    - feb2024 - changed from 12
  localparam MC_AXI_RAC_ADDR_BW    = 52; // araddr  - using bits 51:6 of 64-bits, also grabbing the lower 6 bits?
  localparam MC_AXI_RAC_BLEN_BW    = 10; // arlen
  localparam MC_AXI_RAC_USER_BW    =  1; // aruser
  
  localparam MC_AXI_RRC_ID_BW        =   8; // rid   - feb2024 - changed from 12
  localparam MC_AXI_RRC_DATA_BW      = 512; // rdata
  localparam MC_EMIF_AMM_RRC_DATA_BW = 576; // rdata from EMIF AMM.

// ================================================================================================
// struct for read response channel response field
// ================================================================================================
  typedef struct packed {
	logic poison;
  } t_rd_rsp_user;

  localparam MC_AXI_RRC_USER_BW = $bits( t_rd_rsp_user );
  
// ================================================================================================
// AXI signals from BBS to MC
// ================================================================================================
  typedef struct packed {
    cafu_common_pkg::t_cafu_axi4_wr_resp_ready   bready;
    cafu_common_pkg::t_cafu_axi4_rd_resp_ready   rready;
	
	logic [MC_AXI_WAC_ID_BW-1:0]                 awid;
	logic [MC_AXI_WAC_ADDR_BW-1:0]               awaddr;
	logic [MC_AXI_WAC_BLEN_BW-1:0]               awlen;
	cafu_common_pkg::t_cafu_axi4_burst_size_encoding   awsize;
	cafu_common_pkg::t_cafu_axi4_burst_encoding        awburst;
	cafu_common_pkg::t_cafu_axi4_prot_encoding         awprot;
	cafu_common_pkg::t_cafu_axi4_qos_encoding          awqos;
	logic                                        awvalid;
	cafu_common_pkg::t_cafu_axi4_awcache_encoding      awcache;
	cafu_common_pkg::t_cafu_axi4_lock_encoding         awlock;
	logic [MC_AXI_WAC_REGION_BW-1:0]             awregion;
	logic [MC_AXI_WAC_USER_BW-1:0]               awuser;
	
    logic [MC_AXI_WDC_DATA_BW-1:0] wdata;
	logic [MC_AXI_WDC_STRB_BW-1:0] wstrb;
	logic                          wlast;
	logic                          wvalid;
	logic [MC_AXI_WDC_USER_BW-1:0] wuser; // currently only poison
	
	logic [MC_AXI_RAC_ID_BW-1:0]                 arid;
	logic [MC_AXI_RAC_ADDR_BW-1:0]               araddr;
	logic [MC_AXI_RAC_BLEN_BW-1:0]               arlen;
    cafu_common_pkg::t_cafu_axi4_burst_size_encoding   arsize;
    cafu_common_pkg::t_cafu_axi4_burst_encoding        arburst;
    cafu_common_pkg::t_cafu_axi4_prot_encoding         arprot;
    cafu_common_pkg::t_cafu_axi4_qos_encoding          arqos;
	logic                                        arvalid;
    cafu_common_pkg::t_cafu_axi4_arcache_encoding      arcache;
    cafu_common_pkg::t_cafu_axi4_lock_encoding         arlock;
    logic [MC_AXI_RAC_REGION_BW-1:0]             arregion;
    logic [MC_AXI_RAC_USER_BW-1:0]               aruser;
  } t_to_mc_axi4;
  
  localparam TO_MC_AXI4_BW = $bits(t_to_mc_axi4);
  
// ================================================================================================
  typedef struct packed {
    cafu_common_pkg::t_cafu_axi4_wr_addr_ready   awready;
    cafu_common_pkg::t_cafu_axi4_wr_data_ready    wready;
    cafu_common_pkg::t_cafu_axi4_rd_addr_ready   arready;
	
	logic [MC_AXI_WRC_ID_BW-1:0]           bid;
	cafu_common_pkg::t_cafu_axi4_resp_encoding   bresp;
	logic                                  bvalid;
	logic [MC_AXI_WRC_USER_BW-1:0]         buser;
	
	logic [MC_AXI_RRC_ID_BW-1:0]           rid;
	logic [MC_AXI_RRC_DATA_BW-1:0]         rdata;
	cafu_common_pkg::t_cafu_axi4_resp_encoding   rresp;
	logic                                  rvalid;
	logic                                  rlast;
    //logic [MC_AXI_RRC_USER_BW-1:0]         ruser;
	t_rd_rsp_user                          ruser;
  } t_from_mc_axi4;
  
  localparam FROM_MC_AXI4_BW = $bits(t_from_mc_axi4);
  localparam FROM_MC_AXI4_BW_PARM = $bits(t_from_mc_axi4);
// @@copy for common_afu_pkg@@end
  
// ================================================================================================
  typedef struct packed {
        cafu_common_pkg::t_cafu_axi4_rd_addr_ready   arready;
        logic                                  rd_id_fifo_almost_full;

        logic [MC_AXI_RRC_ID_BW-1:0]           rid;
        logic [MC_EMIF_AMM_RRC_DATA_BW-1:0]    rdata;
        cafu_common_pkg::t_cafu_axi4_resp_encoding   rresp;
        logic                                  rvalid;
        logic                                  rlast;
    //logic [MC_AXI_RRC_USER_BW-1:0]         ruser;
        t_rd_rsp_user                          ruser;
  } t_from_mc_axi4_rchan;

  localparam FROM_MC_AXI4_RCHAN_BW = $bits(t_from_mc_axi4_rchan);

// ================================================================================================
  typedef struct packed {

    cafu_common_pkg::t_cafu_axi4_wr_addr_ready   awready;
    cafu_common_pkg::t_cafu_axi4_wr_data_ready    wready;

        logic [MC_AXI_WRC_ID_BW-1:0]           bid;
        cafu_common_pkg::t_cafu_axi4_resp_encoding   bresp;
        logic                                  bvalid;
        logic [MC_AXI_WRC_USER_BW-1:0]         buser;
  } t_from_mc_axi4_bchan;

  localparam FROM_MC_AXI4_BCHAN_BW = $bits(t_from_mc_axi4_bchan);

  // ================================================================================================
  typedef struct packed {
    logic [MC_AXI_RRC_ID_BW-1:0]           rid;
    logic [MC_AXI_RRC_DATA_BW-1:0]         rdata;
    cafu_common_pkg::t_cafu_axi4_resp_encoding   rresp;
    logic                                  rvalid;
	  logic                                  rlast;
    t_rd_rsp_user                          ruser;
  } t_mc_rdrsp_axi4;

// ================================================================================================
endpackage : ed_mc_axi_if_pkg
`ifdef QUESTA_INTEL_OEM
`pragma questa_oem_00 "qB4EfrSCHCDEC6ssm1QCuidSyIq3PDSoI7CWYk6uTrpXSMorIY8p2LbX8nGKOv5fbPGCFXJ2qIEdsUlzY4RJEgNZr61hA2+IpN4Dt9ctMoMOmwJ98ueOSu5nCqpJH2i01X45iOskL7bROcCcA/qTxUIy7VnygfW1RMQ1eM28Yb7uJxTAhdVR2ckU5e+vHHwodmnBi2iFvkULlT09Qntg+g9N9wPsSQ28HqmNu5chNJZ8Mqs7lCjyBdiR77/plkdqGb71o+yBeRT1+XqiQ7uRIpB4SA/wNNwvkdfLZoIPF8RW7vcHXr3iowtBNJCh0dr91ndS3MxWzY3wARn0/2+MfE5RqWenxcDy+UPxzpgomWhrvQI8YSz3Chqngj/q5S7jKM0tI96pk6ReMYi4CDmYV4569DHf9ETa9TYXM6xiYyQtB85V037egXTAssQabChHI/d15BVlryIrY2WynmLfSihuMFCPsqdnrwgZY1bG9FN5vOaOK7E0nVNwgXvECgT8btRQGJVZSDy07Xeto801EuPvmaFj1y/1oi8INpT6fCmrOVfQxbuDWeqHH2vQAEVF3/oO5cNCrpZKlK7CSHipVPp4M6TH9Dmv3FZNBXuYNpBa7onup3N57jZyJXml+1RzyAvms/T2o0Q2mbdK+L6AgBIzMXijDclIjI5K97ap5KXi/zjkBxNGjcQNjaYv8RFtzqjFCaAlnjyfqFsm8dAmpyCVu+rHiQKpdMnmZKnUv4Pu8IQRrzskKBuFW89dTWFtbmiV+G4GXr4hNmigi1mnfTb4PfVTII/3Xo60MMJPyF8MtASI3Tca5DKvqZsw+eUn9zpTT7il6ZyUnj8+99BPn4JJhrOUXlbINdAo0hn5buNNxHiPEuFEj0bOJsOrwVBVGcqt07lvSBEW8iiVbiouC4mhhfl7pnYU/GbpBf/Yg6E09W5Biw6X6lXNxQzzZWnDF1aBo3VaTZ5dJQ6RTBtY8HlKWgp5IhdrnkF7i4UwtiruHacBQkibCq6c/0u/gr7Q"
`endif