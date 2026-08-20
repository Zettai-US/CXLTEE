	component sdm_mailbox_hw_mailbox is
		port (
			in_clk_clk         : in  std_logic                     := 'X';             -- clk
			in_reset_reset     : in  std_logic                     := 'X';             -- reset
			axi_in_clk_clk     : in  std_logic                     := 'X';             -- clk
			axi_in_reset_reset : in  std_logic                     := 'X';             -- reset
			avmm_address       : in  std_logic_vector(3 downto 0)  := (others => 'X'); -- address
			avmm_write         : in  std_logic                     := 'X';             -- write
			avmm_writedata     : in  std_logic_vector(31 downto 0) := (others => 'X'); -- writedata
			avmm_read          : in  std_logic                     := 'X';             -- read
			avmm_readdata      : out std_logic_vector(31 downto 0);                    -- readdata
			avmm_readdatavalid : out std_logic;                                        -- readdatavalid
			avmm_waitrequest   : out std_logic;                                        -- waitrequest
			irq_irq            : out std_logic;                                        -- irq
			axi_target_awid    : out std_logic_vector(3 downto 0);                     -- awid
			axi_target_awaddr  : out std_logic_vector(31 downto 0);                    -- awaddr
			axi_target_awlen   : out std_logic_vector(7 downto 0);                     -- awlen
			axi_target_awsize  : out std_logic_vector(2 downto 0);                     -- awsize
			axi_target_awburst : out std_logic_vector(1 downto 0);                     -- awburst
			axi_target_awlock  : out std_logic;                                        -- awlock
			axi_target_awcache : out std_logic_vector(3 downto 0);                     -- awcache
			axi_target_awprot  : out std_logic_vector(2 downto 0);                     -- awprot
			axi_target_awqos   : out std_logic_vector(3 downto 0);                     -- awqos
			axi_target_awvalid : out std_logic;                                        -- awvalid
			axi_target_awuser  : out std_logic_vector(4 downto 0);                     -- awuser
			axi_target_awready : in  std_logic                     := 'X';             -- awready
			axi_target_wdata   : out std_logic_vector(63 downto 0);                    -- wdata
			axi_target_wlast   : out std_logic;                                        -- wlast
			axi_target_wready  : in  std_logic                     := 'X';             -- wready
			axi_target_wvalid  : out std_logic;                                        -- wvalid
			axi_target_wstrb   : out std_logic_vector(7 downto 0);                     -- wstrb
			axi_target_bid     : in  std_logic_vector(3 downto 0)  := (others => 'X'); -- bid
			axi_target_bresp   : in  std_logic_vector(1 downto 0)  := (others => 'X'); -- bresp
			axi_target_bvalid  : in  std_logic                     := 'X';             -- bvalid
			axi_target_bready  : out std_logic;                                        -- bready
			axi_target_rdata   : in  std_logic_vector(63 downto 0) := (others => 'X'); -- rdata
			axi_target_rresp   : in  std_logic_vector(1 downto 0)  := (others => 'X'); -- rresp
			axi_target_rlast   : in  std_logic                     := 'X';             -- rlast
			axi_target_rready  : out std_logic;                                        -- rready
			axi_target_rvalid  : in  std_logic                     := 'X';             -- rvalid
			axi_target_arid    : out std_logic_vector(3 downto 0);                     -- arid
			axi_target_araddr  : out std_logic_vector(31 downto 0);                    -- araddr
			axi_target_arlen   : out std_logic_vector(7 downto 0);                     -- arlen
			axi_target_arsize  : out std_logic_vector(2 downto 0);                     -- arsize
			axi_target_arburst : out std_logic_vector(1 downto 0);                     -- arburst
			axi_target_arlock  : out std_logic;                                        -- arlock
			axi_target_arcache : out std_logic_vector(3 downto 0);                     -- arcache
			axi_target_arprot  : out std_logic_vector(2 downto 0);                     -- arprot
			axi_target_arqos   : out std_logic_vector(3 downto 0);                     -- arqos
			axi_target_arvalid : out std_logic;                                        -- arvalid
			axi_target_aruser  : out std_logic_vector(4 downto 0);                     -- aruser
			axi_target_arready : in  std_logic                     := 'X';             -- arready
			axi_target_rid     : in  std_logic_vector(3 downto 0)  := (others => 'X')  -- rid
		);
	end component sdm_mailbox_hw_mailbox;

	u0 : component sdm_mailbox_hw_mailbox
		port map (
			in_clk_clk         => CONNECTED_TO_in_clk_clk,         --       in_clk.clk
			in_reset_reset     => CONNECTED_TO_in_reset_reset,     --     in_reset.reset
			axi_in_clk_clk     => CONNECTED_TO_axi_in_clk_clk,     --   axi_in_clk.clk
			axi_in_reset_reset => CONNECTED_TO_axi_in_reset_reset, -- axi_in_reset.reset
			avmm_address       => CONNECTED_TO_avmm_address,       --         avmm.address
			avmm_write         => CONNECTED_TO_avmm_write,         --             .write
			avmm_writedata     => CONNECTED_TO_avmm_writedata,     --             .writedata
			avmm_read          => CONNECTED_TO_avmm_read,          --             .read
			avmm_readdata      => CONNECTED_TO_avmm_readdata,      --             .readdata
			avmm_readdatavalid => CONNECTED_TO_avmm_readdatavalid, --             .readdatavalid
			avmm_waitrequest   => CONNECTED_TO_avmm_waitrequest,   --             .waitrequest
			irq_irq            => CONNECTED_TO_irq_irq,            --          irq.irq
			axi_target_awid    => CONNECTED_TO_axi_target_awid,    --   axi_target.awid
			axi_target_awaddr  => CONNECTED_TO_axi_target_awaddr,  --             .awaddr
			axi_target_awlen   => CONNECTED_TO_axi_target_awlen,   --             .awlen
			axi_target_awsize  => CONNECTED_TO_axi_target_awsize,  --             .awsize
			axi_target_awburst => CONNECTED_TO_axi_target_awburst, --             .awburst
			axi_target_awlock  => CONNECTED_TO_axi_target_awlock,  --             .awlock
			axi_target_awcache => CONNECTED_TO_axi_target_awcache, --             .awcache
			axi_target_awprot  => CONNECTED_TO_axi_target_awprot,  --             .awprot
			axi_target_awqos   => CONNECTED_TO_axi_target_awqos,   --             .awqos
			axi_target_awvalid => CONNECTED_TO_axi_target_awvalid, --             .awvalid
			axi_target_awuser  => CONNECTED_TO_axi_target_awuser,  --             .awuser
			axi_target_awready => CONNECTED_TO_axi_target_awready, --             .awready
			axi_target_wdata   => CONNECTED_TO_axi_target_wdata,   --             .wdata
			axi_target_wlast   => CONNECTED_TO_axi_target_wlast,   --             .wlast
			axi_target_wready  => CONNECTED_TO_axi_target_wready,  --             .wready
			axi_target_wvalid  => CONNECTED_TO_axi_target_wvalid,  --             .wvalid
			axi_target_wstrb   => CONNECTED_TO_axi_target_wstrb,   --             .wstrb
			axi_target_bid     => CONNECTED_TO_axi_target_bid,     --             .bid
			axi_target_bresp   => CONNECTED_TO_axi_target_bresp,   --             .bresp
			axi_target_bvalid  => CONNECTED_TO_axi_target_bvalid,  --             .bvalid
			axi_target_bready  => CONNECTED_TO_axi_target_bready,  --             .bready
			axi_target_rdata   => CONNECTED_TO_axi_target_rdata,   --             .rdata
			axi_target_rresp   => CONNECTED_TO_axi_target_rresp,   --             .rresp
			axi_target_rlast   => CONNECTED_TO_axi_target_rlast,   --             .rlast
			axi_target_rready  => CONNECTED_TO_axi_target_rready,  --             .rready
			axi_target_rvalid  => CONNECTED_TO_axi_target_rvalid,  --             .rvalid
			axi_target_arid    => CONNECTED_TO_axi_target_arid,    --             .arid
			axi_target_araddr  => CONNECTED_TO_axi_target_araddr,  --             .araddr
			axi_target_arlen   => CONNECTED_TO_axi_target_arlen,   --             .arlen
			axi_target_arsize  => CONNECTED_TO_axi_target_arsize,  --             .arsize
			axi_target_arburst => CONNECTED_TO_axi_target_arburst, --             .arburst
			axi_target_arlock  => CONNECTED_TO_axi_target_arlock,  --             .arlock
			axi_target_arcache => CONNECTED_TO_axi_target_arcache, --             .arcache
			axi_target_arprot  => CONNECTED_TO_axi_target_arprot,  --             .arprot
			axi_target_arqos   => CONNECTED_TO_axi_target_arqos,   --             .arqos
			axi_target_arvalid => CONNECTED_TO_axi_target_arvalid, --             .arvalid
			axi_target_aruser  => CONNECTED_TO_axi_target_aruser,  --             .aruser
			axi_target_arready => CONNECTED_TO_axi_target_arready, --             .arready
			axi_target_rid     => CONNECTED_TO_axi_target_rid      --             .rid
		);

