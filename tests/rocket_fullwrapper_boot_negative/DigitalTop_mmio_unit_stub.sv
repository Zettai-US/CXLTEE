// UNIT_ONLY: pin-compatible idle CPU stub. No CPU execution proof.
module DigitalTop(	
  input          auto_chipyard_prcictrl_domain_reset_setter_clock_in_member_allClocks_uncore_clock,	
  input          auto_chipyard_prcictrl_domain_reset_setter_clock_in_member_allClocks_uncore_reset,	
  output         auto_mbus_fixedClockNode_anon_out_clock,	
  output         auto_cbus_fixedClockNode_anon_out_clock,	
  output         auto_cbus_fixedClockNode_anon_out_reset,	
  output         auto_sbus_fixedClockNode_anon_out_clock,	
  input          resetctrl_hartIsInReset_0,	
  input          debug_clock,	
  input          debug_reset,	
  input          debug_systemjtag_jtag_TCK,	
  input          debug_systemjtag_jtag_TMS,	
  input          debug_systemjtag_jtag_TDI,	
  output         debug_systemjtag_jtag_TDO_data,	
  input          debug_systemjtag_reset,	
  output         debug_dmactive,	
  input          debug_dmactiveAck,	
  input          mem_axi4_0_aw_ready,	
  output         mem_axi4_0_aw_valid,	
  output [11:0]  mem_axi4_0_aw_bits_id,	
  output [34:0]  mem_axi4_0_aw_bits_addr,	
  output [7:0]   mem_axi4_0_aw_bits_len,	
  output [2:0]   mem_axi4_0_aw_bits_size,	
  output [1:0]   mem_axi4_0_aw_bits_burst,	
  output         mem_axi4_0_aw_bits_lock,	
  output [3:0]   mem_axi4_0_aw_bits_cache,	
  output [2:0]   mem_axi4_0_aw_bits_prot,	
  output [3:0]   mem_axi4_0_aw_bits_qos,	
  input          mem_axi4_0_w_ready,	
  output         mem_axi4_0_w_valid,	
  output [511:0] mem_axi4_0_w_bits_data,	
  output [63:0]  mem_axi4_0_w_bits_strb,	
  output         mem_axi4_0_w_bits_last,	
  output         mem_axi4_0_b_ready,	
  input          mem_axi4_0_b_valid,	
  input  [11:0]  mem_axi4_0_b_bits_id,	
  input  [1:0]   mem_axi4_0_b_bits_resp,	
  input          mem_axi4_0_ar_ready,	
  output         mem_axi4_0_ar_valid,	
  output [11:0]  mem_axi4_0_ar_bits_id,	
  output [34:0]  mem_axi4_0_ar_bits_addr,	
  output [7:0]   mem_axi4_0_ar_bits_len,	
  output [2:0]   mem_axi4_0_ar_bits_size,	
  output [1:0]   mem_axi4_0_ar_bits_burst,	
  output         mem_axi4_0_ar_bits_lock,	
  output [3:0]   mem_axi4_0_ar_bits_cache,	
  output [2:0]   mem_axi4_0_ar_bits_prot,	
  output [3:0]   mem_axi4_0_ar_bits_qos,	
  output         mem_axi4_0_r_ready,	
  input          mem_axi4_0_r_valid,	
  input  [11:0]  mem_axi4_0_r_bits_id,	
  input  [511:0] mem_axi4_0_r_bits_data,	
  input  [1:0]   mem_axi4_0_r_bits_resp,	
  input          mem_axi4_0_r_bits_last,	
  input          mmio_axi4_0_aw_ready,	
  output         mmio_axi4_0_aw_valid,	
  output [3:0]   mmio_axi4_0_aw_bits_id,	
  output [34:0]  mmio_axi4_0_aw_bits_addr,	
  output [7:0]   mmio_axi4_0_aw_bits_len,	
  output [2:0]   mmio_axi4_0_aw_bits_size,	
  output [1:0]   mmio_axi4_0_aw_bits_burst,	
  output         mmio_axi4_0_aw_bits_lock,	
  output [3:0]   mmio_axi4_0_aw_bits_cache,	
  output [2:0]   mmio_axi4_0_aw_bits_prot,	
  output [3:0]   mmio_axi4_0_aw_bits_qos,	
  input          mmio_axi4_0_w_ready,	
  output         mmio_axi4_0_w_valid,	
  output [63:0]  mmio_axi4_0_w_bits_data,	
  output [7:0]   mmio_axi4_0_w_bits_strb,	
  output         mmio_axi4_0_w_bits_last,	
  output         mmio_axi4_0_b_ready,	
  input          mmio_axi4_0_b_valid,	
  input  [3:0]   mmio_axi4_0_b_bits_id,	
  input  [1:0]   mmio_axi4_0_b_bits_resp,	
  input          mmio_axi4_0_ar_ready,	
  output         mmio_axi4_0_ar_valid,	
  output [3:0]   mmio_axi4_0_ar_bits_id,	
  output [34:0]  mmio_axi4_0_ar_bits_addr,	
  output [7:0]   mmio_axi4_0_ar_bits_len,	
  output [2:0]   mmio_axi4_0_ar_bits_size,	
  output [1:0]   mmio_axi4_0_ar_bits_burst,	
  output         mmio_axi4_0_ar_bits_lock,	
  output [3:0]   mmio_axi4_0_ar_bits_cache,	
  output [2:0]   mmio_axi4_0_ar_bits_prot,	
  output [3:0]   mmio_axi4_0_ar_bits_qos,	
  output         mmio_axi4_0_r_ready,	
  input          mmio_axi4_0_r_valid,	
  input  [3:0]   mmio_axi4_0_r_bits_id,	
  input  [63:0]  mmio_axi4_0_r_bits_data,	
  input  [1:0]   mmio_axi4_0_r_bits_resp,	
  input          mmio_axi4_0_r_bits_last,	
  input          custom_boot,	
  output         serial_tl_0_in_ready,	
  input          serial_tl_0_in_valid,	
  input  [31:0]  serial_tl_0_in_bits_phit,	
  input          serial_tl_0_out_ready,	
  output         serial_tl_0_out_valid,	
  output [31:0]  serial_tl_0_out_bits_phit,	
  input          serial_tl_0_clock_in,	
  output         uart_0_txd,	
  input          uart_0_rxd,	
  output         clock_tap	
);
assign auto_mbus_fixedClockNode_anon_out_clock = '0;
assign auto_cbus_fixedClockNode_anon_out_clock = '0;
assign auto_cbus_fixedClockNode_anon_out_reset = '0;
assign auto_sbus_fixedClockNode_anon_out_clock = '0;
assign debug_systemjtag_jtag_TDO_data = '0;
assign debug_dmactive = '0;
assign mem_axi4_0_aw_valid = '0;
assign mem_axi4_0_aw_bits_id = '0;
assign mem_axi4_0_aw_bits_addr = '0;
assign mem_axi4_0_aw_bits_len = '0;
assign mem_axi4_0_aw_bits_size = '0;
assign mem_axi4_0_aw_bits_burst = '0;
assign mem_axi4_0_aw_bits_lock = '0;
assign mem_axi4_0_aw_bits_cache = '0;
assign mem_axi4_0_aw_bits_prot = '0;
assign mem_axi4_0_aw_bits_qos = '0;
assign mem_axi4_0_w_valid = '0;
assign mem_axi4_0_w_bits_data = '0;
assign mem_axi4_0_w_bits_strb = '0;
assign mem_axi4_0_w_bits_last = '0;
assign mem_axi4_0_b_ready = '0;
assign mem_axi4_0_ar_valid = '0;
assign mem_axi4_0_ar_bits_id = '0;
assign mem_axi4_0_ar_bits_addr = '0;
assign mem_axi4_0_ar_bits_len = '0;
assign mem_axi4_0_ar_bits_size = '0;
assign mem_axi4_0_ar_bits_burst = '0;
assign mem_axi4_0_ar_bits_lock = '0;
assign mem_axi4_0_ar_bits_cache = '0;
assign mem_axi4_0_ar_bits_prot = '0;
assign mem_axi4_0_ar_bits_qos = '0;
assign mem_axi4_0_r_ready = '0;
assign mmio_axi4_0_aw_valid = '0;
assign mmio_axi4_0_aw_bits_id = '0;
assign mmio_axi4_0_aw_bits_addr = '0;
assign mmio_axi4_0_aw_bits_len = '0;
assign mmio_axi4_0_aw_bits_size = '0;
assign mmio_axi4_0_aw_bits_burst = '0;
assign mmio_axi4_0_aw_bits_lock = '0;
assign mmio_axi4_0_aw_bits_cache = '0;
assign mmio_axi4_0_aw_bits_prot = '0;
assign mmio_axi4_0_aw_bits_qos = '0;
assign mmio_axi4_0_w_valid = '0;
assign mmio_axi4_0_w_bits_data = '0;
assign mmio_axi4_0_w_bits_strb = '0;
assign mmio_axi4_0_w_bits_last = '0;
assign mmio_axi4_0_b_ready = '0;
assign mmio_axi4_0_ar_valid = '0;
assign mmio_axi4_0_ar_bits_id = '0;
assign mmio_axi4_0_ar_bits_addr = '0;
assign mmio_axi4_0_ar_bits_len = '0;
assign mmio_axi4_0_ar_bits_size = '0;
assign mmio_axi4_0_ar_bits_burst = '0;
assign mmio_axi4_0_ar_bits_lock = '0;
assign mmio_axi4_0_ar_bits_cache = '0;
assign mmio_axi4_0_ar_bits_prot = '0;
assign mmio_axi4_0_ar_bits_qos = '0;
assign mmio_axi4_0_r_ready = '0;
assign serial_tl_0_in_ready = '0;
assign serial_tl_0_out_valid = '0;
assign serial_tl_0_out_bits_phit = '0;
assign uart_0_txd = '0;
assign clock_tap = '0;
endmodule
