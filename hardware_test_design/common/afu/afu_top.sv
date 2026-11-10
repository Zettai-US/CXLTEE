// afu_top.sv - IA-780i HDM bridge for the CXL Type 2 shell.
//
// The bootable shell must not advertise CXL.mem unless host HDM requests have
// a completion path.  For the one-slice IA-780i build, R-Tile HDM channel 0 is
// wired directly into mc_top channel 0.  The wrapper-facing HDM channel 1 is
// kept present for the generated R-Tile boundary, but it is not backed by the
// one-slice memory-controller topology.

module afu_top

import ddr_mc_top_common_pkg::*;
(

`ifdef ENABLE_1_SLICE

    output  logic  [4:0]     mc2ip_0_sr_status,               //HDM controller status
    output  logic  [4:0]     mc2ip_1_sr_status,               //HDM controller status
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

//Channel-1 is still present at the CXL wrapper boundary even for one MC slice.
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
// HDM bridge.
//
// In the IA-780i one-slice build, channel 0 is backed by mc_top. Channel 1 is
// intentionally not accepted because no second MC slice is elaborated.
// gpu_avmm outputs are kept harmless; this shell does not implement a GPU CSR
// block or tmatmul accelerator.
// =========================================================================

`ifdef ENABLE_1_SLICE

  // HDM controller status passthrough
  assign mc2ip_0_sr_status = mc_status[0];

`ifdef CXL_SECURED_BOOTSTRAP
  // CXL-Secured bootstrap mode:
  //   BAR page 0 stays public for key-install payload writes.
  //   BAR page 1 is the GPU-pull aperture, locked out of pattern mode at reset.
  //   HDM0 writes are rejected until software explicitly arms the installed key.
  logic        cafu_bar_key_hit;
  logic        cafu_bar_pull_hit;
  logic        kim_ctrl_hit;
  logic        kim_avmm_waitrequest;
  logic [63:0] kim_avmm_readdata;
  logic        kim_avmm_readdatavalid;
  logic        kim_msg_ready_avmm;
  logic [18:0][63:0] kim_msg_data_unused;
  logic        kim_msg_consume_avmm;
  logic        bootstrap_keys_armed_avmm;
  logic [63:0] bootstrap_ctrl_readdata;
  logic        bootstrap_ctrl_readdatavalid;
  logic [1:0]  bootstrap_keys_sync;
  logic        bootstrap_keys_valid_hdm;

  logic        hdm_stream_valid;
  logic        hdm_stream_ready;
  logic [63:0] hdm_stream_data;
  logic [7:0]  hdm_ingress_error_status;

  logic        hdm_stream_fifo_w_ready;
  logic        hdm_stream_fifo_w_full;
  logic [5:0]  hdm_stream_fifo_w_usedw;
  logic        hdm_stream_fifo_r_req;
  logic        hdm_stream_fifo_r_empty;
  logic [5:0]  hdm_stream_fifo_r_usedw;
  logic        hdm_stream_fifo_r_valid;
  logic [63:0] hdm_stream_fifo_r_data;

  logic        pull_avmm_waitrequest;
  logic [63:0] pull_avmm_readdata;
  logic        pull_avmm_readdatavalid;
  logic        pull_stream_ready;
  logic [31:0] pull_fifo_credits;
  logic [31:0] pull_fifo_fill;
  logic [7:0]  pull_error_status;

  assign cafu_bar_key_hit  = (gpu_avmm_address[21:12] == 10'h000);
  assign cafu_bar_pull_hit = (gpu_avmm_address[21:12] == 10'h001);
  assign kim_ctrl_hit      = cafu_bar_key_hit && (gpu_avmm_address[11:0] == 12'hFF8);
  assign kim_msg_consume_avmm = gpu_avmm_write && kim_ctrl_hit &&
                                gpu_avmm_byteenable[0] && gpu_avmm_writedata[0];

  key_install_mailbox u_key_install_mbox (
      .clk                  (gpu_avmm_clk),
      .rst_n                (gpu_avmm_rstn),
      .avmm_address         (gpu_avmm_address),
      .avmm_write           (gpu_avmm_write && cafu_bar_key_hit && !kim_ctrl_hit),
      .avmm_read            (gpu_avmm_read && cafu_bar_key_hit && !kim_ctrl_hit),
      .avmm_writedata       (gpu_avmm_writedata),
      .avmm_byteenable      (gpu_avmm_byteenable),
      .avmm_waitrequest     (kim_avmm_waitrequest),
      .avmm_readdata        (kim_avmm_readdata),
      .avmm_readdatavalid   (kim_avmm_readdatavalid),
      .msg_ready            (kim_msg_ready_avmm),
      .msg_data             (kim_msg_data_unused),
      .msg_consume          (kim_msg_consume_avmm)
  );

  always_ff @(posedge gpu_avmm_clk or negedge gpu_avmm_rstn) begin
      if (!gpu_avmm_rstn) begin
          bootstrap_keys_armed_avmm <= 1'b0;
          bootstrap_ctrl_readdata <= 64'h0;
          bootstrap_ctrl_readdatavalid <= 1'b0;
      end else begin
          bootstrap_ctrl_readdatavalid <= gpu_avmm_read && kim_ctrl_hit;
          if (gpu_avmm_read && kim_ctrl_hit) begin
              bootstrap_ctrl_readdata <= {62'h0, bootstrap_keys_armed_avmm, kim_msg_ready_avmm};
          end

          if (kim_msg_consume_avmm) begin
              bootstrap_keys_armed_avmm <= 1'b0;
          end else if (gpu_avmm_write && kim_ctrl_hit &&
                       gpu_avmm_byteenable[0] && gpu_avmm_writedata[1] &&
                       kim_msg_ready_avmm) begin
              bootstrap_keys_armed_avmm <= 1'b1;
          end
      end
  end

  always_ff @(posedge ip2hdm_clk or negedge ip2hdm_reset_n) begin
      if (!ip2hdm_reset_n)
          bootstrap_keys_sync <= 2'b00;
      else
          bootstrap_keys_sync <= {bootstrap_keys_sync[0], bootstrap_keys_armed_avmm};
  end
  assign bootstrap_keys_valid_hdm = bootstrap_keys_sync[1];

  hdm_stream_ingress u_hdm0_ingress (
      .clk          (ip2hdm_clk),
      .rst_n        (ip2hdm_reset_n),
      .keys_valid   (bootstrap_keys_valid_hdm),

      .s_awvalid    (ip2hdm_aximm0_awvalid),
      .s_awready    (hdm2ip_aximm0_awready),
      .s_awid       (ip2hdm_aximm0_awid),
      .s_awaddr     (ip2hdm_aximm0_awaddr),
      .s_awlen      (ip2hdm_aximm0_awlen),
      .s_awsize     (ip2hdm_aximm0_awsize),
      .s_awburst    (ip2hdm_aximm0_awburst),

      .s_wvalid     (ip2hdm_aximm0_wvalid),
      .s_wready     (hdm2ip_aximm0_wready),
      .s_wdata      (ip2hdm_aximm0_wdata),
      .s_wstrb      (ip2hdm_aximm0_wstrb),
      .s_wlast      (ip2hdm_aximm0_wlast),

      .s_bvalid     (hdm2ip_aximm0_bvalid),
      .s_bready     (ip2hdm_aximm0_bready),
      .s_bid        (hdm2ip_aximm0_bid),
      .s_bresp      (hdm2ip_aximm0_bresp),
      .s_buser      (hdm2ip_aximm0_buser),

      .s_arvalid    (ip2hdm_aximm0_arvalid),
      .s_arready    (hdm2ip_aximm0_arready),
      .s_arid       (ip2hdm_aximm0_arid),
      .s_araddr     (ip2hdm_aximm0_araddr),
      .s_arlen      (ip2hdm_aximm0_arlen),

      .s_rvalid     (hdm2ip_aximm0_rvalid),
      .s_rready     (ip2hdm_aximm0_rready),
      .s_rid        (hdm2ip_aximm0_rid),
      .s_rdata      (hdm2ip_aximm0_rdata),
      .s_rresp      (hdm2ip_aximm0_rresp),
      .s_rlast      (hdm2ip_aximm0_rlast),
      .s_ruser      (hdm2ip_aximm0_ruser),

      .stream_valid (hdm_stream_valid),
      .stream_ready (hdm_stream_ready),
      .stream_data  (hdm_stream_data),
      .error_status (hdm_ingress_error_status)
  );

  assign hdm_stream_ready = hdm_stream_fifo_w_ready;

  fifo2_top #(
      .SCFIFO_MODE  (0),
      .DATAWIDTH    (64),
      .USEDWIDTH    (6)
  ) u_hdm_stream_cdc (
      .clk          (1'b0),
      .aclr         (1'b0),
      .sclr         (1'b0),
      .w_clk        (ip2hdm_clk),
      .w_aclr       (!ip2hdm_reset_n),
      .w_sclr       (1'b0),
      .w_req        (hdm_stream_valid && hdm_stream_ready),
      .w_data       (hdm_stream_data),
      .w_full       (hdm_stream_fifo_w_full),
      .w_usedw      (hdm_stream_fifo_w_usedw),
      .w_ready      (hdm_stream_fifo_w_ready),
      .r_clk        (gpu_avmm_clk),
      .r_aclr       (!gpu_avmm_rstn),
      .r_sclr       (1'b0),
      .r_req        (hdm_stream_fifo_r_req),
      .r_data       (hdm_stream_fifo_r_data),
      .r_empty      (hdm_stream_fifo_r_empty),
      .r_usedw      (hdm_stream_fifo_r_usedw),
      .r_valid      (hdm_stream_fifo_r_valid)
  );

  assign hdm_stream_fifo_r_req = hdm_stream_fifo_r_valid && pull_stream_ready;

  cxl_gpu_pull_window #(
      .RESET_PATTERN_MODE(1'b0)
  ) u_gpu_pull_window (
      .clk                 (gpu_avmm_clk),
      .rst_n               (gpu_avmm_rstn),
      .avmm_address        ({10'h0, gpu_avmm_address[11:0]}),
      .avmm_write          (gpu_avmm_write && cafu_bar_pull_hit),
      .avmm_read           (gpu_avmm_read && cafu_bar_pull_hit),
      .avmm_writedata      (gpu_avmm_writedata),
      .avmm_byteenable     (gpu_avmm_byteenable),
      .avmm_waitrequest    (pull_avmm_waitrequest),
      .avmm_readdata       (pull_avmm_readdata),
      .avmm_readdatavalid  (pull_avmm_readdatavalid),
      .stream_valid        (hdm_stream_fifo_r_valid && !hdm_stream_fifo_r_empty),
      .stream_ready        (pull_stream_ready),
      .stream_data         (hdm_stream_fifo_r_data),
      .fifo_credits        (pull_fifo_credits),
      .fifo_fill           (pull_fifo_fill),
      .error_status        (pull_error_status)
  );

  assign gpu_avmm_waitrequest =
      cafu_bar_key_hit  ? (kim_ctrl_hit ? 1'b0 : kim_avmm_waitrequest) :
      cafu_bar_pull_hit ? pull_avmm_waitrequest :
                          1'b0;

  assign gpu_avmm_readdata =
      (cafu_bar_key_hit && kim_ctrl_hit) ? bootstrap_ctrl_readdata :
      cafu_bar_key_hit  ? kim_avmm_readdata :
      cafu_bar_pull_hit ? pull_avmm_readdata :
                          64'h0;

  assign gpu_avmm_readdatavalid =
      (cafu_bar_key_hit && kim_ctrl_hit) ? bootstrap_ctrl_readdatavalid :
      cafu_bar_key_hit  ? kim_avmm_readdatavalid :
      cafu_bar_pull_hit ? pull_avmm_readdatavalid :
                          (gpu_avmm_read && !cafu_bar_key_hit && !cafu_bar_pull_hit);

  wire unused_cxl_secured_bootstrap = ^{
      ip2hdm_aximm0_awregion, ip2hdm_aximm0_awuser, ip2hdm_aximm0_awprot,
      ip2hdm_aximm0_awqos, ip2hdm_aximm0_awcache, ip2hdm_aximm0_awlock,
      ip2hdm_aximm0_wuser, ip2hdm_aximm0_arregion, ip2hdm_aximm0_aruser,
      ip2hdm_aximm0_arsize, ip2hdm_aximm0_arburst, ip2hdm_aximm0_arprot,
      ip2hdm_aximm0_arqos, ip2hdm_aximm0_arcache, ip2hdm_aximm0_arlock,
      hdm_stream_fifo_w_full, hdm_stream_fifo_w_usedw, hdm_stream_fifo_r_usedw,
      hdm_ingress_error_status, kim_msg_data_unused, pull_fifo_credits, pull_fifo_fill,
      pull_error_status
  };

`else
  // HDM AXI Ch0 slave-facing responses from mc_top channel 0.
  assign hdm2ip_aximm0_awready = hdm2ip_aximm_awready[0];
  assign hdm2ip_aximm0_wready  = hdm2ip_aximm_wready[0];
  assign hdm2ip_aximm0_bvalid  = hdm2ip_aximm_bvalid[0];
  assign hdm2ip_aximm0_bid     = hdm2ip_aximm_bid[0];
  assign hdm2ip_aximm0_buser   = hdm2ip_aximm_buser[0][0];
  assign hdm2ip_aximm0_bresp   = hdm2ip_aximm_bresp[0];
  assign hdm2ip_aximm0_arready = hdm2ip_aximm_arready[0];
  assign hdm2ip_aximm0_rvalid  = hdm2ip_aximm_rvalid[0];
  assign hdm2ip_aximm0_rlast   = hdm2ip_aximm_rlast[0];
  assign hdm2ip_aximm0_rid     = hdm2ip_aximm_rid[0];
  assign hdm2ip_aximm0_rdata   = hdm2ip_aximm_rdata[0];
  assign hdm2ip_aximm0_ruser   = hdm2ip_aximm_ruser[0][0];
  assign hdm2ip_aximm0_rresp   = hdm2ip_aximm_rresp[0];
`endif

  // CXL HDM channel 1 is not backed by a second IA-780i MC slice.
  assign mc2ip_1_sr_status     = 5'b0;
  assign hdm2ip_aximm1_awready = 1'b0;
  assign hdm2ip_aximm1_wready  = 1'b0;
  assign hdm2ip_aximm1_bvalid  = 1'b0;
  assign hdm2ip_aximm1_bid     = 8'h0;
  assign hdm2ip_aximm1_buser   = 1'b0;
  assign hdm2ip_aximm1_bresp   = 2'b00;
  assign hdm2ip_aximm1_arready = 1'b0;
  assign hdm2ip_aximm1_rvalid  = 1'b0;
  assign hdm2ip_aximm1_rlast   = 1'b0;
  assign hdm2ip_aximm1_rid     = 8'h0;
  assign hdm2ip_aximm1_rdata   = 512'h0;
  assign hdm2ip_aximm1_ruser   = 1'b0;
  assign hdm2ip_aximm1_rresp   = 2'b00;

`ifndef CXL_SECURED_BOOTSTRAP
  // GPU AVMM outputs: not busy, no read data
  assign gpu_avmm_waitrequest  = 1'b0;
  assign gpu_avmm_readdata     = 64'h0;
  assign gpu_avmm_readdatavalid = 1'b0;
`endif

`elsif ENABLE_4_SLICE

  // HDM controller status passthrough
  assign mc2ip_0_sr_status = mc_status[0];
  assign mc2ip_1_sr_status = mc_status[1];
  assign mc2ip_2_sr_status = mc_status[2];
  assign mc2ip_3_sr_status = mc_status[3];

  // HDM AXI Ch0 slave-facing outputs
  assign hdm2ip_aximm0_awready = 1'b0;
  assign hdm2ip_aximm0_wready  = 1'b0;
  assign hdm2ip_aximm0_bvalid  = 1'b0;
  assign hdm2ip_aximm0_bid     = 8'h0;
  assign hdm2ip_aximm0_buser   = 1'b0;
  assign hdm2ip_aximm0_bresp   = 2'b00;
  assign hdm2ip_aximm0_arready = 1'b0;
  assign hdm2ip_aximm0_rvalid  = 1'b0;
  assign hdm2ip_aximm0_rlast   = 1'b0;
  assign hdm2ip_aximm0_rid     = 8'h0;
  assign hdm2ip_aximm0_rdata   = 512'h0;
  assign hdm2ip_aximm0_ruser   = 1'b0;
  assign hdm2ip_aximm0_rresp   = 2'b00;

  // HDM AXI Ch1 slave-facing outputs
  assign hdm2ip_aximm1_awready = 1'b0;
  assign hdm2ip_aximm1_wready  = 1'b0;
  assign hdm2ip_aximm1_bvalid  = 1'b0;
  assign hdm2ip_aximm1_bid     = 8'h0;
  assign hdm2ip_aximm1_buser   = 1'b0;
  assign hdm2ip_aximm1_bresp   = 2'b00;
  assign hdm2ip_aximm1_arready = 1'b0;
  assign hdm2ip_aximm1_rvalid  = 1'b0;
  assign hdm2ip_aximm1_rlast   = 1'b0;
  assign hdm2ip_aximm1_rid     = 8'h0;
  assign hdm2ip_aximm1_rdata   = 512'h0;
  assign hdm2ip_aximm1_ruser   = 1'b0;
  assign hdm2ip_aximm1_rresp   = 2'b00;

  // HDM AXI Ch2 slave-facing outputs
  assign hdm2ip_aximm2_awready = 1'b0;
  assign hdm2ip_aximm2_wready  = 1'b0;
  assign hdm2ip_aximm2_bvalid  = 1'b0;
  assign hdm2ip_aximm2_bid     = 8'h0;
  assign hdm2ip_aximm2_buser   = 1'b0;
  assign hdm2ip_aximm2_bresp   = 2'b00;
  assign hdm2ip_aximm2_arready = 1'b0;
  assign hdm2ip_aximm2_rvalid  = 1'b0;
  assign hdm2ip_aximm2_rlast   = 1'b0;
  assign hdm2ip_aximm2_rid     = 8'h0;
  assign hdm2ip_aximm2_rdata   = 512'h0;
  assign hdm2ip_aximm2_ruser   = 1'b0;
  assign hdm2ip_aximm2_rresp   = 2'b00;

  // HDM AXI Ch3 slave-facing outputs
  assign hdm2ip_aximm3_awready = 1'b0;
  assign hdm2ip_aximm3_wready  = 1'b0;
  assign hdm2ip_aximm3_bvalid  = 1'b0;
  assign hdm2ip_aximm3_bid     = 8'h0;
  assign hdm2ip_aximm3_buser   = 1'b0;
  assign hdm2ip_aximm3_bresp   = 2'b00;
  assign hdm2ip_aximm3_arready = 1'b0;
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

  // Both physical IA-780I DDR channels return the packed mc_top responses.
  assign hdm2ip_aximm0_awready = hdm2ip_aximm_awready[0];
  assign hdm2ip_aximm0_wready  = hdm2ip_aximm_wready[0];
  assign hdm2ip_aximm0_bvalid  = hdm2ip_aximm_bvalid[0];
  assign hdm2ip_aximm0_bid     = hdm2ip_aximm_bid[0];
  assign hdm2ip_aximm0_buser   = hdm2ip_aximm_buser[0][0];
  assign hdm2ip_aximm0_bresp   = hdm2ip_aximm_bresp[0];
  assign hdm2ip_aximm0_arready = hdm2ip_aximm_arready[0];
  assign hdm2ip_aximm0_rvalid  = hdm2ip_aximm_rvalid[0];
  assign hdm2ip_aximm0_rlast   = hdm2ip_aximm_rlast[0];
  assign hdm2ip_aximm0_rid     = hdm2ip_aximm_rid[0];
  assign hdm2ip_aximm0_rdata   = hdm2ip_aximm_rdata[0];
  assign hdm2ip_aximm0_ruser   = hdm2ip_aximm_ruser[0][0];
  assign hdm2ip_aximm0_rresp   = hdm2ip_aximm_rresp[0];

  assign hdm2ip_aximm1_awready = hdm2ip_aximm_awready[1];
  assign hdm2ip_aximm1_wready  = hdm2ip_aximm_wready[1];
  assign hdm2ip_aximm1_bvalid  = hdm2ip_aximm_bvalid[1];
  assign hdm2ip_aximm1_bid     = hdm2ip_aximm_bid[1];
  assign hdm2ip_aximm1_buser   = hdm2ip_aximm_buser[1][0];
  assign hdm2ip_aximm1_bresp   = hdm2ip_aximm_bresp[1];
  assign hdm2ip_aximm1_arready = hdm2ip_aximm_arready[1];
  assign hdm2ip_aximm1_rvalid  = hdm2ip_aximm_rvalid[1];
  assign hdm2ip_aximm1_rlast   = hdm2ip_aximm_rlast[1];
  assign hdm2ip_aximm1_rid     = hdm2ip_aximm_rid[1];
  assign hdm2ip_aximm1_rdata   = hdm2ip_aximm_rdata[1];
  assign hdm2ip_aximm1_ruser   = hdm2ip_aximm_ruser[1][0];
  assign hdm2ip_aximm1_rresp   = hdm2ip_aximm_rresp[1];

  // GPU AVMM outputs: not busy, no read data
  assign gpu_avmm_waitrequest  = 1'b0;
  assign gpu_avmm_readdata     = 64'h0;
  assign gpu_avmm_readdatavalid = 1'b0;

`endif

`ifdef ENABLE_1_SLICE
`ifdef CXL_SECURED_BOOTSTRAP
// Secured bootstrap consumes HDM0 locally and streams to the CXL.io pull BAR;
// the DDR-backed MC channel is intentionally idle in this mode.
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

assign ip2hdm_aximm_bready   = '1;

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

assign ip2hdm_aximm_rready   = '1;
`else
// Packed MC master AXI outputs: R-Tile HDM channel 0 -> mc_top channel 0.
assign ip2hdm_aximm_awvalid[0]  = ip2hdm_aximm0_awvalid;
assign ip2hdm_aximm_awid[0]     = ip2hdm_aximm0_awid;
assign ip2hdm_aximm_awaddr[0]   = ip2hdm_aximm0_awaddr;
assign ip2hdm_aximm_awlen[0]    = ip2hdm_aximm0_awlen;
assign ip2hdm_aximm_awregion[0] = ip2hdm_aximm0_awregion;
assign ip2hdm_aximm_awuser[0]   = ip2hdm_aximm0_awuser;
assign ip2hdm_aximm_awsize[0]   = ip2hdm_aximm0_awsize;
assign ip2hdm_aximm_awburst[0]  = ip2hdm_aximm0_awburst;
assign ip2hdm_aximm_awprot[0]   = ip2hdm_aximm0_awprot;
assign ip2hdm_aximm_awqos[0]    = ip2hdm_aximm0_awqos;
assign ip2hdm_aximm_awcache[0]  = ip2hdm_aximm0_awcache;
assign ip2hdm_aximm_awlock[0]   = ip2hdm_aximm0_awlock;

assign ip2hdm_aximm_wvalid[0]   = ip2hdm_aximm0_wvalid;
assign ip2hdm_aximm_wdata[0]    = ip2hdm_aximm0_wdata;
assign ip2hdm_aximm_wstrb[0]    = ip2hdm_aximm0_wstrb;
assign ip2hdm_aximm_wlast[0]    = ip2hdm_aximm0_wlast;
assign ip2hdm_aximm_wuser[0]    = ip2hdm_aximm0_wuser;

assign ip2hdm_aximm_bready[0]   = ip2hdm_aximm0_bready;

assign ip2hdm_aximm_arvalid[0]  = ip2hdm_aximm0_arvalid;
assign ip2hdm_aximm_arid[0]     = ip2hdm_aximm0_arid;
assign ip2hdm_aximm_araddr[0]   = ip2hdm_aximm0_araddr;
assign ip2hdm_aximm_arlen[0]    = ip2hdm_aximm0_arlen;
assign ip2hdm_aximm_arregion[0] = ip2hdm_aximm0_arregion;
assign ip2hdm_aximm_aruser[0]   = ip2hdm_aximm0_aruser;
assign ip2hdm_aximm_arsize[0]   = ip2hdm_aximm0_arsize;
assign ip2hdm_aximm_arburst[0]  = ip2hdm_aximm0_arburst;
assign ip2hdm_aximm_arprot[0]   = ip2hdm_aximm0_arprot;
assign ip2hdm_aximm_arqos[0]    = ip2hdm_aximm0_arqos;
assign ip2hdm_aximm_arcache[0]  = ip2hdm_aximm0_arcache;
assign ip2hdm_aximm_arlock[0]   = ip2hdm_aximm0_arlock;

assign ip2hdm_aximm_rready[0]   = ip2hdm_aximm0_rready;
`endif
`else
// Two-slice packed MC master AXI mappings.
// The top-level admission/authentication writers feed the two scalar HDM
// ports. Carry them to the corresponding physical mc_top channel without a
// bypass or a staging copy.
assign ip2hdm_aximm_awvalid[0]  = ip2hdm_aximm0_awvalid;
assign ip2hdm_aximm_awid[0]     = ip2hdm_aximm0_awid;
assign ip2hdm_aximm_awaddr[0]   = ip2hdm_aximm0_awaddr;
assign ip2hdm_aximm_awlen[0]    = ip2hdm_aximm0_awlen;
assign ip2hdm_aximm_awregion[0] = ip2hdm_aximm0_awregion;
assign ip2hdm_aximm_awuser[0]   = ip2hdm_aximm0_awuser;
assign ip2hdm_aximm_awsize[0]   = ip2hdm_aximm0_awsize;
assign ip2hdm_aximm_awburst[0]  = ip2hdm_aximm0_awburst;
assign ip2hdm_aximm_awprot[0]   = ip2hdm_aximm0_awprot;
assign ip2hdm_aximm_awqos[0]    = ip2hdm_aximm0_awqos;
assign ip2hdm_aximm_awcache[0]  = ip2hdm_aximm0_awcache;
assign ip2hdm_aximm_awlock[0]   = ip2hdm_aximm0_awlock;
assign ip2hdm_aximm_wvalid[0]   = ip2hdm_aximm0_wvalid;
assign ip2hdm_aximm_wdata[0]    = ip2hdm_aximm0_wdata;
assign ip2hdm_aximm_wstrb[0]    = ip2hdm_aximm0_wstrb;
assign ip2hdm_aximm_wlast[0]    = ip2hdm_aximm0_wlast;
assign ip2hdm_aximm_wuser[0]    = ip2hdm_aximm0_wuser;
assign ip2hdm_aximm_bready[0]   = ip2hdm_aximm0_bready;
assign ip2hdm_aximm_arvalid[0]  = ip2hdm_aximm0_arvalid;
assign ip2hdm_aximm_arid[0]     = ip2hdm_aximm0_arid;
assign ip2hdm_aximm_araddr[0]   = ip2hdm_aximm0_araddr;
assign ip2hdm_aximm_arlen[0]    = ip2hdm_aximm0_arlen;
assign ip2hdm_aximm_arregion[0] = ip2hdm_aximm0_arregion;
assign ip2hdm_aximm_aruser[0]   = ip2hdm_aximm0_aruser;
assign ip2hdm_aximm_arsize[0]   = ip2hdm_aximm0_arsize;
assign ip2hdm_aximm_arburst[0]  = ip2hdm_aximm0_arburst;
assign ip2hdm_aximm_arprot[0]   = ip2hdm_aximm0_arprot;
assign ip2hdm_aximm_arqos[0]    = ip2hdm_aximm0_arqos;
assign ip2hdm_aximm_arcache[0]  = ip2hdm_aximm0_arcache;
assign ip2hdm_aximm_arlock[0]   = ip2hdm_aximm0_arlock;
assign ip2hdm_aximm_rready[0]   = ip2hdm_aximm0_rready;

assign ip2hdm_aximm_awvalid[1]  = ip2hdm_aximm1_awvalid;
assign ip2hdm_aximm_awid[1]     = ip2hdm_aximm1_awid;
assign ip2hdm_aximm_awaddr[1]   = ip2hdm_aximm1_awaddr;
assign ip2hdm_aximm_awlen[1]    = ip2hdm_aximm1_awlen;
assign ip2hdm_aximm_awregion[1] = ip2hdm_aximm1_awregion;
assign ip2hdm_aximm_awuser[1]   = ip2hdm_aximm1_awuser;
assign ip2hdm_aximm_awsize[1]   = ip2hdm_aximm1_awsize;
assign ip2hdm_aximm_awburst[1]  = ip2hdm_aximm1_awburst;
assign ip2hdm_aximm_awprot[1]   = ip2hdm_aximm1_awprot;
assign ip2hdm_aximm_awqos[1]    = ip2hdm_aximm1_awqos;
assign ip2hdm_aximm_awcache[1]  = ip2hdm_aximm1_awcache;
assign ip2hdm_aximm_awlock[1]   = ip2hdm_aximm1_awlock;
assign ip2hdm_aximm_wvalid[1]   = ip2hdm_aximm1_wvalid;
assign ip2hdm_aximm_wdata[1]    = ip2hdm_aximm1_wdata;
assign ip2hdm_aximm_wstrb[1]    = ip2hdm_aximm1_wstrb;
assign ip2hdm_aximm_wlast[1]    = ip2hdm_aximm1_wlast;
assign ip2hdm_aximm_wuser[1]    = ip2hdm_aximm1_wuser;
assign ip2hdm_aximm_bready[1]   = ip2hdm_aximm1_bready;
assign ip2hdm_aximm_arvalid[1]  = ip2hdm_aximm1_arvalid;
assign ip2hdm_aximm_arid[1]     = ip2hdm_aximm1_arid;
assign ip2hdm_aximm_araddr[1]   = ip2hdm_aximm1_araddr;
assign ip2hdm_aximm_arlen[1]    = ip2hdm_aximm1_arlen;
assign ip2hdm_aximm_arregion[1] = ip2hdm_aximm1_arregion;
assign ip2hdm_aximm_aruser[1]   = ip2hdm_aximm1_aruser;
assign ip2hdm_aximm_arsize[1]   = ip2hdm_aximm1_arsize;
assign ip2hdm_aximm_arburst[1]  = ip2hdm_aximm1_arburst;
assign ip2hdm_aximm_arprot[1]   = ip2hdm_aximm1_arprot;
assign ip2hdm_aximm_arqos[1]    = ip2hdm_aximm1_arqos;
assign ip2hdm_aximm_arcache[1]  = ip2hdm_aximm1_arcache;
assign ip2hdm_aximm_arlock[1]   = ip2hdm_aximm1_arlock;
assign ip2hdm_aximm_rready[1]   = ip2hdm_aximm1_rready;
`endif

endmodule
