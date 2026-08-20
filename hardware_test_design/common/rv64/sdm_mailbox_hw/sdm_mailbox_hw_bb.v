module sdm_mailbox_hw (
		input  wire        clk_clk,            //   clk.clk
		input  wire [3:0]  avmm_address,       //  avmm.address
		input  wire        avmm_write,         //      .write
		input  wire [31:0] avmm_writedata,     //      .writedata
		input  wire        avmm_read,          //      .read
		output wire [31:0] avmm_readdata,      //      .readdata
		output wire        avmm_readdatavalid, //      .readdatavalid
		output wire        avmm_waitrequest,   //      .waitrequest
		output wire        irq_irq,            //   irq.irq
		input  wire        reset_reset         // reset.reset
	);
endmodule

