	component rv64_qsys is
		port (
			ddr4_mm_awid                              : out std_logic_vector(11 downto 0);                     -- awid
			ddr4_mm_awaddr                            : out std_logic_vector(34 downto 0);                     -- awaddr
			ddr4_mm_awlen                             : out std_logic_vector(7 downto 0);                      -- awlen
			ddr4_mm_awsize                            : out std_logic_vector(2 downto 0);                      -- awsize
			ddr4_mm_awburst                           : out std_logic_vector(1 downto 0);                      -- awburst
			ddr4_mm_awprot                            : out std_logic_vector(2 downto 0);                      -- awprot
			ddr4_mm_awvalid                           : out std_logic;                                         -- awvalid
			ddr4_mm_awready                           : in  std_logic                      := 'X';             -- awready
			ddr4_mm_wdata                             : out std_logic_vector(511 downto 0);                    -- wdata
			ddr4_mm_wstrb                             : out std_logic_vector(63 downto 0);                     -- wstrb
			ddr4_mm_wlast                             : out std_logic;                                         -- wlast
			ddr4_mm_wvalid                            : out std_logic;                                         -- wvalid
			ddr4_mm_wready                            : in  std_logic                      := 'X';             -- wready
			ddr4_mm_bid                               : in  std_logic_vector(11 downto 0)  := (others => 'X'); -- bid
			ddr4_mm_bresp                             : in  std_logic_vector(1 downto 0)   := (others => 'X'); -- bresp
			ddr4_mm_bvalid                            : in  std_logic                      := 'X';             -- bvalid
			ddr4_mm_bready                            : out std_logic;                                         -- bready
			ddr4_mm_arid                              : out std_logic_vector(11 downto 0);                     -- arid
			ddr4_mm_araddr                            : out std_logic_vector(34 downto 0);                     -- araddr
			ddr4_mm_arlen                             : out std_logic_vector(7 downto 0);                      -- arlen
			ddr4_mm_arsize                            : out std_logic_vector(2 downto 0);                      -- arsize
			ddr4_mm_arburst                           : out std_logic_vector(1 downto 0);                      -- arburst
			ddr4_mm_arprot                            : out std_logic_vector(2 downto 0);                      -- arprot
			ddr4_mm_arvalid                           : out std_logic;                                         -- arvalid
			ddr4_mm_arready                           : in  std_logic                      := 'X';             -- arready
			ddr4_mm_rid                               : in  std_logic_vector(11 downto 0)  := (others => 'X'); -- rid
			ddr4_mm_rdata                             : in  std_logic_vector(511 downto 0) := (others => 'X'); -- rdata
			ddr4_mm_rresp                             : in  std_logic_vector(1 downto 0)   := (others => 'X'); -- rresp
			ddr4_mm_rlast                             : in  std_logic                      := 'X';             -- rlast
			ddr4_mm_rvalid                            : in  std_logic                      := 'X';             -- rvalid
			ddr4_mm_rready                            : out std_logic;                                         -- rready
			slow_clk_clk                              : in  std_logic                      := 'X';             -- clk
			csr_clk_clk                               : in  std_logic                      := 'X';             -- clk
			hip_clk_clk                               : in  std_logic                      := 'X';             -- clk
			jtag_uart_0_avalon_jtag_slave_chipselect  : in  std_logic                      := 'X';             -- chipselect
			jtag_uart_0_avalon_jtag_slave_address     : in  std_logic                      := 'X';             -- address
			jtag_uart_0_avalon_jtag_slave_read_n      : in  std_logic                      := 'X';             -- read_n
			jtag_uart_0_avalon_jtag_slave_readdata    : out std_logic_vector(31 downto 0);                     -- readdata
			jtag_uart_0_avalon_jtag_slave_write_n     : in  std_logic                      := 'X';             -- write_n
			jtag_uart_0_avalon_jtag_slave_writedata   : in  std_logic_vector(31 downto 0)  := (others => 'X'); -- writedata
			jtag_uart_0_avalon_jtag_slave_waitrequest : out std_logic;                                         -- waitrequest
			csr_mm_m0_waitrequest                     : in  std_logic                      := 'X';             -- waitrequest
			csr_mm_m0_readdata                        : in  std_logic_vector(63 downto 0)  := (others => 'X'); -- readdata
			csr_mm_m0_readdatavalid                   : in  std_logic                      := 'X';             -- readdatavalid
			csr_mm_m0_burstcount                      : out std_logic_vector(0 downto 0);                      -- burstcount
			csr_mm_m0_writedata                       : out std_logic_vector(63 downto 0);                     -- writedata
			csr_mm_m0_address                         : out std_logic_vector(22 downto 0);                     -- address
			csr_mm_m0_write                           : out std_logic;                                         -- write
			csr_mm_m0_read                            : out std_logic;                                         -- read
			csr_mm_m0_byteenable                      : out std_logic_vector(7 downto 0);                      -- byteenable
			csr_mm_m0_debugaccess                     : out std_logic;                                         -- debugaccess
			csr_mm_s0_waitrequest                     : out std_logic;                                         -- waitrequest
			csr_mm_s0_readdata                        : out std_logic_vector(63 downto 0);                     -- readdata
			csr_mm_s0_readdatavalid                   : out std_logic;                                         -- readdatavalid
			csr_mm_s0_burstcount                      : in  std_logic_vector(0 downto 0)   := (others => 'X'); -- burstcount
			csr_mm_s0_writedata                       : in  std_logic_vector(63 downto 0)  := (others => 'X'); -- writedata
			csr_mm_s0_address                         : in  std_logic_vector(23 downto 0)  := (others => 'X'); -- address
			csr_mm_s0_write                           : in  std_logic                      := 'X';             -- write
			csr_mm_s0_read                            : in  std_logic                      := 'X';             -- read
			csr_mm_s0_byteenable                      : in  std_logic_vector(7 downto 0)   := (others => 'X'); -- byteenable
			csr_mm_s0_debugaccess                     : in  std_logic                      := 'X';             -- debugaccess
			slow_rstn_reset_n                         : in  std_logic                      := 'X';             -- reset_n
			csr_rstn_reset_n                          : in  std_logic                      := 'X';             -- reset_n
			hip_rstn_reset_n                          : in  std_logic                      := 'X'              -- reset_n
		);
	end component rv64_qsys;

	u0 : component rv64_qsys
		port map (
			ddr4_mm_awid                              => CONNECTED_TO_ddr4_mm_awid,                              --                       ddr4_mm.awid
			ddr4_mm_awaddr                            => CONNECTED_TO_ddr4_mm_awaddr,                            --                              .awaddr
			ddr4_mm_awlen                             => CONNECTED_TO_ddr4_mm_awlen,                             --                              .awlen
			ddr4_mm_awsize                            => CONNECTED_TO_ddr4_mm_awsize,                            --                              .awsize
			ddr4_mm_awburst                           => CONNECTED_TO_ddr4_mm_awburst,                           --                              .awburst
			ddr4_mm_awprot                            => CONNECTED_TO_ddr4_mm_awprot,                            --                              .awprot
			ddr4_mm_awvalid                           => CONNECTED_TO_ddr4_mm_awvalid,                           --                              .awvalid
			ddr4_mm_awready                           => CONNECTED_TO_ddr4_mm_awready,                           --                              .awready
			ddr4_mm_wdata                             => CONNECTED_TO_ddr4_mm_wdata,                             --                              .wdata
			ddr4_mm_wstrb                             => CONNECTED_TO_ddr4_mm_wstrb,                             --                              .wstrb
			ddr4_mm_wlast                             => CONNECTED_TO_ddr4_mm_wlast,                             --                              .wlast
			ddr4_mm_wvalid                            => CONNECTED_TO_ddr4_mm_wvalid,                            --                              .wvalid
			ddr4_mm_wready                            => CONNECTED_TO_ddr4_mm_wready,                            --                              .wready
			ddr4_mm_bid                               => CONNECTED_TO_ddr4_mm_bid,                               --                              .bid
			ddr4_mm_bresp                             => CONNECTED_TO_ddr4_mm_bresp,                             --                              .bresp
			ddr4_mm_bvalid                            => CONNECTED_TO_ddr4_mm_bvalid,                            --                              .bvalid
			ddr4_mm_bready                            => CONNECTED_TO_ddr4_mm_bready,                            --                              .bready
			ddr4_mm_arid                              => CONNECTED_TO_ddr4_mm_arid,                              --                              .arid
			ddr4_mm_araddr                            => CONNECTED_TO_ddr4_mm_araddr,                            --                              .araddr
			ddr4_mm_arlen                             => CONNECTED_TO_ddr4_mm_arlen,                             --                              .arlen
			ddr4_mm_arsize                            => CONNECTED_TO_ddr4_mm_arsize,                            --                              .arsize
			ddr4_mm_arburst                           => CONNECTED_TO_ddr4_mm_arburst,                           --                              .arburst
			ddr4_mm_arprot                            => CONNECTED_TO_ddr4_mm_arprot,                            --                              .arprot
			ddr4_mm_arvalid                           => CONNECTED_TO_ddr4_mm_arvalid,                           --                              .arvalid
			ddr4_mm_arready                           => CONNECTED_TO_ddr4_mm_arready,                           --                              .arready
			ddr4_mm_rid                               => CONNECTED_TO_ddr4_mm_rid,                               --                              .rid
			ddr4_mm_rdata                             => CONNECTED_TO_ddr4_mm_rdata,                             --                              .rdata
			ddr4_mm_rresp                             => CONNECTED_TO_ddr4_mm_rresp,                             --                              .rresp
			ddr4_mm_rlast                             => CONNECTED_TO_ddr4_mm_rlast,                             --                              .rlast
			ddr4_mm_rvalid                            => CONNECTED_TO_ddr4_mm_rvalid,                            --                              .rvalid
			ddr4_mm_rready                            => CONNECTED_TO_ddr4_mm_rready,                            --                              .rready
			slow_clk_clk                              => CONNECTED_TO_slow_clk_clk,                              --                      slow_clk.clk
			csr_clk_clk                               => CONNECTED_TO_csr_clk_clk,                               --                       csr_clk.clk
			hip_clk_clk                               => CONNECTED_TO_hip_clk_clk,                               --                       hip_clk.clk
			jtag_uart_0_avalon_jtag_slave_chipselect  => CONNECTED_TO_jtag_uart_0_avalon_jtag_slave_chipselect,  -- jtag_uart_0_avalon_jtag_slave.chipselect
			jtag_uart_0_avalon_jtag_slave_address     => CONNECTED_TO_jtag_uart_0_avalon_jtag_slave_address,     --                              .address
			jtag_uart_0_avalon_jtag_slave_read_n      => CONNECTED_TO_jtag_uart_0_avalon_jtag_slave_read_n,      --                              .read_n
			jtag_uart_0_avalon_jtag_slave_readdata    => CONNECTED_TO_jtag_uart_0_avalon_jtag_slave_readdata,    --                              .readdata
			jtag_uart_0_avalon_jtag_slave_write_n     => CONNECTED_TO_jtag_uart_0_avalon_jtag_slave_write_n,     --                              .write_n
			jtag_uart_0_avalon_jtag_slave_writedata   => CONNECTED_TO_jtag_uart_0_avalon_jtag_slave_writedata,   --                              .writedata
			jtag_uart_0_avalon_jtag_slave_waitrequest => CONNECTED_TO_jtag_uart_0_avalon_jtag_slave_waitrequest, --                              .waitrequest
			csr_mm_m0_waitrequest                     => CONNECTED_TO_csr_mm_m0_waitrequest,                     --                     csr_mm_m0.waitrequest
			csr_mm_m0_readdata                        => CONNECTED_TO_csr_mm_m0_readdata,                        --                              .readdata
			csr_mm_m0_readdatavalid                   => CONNECTED_TO_csr_mm_m0_readdatavalid,                   --                              .readdatavalid
			csr_mm_m0_burstcount                      => CONNECTED_TO_csr_mm_m0_burstcount,                      --                              .burstcount
			csr_mm_m0_writedata                       => CONNECTED_TO_csr_mm_m0_writedata,                       --                              .writedata
			csr_mm_m0_address                         => CONNECTED_TO_csr_mm_m0_address,                         --                              .address
			csr_mm_m0_write                           => CONNECTED_TO_csr_mm_m0_write,                           --                              .write
			csr_mm_m0_read                            => CONNECTED_TO_csr_mm_m0_read,                            --                              .read
			csr_mm_m0_byteenable                      => CONNECTED_TO_csr_mm_m0_byteenable,                      --                              .byteenable
			csr_mm_m0_debugaccess                     => CONNECTED_TO_csr_mm_m0_debugaccess,                     --                              .debugaccess
			csr_mm_s0_waitrequest                     => CONNECTED_TO_csr_mm_s0_waitrequest,                     --                     csr_mm_s0.waitrequest
			csr_mm_s0_readdata                        => CONNECTED_TO_csr_mm_s0_readdata,                        --                              .readdata
			csr_mm_s0_readdatavalid                   => CONNECTED_TO_csr_mm_s0_readdatavalid,                   --                              .readdatavalid
			csr_mm_s0_burstcount                      => CONNECTED_TO_csr_mm_s0_burstcount,                      --                              .burstcount
			csr_mm_s0_writedata                       => CONNECTED_TO_csr_mm_s0_writedata,                       --                              .writedata
			csr_mm_s0_address                         => CONNECTED_TO_csr_mm_s0_address,                         --                              .address
			csr_mm_s0_write                           => CONNECTED_TO_csr_mm_s0_write,                           --                              .write
			csr_mm_s0_read                            => CONNECTED_TO_csr_mm_s0_read,                            --                              .read
			csr_mm_s0_byteenable                      => CONNECTED_TO_csr_mm_s0_byteenable,                      --                              .byteenable
			csr_mm_s0_debugaccess                     => CONNECTED_TO_csr_mm_s0_debugaccess,                     --                              .debugaccess
			slow_rstn_reset_n                         => CONNECTED_TO_slow_rstn_reset_n,                         --                     slow_rstn.reset_n
			csr_rstn_reset_n                          => CONNECTED_TO_csr_rstn_reset_n,                          --                      csr_rstn.reset_n
			hip_rstn_reset_n                          => CONNECTED_TO_hip_rstn_reset_n                           --                      hip_rstn.reset_n
		);

