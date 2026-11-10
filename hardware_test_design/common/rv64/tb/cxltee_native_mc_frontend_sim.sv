// Write-only simulation shell: unmodified board MC request RTL.
// Read inputs tied inactive; no memory, response or read/write arbitration model.
module cxltee_native_mc_frontend_sim(
 input logic clk,rst_n,mem_ready,
 input logic [7:0] awid,input logic [51:0] awaddr,input logic [9:0] awlen,
 input logic [2:0] awsize,input logic [1:0] awburst,input logic awvalid,output logic awready,
 input logic [511:0] wdata,input logic [63:0] wstrb,input logic wlast,wvalid,output logic wready,
 output ddr_mc_top_common_pkg::t_reqfifo_data req
);
 mc_single_chan_ip2hdm_axi_req_chans mc(
 .ipclk(clk),.ipresetn(rst_n),.i_mem_cntrl_ready_post_ram_init_ipclk(mem_ready),
 .i_cdc_reqfifo_full_ipclk(1'b0),.i_cdc_reqfifo_empty_ipclk(1'b1),.i_cdc_reqfifo_fill_level_ipclk(6'b0),
 .o_ip2reqfifo_new_req_ipclk(req),.ip2hdm_aximm_awvalid(awvalid),.ip2hdm_aximm_awid(awid),
 .ip2hdm_aximm_awaddr(awaddr),.ip2hdm_aximm_awlen(awlen),.ip2hdm_aximm_awregion(4'b0),
 .ip2hdm_aximm_awuser(1'b0),.ip2hdm_aximm_awsize(awsize),.ip2hdm_aximm_awburst(awburst),
 .ip2hdm_aximm_awprot(3'b0),.ip2hdm_aximm_awqos(4'b0),.ip2hdm_aximm_awcache(4'b0),.ip2hdm_aximm_awlock(2'b0),
 .hdm2ip_aximm_awready(awready),.ip2hdm_aximm_wvalid(wvalid),.ip2hdm_aximm_wdata(wdata),
 .ip2hdm_aximm_wstrb(wstrb),.ip2hdm_aximm_wlast(wlast),.ip2hdm_aximm_wuser(1'b0),.hdm2ip_aximm_wready(wready),
 .ip2hdm_aximm_arvalid(1'b0),.ip2hdm_aximm_arid(8'b0),.ip2hdm_aximm_araddr(52'b0),.ip2hdm_aximm_arlen(10'b0),
 .ip2hdm_aximm_arregion(4'b0),.ip2hdm_aximm_aruser(1'b0),.ip2hdm_aximm_arsize(3'b0),.ip2hdm_aximm_arburst(2'b0),
 .ip2hdm_aximm_arprot(3'b0),.ip2hdm_aximm_arqos(4'b0),.ip2hdm_aximm_arcache(4'b0),.ip2hdm_aximm_arlock(2'b0),.hdm2ip_aximm_arready());
endmodule
