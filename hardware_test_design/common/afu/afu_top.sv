// afu_top.sv — minimal idle stub for the TEE design.
//
// Replaces the original Vortex GPU AFU. ed_top_wrapper_typ2 still
// instantiates afu_top, but in the TEE design RocketChip is the key
// authority and afu_top has no functional role. All AXI master valids
// are tied LOW; all slave readies are tied HIGH. This stub keeps the
// link bring-up path correct while letting us defer real AFU work.

module afu_top

import ddr_mc_top_common_pkg::*;
(

`ifdef ENABLE_1_SLICE

    output  logic  [4:0]     mc2ip_0_sr_status,               //HDM controller status
//Channel-0
     /* write address channel
      */
  input logic          ip2hdm_aximm0_awvalid    ,
  input logic  [7:0]  ip2hdm_aximm0_awid       ,
  input logic  [51:0]  ip2hdm_aximm0_awaddr     ,
  input logic  [9:0]   ip2hdm_aximm0_awlen      ,
  input logic  [3:0]   ip2hdm_aximm0_awregion   ,
  input logic          ip2hdm_aximm0_awuser     ,
  input logic  [2:0]   ip2hdm_aximm0_awsize     ,
  input logic  [1:0]   ip2hdm_aximm0_awburst    ,
  input logic  [2:0]   ip2hdm_aximm0_awprot     ,
  input logic  [3:0]   ip2hdm_aximm0_awqos      ,
  input logic  [3:0]   ip2hdm_aximm0_awcache    ,
  input logic  [1:0]   ip2hdm_aximm0_awlock     ,
  output  logic          hdm2ip_aximm0_awready    ,
     /* write data channel
      */
  input logic          ip2hdm_aximm0_wvalid     ,
  input logic  [511:0] ip2hdm_aximm0_wdata      ,
  input logic  [63:0]  ip2hdm_aximm0_wstrb      ,
  input logic          ip2hdm_aximm0_wlast      ,
  input logic          ip2hdm_aximm0_wuser      ,
  output logic           hdm2ip_aximm0_wready     ,
     /* write response channel
      */
  output  logic          hdm2ip_aximm0_bvalid     ,
  output  logic [7:0]    hdm2ip_aximm0_bid        ,
  output  logic          hdm2ip_aximm0_buser      ,
  output  logic [1:0]    hdm2ip_aximm0_bresp      ,
  input logic          ip2hdm_aximm0_bready     ,
     /* read address channel
      */
  input logic          ip2hdm_aximm0_arvalid    ,
  input logic  [7:0]  ip2hdm_aximm0_arid       ,
  input logic  [51:0]  ip2hdm_aximm0_araddr     ,
  input logic  [9:0]   ip2hdm_aximm0_arlen      ,
  input logic  [3:0]   ip2hdm_aximm0_arregion   ,
  input logic          ip2hdm_aximm0_aruser     ,
  input logic  [2:0]   ip2hdm_aximm0_arsize     ,
  input logic  [1:0]   ip2hdm_aximm0_arburst    ,
  input logic  [2:0]   ip2hdm_aximm0_arprot     ,
  input logic  [3:0]   ip2hdm_aximm0_arqos      ,
  input logic  [3:0]   ip2hdm_aximm0_arcache    ,
  input logic  [1:0]   ip2hdm_aximm0_arlock     ,
  output logic          hdm2ip_aximm0_arready    ,
     /* read response channel
      */
  output  logic          hdm2ip_aximm0_rvalid     ,
  output  logic          hdm2ip_aximm0_rlast      ,
  output  logic  [7:0]   hdm2ip_aximm0_rid        ,
  output  logic  [511:0] hdm2ip_aximm0_rdata      ,
  output  logic          hdm2ip_aximm0_ruser      ,
  output  logic  [1:0]   hdm2ip_aximm0_rresp      ,
  input   logic          ip2hdm_aximm0_rready    ,


`elsif ENABLE_4_SLICE   // MC_CHANNEL=4

  output  logic  [4:0]     mc2ip_0_sr_status,               //HDM controller status
  output  logic  [4:0]     mc2ip_1_sr_status,               //HDM controller status
  output  logic  [4:0]     mc2ip_2_sr_status,               //HDM controller status
  output  logic  [4:0]     mc2ip_3_sr_status,               //HDM controller status
//Channel-0
     /* write address channel
      */
  input logic          ip2hdm_aximm0_awvalid    ,
  input logic  [7:0]   ip2hdm_aximm0_awid       ,
  input logic  [51:0]  ip2hdm_aximm0_awaddr     ,
  input logic  [9:0]   ip2hdm_aximm0_awlen      ,
  input logic  [3:0]   ip2hdm_aximm0_awregion   ,
  input logic          ip2hdm_aximm0_awuser     ,
  input logic  [2:0]   ip2hdm_aximm0_awsize     ,
  input logic  [1:0]   ip2hdm_aximm0_awburst    ,
  input logic  [2:0]   ip2hdm_aximm0_awprot     ,
  input logic  [3:0]   ip2hdm_aximm0_awqos      ,
  input logic  [3:0]   ip2hdm_aximm0_awcache    ,
  input logic  [1:0]   ip2hdm_aximm0_awlock     ,
  output  logic          hdm2ip_aximm0_awready    ,
     /* write data channel
      */
  input logic          ip2hdm_aximm0_wvalid     ,
  input logic  [511:0] ip2hdm_aximm0_wdata      ,
  input logic  [63:0]  ip2hdm_aximm0_wstrb      ,
  input logic          ip2hdm_aximm0_wlast      ,
  input logic          ip2hdm_aximm0_wuser      ,
  output logic           hdm2ip_aximm0_wready     ,
     /* write response channel
      */
  output  logic          hdm2ip_aximm0_bvalid     ,
  output  logic [7:0]    hdm2ip_aximm0_bid        ,
  output  logic          hdm2ip_aximm0_buser      ,
  output  logic [1:0]    hdm2ip_aximm0_bresp      ,
  input logic          ip2hdm_aximm0_bready     ,
     /* read address channel
      */
  input logic          ip2hdm_aximm0_arvalid    ,
  input logic  [7:0]  ip2hdm_aximm0_arid       ,
  input logic  [51:0]  ip2hdm_aximm0_araddr     ,
  input logic  [9:0]   ip2hdm_aximm0_arlen      ,
  input logic  [3:0]   ip2hdm_aximm0_arregion   ,
  input logic          ip2hdm_aximm0_aruser     ,
  input logic  [2:0]   ip2hdm_aximm0_arsize     ,
  input logic  [1:0]   ip2hdm_aximm0_arburst    ,
  input logic  [2:0]   ip2hdm_aximm0_arprot     ,
  input logic  [3:0]   ip2hdm_aximm0_arqos      ,
  input logic  [3:0]   ip2hdm_aximm0_arcache    ,
  input logic  [1:0]   ip2hdm_aximm0_arlock     ,
  output logic          hdm2ip_aximm0_arready    ,
     /* read response channel
      */
  output  logic          hdm2ip_aximm0_rvalid     ,
  output  logic          hdm2ip_aximm0_rlast      ,
  output  logic  [7:0]   hdm2ip_aximm0_rid        ,
  output  logic  [511:0] hdm2ip_aximm0_rdata      ,
  output  logic          hdm2ip_aximm0_ruser      ,
  output  logic  [1:0]   hdm2ip_aximm0_rresp      ,
  input   logic          ip2hdm_aximm0_rready    ,


//Channel-1
     /* write address channel
      */
  input logic          ip2hdm_aximm1_awvalid    ,
  input logic  [7:0]  ip2hdm_aximm1_awid       ,
  input logic  [51:0]  ip2hdm_aximm1_awaddr     ,
  input logic  [9:0]   ip2hdm_aximm1_awlen      ,
  input logic  [3:0]   ip2hdm_aximm1_awregion   ,
  input logic          ip2hdm_aximm1_awuser     ,
  input logic  [2:0]   ip2hdm_aximm1_awsize     ,
  input logic  [1:0]   ip2hdm_aximm1_awburst    ,
  input logic  [2:0]   ip2hdm_aximm1_awprot     ,
  input logic  [3:0]   ip2hdm_aximm1_awqos      ,
  input logic  [3:0]   ip2hdm_aximm1_awcache    ,
  input logic  [1:0]   ip2hdm_aximm1_awlock     ,
  output  logic          hdm2ip_aximm1_awready    ,
     /* write data channel
      */
  input logic          ip2hdm_aximm1_wvalid     ,
  input logic  [511:0] ip2hdm_aximm1_wdata      ,
  input logic  [63:0]  ip2hdm_aximm1_wstrb      ,
  input logic          ip2hdm_aximm1_wlast      ,
  input logic          ip2hdm_aximm1_wuser      ,
  output logic           hdm2ip_aximm1_wready     ,
     /* write response channel
      */
  output  logic          hdm2ip_aximm1_bvalid     ,
  output  logic [7:0]    hdm2ip_aximm1_bid        ,
  output  logic          hdm2ip_aximm1_buser      ,
  output  logic [1:0]    hdm2ip_aximm1_bresp      ,
  input logic          ip2hdm_aximm1_bready     ,
     /* read address channel
      */
  input logic          ip2hdm_aximm1_arvalid    ,
  input logic  [7:0]  ip2hdm_aximm1_arid       ,
  input logic  [51:0]  ip2hdm_aximm1_araddr     ,
  input logic  [9:0]   ip2hdm_aximm1_arlen      ,
  input logic  [3:0]   ip2hdm_aximm1_arregion   ,
  input logic          ip2hdm_aximm1_aruser     ,
  input logic  [2:0]   ip2hdm_aximm1_arsize     ,
  input logic  [1:0]   ip2hdm_aximm1_arburst    ,
  input logic  [2:0]   ip2hdm_aximm1_arprot     ,
  input logic  [3:0]   ip2hdm_aximm1_arqos      ,
  input logic  [3:0]   ip2hdm_aximm1_arcache    ,
  input logic  [1:0]   ip2hdm_aximm1_arlock     ,
  output logic          hdm2ip_aximm1_arready    ,
     /* read response channel
      */
  output  logic          hdm2ip_aximm1_rvalid     ,
  output  logic          hdm2ip_aximm1_rlast      ,
  output  logic  [7:0]   hdm2ip_aximm1_rid        ,
  output  logic  [511:0] hdm2ip_aximm1_rdata      ,
  output  logic          hdm2ip_aximm1_ruser      ,
  output  logic  [1:0]   hdm2ip_aximm1_rresp      ,
  input   logic          ip2hdm_aximm1_rready    ,

//Channel-2
     /* write address channel
      */
  input logic          ip2hdm_aximm2_awvalid    ,
  input logic  [7:0]  ip2hdm_aximm2_awid       ,
  input logic  [51:0]  ip2hdm_aximm2_awaddr     ,
  input logic  [9:0]   ip2hdm_aximm2_awlen      ,
  input logic  [3:0]   ip2hdm_aximm2_awregion   ,
  input logic          ip2hdm_aximm2_awuser     ,
  input logic  [2:0]   ip2hdm_aximm2_awsize     ,
  input logic  [1:0]   ip2hdm_aximm2_awburst    ,
  input logic  [2:0]   ip2hdm_aximm2_awprot     ,
  input logic  [3:0]   ip2hdm_aximm2_awqos      ,
  input logic  [3:0]   ip2hdm_aximm2_awcache    ,
  input logic  [1:0]   ip2hdm_aximm2_awlock     ,
  output  logic          hdm2ip_aximm2_awready    ,
     /* write data channel
      */
  input logic          ip2hdm_aximm2_wvalid     ,
  input logic  [511:0] ip2hdm_aximm2_wdata      ,
  input logic  [63:0]  ip2hdm_aximm2_wstrb      ,
  input logic          ip2hdm_aximm2_wlast      ,
  input logic          ip2hdm_aximm2_wuser      ,
  output logic           hdm2ip_aximm2_wready     ,
     /* write response channel
      */
  output  logic          hdm2ip_aximm2_bvalid     ,
  output  logic [7:0]    hdm2ip_aximm2_bid        ,
  output  logic          hdm2ip_aximm2_buser      ,
  output  logic [1:0]    hdm2ip_aximm2_bresp      ,
  input logic          ip2hdm_aximm2_bready     ,
     /* read address channel
      */
  input logic          ip2hdm_aximm2_arvalid    ,
  input logic  [7:0]  ip2hdm_aximm2_arid       ,
  input logic  [51:0]  ip2hdm_aximm2_araddr     ,
  input logic  [9:0]   ip2hdm_aximm2_arlen      ,
  input logic  [3:0]   ip2hdm_aximm2_arregion   ,
  input logic          ip2hdm_aximm2_aruser     ,
  input logic  [2:0]   ip2hdm_aximm2_arsize     ,
  input logic  [1:0]   ip2hdm_aximm2_arburst    ,
  input logic  [2:0]   ip2hdm_aximm2_arprot     ,
  input logic  [3:0]   ip2hdm_aximm2_arqos      ,
  input logic  [3:0]   ip2hdm_aximm2_arcache    ,
  input logic  [1:0]   ip2hdm_aximm2_arlock     ,
  output logic          hdm2ip_aximm2_arready    ,
     /* read response channel
      */
  output  logic          hdm2ip_aximm2_rvalid     ,
  output  logic          hdm2ip_aximm2_rlast      ,
  output  logic  [7:0]   hdm2ip_aximm2_rid        ,
  output  logic  [511:0] hdm2ip_aximm2_rdata      ,
  output  logic          hdm2ip_aximm2_ruser      ,
  output  logic  [1:0]   hdm2ip_aximm2_rresp      ,
  input   logic          ip2hdm_aximm2_rready     ,

//Channel-3
     /* write address channel
      */
  input logic          ip2hdm_aximm3_awvalid    ,
  input logic  [7:0]  ip2hdm_aximm3_awid       ,
  input logic  [51:0]  ip2hdm_aximm3_awaddr     ,
  input logic  [9:0]   ip2hdm_aximm3_awlen      ,
  input logic  [3:0]   ip2hdm_aximm3_awregion   ,
  input logic          ip2hdm_aximm3_awuser     ,
  input logic  [2:0]   ip2hdm_aximm3_awsize     ,
  input logic  [1:0]   ip2hdm_aximm3_awburst    ,
  input logic  [2:0]   ip2hdm_aximm3_awprot     ,
  input logic  [3:0]   ip2hdm_aximm3_awqos      ,
  input logic  [3:0]   ip2hdm_aximm3_awcache    ,
  input logic  [1:0]   ip2hdm_aximm3_awlock     ,
  output  logic          hdm2ip_aximm3_awready    ,
     /* write data channel
      */
  input logic          ip2hdm_aximm3_wvalid     ,
  input logic  [511:0] ip2hdm_aximm3_wdata      ,
  input logic  [63:0]  ip2hdm_aximm3_wstrb      ,
  input logic          ip2hdm_aximm3_wlast      ,
  input logic          ip2hdm_aximm3_wuser      ,
  output logic           hdm2ip_aximm3_wready     ,
     /* write response channel
      */
  output  logic          hdm2ip_aximm3_bvalid     ,
  output  logic [7:0]    hdm2ip_aximm3_bid        ,
  output  logic          hdm2ip_aximm3_buser      ,
  output  logic [1:0]    hdm2ip_aximm3_bresp      ,
  input logic          ip2hdm_aximm3_bready     ,
     /* read address channel
      */
  input logic          ip2hdm_aximm3_arvalid    ,
  input logic  [7:0]  ip2hdm_aximm3_arid       ,
  input logic  [51:0]  ip2hdm_aximm3_araddr     ,
  input logic  [9:0]   ip2hdm_aximm3_arlen      ,
  input logic  [3:0]   ip2hdm_aximm3_arregion   ,
  input logic          ip2hdm_aximm3_aruser     ,
  input logic  [2:0]   ip2hdm_aximm3_arsize     ,
  input logic  [1:0]   ip2hdm_aximm3_arburst    ,
  input logic  [2:0]   ip2hdm_aximm3_arprot     ,
  input logic  [3:0]   ip2hdm_aximm3_arqos      ,
  input logic  [3:0]   ip2hdm_aximm3_arcache    ,
  input logic  [1:0]   ip2hdm_aximm3_arlock     ,
  output logic          hdm2ip_aximm3_arready    ,
     /* read response channel
      */
  output  logic          hdm2ip_aximm3_rvalid     ,
  output  logic          hdm2ip_aximm3_rlast      ,
  output  logic  [7:0]   hdm2ip_aximm3_rid        ,
  output  logic  [511:0] hdm2ip_aximm3_rdata      ,
  output  logic          hdm2ip_aximm3_ruser      ,
  output  logic  [1:0]   hdm2ip_aximm3_rresp      ,
  input   logic          ip2hdm_aximm3_rready   ,

   `else // 2_SLICE

  output  logic  [4:0]     mc2ip_0_sr_status,               //HDM controller status
  output  logic  [4:0]     mc2ip_1_sr_status,               //HDM controller status
//Channel-0
     /* write address channel
      */
  input logic          ip2hdm_aximm0_awvalid    ,
  input logic  [7:0]   ip2hdm_aximm0_awid       ,
  input logic  [51:0]  ip2hdm_aximm0_awaddr     ,
  input logic  [9:0]   ip2hdm_aximm0_awlen      ,
  input logic  [3:0]   ip2hdm_aximm0_awregion   ,
  input logic          ip2hdm_aximm0_awuser     ,
  input logic  [2:0]   ip2hdm_aximm0_awsize     ,
  input logic  [1:0]   ip2hdm_aximm0_awburst    ,
  input logic  [2:0]   ip2hdm_aximm0_awprot     ,
  input logic  [3:0]   ip2hdm_aximm0_awqos      ,
  input logic  [3:0]   ip2hdm_aximm0_awcache    ,
  input logic  [1:0]   ip2hdm_aximm0_awlock     ,
  output  logic          hdm2ip_aximm0_awready    ,
     /* write data channel
      */
  input logic          ip2hdm_aximm0_wvalid     ,
  input logic  [511:0] ip2hdm_aximm0_wdata      ,
  input logic  [63:0]  ip2hdm_aximm0_wstrb      ,
  input logic          ip2hdm_aximm0_wlast      ,
  input logic          ip2hdm_aximm0_wuser      ,
  output logic           hdm2ip_aximm0_wready     ,
     /* write response channel
      */
  output  logic          hdm2ip_aximm0_bvalid     ,
  output  logic [7:0]    hdm2ip_aximm0_bid        ,
  output  logic          hdm2ip_aximm0_buser      ,
  output  logic [1:0]    hdm2ip_aximm0_bresp      ,
  input logic          ip2hdm_aximm0_bready     ,
     /* read address channel
      */
  input logic          ip2hdm_aximm0_arvalid    ,
  input logic  [7:0]  ip2hdm_aximm0_arid       ,
  input logic  [51:0]  ip2hdm_aximm0_araddr     ,
  input logic  [9:0]   ip2hdm_aximm0_arlen      ,
  input logic  [3:0]   ip2hdm_aximm0_arregion   ,
  input logic          ip2hdm_aximm0_aruser     ,
  input logic  [2:0]   ip2hdm_aximm0_arsize     ,
  input logic  [1:0]   ip2hdm_aximm0_arburst    ,
  input logic  [2:0]   ip2hdm_aximm0_arprot     ,
  input logic  [3:0]   ip2hdm_aximm0_arqos      ,
  input logic  [3:0]   ip2hdm_aximm0_arcache    ,
  input logic  [1:0]   ip2hdm_aximm0_arlock     ,
  output logic          hdm2ip_aximm0_arready    ,
     /* read response channel
      */
  output  logic          hdm2ip_aximm0_rvalid     ,
  output  logic          hdm2ip_aximm0_rlast      ,
  output  logic  [7:0]   hdm2ip_aximm0_rid        ,
  output  logic  [511:0] hdm2ip_aximm0_rdata      ,
  output  logic          hdm2ip_aximm0_ruser      ,
  output  logic  [1:0]   hdm2ip_aximm0_rresp      ,
  input   logic          ip2hdm_aximm0_rready    ,


//Channel-1
     /* write address channel
      */
  input logic          ip2hdm_aximm1_awvalid    ,
  input logic  [7:0]  ip2hdm_aximm1_awid       ,
  input logic  [51:0]  ip2hdm_aximm1_awaddr     ,
  input logic  [9:0]   ip2hdm_aximm1_awlen      ,
  input logic  [3:0]   ip2hdm_aximm1_awregion   ,
  input logic          ip2hdm_aximm1_awuser     ,
  input logic  [2:0]   ip2hdm_aximm1_awsize     ,
  input logic  [1:0]   ip2hdm_aximm1_awburst    ,
  input logic  [2:0]   ip2hdm_aximm1_awprot     ,
  input logic  [3:0]   ip2hdm_aximm1_awqos      ,
  input logic  [3:0]   ip2hdm_aximm1_awcache    ,
  input logic  [1:0]   ip2hdm_aximm1_awlock     ,
  output  logic          hdm2ip_aximm1_awready    ,
     /* write data channel
      */
  input logic          ip2hdm_aximm1_wvalid     ,
  input logic  [511:0] ip2hdm_aximm1_wdata      ,
  input logic  [63:0]  ip2hdm_aximm1_wstrb      ,
  input logic          ip2hdm_aximm1_wlast      ,
  input logic          ip2hdm_aximm1_wuser      ,
  output logic           hdm2ip_aximm1_wready     ,
     /* write response channel
      */
  output  logic          hdm2ip_aximm1_bvalid     ,
  output  logic [7:0]    hdm2ip_aximm1_bid        ,
  output  logic          hdm2ip_aximm1_buser      ,
  output  logic [1:0]    hdm2ip_aximm1_bresp      ,
  input logic          ip2hdm_aximm1_bready     ,
     /* read address channel
      */
  input logic          ip2hdm_aximm1_arvalid    ,
  input logic  [7:0]  ip2hdm_aximm1_arid       ,
  input logic  [51:0]  ip2hdm_aximm1_araddr     ,
  input logic  [9:0]   ip2hdm_aximm1_arlen      ,
  input logic  [3:0]   ip2hdm_aximm1_arregion   ,
  input logic          ip2hdm_aximm1_aruser     ,
  input logic  [2:0]   ip2hdm_aximm1_arsize     ,
  input logic  [1:0]   ip2hdm_aximm1_arburst    ,
  input logic  [2:0]   ip2hdm_aximm1_arprot     ,
  input logic  [3:0]   ip2hdm_aximm1_arqos      ,
  input logic  [3:0]   ip2hdm_aximm1_arcache    ,
  input logic  [1:0]   ip2hdm_aximm1_arlock     ,
  output logic          hdm2ip_aximm1_arready    ,
     /* read response channel
      */
  output  logic          hdm2ip_aximm1_rvalid     ,
  output  logic          hdm2ip_aximm1_rlast      ,
  output  logic  [7:0]   hdm2ip_aximm1_rid        ,
  output  logic  [511:0] hdm2ip_aximm1_rdata      ,
  output  logic          hdm2ip_aximm1_ruser      ,
  output  logic  [1:0]   hdm2ip_aximm1_rresp      ,
  input   logic          ip2hdm_aximm1_rready    ,

  // GPU CSR via CAFU AVMM (125 MHz domain)
  input  logic        gpu_avmm_clk,
  input  logic        gpu_avmm_rstn,
  input  logic [21:0] gpu_avmm_address,
  input  logic [63:0] gpu_avmm_writedata,
  input  logic        gpu_avmm_write,
  input  logic        gpu_avmm_read,
  input  logic [7:0]  gpu_avmm_byteenable,
  output logic        gpu_avmm_waitrequest,
  output logic [63:0] gpu_avmm_readdata,
  output logic        gpu_avmm_readdatavalid,

`endif

  input logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0][4:0] mc_status,
  /* only supporting the axi4 for HDM memory traffic to/from IP
   */
  /* External MC_TOP <--> CXL-IP - write address channels
   */
   output logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0]                                                        ip2hdm_aximm_awvalid,
   output logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0][ddr_mc_top_common_pkg::MCTOP_MC_AXI_WAC_ID_BW-1:0]     ip2hdm_aximm_awid,
   output logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0][ddr_mc_top_common_pkg::MCTOP_MC_AXI_WAC_ADDR_BW-1:0]   ip2hdm_aximm_awaddr,
   output logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0][ddr_mc_top_common_pkg::MCTOP_MC_AXI_WAC_BLEN_BW-1:0]   ip2hdm_aximm_awlen,
   output logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0][ddr_mc_top_common_pkg::MCTOP_MC_AXI_WAC_REGION_BW-1:0] ip2hdm_aximm_awregion,
   output logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0][ddr_mc_top_common_pkg::MCTOP_MC_AXI_WAC_USER_BW-1:0]   ip2hdm_aximm_awuser,
   output logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0][ddr_mc_top_common_pkg::MCTOP_AFU_AXI_SIZE_WIDTH-1:0]   ip2hdm_aximm_awsize,
   output logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0][ddr_mc_top_common_pkg::MCTOP_AFU_AXI_BURST_WIDTH-1:0]  ip2hdm_aximm_awburst,
   output logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0][ddr_mc_top_common_pkg::MCTOP_AFU_AXI_PROT_WIDTH-1:0]   ip2hdm_aximm_awprot,
   output logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0][ddr_mc_top_common_pkg::MCTOP_AFU_AXI_QOS_WIDTH-1:0]    ip2hdm_aximm_awqos,
   output logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0][ddr_mc_top_common_pkg::MCTOP_AFU_AXI_CACHE_WIDTH-1:0]  ip2hdm_aximm_awcache,
   output logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0][ddr_mc_top_common_pkg::MCTOP_AFU_AXI_LOCK_WIDTH-1:0]   ip2hdm_aximm_awlock,
  input logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0]                                                        hdm2ip_aximm_awready,
  /* External MC_TOP <--> CXL-IP - write data channel
   */
   output logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0]                                                      ip2hdm_aximm_wvalid,
   output logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0][ddr_mc_top_common_pkg::MCTOP_MC_AXI_WDC_DATA_BW-1:0] ip2hdm_aximm_wdata,
   output logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0][ddr_mc_top_common_pkg::MCTOP_MC_AXI_WDC_STRB_BW-1:0] ip2hdm_aximm_wstrb,
   output logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0]                                                      ip2hdm_aximm_wlast,
   output logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0][ddr_mc_top_common_pkg::MCTOP_MC_AXI_WDC_USER_BW-1:0] ip2hdm_aximm_wuser,
  input logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0]                                                      hdm2ip_aximm_wready,
  /* External MC_TOP <--> CXL-IP - write response channel
   */
  input logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0]                                                      hdm2ip_aximm_bvalid,
  input logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0][ddr_mc_top_common_pkg::MCTOP_MC_AXI_WRC_ID_BW-1:0]   hdm2ip_aximm_bid,
  input logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0][ddr_mc_top_common_pkg::MCTOP_MC_AXI_WRC_USER_BW-1:0] hdm2ip_aximm_buser,
  input logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0][ddr_mc_top_common_pkg::MCTOP_AFU_AXI_RESP_WIDTH-1:0] hdm2ip_aximm_bresp,
   output logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0]                                                      ip2hdm_aximm_bready,
  /* External MC_TOP <--> CXL-IP - read address channel
   */
   output logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0]                                                        ip2hdm_aximm_arvalid,
   output logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0][ddr_mc_top_common_pkg::MCTOP_MC_AXI_RAC_ID_BW-1:0]     ip2hdm_aximm_arid,
   output logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0][ddr_mc_top_common_pkg::MCTOP_MC_AXI_RAC_ADDR_BW-1:0]   ip2hdm_aximm_araddr,
   output logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0][ddr_mc_top_common_pkg::MCTOP_MC_AXI_RAC_BLEN_BW-1:0]   ip2hdm_aximm_arlen,
   output logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0][ddr_mc_top_common_pkg::MCTOP_MC_AXI_RAC_REGION_BW-1:0] ip2hdm_aximm_arregion,
   output logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0][ddr_mc_top_common_pkg::MCTOP_MC_AXI_RAC_USER_BW-1:0]   ip2hdm_aximm_aruser,
   output logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0][ddr_mc_top_common_pkg::MCTOP_AFU_AXI_SIZE_WIDTH-1:0]   ip2hdm_aximm_arsize,
   output logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0][ddr_mc_top_common_pkg::MCTOP_AFU_AXI_BURST_WIDTH-1:0]  ip2hdm_aximm_arburst,
   output logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0][ddr_mc_top_common_pkg::MCTOP_AFU_AXI_PROT_WIDTH-1:0]   ip2hdm_aximm_arprot,
   output logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0][ddr_mc_top_common_pkg::MCTOP_AFU_AXI_QOS_WIDTH-1:0]    ip2hdm_aximm_arqos,
   output logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0][ddr_mc_top_common_pkg::MCTOP_AFU_AXI_CACHE_WIDTH-1:0]  ip2hdm_aximm_arcache,
   output logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0][ddr_mc_top_common_pkg::MCTOP_AFU_AXI_LOCK_WIDTH-1:0]   ip2hdm_aximm_arlock,
  input logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0]                                                        hdm2ip_aximm_arready,
  /* External MC_TOP <--> CXL-IP - read response channel
   */
  input logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0]                                                      hdm2ip_aximm_rvalid,
  input logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0]                                                      hdm2ip_aximm_rlast,
  input logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0][ddr_mc_top_common_pkg::MCTOP_MC_AXI_RRC_ID_BW-1:0]   hdm2ip_aximm_rid,
  input logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0][ddr_mc_top_common_pkg::MCTOP_MC_AXI_RRC_DATA_BW-1:0] hdm2ip_aximm_rdata,
  input logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0][ddr_mc_top_common_pkg::MCTOP_MC_AXI_RRC_USER_BW-1:0] hdm2ip_aximm_ruser,
  input logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0][ddr_mc_top_common_pkg::MCTOP_AFU_AXI_RESP_WIDTH-1:0] hdm2ip_aximm_rresp,
   output logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0]                                                      ip2hdm_aximm_rready

