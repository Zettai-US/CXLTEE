module sdm_mailbox_hw_mailbox_core #(
		parameter CMD_FIFO_DEPTH        = 16,
		parameter CMD_USE_MEMORY_BLOCKS = 1,
		parameter RSP_FIFO_DEPTH        = 16,
		parameter RSP_USE_MEMORY_BLOCKS = 1,
		parameter URG_FIFO_DEPTH        = 4,
		parameter URG_USE_MEMORY_BLOCKS = 1,
		parameter HAS_URGENT            = 0,
		parameter HAS_STATUS            = 1
	) (
		input  wire        clk,                    //            clk.clk
		input  wire        reset,                  //          reset.reset
		input  wire        command_ready,          //        command.ready
		output wire        command_valid,          //               .valid
		output wire [31:0] command_data,           //               .data
		output wire        command_startofpacket,  //               .startofpacket
		output wire        command_endofpacket,    //               .endofpacket
		output wire        response_ready,         //       response.ready
		input  wire        response_valid,         //               .valid
		input  wire [31:0] response_data,          //               .data
		input  wire        response_startofpacket, //               .startofpacket
		input  wire        response_endofpacket,   //               .endofpacket
		input  wire        command_invalid,        // command_status.invalid
		input  wire [3:0]  avmm_address,           //           avmm.address
		input  wire        avmm_write,             //               .write
		input  wire [31:0] avmm_writedata,         //               .writedata
		input  wire        avmm_read,              //               .read
		output wire [31:0] avmm_readdata,          //               .readdata
		output wire        avmm_readdatavalid,     //               .readdatavalid
		output wire        avmm_waitrequest,       //               .waitrequest
		output wire        irq                     //            irq.irq
	);
endmodule

