// DIRECT_SIM_FIXTURE_BOOT; no rv64_cxl_top, Stage0/1 or secure boot.
module cxltee_rocket_native_sim_top(
 input logic cfg_clk,cfg_rst_n,hdm_clk,hdm_rst_n,external_revoke,admission_enable,
 input logic [7:0] s_awid [0:1],
 input logic [51:0] s_awaddr [0:1],
 input logic [9:0] s_awlen [0:1],
 input logic [2:0] s_awsize [0:1],
 input logic [1:0] s_awburst [0:1],
 input logic s_awvalid [0:1],
 output logic s_awready [0:1],
 input logic [511:0] s_wdata [0:1],
 input logic [63:0] s_wstrb [0:1],
 input logic s_wlast [0:1],
 input logic s_wvalid [0:1],
 output logic s_wready [0:1],
 output logic [7:0] s_bid [0:1],
 output logic [1:0] s_bresp [0:1],
 output logic s_bvalid [0:1],
 input logic s_bready [0:1],
 input logic [7:0] s_arid [0:1],
 input logic [51:0] s_araddr [0:1],
 input logic [9:0] s_arlen [0:1],
 input logic [2:0] s_arsize [0:1],
 input logic [1:0] s_arburst [0:1],
 input logic s_arvalid [0:1],
 output logic s_arready [0:1],
 output logic [7:0] s_rid [0:1],
 output logic [511:0] s_rdata [0:1],
 output logic [1:0] s_rresp [0:1],
 output logic s_rlast [0:1],
 output logic s_rvalid [0:1],
 input logic s_rready [0:1],
 input logic [3:0] host_source [0:1],
 input logic policy_cfg_write,policy_cfg_lock,
 input logic [63:0] policy_base,policy_limit,
 input logic [15:0] policy_source_mask,
 output logic policy_locked,policy_error,
 input logic mem_ready [0:1],
 input logic m_bvalid [0:1],
 input logic [7:0] m_bid [0:1],
 input logic [1:0] m_bresp [0:1],
 output logic m_bready [0:1],
 input logic m_rvalid [0:1],
 input logic [7:0] m_rid [0:1],
 input logic [511:0] m_rdata [0:1],
 input logic [1:0] m_rresp [0:1],
 input logic m_rlast [0:1],
 output logic m_rready [0:1],
 output logic mc_capture_write [0:1],
 output logic mc_capture_read [0:1],
 output logic mc_capture_partial [0:1],
 output logic [45:0] mc_capture_address [0:1],
 output logic [511:0] mc_capture_data [0:1],
 output logic [63:0] mc_capture_strb [0:1],
 output logic [8:0] mc_capture_wr_id [0:1],
 output logic [8:0] mc_capture_rd_id [0:1],
 output logic admitted_read [0:1],
 output logic native_write_accept,
 output logic mc_offer_collision [0:1],mc_offer_stalled [0:1],
 output logic authority_valid,publication_valid,busy,cleanup_done,quarantined,k1_authenticated,router_protocol_error,
 output logic [63:0] publication_reservation_id,
 output logic [7:0] error_status,
 input logic [1:0] sim_scenario,
 output logic [31:0] sim_progress,sim_status,sim_result_low,sim_result_high,sim_fetches,sim_cfg_writes,sim_installs,sim_reserves,sim_acks,sim_revokes,sim_mmio_errors
);
    logic [11:0] mem_aw_id;
    logic [34:0] mem_aw_addr;
    logic [7:0] mem_aw_len;
    logic [2:0] mem_aw_size;
    logic [1:0] mem_aw_burst;
    logic mem_aw_valid, mem_aw_ready;
    logic [511:0] mem_w_data;
    logic [63:0] mem_w_strb;
    logic mem_w_valid, mem_w_ready, mem_w_last;
    logic mem_b_valid, mem_b_ready;
    logic [11:0] mem_b_id;
    logic [1:0] mem_b_resp;
    logic [11:0] mem_ar_id;
    logic [34:0] mem_ar_addr;
    logic [7:0] mem_ar_len;
    logic [2:0] mem_ar_size;
    logic [1:0] mem_ar_burst;
    logic mem_ar_valid, mem_ar_ready;
    logic mem_r_valid, mem_r_ready;
    logic [11:0] mem_r_id;
    logic [511:0] mem_r_data;
    logic [1:0] mem_r_resp;
    logic mem_r_last;

    logic [3:0] mmio_aw_id, mmio_ar_id;
    logic [34:0] mmio_aw_addr, mmio_ar_addr;
    logic [7:0] mmio_aw_len, mmio_ar_len;
    logic [2:0] mmio_aw_size, mmio_ar_size;
    logic [1:0] mmio_aw_burst, mmio_ar_burst;
    logic [3:0] mmio_aw_cache, mmio_ar_cache, mmio_aw_qos, mmio_ar_qos;
    logic [2:0] mmio_aw_prot, mmio_ar_prot;
    logic mmio_aw_lock, mmio_ar_lock;
    logic mmio_aw_valid, mmio_aw_ready, mmio_w_valid, mmio_w_ready;
    logic [63:0] mmio_w_data;
    logic [7:0] mmio_w_strb;
    logic mmio_w_last, mmio_b_valid, mmio_b_ready;
    logic [3:0] mmio_b_id;
    logic [1:0] mmio_b_resp;
    logic mmio_ar_valid, mmio_ar_ready, mmio_r_valid, mmio_r_ready;
    logic [3:0] mmio_r_id;
    logic [63:0] mmio_r_data;
    logic [1:0] mmio_r_resp;
    logic mmio_r_last;


