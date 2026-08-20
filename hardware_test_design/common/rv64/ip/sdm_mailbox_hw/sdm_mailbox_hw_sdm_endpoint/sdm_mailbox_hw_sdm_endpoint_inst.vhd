	component sdm_mailbox_hw_sdm_endpoint is
		generic (
			READY_LATENCY  : integer := 0;
			HAS_URGENT     : integer := 0;
			HAS_STATUS     : integer := 1;
			HAS_STREAM     : integer := 0;
			MAX_SIZE       : integer := 256;
			STREAM_WIDTH   : integer := 32;
			TYPE_NAME      : integer := 0;
			INSTANCE_NAME  : integer := 0;
			CLOCK_RATE_CLK : integer := 100000000
		);
		port (
			clk                    : in  std_logic                     := 'X';             -- clk
			reset                  : in  std_logic                     := 'X';             -- reset
			command_ready          : out std_logic;                                        -- ready
			command_valid          : in  std_logic                     := 'X';             -- valid
			command_data           : in  std_logic_vector(31 downto 0) := (others => 'X'); -- data
			command_startofpacket  : in  std_logic                     := 'X';             -- startofpacket
			command_endofpacket    : in  std_logic                     := 'X';             -- endofpacket
			command_invalid        : out std_logic;                                        -- invalid
			response_ready         : in  std_logic                     := 'X';             -- ready
			response_valid         : out std_logic;                                        -- valid
			response_data          : out std_logic_vector(31 downto 0);                    -- data
			response_startofpacket : out std_logic;                                        -- startofpacket
			response_endofpacket   : out std_logic                                         -- endofpacket
		);
	end component sdm_mailbox_hw_sdm_endpoint;

	u0 : component sdm_mailbox_hw_sdm_endpoint
		generic map (
			READY_LATENCY  => INTEGER_VALUE_FOR_READY_LATENCY,
			HAS_URGENT     => INTEGER_VALUE_FOR_HAS_URGENT,
			HAS_STATUS     => INTEGER_VALUE_FOR_HAS_STATUS,
			HAS_STREAM     => INTEGER_VALUE_FOR_HAS_STREAM,
			MAX_SIZE       => INTEGER_VALUE_FOR_MAX_SIZE,
			STREAM_WIDTH   => INTEGER_VALUE_FOR_STREAM_WIDTH,
			TYPE_NAME      => INTEGER_VALUE_FOR_TYPE_NAME,
			INSTANCE_NAME  => INTEGER_VALUE_FOR_INSTANCE_NAME,
			CLOCK_RATE_CLK => INTEGER_VALUE_FOR_CLOCK_RATE_CLK
		)
		port map (
			clk                    => CONNECTED_TO_clk,                    --            clk.clk
			reset                  => CONNECTED_TO_reset,                  --          reset.reset
			command_ready          => CONNECTED_TO_command_ready,          --        command.ready
			command_valid          => CONNECTED_TO_command_valid,          --               .valid
			command_data           => CONNECTED_TO_command_data,           --               .data
			command_startofpacket  => CONNECTED_TO_command_startofpacket,  --               .startofpacket
			command_endofpacket    => CONNECTED_TO_command_endofpacket,    --               .endofpacket
			command_invalid        => CONNECTED_TO_command_invalid,        -- command_status.invalid
			response_ready         => CONNECTED_TO_response_ready,         --       response.ready
			response_valid         => CONNECTED_TO_response_valid,         --               .valid
			response_data          => CONNECTED_TO_response_data,          --               .data
			response_startofpacket => CONNECTED_TO_response_startofpacket, --               .startofpacket
			response_endofpacket   => CONNECTED_TO_response_endofpacket    --               .endofpacket
		);

