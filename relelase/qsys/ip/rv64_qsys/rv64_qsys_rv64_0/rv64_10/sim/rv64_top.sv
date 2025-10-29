module rv64_top (/*AUTOARG*/
   // Outputs
   uart_0_txd, mem_axi4_0_w_valid, mem_axi4_0_w_bits_strb,
   mem_axi4_0_w_bits_last, mem_axi4_0_w_bits_data, mem_axi4_0_r_ready,
   mem_axi4_0_b_ready, mem_axi4_0_aw_valid, mem_axi4_0_aw_bits_size,
   mem_axi4_0_aw_bits_qos, mem_axi4_0_aw_bits_prot,
   mem_axi4_0_aw_bits_lock, mem_axi4_0_aw_bits_len,
   mem_axi4_0_aw_bits_id, mem_axi4_0_aw_bits_cache,
   mem_axi4_0_aw_bits_burst, mem_axi4_0_aw_bits_addr,
   mem_axi4_0_ar_valid, mem_axi4_0_ar_bits_size,
   mem_axi4_0_ar_bits_qos, mem_axi4_0_ar_bits_prot,
   mem_axi4_0_ar_bits_lock, mem_axi4_0_ar_bits_len,
   mem_axi4_0_ar_bits_id, mem_axi4_0_ar_bits_cache,
   mem_axi4_0_ar_bits_burst, mem_axi4_0_ar_bits_addr,
   avmm_waitrequest, avmm_readdatavalid, avmm_readdata,
   // Inputs
   uart_0_rxd, sys_rst, sys_clk, mem_axi4_0_w_ready,
   mem_axi4_0_r_valid, mem_axi4_0_r_bits_resp, mem_axi4_0_r_bits_last,
   mem_axi4_0_r_bits_id, mem_axi4_0_r_bits_data, mem_axi4_0_b_valid,
   mem_axi4_0_b_bits_resp, mem_axi4_0_b_bits_id, mem_axi4_0_aw_ready,
   mem_axi4_0_ar_ready, csr_rst, csr_clk, avmm_writedata, avmm_write,
   avmm_read, avmm_poison, avmm_byteenable, avmm_address
   );
   /*AUTOINPUT*/
   // Beginning of automatic inputs (from unused autoinst inputs)
   input [23:0]		avmm_address;		// To jtag_csr of jtag_csr.v
   input [3:0]		avmm_byteenable;	// To jtag_csr of jtag_csr.v
   input		avmm_poison;		// To jtag_csr of jtag_csr.v
   input		avmm_read;		// To jtag_csr of jtag_csr.v
   input		avmm_write;		// To jtag_csr of jtag_csr.v
   input [31:0]		avmm_writedata;		// To jtag_csr of jtag_csr.v
   input		csr_clk;		// To DigitalTop of DigitalTop.v, ...
   input		csr_rst;		// To DigitalTop of DigitalTop.v, ...
   input		mem_axi4_0_ar_ready;	// To DigitalTop of DigitalTop.v
   input		mem_axi4_0_aw_ready;	// To DigitalTop of DigitalTop.v
   input [11:0]		mem_axi4_0_b_bits_id;	// To DigitalTop of DigitalTop.v
   input [1:0]		mem_axi4_0_b_bits_resp;	// To DigitalTop of DigitalTop.v
   input		mem_axi4_0_b_valid;	// To DigitalTop of DigitalTop.v
   input [511:0]	mem_axi4_0_r_bits_data;	// To DigitalTop of DigitalTop.v
   input [11:0]		mem_axi4_0_r_bits_id;	// To DigitalTop of DigitalTop.v
   input		mem_axi4_0_r_bits_last;	// To DigitalTop of DigitalTop.v
   input [1:0]		mem_axi4_0_r_bits_resp;	// To DigitalTop of DigitalTop.v
   input		mem_axi4_0_r_valid;	// To DigitalTop of DigitalTop.v
   input		mem_axi4_0_w_ready;	// To DigitalTop of DigitalTop.v
   input		sys_clk;		// To DigitalTop of DigitalTop.v, ...
   input		sys_rst;		// To DigitalTop of DigitalTop.v, ...
   input		uart_0_rxd;		// To DigitalTop of DigitalTop.v
   // End of automatics
   /*AUTOOUTPUT*/
   // Beginning of automatic outputs (from unused autoinst outputs)
   output [31:0]	avmm_readdata;		// From jtag_csr of jtag_csr.v
   output		avmm_readdatavalid;	// From jtag_csr of jtag_csr.v
   output		avmm_waitrequest;	// From jtag_csr of jtag_csr.v
   output [34:0]	mem_axi4_0_ar_bits_addr;// From DigitalTop of DigitalTop.v
   output [1:0]		mem_axi4_0_ar_bits_burst;// From DigitalTop of DigitalTop.v
   output [3:0]		mem_axi4_0_ar_bits_cache;// From DigitalTop of DigitalTop.v
   output [11:0]	mem_axi4_0_ar_bits_id;	// From DigitalTop of DigitalTop.v
   output [7:0]		mem_axi4_0_ar_bits_len;	// From DigitalTop of DigitalTop.v
   output		mem_axi4_0_ar_bits_lock;// From DigitalTop of DigitalTop.v
   output [2:0]		mem_axi4_0_ar_bits_prot;// From DigitalTop of DigitalTop.v
   output [3:0]		mem_axi4_0_ar_bits_qos;	// From DigitalTop of DigitalTop.v
   output [2:0]		mem_axi4_0_ar_bits_size;// From DigitalTop of DigitalTop.v
   output		mem_axi4_0_ar_valid;	// From DigitalTop of DigitalTop.v
   output [34:0]	mem_axi4_0_aw_bits_addr;// From DigitalTop of DigitalTop.v
   output [1:0]		mem_axi4_0_aw_bits_burst;// From DigitalTop of DigitalTop.v
   output [3:0]		mem_axi4_0_aw_bits_cache;// From DigitalTop of DigitalTop.v
   output [11:0]	mem_axi4_0_aw_bits_id;	// From DigitalTop of DigitalTop.v
   output [7:0]		mem_axi4_0_aw_bits_len;	// From DigitalTop of DigitalTop.v
   output		mem_axi4_0_aw_bits_lock;// From DigitalTop of DigitalTop.v
   output [2:0]		mem_axi4_0_aw_bits_prot;// From DigitalTop of DigitalTop.v
   output [3:0]		mem_axi4_0_aw_bits_qos;	// From DigitalTop of DigitalTop.v
   output [2:0]		mem_axi4_0_aw_bits_size;// From DigitalTop of DigitalTop.v
   output		mem_axi4_0_aw_valid;	// From DigitalTop of DigitalTop.v
   output		mem_axi4_0_b_ready;	// From DigitalTop of DigitalTop.v
   output		mem_axi4_0_r_ready;	// From DigitalTop of DigitalTop.v
   output [511:0]	mem_axi4_0_w_bits_data;	// From DigitalTop of DigitalTop.v
   output		mem_axi4_0_w_bits_last;	// From DigitalTop of DigitalTop.v
   output [63:0]	mem_axi4_0_w_bits_strb;	// From DigitalTop of DigitalTop.v
   output		mem_axi4_0_w_valid;	// From DigitalTop of DigitalTop.v
   output		uart_0_txd;		// From DigitalTop of DigitalTop.v
   // End of automatics
  
   /*AUTOWIRE*/
   // Beginning of automatic wires (for undeclared instantiated-module outputs)
   wire			custom_boot;		// From jtag_csr of jtag_csr.v
   wire			debug_dmactive;		// From DigitalTop of DigitalTop.v
   wire			debug_dmactiveAck;	// From jtag_csr of jtag_csr.v
   wire			debug_systemjtag_jtag_TCK;// From VerilogJtagSerial of VerilogJtagSerial.v
   wire			debug_systemjtag_jtag_TDI;// From VerilogJtagSerial of VerilogJtagSerial.v
   wire			debug_systemjtag_jtag_TDO_data;// From DigitalTop of DigitalTop.v
   wire			debug_systemjtag_jtag_TMS;// From VerilogJtagSerial of VerilogJtagSerial.v
   wire			debug_systemjtag_reset;	// From jtag_csr of jtag_csr.v
   wire			jtag_done;		// From VerilogJtagSerial of VerilogJtagSerial.v
   wire			jtag_enable;		// From jtag_csr of jtag_csr.v
   wire [31:0]		jtag_length;		// From jtag_csr of jtag_csr.v
   wire [31:0]		tdi_vector;		// From jtag_csr of jtag_csr.v
   wire [31:0]		tdo_vector;		// From VerilogJtagSerial of VerilogJtagSerial.v
   wire [31:0]		tms_vector;		// From jtag_csr of jtag_csr.v
   // End of automatics

   /* DigitalTop AUTO_TEMPLATE (
    .auto_mbus_fixedClockNode_anon_out_clock (),
    .auto_cbus_fixedClockNode_anon_out_clock (),
    .auto_cbus_fixedClockNode_anon_out_reset (),
    
    .serial_tl_\(.*\) (),
    .clock_tap        (),
    
    .auto_chipyard_prcictrl_domain_reset_setter_clock_in_member_allClocks_uncore_clock (sys_clk),
    .auto_chipyard_prcictrl_domain_reset_setter_clock_in_member_allClocks_uncore_reset (sys_rst),
    .resetctrl_hartIsInReset_0                                                         (sys_rst),
    .debug_clock (csr_clk),
    .debug_reset (csr_rst),
    
    
    )*/
   DigitalTop DigitalTop(/*AUTOINST*/
			 // Outputs
			 .auto_mbus_fixedClockNode_anon_out_clock(), // Templated
			 .auto_cbus_fixedClockNode_anon_out_clock(), // Templated
			 .auto_cbus_fixedClockNode_anon_out_reset(), // Templated
			 .debug_systemjtag_jtag_TDO_data(debug_systemjtag_jtag_TDO_data),
			 .debug_dmactive	(debug_dmactive),
			 .mem_axi4_0_aw_valid	(mem_axi4_0_aw_valid),
			 .mem_axi4_0_aw_bits_id	(mem_axi4_0_aw_bits_id[11:0]),
			 .mem_axi4_0_aw_bits_addr(mem_axi4_0_aw_bits_addr[34:0]),
			 .mem_axi4_0_aw_bits_len(mem_axi4_0_aw_bits_len[7:0]),
			 .mem_axi4_0_aw_bits_size(mem_axi4_0_aw_bits_size[2:0]),
			 .mem_axi4_0_aw_bits_burst(mem_axi4_0_aw_bits_burst[1:0]),
			 .mem_axi4_0_aw_bits_lock(mem_axi4_0_aw_bits_lock),
			 .mem_axi4_0_aw_bits_cache(mem_axi4_0_aw_bits_cache[3:0]),
			 .mem_axi4_0_aw_bits_prot(mem_axi4_0_aw_bits_prot[2:0]),
			 .mem_axi4_0_aw_bits_qos(mem_axi4_0_aw_bits_qos[3:0]),
			 .mem_axi4_0_w_valid	(mem_axi4_0_w_valid),
			 .mem_axi4_0_w_bits_data(mem_axi4_0_w_bits_data[511:0]),
			 .mem_axi4_0_w_bits_strb(mem_axi4_0_w_bits_strb[63:0]),
			 .mem_axi4_0_w_bits_last(mem_axi4_0_w_bits_last),
			 .mem_axi4_0_b_ready	(mem_axi4_0_b_ready),
			 .mem_axi4_0_ar_valid	(mem_axi4_0_ar_valid),
			 .mem_axi4_0_ar_bits_id	(mem_axi4_0_ar_bits_id[11:0]),
			 .mem_axi4_0_ar_bits_addr(mem_axi4_0_ar_bits_addr[34:0]),
			 .mem_axi4_0_ar_bits_len(mem_axi4_0_ar_bits_len[7:0]),
			 .mem_axi4_0_ar_bits_size(mem_axi4_0_ar_bits_size[2:0]),
			 .mem_axi4_0_ar_bits_burst(mem_axi4_0_ar_bits_burst[1:0]),
			 .mem_axi4_0_ar_bits_lock(mem_axi4_0_ar_bits_lock),
			 .mem_axi4_0_ar_bits_cache(mem_axi4_0_ar_bits_cache[3:0]),
			 .mem_axi4_0_ar_bits_prot(mem_axi4_0_ar_bits_prot[2:0]),
			 .mem_axi4_0_ar_bits_qos(mem_axi4_0_ar_bits_qos[3:0]),
			 .mem_axi4_0_r_ready	(mem_axi4_0_r_ready),
			 .serial_tl_0_in_ready	(),		 // Templated
			 .serial_tl_0_out_valid	(),		 // Templated
			 .serial_tl_0_out_bits_phit(),		 // Templated
			 .uart_0_txd		(uart_0_txd),
			 .clock_tap		(),		 // Templated
			 // Inputs
			 .auto_chipyard_prcictrl_domain_reset_setter_clock_in_member_allClocks_uncore_clock(sys_clk), // Templated
			 .auto_chipyard_prcictrl_domain_reset_setter_clock_in_member_allClocks_uncore_reset(sys_rst), // Templated
			 .resetctrl_hartIsInReset_0(sys_rst),	 // Templated
			 .debug_clock		(csr_clk),	 // Templated
			 .debug_reset		(csr_rst),	 // Templated
			 .debug_systemjtag_jtag_TCK(debug_systemjtag_jtag_TCK),
			 .debug_systemjtag_jtag_TMS(debug_systemjtag_jtag_TMS),
			 .debug_systemjtag_jtag_TDI(debug_systemjtag_jtag_TDI),
			 .debug_systemjtag_reset(debug_systemjtag_reset),
			 .debug_dmactiveAck	(debug_dmactiveAck),
			 .mem_axi4_0_aw_ready	(mem_axi4_0_aw_ready),
			 .mem_axi4_0_w_ready	(mem_axi4_0_w_ready),
			 .mem_axi4_0_b_valid	(mem_axi4_0_b_valid),
			 .mem_axi4_0_b_bits_id	(mem_axi4_0_b_bits_id[11:0]),
			 .mem_axi4_0_b_bits_resp(mem_axi4_0_b_bits_resp[1:0]),
			 .mem_axi4_0_ar_ready	(mem_axi4_0_ar_ready),
			 .mem_axi4_0_r_valid	(mem_axi4_0_r_valid),
			 .mem_axi4_0_r_bits_id	(mem_axi4_0_r_bits_id[11:0]),
			 .mem_axi4_0_r_bits_data(mem_axi4_0_r_bits_data[511:0]),
			 .mem_axi4_0_r_bits_resp(mem_axi4_0_r_bits_resp[1:0]),
			 .mem_axi4_0_r_bits_last(mem_axi4_0_r_bits_last),
			 .custom_boot		(custom_boot),
			 .serial_tl_0_in_valid	(),		 // Templated
			 .serial_tl_0_in_bits_phit(),		 // Templated
			 .serial_tl_0_out_ready	(),		 // Templated
			 .serial_tl_0_clock_in	(),		 // Templated
			 .uart_0_rxd		(uart_0_rxd));

   /* VerilogJtagSerial AUTO_TEMPLATE (
    .dbg        (),
    .done       (jtag_done),
    .tdo_vector (tdo_vector[]),
    .tck        (debug_systemjtag_jtag_TCK),
    .tms        (debug_systemjtag_jtag_TMS),
    .tdi        (debug_systemjtag_jtag_TDI),
    .clk        (csr_clk),
    .reset      (csr_rst),
    .ce         (1'b1),
    .enable     (jtag_enable[]),
    .length     (jtag_length[]),
    .tms_vector (tms_vector[]),
    .tdi_vector (tdi_vector[]),
    .tdo        (debug_systemjtag_jtag_TDO_data),
    ) */
   VerilogJtagSerial VerilogJtagSerial (/*AUTOINST*/
					// Outputs
					.dbg		(),		 // Templated
					.done		(jtag_done),	 // Templated
					.tdo_vector	(tdo_vector[31:0]), // Templated
					.tck		(debug_systemjtag_jtag_TCK), // Templated
					.tms		(debug_systemjtag_jtag_TMS), // Templated
					.tdi		(debug_systemjtag_jtag_TDI), // Templated
					// Inputs
					.clk		(csr_clk),	 // Templated
					.reset		(csr_rst),	 // Templated
					.ce		(1'b1),		 // Templated
					.enable		(jtag_enable),	 // Templated
					.length		(jtag_length[31:0]), // Templated
					.tms_vector	(tms_vector[31:0]), // Templated
					.tdi_vector	(tdi_vector[31:0]), // Templated
					.tdo		(debug_systemjtag_jtag_TDO_data)); // Templated
   
   jtag_csr jtag_csr (/*AUTOINST*/
		      // Outputs
		      .custom_boot	(custom_boot),
		      .debug_dmactiveAck(debug_dmactiveAck),
		      .debug_systemjtag_reset(debug_systemjtag_reset),
		      .jtag_enable	(jtag_enable),
		      .jtag_length	(jtag_length[31:0]),
		      .tdi_vector	(tdi_vector[31:0]),
		      .tms_vector	(tms_vector[31:0]),
		      .avmm_waitrequest	(avmm_waitrequest),
		      .avmm_readdata	(avmm_readdata[31:0]),
		      .avmm_readdatavalid(avmm_readdatavalid),
		      // Inputs
		      .sys_clk		(sys_clk),
		      .sys_rst		(sys_rst),
		      .csr_clk		(csr_clk),
		      .csr_rst		(csr_rst),
		      .debug_dmactive	(debug_dmactive),
		      .tdo_vector	(tdo_vector[31:0]),
		      .jtag_done	(jtag_done),
		      .avmm_writedata	(avmm_writedata[31:0]),
		      .avmm_poison	(avmm_poison),
		      .avmm_address	(avmm_address[23:0]),
		      .avmm_write	(avmm_write),
		      .avmm_read	(avmm_read),
		      .avmm_byteenable	(avmm_byteenable[3:0]));
   
endmodule // rv64_top