logic clock,reset;logic[2:0] mem_ar_prot;
assign clock=cfg_clk;assign reset=!cfg_rst_n;
logic cfg_write,cfg_read,cfg_ready;logic[11:0]cfg_address;logic[31:0]cfg_writedata,cfg_readdata;logic[3:0]cfg_byteenable;
logic[511:0] private_memory[0:4095];
logic write_pending;logic[34:0] pending_write_addr;logic[11:0] pending_write_id;
function automatic logic private_address(input logic[34:0] a);return a>=35'h80000000&&a<35'h80040000;endfunction
function automatic integer line_index(input logic[34:0] a);return integer'((a-35'h80000000)>>6);endfunction
string image_path;
initial begin
 for(int i=0;i<4096;i++)private_memory[i]='0;
 if(!$value$plusargs("fixture_image=%s",image_path))$fatal(1,"fixture_image required");
 $readmemh(image_path,private_memory);
end
assign mem_aw_ready=!write_pending&&!mem_b_valid;
assign mem_w_ready=write_pending;
assign mem_ar_ready=!mem_r_valid;
always_ff @(posedge clock or posedge reset)begin
 if(reset)begin
 write_pending<=0;pending_write_addr<=0;pending_write_id<=0;
 mem_b_valid<=0;mem_b_id<=0;mem_b_resp<=0;mem_r_valid<=0;mem_r_id<=0;mem_r_data<=0;mem_r_resp<=0;mem_r_last<=1;sim_fetches<=0;
 end else begin
 if(mem_b_valid&&mem_b_ready)mem_b_valid<=0;
 if(mem_r_valid&&mem_r_ready)mem_r_valid<=0;
 if(mem_aw_valid&&mem_aw_ready)begin
  if(!private_address(mem_aw_addr)||mem_aw_size!=6||mem_aw_len!=0)$fatal(1,"private AW boundary/shape");
  write_pending<=1;pending_write_addr<=mem_aw_addr;pending_write_id<=mem_aw_id;
 end
 if(mem_w_valid&&mem_w_ready)begin
  if(!mem_w_last)$fatal(1,"private WLAST");
  for(int i=0;i<64;i++)if(mem_w_strb[i])private_memory[line_index(pending_write_addr)][i*8+:8]<=mem_w_data[i*8+:8];
  mem_b_valid<=1;mem_b_id<=pending_write_id;mem_b_resp<=0;write_pending<=0;
 end
 if(mem_ar_valid&&mem_ar_ready)begin
  if(!private_address(mem_ar_addr)||mem_ar_size!=6||mem_ar_len!=0)$fatal(1,"private AR boundary/shape");
  mem_r_valid<=1;mem_r_id<=mem_ar_id;mem_r_last<=1;mem_r_data<=private_memory[line_index(mem_ar_addr)];mem_r_resp<=0;// The generated memory fabric collapses PROT. This line contains startup instructions only.
  if(mem_ar_addr>=35'h80000000&&mem_ar_addr<35'h80000040)sim_fetches<=sim_fetches+1;
 end
 end
