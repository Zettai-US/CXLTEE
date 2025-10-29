	component rv64_qsys_rv64_0 is
		port (
			mem_axi4_0_w_valid       : out std_logic;                                         -- wvalid
			mem_axi4_0_w_bits_strb   : out std_logic_vector(63 downto 0);                     -- wstrb
			mem_axi4_0_w_bits_last   : out std_logic;                                         -- wlast
			mem_axi4_0_w_bits_data   : out std_logic_vector(511 downto 0);                    -- wdata
			mem_axi4_0_r_ready       : out std_logic;                                         -- rready
			mem_axi4_0_b_ready       : out std_logic;                                         -- bready
			mem_axi4_0_aw_valid      : out std_logic;                                         -- awvalid
			mem_axi4_0_aw_bits_size  : out std_logic_vector(2 downto 0);                      -- awsize
			mem_axi4_0_aw_bits_qos   : out std_logic_vector(3 downto 0);                      -- awqos
			mem_axi4_0_aw_bits_prot  : out std_logic_vector(2 downto 0);                      -- awprot
			mem_axi4_0_aw_bits_lock  : out std_logic;                                         -- awlock
			mem_axi4_0_aw_bits_len   : out std_logic_vector(7 downto 0);                      -- awlen
			mem_axi4_0_aw_bits_id    : out std_logic_vector(11 downto 0);                     -- awid
			mem_axi4_0_aw_bits_cache : out std_logic_vector(3 downto 0);                      -- awcache
			mem_axi4_0_aw_bits_burst : out std_logic_vector(1 downto 0);                      -- awburst
			mem_axi4_0_aw_bits_addr  : out std_logic_vector(34 downto 0);                     -- awaddr
			mem_axi4_0_ar_valid      : out std_logic;                                         -- arvalid
			mem_axi4_0_ar_bits_size  : out std_logic_vector(2 downto 0);                      -- arsize
			mem_axi4_0_ar_bits_qos   : out std_logic_vector(3 downto 0);                      -- arqos
			mem_axi4_0_ar_bits_prot  : out std_logic_vector(2 downto 0);                      -- arprot
			mem_axi4_0_ar_bits_lock  : out std_logic;                                         -- arlock
			mem_axi4_0_ar_bits_len   : out std_logic_vector(7 downto 0);                      -- arlen
			mem_axi4_0_ar_bits_id    : out std_logic_vector(11 downto 0);                     -- arid
			mem_axi4_0_ar_bits_cache : out std_logic_vector(3 downto 0);                      -- arcache
			mem_axi4_0_ar_bits_burst : out std_logic_vector(1 downto 0);                      -- arburst
			mem_axi4_0_ar_bits_addr  : out std_logic_vector(34 downto 0);                     -- araddr
			mem_axi4_0_w_ready       : in  std_logic                      := 'X';             -- wready
			mem_axi4_0_r_valid       : in  std_logic                      := 'X';             -- rvalid
			mem_axi4_0_r_bits_resp   : in  std_logic_vector(1 downto 0)   := (others => 'X'); -- rresp
			mem_axi4_0_r_bits_last   : in  std_logic                      := 'X';             -- rlast
			mem_axi4_0_r_bits_id     : in  std_logic_vector(11 downto 0)  := (others => 'X'); -- rid
			mem_axi4_0_r_bits_data   : in  std_logic_vector(511 downto 0) := (others => 'X'); -- rdata
			mem_axi4_0_b_valid       : in  std_logic                      := 'X';             -- bvalid
			mem_axi4_0_b_bits_resp   : in  std_logic_vector(1 downto 0)   := (others => 'X'); -- bresp
			mem_axi4_0_b_bits_id     : in  std_logic_vector(11 downto 0)  := (others => 'X'); -- bid
			mem_axi4_0_aw_ready      : in  std_logic                      := 'X';             -- awready
			mem_axi4_0_ar_ready      : in  std_logic                      := 'X';             -- arready
			sys_clk                  : in  std_logic                      := 'X';             -- clk
			sys_rst                  : in  std_logic                      := 'X';             -- reset
			csr_rst                  : in  std_logic                      := 'X';             -- reset
			csr_clk                  : in  std_logic                      := 'X';             -- clk
			avmm_waitrequest         : out std_logic;                                         -- waitrequest
			avmm_readdatavalid       : out std_logic;                                         -- readdatavalid
			avmm_readdata            : out std_logic_vector(31 downto 0);                     -- readdata
			avmm_writedata           : in  std_logic_vector(31 downto 0)  := (others => 'X'); -- writedata
			avmm_write               : in  std_logic                      := 'X';             -- write
			avmm_read                : in  std_logic                      := 'X';             -- read
			avmm_byteenable          : in  std_logic_vector(3 downto 0)   := (others => 'X'); -- byteenable
			avmm_address             : in  std_logic_vector(22 downto 0)  := (others => 'X'); -- address
			uart_0_txd               : out std_logic;                                         -- txd
			uart_0_rxd               : in  std_logic                      := 'X';             -- rxd
			avmm_poison              : in  std_logic                      := 'X'              -- poison
		);
	end component rv64_qsys_rv64_0;

	u0 : component rv64_qsys_rv64_0
		port map (
			mem_axi4_0_w_valid       => CONNECTED_TO_mem_axi4_0_w_valid,       --    axi4_mem.wvalid
			mem_axi4_0_w_bits_strb   => CONNECTED_TO_mem_axi4_0_w_bits_strb,   --            .wstrb
			mem_axi4_0_w_bits_last   => CONNECTED_TO_mem_axi4_0_w_bits_last,   --            .wlast
			mem_axi4_0_w_bits_data   => CONNECTED_TO_mem_axi4_0_w_bits_data,   --            .wdata
			mem_axi4_0_r_ready       => CONNECTED_TO_mem_axi4_0_r_ready,       --            .rready
			mem_axi4_0_b_ready       => CONNECTED_TO_mem_axi4_0_b_ready,       --            .bready
			mem_axi4_0_aw_valid      => CONNECTED_TO_mem_axi4_0_aw_valid,      --            .awvalid
			mem_axi4_0_aw_bits_size  => CONNECTED_TO_mem_axi4_0_aw_bits_size,  --            .awsize
			mem_axi4_0_aw_bits_qos   => CONNECTED_TO_mem_axi4_0_aw_bits_qos,   --            .awqos
			mem_axi4_0_aw_bits_prot  => CONNECTED_TO_mem_axi4_0_aw_bits_prot,  --            .awprot
			mem_axi4_0_aw_bits_lock  => CONNECTED_TO_mem_axi4_0_aw_bits_lock,  --            .awlock
			mem_axi4_0_aw_bits_len   => CONNECTED_TO_mem_axi4_0_aw_bits_len,   --            .awlen
			mem_axi4_0_aw_bits_id    => CONNECTED_TO_mem_axi4_0_aw_bits_id,    --            .awid
			mem_axi4_0_aw_bits_cache => CONNECTED_TO_mem_axi4_0_aw_bits_cache, --            .awcache
			mem_axi4_0_aw_bits_burst => CONNECTED_TO_mem_axi4_0_aw_bits_burst, --            .awburst
			mem_axi4_0_aw_bits_addr  => CONNECTED_TO_mem_axi4_0_aw_bits_addr,  --            .awaddr
			mem_axi4_0_ar_valid      => CONNECTED_TO_mem_axi4_0_ar_valid,      --            .arvalid
			mem_axi4_0_ar_bits_size  => CONNECTED_TO_mem_axi4_0_ar_bits_size,  --            .arsize
			mem_axi4_0_ar_bits_qos   => CONNECTED_TO_mem_axi4_0_ar_bits_qos,   --            .arqos
			mem_axi4_0_ar_bits_prot  => CONNECTED_TO_mem_axi4_0_ar_bits_prot,  --            .arprot
			mem_axi4_0_ar_bits_lock  => CONNECTED_TO_mem_axi4_0_ar_bits_lock,  --            .arlock
			mem_axi4_0_ar_bits_len   => CONNECTED_TO_mem_axi4_0_ar_bits_len,   --            .arlen
			mem_axi4_0_ar_bits_id    => CONNECTED_TO_mem_axi4_0_ar_bits_id,    --            .arid
			mem_axi4_0_ar_bits_cache => CONNECTED_TO_mem_axi4_0_ar_bits_cache, --            .arcache
			mem_axi4_0_ar_bits_burst => CONNECTED_TO_mem_axi4_0_ar_bits_burst, --            .arburst
			mem_axi4_0_ar_bits_addr  => CONNECTED_TO_mem_axi4_0_ar_bits_addr,  --            .araddr
			mem_axi4_0_w_ready       => CONNECTED_TO_mem_axi4_0_w_ready,       --            .wready
			mem_axi4_0_r_valid       => CONNECTED_TO_mem_axi4_0_r_valid,       --            .rvalid
			mem_axi4_0_r_bits_resp   => CONNECTED_TO_mem_axi4_0_r_bits_resp,   --            .rresp
			mem_axi4_0_r_bits_last   => CONNECTED_TO_mem_axi4_0_r_bits_last,   --            .rlast
			mem_axi4_0_r_bits_id     => CONNECTED_TO_mem_axi4_0_r_bits_id,     --            .rid
			mem_axi4_0_r_bits_data   => CONNECTED_TO_mem_axi4_0_r_bits_data,   --            .rdata
			mem_axi4_0_b_valid       => CONNECTED_TO_mem_axi4_0_b_valid,       --            .bvalid
			mem_axi4_0_b_bits_resp   => CONNECTED_TO_mem_axi4_0_b_bits_resp,   --            .bresp
			mem_axi4_0_b_bits_id     => CONNECTED_TO_mem_axi4_0_b_bits_id,     --            .bid
			mem_axi4_0_aw_ready      => CONNECTED_TO_mem_axi4_0_aw_ready,      --            .awready
			mem_axi4_0_ar_ready      => CONNECTED_TO_mem_axi4_0_ar_ready,      --            .arready
			sys_clk                  => CONNECTED_TO_sys_clk,                  --     cpu_clk.clk
			sys_rst                  => CONNECTED_TO_sys_rst,                  --     cpu_rst.reset
			csr_rst                  => CONNECTED_TO_csr_rst,                  --     csr_rst.reset
			csr_clk                  => CONNECTED_TO_csr_clk,                  --     csr_clk.clk
			avmm_waitrequest         => CONNECTED_TO_avmm_waitrequest,         --         csr.waitrequest
			avmm_readdatavalid       => CONNECTED_TO_avmm_readdatavalid,       --            .readdatavalid
			avmm_readdata            => CONNECTED_TO_avmm_readdata,            --            .readdata
			avmm_writedata           => CONNECTED_TO_avmm_writedata,           --            .writedata
			avmm_write               => CONNECTED_TO_avmm_write,               --            .write
			avmm_read                => CONNECTED_TO_avmm_read,                --            .read
			avmm_byteenable          => CONNECTED_TO_avmm_byteenable,          --            .byteenable
			avmm_address             => CONNECTED_TO_avmm_address,             --            .address
			uart_0_txd               => CONNECTED_TO_uart_0_txd,               -- conduit_end.txd
			uart_0_rxd               => CONNECTED_TO_uart_0_rxd,               --            .rxd
			avmm_poison              => CONNECTED_TO_avmm_poison               --            .poison
		);

