module rv64_qsys_rv64_0 (
		output wire         mem_axi4_0_w_valid,       //    axi4_mem.wvalid
		output wire [63:0]  mem_axi4_0_w_bits_strb,   //            .wstrb
		output wire         mem_axi4_0_w_bits_last,   //            .wlast
		output wire [511:0] mem_axi4_0_w_bits_data,   //            .wdata
		output wire         mem_axi4_0_r_ready,       //            .rready
		output wire         mem_axi4_0_b_ready,       //            .bready
		output wire         mem_axi4_0_aw_valid,      //            .awvalid
		output wire [2:0]   mem_axi4_0_aw_bits_size,  //            .awsize
		output wire [3:0]   mem_axi4_0_aw_bits_qos,   //            .awqos
		output wire [2:0]   mem_axi4_0_aw_bits_prot,  //            .awprot
		output wire         mem_axi4_0_aw_bits_lock,  //            .awlock
		output wire [7:0]   mem_axi4_0_aw_bits_len,   //            .awlen
		output wire [11:0]  mem_axi4_0_aw_bits_id,    //            .awid
		output wire [3:0]   mem_axi4_0_aw_bits_cache, //            .awcache
		output wire [1:0]   mem_axi4_0_aw_bits_burst, //            .awburst
		output wire [34:0]  mem_axi4_0_aw_bits_addr,  //            .awaddr
		output wire         mem_axi4_0_ar_valid,      //            .arvalid
		output wire [2:0]   mem_axi4_0_ar_bits_size,  //            .arsize
		output wire [3:0]   mem_axi4_0_ar_bits_qos,   //            .arqos
		output wire [2:0]   mem_axi4_0_ar_bits_prot,  //            .arprot
		output wire         mem_axi4_0_ar_bits_lock,  //            .arlock
		output wire [7:0]   mem_axi4_0_ar_bits_len,   //            .arlen
		output wire [11:0]  mem_axi4_0_ar_bits_id,    //            .arid
		output wire [3:0]   mem_axi4_0_ar_bits_cache, //            .arcache
		output wire [1:0]   mem_axi4_0_ar_bits_burst, //            .arburst
		output wire [34:0]  mem_axi4_0_ar_bits_addr,  //            .araddr
		input  wire         mem_axi4_0_w_ready,       //            .wready
		input  wire         mem_axi4_0_r_valid,       //            .rvalid
		input  wire [1:0]   mem_axi4_0_r_bits_resp,   //            .rresp
		input  wire         mem_axi4_0_r_bits_last,   //            .rlast
		input  wire [11:0]  mem_axi4_0_r_bits_id,     //            .rid
		input  wire [511:0] mem_axi4_0_r_bits_data,   //            .rdata
		input  wire         mem_axi4_0_b_valid,       //            .bvalid
		input  wire [1:0]   mem_axi4_0_b_bits_resp,   //            .bresp
		input  wire [11:0]  mem_axi4_0_b_bits_id,     //            .bid
		input  wire         mem_axi4_0_aw_ready,      //            .awready
		input  wire         mem_axi4_0_ar_ready,      //            .arready
		input  wire         sys_clk,                  //     cpu_clk.clk
		input  wire         sys_rst,                  //     cpu_rst.reset
		input  wire         csr_rst,                  //     csr_rst.reset
		input  wire         csr_clk,                  //     csr_clk.clk
		output wire         avmm_waitrequest,         //         csr.waitrequest
		output wire         avmm_readdatavalid,       //            .readdatavalid
		output wire [31:0]  avmm_readdata,            //            .readdata
		input  wire [31:0]  avmm_writedata,           //            .writedata
		input  wire         avmm_write,               //            .write
		input  wire         avmm_read,                //            .read
		input  wire [3:0]   avmm_byteenable,          //            .byteenable
		input  wire [22:0]  avmm_address,             //            .address
		output wire         uart_0_txd,               // conduit_end.txd
		input  wire         uart_0_rxd,               //            .rxd
		input  wire         avmm_poison               //            .poison
	);
endmodule