, input ip2hdm_clk
, input ip2hdm_reset_n
, input [31:0] read_delay

`ifdef BOUNCE_BUF_EN
// Bounce buffer interceptor configuration & crypto keys
, input  logic        bb_enable
, input  logic [51:0] bb_base_addr_cfg
, input  logic [5:0]  bb_size_log2_cfg
, input  logic [255:0] bb_k1_key
, input  logic [255:0] bb_k2_key
, input  logic [95:0]  bb_k1_iv_base
, input  logic [95:0]  bb_k2_iv_base
, input  logic         bb_keys_valid
`endif
);

// =========================================================================
// Minimal idle stub — all outputs driven to safe defaults.
//
// HDM slave-side ready signals are HIGH so the R-Tile never stalls.
// HDM slave-side valid/response outputs are LOW (no responses generated).
// Packed master AXI outputs (ip2hdm_aximm_*) are all zero (no traffic).
// mc2ip_*_sr_status reflects mc_status passthrough (informational only).
// gpu_avmm outputs: waitrequest LOW (not busy), readdata/readdatavalid 0.
// =========================================================================

`ifdef ENABLE_1_SLICE

  // HDM controller status passthrough
  assign mc2ip_0_sr_status = mc_status[0];

  // HDM AXI Ch0 slave-facing outputs: readies HIGH, valids/data LOW
  assign hdm2ip_aximm0_awready = 1'b1;
  assign hdm2ip_aximm0_wready  = 1'b1;
  assign hdm2ip_aximm0_bvalid  = 1'b0;
  assign hdm2ip_aximm0_bid     = 8'h0;
  assign hdm2ip_aximm0_buser   = 1'b0;
  assign hdm2ip_aximm0_bresp   = 2'b00;
  assign hdm2ip_aximm0_arready = 1'b1;
  assign hdm2ip_aximm0_rvalid  = 1'b0;
  assign hdm2ip_aximm0_rlast   = 1'b0;
  assign hdm2ip_aximm0_rid     = 8'h0;
  assign hdm2ip_aximm0_rdata   = 512'h0;
  assign hdm2ip_aximm0_ruser   = 1'b0;
  assign hdm2ip_aximm0_rresp   = 2'b00;

`elsif ENABLE_4_SLICE

  // HDM controller status passthrough
  assign mc2ip_0_sr_status = mc_status[0];
  assign mc2ip_1_sr_status = mc_status[1];
  assign mc2ip_2_sr_status = mc_status[2];
  assign mc2ip_3_sr_status = mc_status[3];

  // HDM AXI Ch0 slave-facing outputs
  assign hdm2ip_aximm0_awready = 1'b1;
  assign hdm2ip_aximm0_wready  = 1'b1;
  assign hdm2ip_aximm0_bvalid  = 1'b0;
  assign hdm2ip_aximm0_bid     = 8'h0;
  assign hdm2ip_aximm0_buser   = 1'b0;
  assign hdm2ip_aximm0_bresp   = 2'b00;
  assign hdm2ip_aximm0_arready = 1'b1;
  assign hdm2ip_aximm0_rvalid  = 1'b0;
  assign hdm2ip_aximm0_rlast   = 1'b0;
  assign hdm2ip_aximm0_rid     = 8'h0;
  assign hdm2ip_aximm0_rdata   = 512'h0;
  assign hdm2ip_aximm0_ruser   = 1'b0;
  assign hdm2ip_aximm0_rresp   = 2'b00;

  // HDM AXI Ch1 slave-facing outputs
  assign hdm2ip_aximm1_awready = 1'b1;
  assign hdm2ip_aximm1_wready  = 1'b1;
  assign hdm2ip_aximm1_bvalid  = 1'b0;
  assign hdm2ip_aximm1_bid     = 8'h0;
  assign hdm2ip_aximm1_buser   = 1'b0;
  assign hdm2ip_aximm1_bresp   = 2'b00;
  assign hdm2ip_aximm1_arready = 1'b1;
  assign hdm2ip_aximm1_rvalid  = 1'b0;
  assign hdm2ip_aximm1_rlast   = 1'b0;
  assign hdm2ip_aximm1_rid     = 8'h0;
  assign hdm2ip_aximm1_rdata   = 512'h0;
  assign hdm2ip_aximm1_ruser   = 1'b0;
  assign hdm2ip_aximm1_rresp   = 2'b00;

  // HDM AXI Ch2 slave-facing outputs
  assign hdm2ip_aximm2_awready = 1'b1;
  assign hdm2ip_aximm2_wready  = 1'b1;
  assign hdm2ip_aximm2_bvalid  = 1'b0;
  assign hdm2ip_aximm2_bid     = 8'h0;
  assign hdm2ip_aximm2_buser   = 1'b0;
  assign hdm2ip_aximm2_bresp   = 2'b00;
  assign hdm2ip_aximm2_arready = 1'b1;
  assign hdm2ip_aximm2_rvalid  = 1'b0;
  assign hdm2ip_aximm2_rlast   = 1'b0;
  assign hdm2ip_aximm2_rid     = 8'h0;
  assign hdm2ip_aximm2_rdata   = 512'h0;
  assign hdm2ip_aximm2_ruser   = 1'b0;
  assign hdm2ip_aximm2_rresp   = 2'b00;

  // HDM AXI Ch3 slave-facing outputs
  assign hdm2ip_aximm3_awready = 1'b1;
  assign hdm2ip_aximm3_wready  = 1'b1;
  assign hdm2ip_aximm3_bvalid  = 1'b0;
  assign hdm2ip_aximm3_bid     = 8'h0;
  assign hdm2ip_aximm3_buser   = 1'b0;
  assign hdm2ip_aximm3_bresp   = 2'b00;
  assign hdm2ip_aximm3_arready = 1'b1;
  assign hdm2ip_aximm3_rvalid  = 1'b0;
  assign hdm2ip_aximm3_rlast   = 1'b0;
  assign hdm2ip_aximm3_rid     = 8'h0;
  assign hdm2ip_aximm3_rdata   = 512'h0;
  assign hdm2ip_aximm3_ruser   = 1'b0;
  assign hdm2ip_aximm3_rresp   = 2'b00;

