module rv64_qsys (
		output wire [11:0]  ddr4_mm_awid,                              //                       ddr4_mm.awid
		output wire [34:0]  ddr4_mm_awaddr,                            //                              .awaddr
		output wire [7:0]   ddr4_mm_awlen,                             //                              .awlen
		output wire [2:0]   ddr4_mm_awsize,                            //                              .awsize
		output wire [1:0]   ddr4_mm_awburst,                           //                              .awburst
		output wire [2:0]   ddr4_mm_awprot,                            //                              .awprot
		output wire         ddr4_mm_awvalid,                           //                              .awvalid
		input  wire         ddr4_mm_awready,                           //                              .awready
		output wire [511:0] ddr4_mm_wdata,                             //                              .wdata
		output wire [63:0]  ddr4_mm_wstrb,                             //                              .wstrb
		output wire         ddr4_mm_wlast,                             //                              .wlast
		output wire         ddr4_mm_wvalid,                            //                              .wvalid
		input  wire         ddr4_mm_wready,                            //                              .wready
		input  wire [11:0]  ddr4_mm_bid,                               //                              .bid
		input  wire [1:0]   ddr4_mm_bresp,                             //                              .bresp
		input  wire         ddr4_mm_bvalid,                            //                              .bvalid
		output wire         ddr4_mm_bready,                            //                              .bready
		output wire [11:0]  ddr4_mm_arid,                              //                              .arid
		output wire [34:0]  ddr4_mm_araddr,                            //                              .araddr
		output wire [7:0]   ddr4_mm_arlen,                             //                              .arlen
		output wire [2:0]   ddr4_mm_arsize,                            //                              .arsize
		output wire [1:0]   ddr4_mm_arburst,                           //                              .arburst
		output wire [2:0]   ddr4_mm_arprot,                            //                              .arprot
		output wire         ddr4_mm_arvalid,                           //                              .arvalid
		input  wire         ddr4_mm_arready,                           //                              .arready
		input  wire [11:0]  ddr4_mm_rid,                               //                              .rid
		input  wire [511:0] ddr4_mm_rdata,                             //                              .rdata
		input  wire [1:0]   ddr4_mm_rresp,                             //                              .rresp
		input  wire         ddr4_mm_rlast,                             //                              .rlast
		input  wire         ddr4_mm_rvalid,                            //                              .rvalid
		output wire         ddr4_mm_rready,                            //                              .rready
		input  wire         slow_clk_clk,                              //                      slow_clk.clk
		input  wire         csr_clk_clk,                               //                       csr_clk.clk
		input  wire         hip_clk_clk,                               //                       hip_clk.clk
		input  wire         jtag_uart_0_avalon_jtag_slave_chipselect,  // jtag_uart_0_avalon_jtag_slave.chipselect
		input  wire         jtag_uart_0_avalon_jtag_slave_address,     //                              .address
		input  wire         jtag_uart_0_avalon_jtag_slave_read_n,      //                              .read_n
		output wire [31:0]  jtag_uart_0_avalon_jtag_slave_readdata,    //                              .readdata
		input  wire         jtag_uart_0_avalon_jtag_slave_write_n,     //                              .write_n
		input  wire [31:0]  jtag_uart_0_avalon_jtag_slave_writedata,   //                              .writedata
		output wire         jtag_uart_0_avalon_jtag_slave_waitrequest, //                              .waitrequest
		input  wire         csr_mm_m0_waitrequest,                     //                     csr_mm_m0.waitrequest
		input  wire [63:0]  csr_mm_m0_readdata,                        //                              .readdata
		input  wire         csr_mm_m0_readdatavalid,                   //                              .readdatavalid
		output wire [0:0]   csr_mm_m0_burstcount,                      //                              .burstcount
		output wire [63:0]  csr_mm_m0_writedata,                       //                              .writedata
		output wire [22:0]  csr_mm_m0_address,                         //                              .address
		output wire         csr_mm_m0_write,                           //                              .write
		output wire         csr_mm_m0_read,                            //                              .read
		output wire [7:0]   csr_mm_m0_byteenable,                      //                              .byteenable
		output wire         csr_mm_m0_debugaccess,                     //                              .debugaccess
		output wire         csr_mm_s0_waitrequest,                     //                     csr_mm_s0.waitrequest
		output wire [63:0]  csr_mm_s0_readdata,                        //                              .readdata
		output wire         csr_mm_s0_readdatavalid,                   //                              .readdatavalid
		input  wire [0:0]   csr_mm_s0_burstcount,                      //                              .burstcount
		input  wire [63:0]  csr_mm_s0_writedata,                       //                              .writedata
		input  wire [23:0]  csr_mm_s0_address,                         //                              .address
		input  wire         csr_mm_s0_write,                           //                              .write
		input  wire         csr_mm_s0_read,                            //                              .read
		input  wire [7:0]   csr_mm_s0_byteenable,                      //                              .byteenable
		input  wire         csr_mm_s0_debugaccess,                     //                              .debugaccess
		input  wire         slow_rstn_reset_n,                         //                     slow_rstn.reset_n
		input  wire         csr_rstn_reset_n,                          //                      csr_rstn.reset_n
		input  wire         hip_rstn_reset_n                           //                      hip_rstn.reset_n
	);
endmodule

