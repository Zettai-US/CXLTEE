module sdm_mailbox_hw_mailbox (
		input  wire        in_clk_clk,         //       in_clk.clk,          Clock Input
		input  wire        in_reset_reset,     //     in_reset.reset,        Reset Input
		input  wire        axi_in_clk_clk,     //   axi_in_clk.clk,          Clock Input
		input  wire        axi_in_reset_reset, // axi_in_reset.reset,        Reset Input
		input  wire [3:0]  avmm_address,       //         avmm.address
		input  wire        avmm_write,         //             .write
		input  wire [31:0] avmm_writedata,     //             .writedata
		input  wire        avmm_read,          //             .read
		output wire [31:0] avmm_readdata,      //             .readdata
		output wire        avmm_readdatavalid, //             .readdatavalid
		output wire        avmm_waitrequest,   //             .waitrequest
		output wire        irq_irq,            //          irq.irq
		output wire [3:0]  axi_target_awid,    //   axi_target.awid
		output wire [31:0] axi_target_awaddr,  //             .awaddr
		output wire [7:0]  axi_target_awlen,   //             .awlen
		output wire [2:0]  axi_target_awsize,  //             .awsize
		output wire [1:0]  axi_target_awburst, //             .awburst
		output wire        axi_target_awlock,  //             .awlock
		output wire [3:0]  axi_target_awcache, //             .awcache
		output wire [2:0]  axi_target_awprot,  //             .awprot
		output wire [3:0]  axi_target_awqos,   //             .awqos
		output wire        axi_target_awvalid, //             .awvalid
		output wire [4:0]  axi_target_awuser,  //             .awuser
		input  wire        axi_target_awready, //             .awready
		output wire [63:0] axi_target_wdata,   //             .wdata
		output wire        axi_target_wlast,   //             .wlast
		input  wire        axi_target_wready,  //             .wready
		output wire        axi_target_wvalid,  //             .wvalid
		output wire [7:0]  axi_target_wstrb,   //             .wstrb
		input  wire [3:0]  axi_target_bid,     //             .bid
		input  wire [1:0]  axi_target_bresp,   //             .bresp
		input  wire        axi_target_bvalid,  //             .bvalid
		output wire        axi_target_bready,  //             .bready
		input  wire [63:0] axi_target_rdata,   //             .rdata
		input  wire [1:0]  axi_target_rresp,   //             .rresp
		input  wire        axi_target_rlast,   //             .rlast
		output wire        axi_target_rready,  //             .rready
		input  wire        axi_target_rvalid,  //             .rvalid
		output wire [3:0]  axi_target_arid,    //             .arid
		output wire [31:0] axi_target_araddr,  //             .araddr
		output wire [7:0]  axi_target_arlen,   //             .arlen
		output wire [2:0]  axi_target_arsize,  //             .arsize
		output wire [1:0]  axi_target_arburst, //             .arburst
		output wire        axi_target_arlock,  //             .arlock
		output wire [3:0]  axi_target_arcache, //             .arcache
		output wire [2:0]  axi_target_arprot,  //             .arprot
		output wire [3:0]  axi_target_arqos,   //             .arqos
		output wire        axi_target_arvalid, //             .arvalid
		output wire [4:0]  axi_target_aruser,  //             .aruser
		input  wire        axi_target_arready, //             .arready
		input  wire [3:0]  axi_target_rid      //             .rid
	);
endmodule