`else // 2_SLICE

  // HDM controller status passthrough
  assign mc2ip_0_sr_status = mc_status[0];
  assign mc2ip_1_sr_status = mc_status[1];

  // HDM AXI Ch0 slave-facing outputs
  assign hdm2ip_aximm0_awready = 1'b1;
  assign hdm2ip_aximm0_wready  = 1'b1;
  assign hdm2ip_aximm0_bvalid  = 1'b0;
  assign hdm2ip_aximm0_bid     = 8'h0;
  assign hdm2ip_aximm0_buser   = 1'b0;
  assign hdm2ip_aximm0_bresp   = 2'b00;
  assign hdm2ip_aximm0_arready = 1'b1;
  assign hdm2ip_aximm0_rvalid  = 1'b0;
  assign hdm2ip_aximm0_rlast   = 1'b0;
  assign hdm2ip_aximm0_rid     = 8'h0;
  assign hdm2ip_aximm0_rdata   = 512'h0;
  assign hdm2ip_aximm0_ruser   = 1'b0;
  assign hdm2ip_aximm0_rresp   = 2'b00;

  // HDM AXI Ch1 slave-facing outputs
  assign hdm2ip_aximm1_awready = 1'b1;
  assign hdm2ip_aximm1_wready  = 1'b1;
  assign hdm2ip_aximm1_bvalid  = 1'b0;
  assign hdm2ip_aximm1_bid     = 8'h0;
  assign hdm2ip_aximm1_buser   = 1'b0;
  assign hdm2ip_aximm1_bresp   = 2'b00;
  assign hdm2ip_aximm1_arready = 1'b1;
  assign hdm2ip_aximm1_rvalid  = 1'b0;
  assign hdm2ip_aximm1_rlast   = 1'b0;
  assign hdm2ip_aximm1_rid     = 8'h0;
  assign hdm2ip_aximm1_rdata   = 512'h0;
  assign hdm2ip_aximm1_ruser   = 1'b0;
  assign hdm2ip_aximm1_rresp   = 2'b00;

  // GPU AVMM outputs: not busy, no read data
  assign gpu_avmm_waitrequest  = 1'b0;
  assign gpu_avmm_readdata     = 64'h0;
  assign gpu_avmm_readdatavalid = 1'b0;

`endif

