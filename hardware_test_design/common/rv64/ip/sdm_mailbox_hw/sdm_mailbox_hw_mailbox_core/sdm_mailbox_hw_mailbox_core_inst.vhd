	component sdm_mailbox_hw_mailbox_core is
		generic (
			CMD_FIFO_DEPTH        : integer := 16;
			CMD_USE_MEMORY_BLOCKS : integer := 1;
			RSP_FIFO_DEPTH        : integer := 16;
			RSP_USE_MEMORY_BLOCKS : integer := 1;
			URG_FIFO_DEPTH        : integer := 4;
			URG_USE_MEMORY_BLOCKS : integer := 1;
			HAS_URGENT            : integer := 0;
			HAS_STATUS            : integer := 1
		);
		port (
			clk                    : in  std_logic                     := 'X';             -- clk
			reset                  : in  std_logic                     := 'X';             -- reset
			command_ready          : in  std_logic                     := 'X';             -- ready
			command_valid          : out std_logic;                                        -- valid
			command_data           : out std_logic_vector(31 downto 0);                    -- data
			command_startofpacket  : out std_logic;                                        -- startofpacket
			command_endofpacket    : out std_logic;                                        -- endofpacket
			response_ready         : out std_logic;                                        -- ready
			response_valid         : in  std_logic                     := 'X';             -- valid
			response_data          : in  std_logic_vector(31 downto 0) := (others => 'X'); -- data
			response_startofpacket : in  std_logic                     := 'X';             -- startofpacket
			response_endofpacket   : in  std_logic                     := 'X';             -- endofpacket
			command_invalid        : in  std_logic                     := 'X';             -- invalid
			avmm_address           : in  std_logic_vector(3 downto 0)  := (others => 'X'); -- address
			avmm_write             : in  std_logic                     := 'X';             -- write
			avmm_writedata         : in  std_logic_vector(31 downto 0) := (others => 'X'); -- writedata
			avmm_read              : in  std_logic                     := 'X';             -- read
			avmm_readdata          : out std_logic_vector(31 downto 0);                    -- readdata
			avmm_readdatavalid     : out std_logic;                                        -- readdatavalid
			avmm_waitrequest       : out std_logic;                                        -- waitrequest
			irq                    : out std_logic                                         -- irq
		);
	end component sdm_mailbox_hw_mailbox_core;

	u0 : component sdm_mailbox_hw_mailbox_core
		generic map (
			CMD_FIFO_DEPTH        => INTEGER_VALUE_FOR_CMD_FIFO_DEPTH,
			CMD_USE_MEMORY_BLOCKS => INTEGER_VALUE_FOR_CMD_USE_MEMORY_BLOCKS,
			RSP_FIFO_DEPTH        => INTEGER_VALUE_FOR_RSP_FIFO_DEPTH,
			RSP_USE_MEMORY_BLOCKS => INTEGER_VALUE_FOR_RSP_USE_MEMORY_BLOCKS,
			URG_FIFO_DEPTH        => INTEGER_VALUE_FOR_URG_FIFO_DEPTH,
			URG_USE_MEMORY_BLOCKS => INTEGER_VALUE_FOR_URG_USE_MEMORY_BLOCKS,
			HAS_URGENT            => INTEGER_VALUE_FOR_HAS_URGENT,
			HAS_STATUS            => INTEGER_VALUE_FOR_HAS_STATUS
		)
		port map (
			clk                    => CONNECTED_TO_clk,                    --            clk.clk
			reset                  => CONNECTED_TO_reset,                  --          reset.reset
			command_ready          => CONNECTED_TO_command_ready,          --        command.ready
			command_valid          => CONNECTED_TO_command_valid,          --               .valid
			command_data           => CONNECTED_TO_command_data,           --               .data
			command_startofpacket  => CONNECTED_TO_command_startofpacket,  --               .startofpacket
			command_endofpacket    => CONNECTED_TO_command_endofpacket,    --               .endofpacket
			response_ready         => CONNECTED_TO_response_ready,         --       response.ready
			response_valid         => CONNECTED_TO_response_valid,         --               .valid
			response_data          => CONNECTED_TO_response_data,          --               .data
			response_startofpacket => CONNECTED_TO_response_startofpacket, --               .startofpacket
			response_endofpacket   => CONNECTED_TO_response_endofpacket,   --               .endofpacket
			command_invalid        => CONNECTED_TO_command_invalid,        -- command_status.invalid
			avmm_address           => CONNECTED_TO_avmm_address,           --           avmm.address
			avmm_write             => CONNECTED_TO_avmm_write,             --               .write
			avmm_writedata         => CONNECTED_TO_avmm_writedata,         --               .writedata
			avmm_read              => CONNECTED_TO_avmm_read,              --               .read
			avmm_readdata          => CONNECTED_TO_avmm_readdata,          --               .readdata
			avmm_readdatavalid     => CONNECTED_TO_avmm_readdatavalid,     --               .readdatavalid
			avmm_waitrequest       => CONNECTED_TO_avmm_waitrequest,       --               .waitrequest
			irq                    => CONNECTED_TO_irq                     --            irq.irq
		);

