	sdm_mailbox_hw_sdm_endpoint #(
		.READY_LATENCY  (INTEGER_VALUE_FOR_READY_LATENCY),
		.HAS_URGENT     (INTEGER_VALUE_FOR_HAS_URGENT),
		.HAS_STATUS     (INTEGER_VALUE_FOR_HAS_STATUS),
		.HAS_STREAM     (INTEGER_VALUE_FOR_HAS_STREAM),
		.MAX_SIZE       (INTEGER_VALUE_FOR_MAX_SIZE),
		.STREAM_WIDTH   (INTEGER_VALUE_FOR_STREAM_WIDTH),
		.TYPE_NAME      (INTEGER_VALUE_FOR_TYPE_NAME),
		.INSTANCE_NAME  (INTEGER_VALUE_FOR_INSTANCE_NAME),
		.CLOCK_RATE_CLK (INTEGER_VALUE_FOR_CLOCK_RATE_CLK)
	) u0 (
		.clk                    (_connected_to_clk_),                    //   input,   width = 1,            clk.clk
		.reset                  (_connected_to_reset_),                  //   input,   width = 1,          reset.reset
		.command_ready          (_connected_to_command_ready_),          //  output,   width = 1,        command.ready
		.command_valid          (_connected_to_command_valid_),          //   input,   width = 1,               .valid
		.command_data           (_connected_to_command_data_),           //   input,  width = 32,               .data
		.command_startofpacket  (_connected_to_command_startofpacket_),  //   input,   width = 1,               .startofpacket
		.command_endofpacket    (_connected_to_command_endofpacket_),    //   input,   width = 1,               .endofpacket
		.command_invalid        (_connected_to_command_invalid_),        //  output,   width = 1, command_status.invalid
		.response_ready         (_connected_to_response_ready_),         //   input,   width = 1,       response.ready
		.response_valid         (_connected_to_response_valid_),         //  output,   width = 1,               .valid
		.response_data          (_connected_to_response_data_),          //  output,  width = 32,               .data
		.response_startofpacket (_connected_to_response_startofpacket_), //  output,   width = 1,               .startofpacket
		.response_endofpacket   (_connected_to_response_endofpacket_)    //  output,   width = 1,               .endofpacket
	);