// Packed MC master AXI outputs — all zero (no traffic to EMIF/MC)
assign ip2hdm_aximm_awvalid  = '0;
assign ip2hdm_aximm_awid     = '0;
assign ip2hdm_aximm_awaddr   = '0;
assign ip2hdm_aximm_awlen    = '0;
assign ip2hdm_aximm_awregion = '0;
assign ip2hdm_aximm_awuser   = '0;
assign ip2hdm_aximm_awsize   = '0;
assign ip2hdm_aximm_awburst  = '0;
assign ip2hdm_aximm_awprot   = '0;
assign ip2hdm_aximm_awqos    = '0;
assign ip2hdm_aximm_awcache  = '0;
assign ip2hdm_aximm_awlock   = '0;

assign ip2hdm_aximm_wvalid   = '0;
assign ip2hdm_aximm_wdata    = '0;
assign ip2hdm_aximm_wstrb    = '0;
assign ip2hdm_aximm_wlast    = '0;
assign ip2hdm_aximm_wuser    = '0;

assign ip2hdm_aximm_bready   = '1;  // always ready to accept write responses

assign ip2hdm_aximm_arvalid  = '0;
assign ip2hdm_aximm_arid     = '0;
assign ip2hdm_aximm_araddr   = '0;
assign ip2hdm_aximm_arlen    = '0;
assign ip2hdm_aximm_arregion = '0;
assign ip2hdm_aximm_aruser   = '0;
assign ip2hdm_aximm_arsize   = '0;
assign ip2hdm_aximm_arburst  = '0;
assign ip2hdm_aximm_arprot   = '0;
assign ip2hdm_aximm_arqos    = '0;
assign ip2hdm_aximm_arcache  = '0;
assign ip2hdm_aximm_arlock   = '0;

assign ip2hdm_aximm_rready   = '1;  // always ready to accept read responses

endmodule
