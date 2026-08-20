	sdm_mailbox_hw_mailbox_core #(
		.CMD_FIFO_DEPTH        (INTEGER_VALUE_FOR_CMD_FIFO_DEPTH),
		.CMD_USE_MEMORY_BLOCKS (INTEGER_VALUE_FOR_CMD_USE_MEMORY_BLOCKS),
		.RSP_FIFO_DEPTH        (INTEGER_VALUE_FOR_RSP_FIFO_DEPTH),
		.RSP_USE_MEMORY_BLOCKS (INTEGER_VALUE_FOR_RSP_USE_MEMORY_BLOCKS),
		.URG_FIFO_DEPTH        (INTEGER_VALUE_FOR_URG_FIFO_DEPTH),
		.URG_USE_MEMORY_BLOCKS (INTEGER_VALUE_FOR_URG_USE_MEMORY_BLOCKS),
		.HAS_URGENT            (INTEGER_VALUE_FOR_HAS_URGENT),
		.HAS_STATUS            (INTEGER_VALUE_FOR_HAS_STATUS)
	) u0 (
		.clk                    (_connected_to_clk_),                    //   input,   width = 1,            clk.clk
		.reset                  (_connected_to_reset_),                  //   input,   width = 1,          reset.reset
		.command_ready          (_connected_to_command_ready_),          //   input,   width = 1,        command.ready
		.command_valid          (_connected_to_command_valid_),          //  output,   width = 1,               .valid
		.command_data           (_connected_to_command_data_),           //  output,  width = 32,               .data
		.command_startofpacket  (_connected_to_command_startofpacket_),  //  output,   width = 1,               .startofpacket
		.command_endofpacket    (_connected_to_command_endofpacket_),    //  output,   width = 1,               .endofpacket
		.response_ready         (_connected_to_response_ready_),         //  output,   width = 1,       response.ready
		.response_valid         (_connected_to_response_valid_),         //   input,   width = 1,               .valid
		.response_data          (_connected_to_response_data_),          //   input,  width = 32,               .data
		.response_startofpacket (_connected_to_response_startofpacket_), //   input,   width = 1,               .startofpacket
		.response_endofpacket   (_connected_to_response_endofpacket_),   //   input,   width = 1,               .endofpacket
		.command_invalid        (_connected_to_command_invalid_),        //   input,   width = 1, command_status.invalid
		.avmm_address           (_connected_to_avmm_address_),           //   input,   width = 4,           avmm.address
		.avmm_write             (_connected_to_avmm_write_),             //   input,   width = 1,               .write
		.avmm_writedata         (_connected_to_avmm_writedata_),         //   input,  width = 32,               .writedata
		.avmm_read              (_connected_to_avmm_read_),              //   input,   width = 1,               .read
		.avmm_readdata          (_connected_to_avmm_readdata_),          //  output,  width = 32,               .readdata
		.avmm_readdatavalid     (_connected_to_avmm_readdatavalid_),     //  output,   width = 1,               .readdatavalid
		.avmm_waitrequest       (_connected_to_avmm_waitrequest_),       //  output,   width = 1,               .waitrequest
		.irq                    (_connected_to_irq_)                     //  output,   width = 1,            irq.irq
	);

