module sdm_mailbox_hw_sdm_endpoint #(
		parameter READY_LATENCY  = 0,
		parameter HAS_URGENT     = 0,
		parameter HAS_STATUS     = 1,
		parameter HAS_STREAM     = 0,
		parameter MAX_SIZE       = 256,
		parameter STREAM_WIDTH   = 32,
		parameter TYPE_NAME      = 0,
		parameter INSTANCE_NAME  = 0,
		parameter CLOCK_RATE_CLK = 100000000
	) (
		input  wire        clk,                    //            clk.clk
		input  wire        reset,                  //          reset.reset
		output wire        command_ready,          //        command.ready
		input  wire        command_valid,          //               .valid
		input  wire [31:0] command_data,           //               .data
		input  wire        command_startofpacket,  //               .startofpacket
		input  wire        command_endofpacket,    //               .endofpacket
		output wire        command_invalid,        // command_status.invalid
		input  wire        response_ready,         //       response.ready
		output wire        response_valid,         //               .valid
		output wire [31:0] response_data,          //               .data
		output wire        response_startofpacket, //               .startofpacket
		output wire        response_endofpacket    //               .endofpacket
	);
endmodule