end
// Separate SIM mailbox. It has no cfg connection, credentials or status override.
logic fallback_pending,fallback_bvalid,fallback_rvalid,fallback_ok;
logic[34:0] fallback_address;logic[3:0] fallback_id,fallback_rid;logic[63:0]fallback_rdata;logic[1:0]fallback_bresp,fallback_rresp;
wire native_aw=mmio_aw_addr>=35'h47fff0800&&mmio_aw_addr<35'h47fff0a00;
wire native_ar=mmio_ar_addr>=35'h47fff0800&&mmio_ar_addr<35'h47fff0a00;
logic n_awready,n_wready,n_bvalid,n_arready,n_rvalid,n_rlast;logic[3:0]n_bid,n_rid;logic[1:0]n_bresp,n_rresp;logic[63:0]n_rdata;
assign mmio_aw_ready=native_aw?n_awready:(!fallback_pending&&!fallback_bvalid&&!n_bvalid);
assign mmio_w_ready=n_wready||fallback_pending;
assign mmio_b_valid=n_bvalid||fallback_bvalid;
assign mmio_b_id=n_bvalid?n_bid:fallback_id;assign mmio_b_resp=n_bvalid?n_bresp:fallback_bresp;
assign mmio_ar_ready=native_ar?n_arready:(!fallback_rvalid&&!n_rvalid);
assign mmio_r_valid=n_rvalid||fallback_rvalid;assign mmio_r_id=n_rvalid?n_rid:fallback_rid;
assign mmio_r_data=n_rvalid?n_rdata:fallback_rdata;assign mmio_r_resp=n_rvalid?n_rresp:fallback_rresp;assign mmio_r_last=n_rvalid?n_rlast:1'b1;
`ifdef ROCKET_NATIVE_DISCONNECTED
localparam bit CONNECTED=0;
`else
localparam bit CONNECTED=1;
`endif
cxltee_native_mmio_axi #(.ENABLE(CONNECTED)) native_mmio(
.clk(clock),.rst_n(cfg_rst_n),.admission_enable(admission_enable),.accept_enable(1'b1),
.awvalid(mmio_aw_valid&&native_aw),.awready(n_awready),.awaddr(mmio_aw_addr),.awid(mmio_aw_id),.awlen(mmio_aw_len),.awsize(mmio_aw_size),.awburst(mmio_aw_burst),
.wvalid(mmio_w_valid&&!fallback_pending),.wready(n_wready),.wdata(mmio_w_data),.wstrb(mmio_w_strb),.wlast(mmio_w_last),
.bvalid(n_bvalid),.bready(mmio_b_ready),.bid(n_bid),.bresp(n_bresp),
.arvalid(mmio_ar_valid&&native_ar),.arready(n_arready),.araddr(mmio_ar_addr),.arid(mmio_ar_id),.arlen(mmio_ar_len),.arsize(mmio_ar_size),.arburst(mmio_ar_burst),
.rvalid(n_rvalid),.rready(mmio_r_ready),.rid(n_rid),.rdata(n_rdata),.rresp(n_rresp),.rlast(n_rlast),
.claim_aw(),.claim_ar(),.busy(),.cfg_write(cfg_write),.cfg_read(cfg_read),.cfg_address(cfg_address),.cfg_writedata(cfg_writedata),.cfg_byteenable(cfg_byteenable),.cfg_ready(cfg_ready),.cfg_readdata(cfg_readdata));
always_ff @(posedge clock or posedge reset)begin
 if(reset)begin
 fallback_pending<=0;fallback_bvalid<=0;fallback_rvalid<=0;fallback_address<=0;fallback_id<=0;fallback_rid<=0;fallback_rdata<=0;fallback_bresp<=0;fallback_rresp<=0;fallback_ok<=0;
 sim_progress<=0;sim_status<=0;sim_result_low<=0;sim_result_high<=0;sim_cfg_writes<=0;sim_installs<=0;sim_reserves<=0;sim_acks<=0;sim_revokes<=0;sim_mmio_errors<=0;
 end else begin
 if(fallback_bvalid&&mmio_b_ready)fallback_bvalid<=0;
 if(fallback_rvalid&&mmio_r_ready)fallback_rvalid<=0;
 if(mmio_b_valid&&mmio_b_ready&&mmio_b_resp!=0)sim_mmio_errors<=sim_mmio_errors+1;
 if(mmio_r_valid&&mmio_r_ready&&mmio_r_resp!=0)sim_mmio_errors<=sim_mmio_errors+1;
 if(cfg_write&&cfg_ready)begin
  sim_cfg_writes<=sim_cfg_writes+1;
  if(cfg_address==0)case(cfg_writedata)
   4:sim_installs<=sim_installs+1;1:sim_reserves<=sim_reserves+1;8:sim_acks<=sim_acks+1;2:sim_revokes<=sim_revokes+1;
  endcase
 end
 if(mmio_aw_valid&&mmio_aw_ready&&!native_aw)begin
  fallback_pending<=1;fallback_address<=mmio_aw_addr;fallback_id<=mmio_aw_id;
  fallback_ok<=mmio_aw_addr>=35'h47ffc1000&&mmio_aw_addr<35'h47ffc1020&&mmio_aw_addr[1:0]==0&&mmio_aw_len==0&&mmio_aw_size==2&&mmio_aw_burst==1;
 end
 if(mmio_w_valid&&fallback_pending)begin
  fallback_pending<=0;fallback_bvalid<=1;fallback_bresp<=fallback_ok?0:2;
  if(fallback_ok&&mmio_w_last&&mmio_w_strb==(fallback_address[2]?8'hf0:8'h0f))begin
   case(fallback_address[4:2])
   0:sim_progress<=fallback_address[2]?mmio_w_data[63:32]:mmio_w_data[31:0];
   1:sim_status<=mmio_w_data[63:32];
   2:sim_result_low<=mmio_w_data[31:0];
   4:sim_result_high<=mmio_w_data[31:0];
   default:;
   endcase
  end else fallback_bresp<=2;
 end
 if(mmio_ar_valid&&mmio_ar_ready&&!native_ar)begin
  fallback_rvalid<=1;fallback_rid<=mmio_ar_id;
  fallback_rresp<=mmio_ar_addr==35'h47ffc100c&&mmio_ar_len==0&&mmio_ar_size==2?0:2;
  fallback_rdata<=mmio_ar_addr==35'h47ffc100c ? {30'b0,sim_scenario,32'b0}:64'b0;
 end
 end
end
    DigitalTop dut (
        .auto_chipyard_prcictrl_domain_reset_setter_clock_in_member_allClocks_uncore_clock(clock),
        .auto_chipyard_prcictrl_domain_reset_setter_clock_in_member_allClocks_uncore_reset(reset),
        .resetctrl_hartIsInReset_0(1'b0),
        .debug_clock(clock), .debug_reset(reset),
        .debug_systemjtag_jtag_TCK(1'b0), .debug_systemjtag_jtag_TMS(1'b0),
        .debug_systemjtag_jtag_TDI(1'b0), .debug_systemjtag_reset(reset),
        .debug_dmactiveAck(1'b0),
        .mem_axi4_0_aw_ready(mem_aw_ready), .mem_axi4_0_aw_valid(mem_aw_valid),
        .mem_axi4_0_aw_bits_id(mem_aw_id), .mem_axi4_0_aw_bits_addr(mem_aw_addr),
        .mem_axi4_0_aw_bits_len(mem_aw_len), .mem_axi4_0_aw_bits_size(mem_aw_size),
        .mem_axi4_0_aw_bits_burst(mem_aw_burst), .mem_axi4_0_aw_bits_lock(),
        .mem_axi4_0_aw_bits_cache(), .mem_axi4_0_aw_bits_prot(),
        .mem_axi4_0_aw_bits_qos(), .mem_axi4_0_w_ready(mem_w_ready),
        .mem_axi4_0_w_valid(mem_w_valid), .mem_axi4_0_w_bits_data(mem_w_data),
        .mem_axi4_0_w_bits_strb(mem_w_strb), .mem_axi4_0_w_bits_last(mem_w_last),
        .mem_axi4_0_b_ready(mem_b_ready), .mem_axi4_0_b_valid(mem_b_valid),
        .mem_axi4_0_b_bits_id(mem_b_id), .mem_axi4_0_b_bits_resp(mem_b_resp),
        .mem_axi4_0_ar_ready(mem_ar_ready), .mem_axi4_0_ar_valid(mem_ar_valid),
        .mem_axi4_0_ar_bits_id(mem_ar_id), .mem_axi4_0_ar_bits_addr(mem_ar_addr),
        .mem_axi4_0_ar_bits_len(mem_ar_len), .mem_axi4_0_ar_bits_size(mem_ar_size),
        .mem_axi4_0_ar_bits_burst(mem_ar_burst), .mem_axi4_0_ar_bits_lock(),
        .mem_axi4_0_ar_bits_cache(), .mem_axi4_0_ar_bits_prot(mem_ar_prot),
        .mem_axi4_0_ar_bits_qos(), .mem_axi4_0_r_ready(mem_r_ready),
        .mem_axi4_0_r_valid(mem_r_valid), .mem_axi4_0_r_bits_id(mem_r_id),
        .mem_axi4_0_r_bits_data(mem_r_data), .mem_axi4_0_r_bits_resp(mem_r_resp),
        .mem_axi4_0_r_bits_last(mem_r_last),
        .mmio_axi4_0_aw_ready(mmio_aw_ready), .mmio_axi4_0_aw_valid(mmio_aw_valid),
        .mmio_axi4_0_aw_bits_id(mmio_aw_id), .mmio_axi4_0_aw_bits_addr(mmio_aw_addr),
        .mmio_axi4_0_aw_bits_len(mmio_aw_len), .mmio_axi4_0_aw_bits_size(mmio_aw_size),
        .mmio_axi4_0_aw_bits_burst(mmio_aw_burst), .mmio_axi4_0_aw_bits_lock(mmio_aw_lock),
        .mmio_axi4_0_aw_bits_cache(mmio_aw_cache), .mmio_axi4_0_aw_bits_prot(mmio_aw_prot),
        .mmio_axi4_0_aw_bits_qos(mmio_aw_qos), .mmio_axi4_0_w_ready(mmio_w_ready),
        .mmio_axi4_0_w_valid(mmio_w_valid), .mmio_axi4_0_w_bits_data(mmio_w_data),
        .mmio_axi4_0_w_bits_strb(mmio_w_strb), .mmio_axi4_0_w_bits_last(mmio_w_last),
        .mmio_axi4_0_b_ready(mmio_b_ready), .mmio_axi4_0_b_valid(mmio_b_valid),
        .mmio_axi4_0_b_bits_id(mmio_b_id), .mmio_axi4_0_b_bits_resp(mmio_b_resp),
        .mmio_axi4_0_ar_ready(mmio_ar_ready), .mmio_axi4_0_ar_valid(mmio_ar_valid),
        .mmio_axi4_0_ar_bits_id(mmio_ar_id), .mmio_axi4_0_ar_bits_addr(mmio_ar_addr),
        .mmio_axi4_0_ar_bits_len(mmio_ar_len), .mmio_axi4_0_ar_bits_size(mmio_ar_size),
        .mmio_axi4_0_ar_bits_burst(mmio_ar_burst), .mmio_axi4_0_ar_bits_lock(mmio_ar_lock),
        .mmio_axi4_0_ar_bits_cache(mmio_ar_cache), .mmio_axi4_0_ar_bits_prot(mmio_ar_prot),
        .mmio_axi4_0_ar_bits_qos(mmio_ar_qos), .mmio_axi4_0_r_ready(mmio_r_ready),
        .mmio_axi4_0_r_valid(mmio_r_valid), .mmio_axi4_0_r_bits_id(mmio_r_id),
        .mmio_axi4_0_r_bits_data(mmio_r_data), .mmio_axi4_0_r_bits_resp(mmio_r_resp),
        .mmio_axi4_0_r_bits_last(mmio_r_last), .custom_boot(1'b1),
        .serial_tl_0_in_valid(1'b0), .serial_tl_0_in_bits_phit('0),
        .serial_tl_0_out_ready(1'b1), .serial_tl_0_clock_in(clock),
        .uart_0_rxd(1'b1)
    );

cxltee_native_two_channel_board_sim_top board(
.cfg_clk(cfg_clk),
.cfg_rst_n(cfg_rst_n),
.hdm_clk(hdm_clk),
.hdm_rst_n(hdm_rst_n),
.external_revoke(external_revoke),
.admission_enable(admission_enable),
.cfg_write(cfg_write),
.cfg_read(cfg_read),
.cfg_address(cfg_address),
.cfg_writedata(cfg_writedata),
.cfg_byteenable(cfg_byteenable),
.cfg_ready(cfg_ready),
.cfg_readdata(cfg_readdata),
.s_awid(s_awid),
.s_awaddr(s_awaddr),
.s_awlen(s_awlen),
.s_awsize(s_awsize),
.s_awburst(s_awburst),
.s_awvalid(s_awvalid),
.s_awready(s_awready),
.s_wdata(s_wdata),
.s_wstrb(s_wstrb),
.s_wlast(s_wlast),
.s_wvalid(s_wvalid),
.s_wready(s_wready),
.s_bid(s_bid),
.s_bresp(s_bresp),
.s_bvalid(s_bvalid),
.s_bready(s_bready),
.s_arid(s_arid),
.s_araddr(s_araddr),
.s_arlen(s_arlen),
.s_arsize(s_arsize),
.s_arburst(s_arburst),
.s_arvalid(s_arvalid),
.s_arready(s_arready),
.s_rid(s_rid),
.s_rdata(s_rdata),
.s_rresp(s_rresp),
.s_rlast(s_rlast),
.s_rvalid(s_rvalid),
.s_rready(s_rready),
.host_source(host_source),
.policy_cfg_write(policy_cfg_write),
.policy_cfg_lock(policy_cfg_lock),
.policy_base(policy_base),
.policy_limit(policy_limit),
.policy_source_mask(policy_source_mask),
.policy_locked(policy_locked),
.policy_error(policy_error),
.mem_ready(mem_ready),
.m_bvalid(m_bvalid),
.m_bid(m_bid),
.m_bresp(m_bresp),
.m_bready(m_bready),
.m_rvalid(m_rvalid),
.m_rid(m_rid),
.m_rdata(m_rdata),
.m_rresp(m_rresp),
.m_rlast(m_rlast),
.m_rready(m_rready),
.mc_capture_write(mc_capture_write),
.mc_capture_read(mc_capture_read),
.mc_capture_partial(mc_capture_partial),
.mc_capture_address(mc_capture_address),
.mc_capture_data(mc_capture_data),
.mc_capture_strb(mc_capture_strb),
.mc_capture_wr_id(mc_capture_wr_id),
.mc_capture_rd_id(mc_capture_rd_id),
.admitted_read(admitted_read),
.native_write_accept(native_write_accept),
.mc_offer_collision(mc_offer_collision),
.mc_offer_stalled(mc_offer_stalled),
.authority_valid(authority_valid),
.publication_valid(publication_valid),
.busy(busy),
.cleanup_done(cleanup_done),
.quarantined(quarantined),
.k1_authenticated(k1_authenticated),
.router_protocol_error(router_protocol_error),
.publication_reservation_id(publication_reservation_id),
.error_status(error_status)
);
endmodule
