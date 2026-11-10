`timescale 1ns/1ps
// SIM-ONLY protocol stimulus at generated CPU AXI outputs. The production
// wrapper, adapter, ROM, route and obligation counter remain the actual RTL.
// No trust state, memory contents, admission, or CPU instruction is forced.
module tb_fullwrapper_embedded_rom;
 tb_fullwrapper_default_negative base();
 `define D base.dut
 logic arvalid=0, rready=0, target_ready=0;
 logic [34:0] address=0;
 logic [11:0] request_id=0;
 integer source_accepts=0, target_accepts=0, target_beats=0;
 integer target_retires=0, source_retires=0;
 logic [511:0] expected_line;
 logic [63:0] held_word;

 // Reapply when stimulus changes: this Verilator version snapshots a force
 // expression in an initial block instead of tracking its RHS continuously.
 always_comb begin
  force `D.rocket_ar_valid=arvalid;
  force `D.rocket_ar_addr=address;
  force `D.rocket_ar_id=request_id;
  force `D.rocket_r_ready=rready;
  force `D.private_r_ready=target_ready;
 end

 always @(posedge base.clk) if(base.rst_n) begin
  if(`D.wc_arvalid) $fatal(1,"PRIVATE_ROM_ESCAPED_TO_CXL");
  if(`D.rocket_ar_valid && `D.rocket_ar_ready) source_accepts++;
  if(`D.private_ar_valid && `D.private_ar_ready_target) begin
   target_accepts++;
   if(`D.private_ar_ready || !`D.private_ar_is_image ||
      `D.private_ar_len!=7 || `D.private_ar_size!=3)
    $fatal(1,"TARGET_HANDSHAKE_DOMAIN_REQUIRED");
  end
  if(`D.private_r_valid_target && `D.private_r_ready) begin
   target_beats++;
   if(`D.private_r_last_target) target_retires++;
  end
  if(`D.rocket_r_valid && `D.rocket_r_ready) source_retires++;
 end

 task automatic read_line(input logic [34:0] boot_address,
                          input logic [34:0] next_source_address,
                          input logic [11:0] id);
  integer before_source, before_target, before_beats, before_retire;
  begin
   before_source=source_accepts; before_target=target_accepts;
   before_beats=target_beats; before_retire=source_retires;
   for(integer k=0;k<8;k++)
    expected_line[k*64+:64]=`D.u_image_ram.u_memory.memory[int'((boot_address-35'h0800a0000)>>3)+k];
   @(negedge base.clk); address=boot_address; request_id=id; arvalid=1;
   #1;
   if(!`D.rocket_ar_ready) $fatal(1,"SOURCE_ACCEPT_REQUIRED");
   @(posedge base.clk); @(negedge base.clk);
   arvalid=0; address=next_source_address; request_id=12'hfff;
   #1;
   if(!`D.private_ar_valid || !`D.private_ar_ready_target ||
      `D.private_ar_addr!=boot_address || `D.private_ar_id!=id[3:0])
    $fatal(1,"CAPTURED_TARGET_AR_REQUIRED");
   @(posedge base.clk); @(negedge base.clk); #1;
   if(!`D.image_read_selected || !`D.private_r_valid_target)
    $fatal(1,"ROM_TARGET_RESPONSE_REQUIRED accepted target AR must start ROM response independently of source readiness/address");
   if(source_accepts!=before_source+1 || target_accepts!=before_target+1 ||
      `D.rocket_obligation_count!=2)
    $fatal(1,"TWO_ACCEPTED_OBLIGATIONS_REQUIRED");
   for(integer beat=0;beat<8;beat++) begin
    held_word=expected_line[beat*64+:64];
    // Apply target-side backpressure to the real adapter-to-ROM R channel.
    // No adapter state is written. Source R backpressure is independent.
    for(integer stall=0;stall<3;stall++) begin
     #1;
     if(!`D.private_r_valid_target || `D.private_r_ready ||
        `D.private_r_data_target!==held_word ||
        `D.private_r_id_target!=id[3:0] || `D.private_r_resp_target!=0 ||
        `D.private_r_last_target!=(beat==7) || int'(`D.u_image_ram.read_remaining)!=(7-beat) ||
        (`D.ar_is_private && `D.rocket_ar_ready) || `D.rocket_obligation_count!=2)
      $fatal(1,"TARGET_R_STABILITY beat=%0d valid=%b ready=%b data=%h expected=%h id=%h resp=%h last=%b remaining=%d source_ready=%b obligations=%d",beat,`D.private_r_valid_target,`D.private_r_ready,`D.private_r_data_target,held_word,`D.private_r_id_target,`D.private_r_resp_target,`D.private_r_last_target,`D.u_image_ram.read_remaining,`D.rocket_ar_ready,`D.rocket_obligation_count);
     @(posedge base.clk); @(negedge base.clk);
    end
    target_ready=1;
    @(posedge base.clk); @(negedge base.clk); target_ready=0;
   end
   #1;
   if(`D.image_read_selected || target_beats!=before_beats+8 ||
      target_retires!=before_target+1 || `D.rocket_obligation_count!=1)
    $fatal(1,"EXACT_EIGHT_BEATS_AND_TARGET_RETIRE_REQUIRED");
   for(integer stall=0;stall<4;stall++) begin
    #1;
    if(!`D.rocket_r_valid || `D.rocket_r_data!==expected_line ||
       `D.rocket_r_id!=id || `D.rocket_r_resp!=0 || !`D.rocket_r_last ||
       (`D.ar_is_private && `D.rocket_ar_ready) || `D.rocket_obligation_count!=1)
     $fatal(1,"SOURCE_R_STABILITY_FULL_ID_LAST_OR_OBLIGATION_REQUIRED");
    @(posedge base.clk); @(negedge base.clk);
   end
   rready=1;
   @(posedge base.clk); @(negedge base.clk); rready=0;
   repeat(3) @(negedge base.clk);
   if(`D.rocket_r_valid || `D.private_r_valid_target ||
      `D.rocket_obligation_count!=0 || source_retires!=before_retire+1 ||
      target_beats!=before_beats+8 || target_accepts!=before_target+1)
    $fatal(1,"EXACT_SINGLE_LINE_COMPLETION_AND_DRAIN_REQUIRED");
   $display("ROM_PROTOCOL_LINE_PASS address=%h changed_source=%h id=%h target_beats=8 target_last=1 source_responses=1 obligations=0",boot_address,next_source_address,id);
  end
 endtask

 initial begin
  // The synthetic bus master owns this boundary; keep the actual generated
  // CPU in reset so it cannot treat our injected responses as its own. This
  // input is the inversion of the island reset output; the island, wrapper,
  // adapter, ROM and obligation logic continue under normal external reset.
  force `D.u_digital_top.auto_chipyard_prcictrl_domain_reset_setter_clock_in_member_allClocks_uncore_reset=1'b1;
  force `D.u_digital_top.debug_reset=1'b1;
  force `D.u_digital_top.debug_systemjtag_reset=1'b1;
  // Override only generated CPU-owned AXI request/ready outputs. This is an
  // explicitly synthetic bus-master test and makes no CPU execution claim.
  force `D.rocket_ar_len=0;
  force `D.rocket_ar_size=6;
  force `D.rocket_ar_burst=1;
  force `D.rocket_ar_lock=0;
  force `D.rocket_ar_cache=0;
  force `D.rocket_ar_prot=0;
  force `D.rocket_ar_qos=0;
  force `D.rocket_aw_valid=0;
  force `D.rocket_w_valid=0;
  wait(base.rst_n);
  repeat(5) @(negedge base.clk);
  read_line(35'h0800a0000,35'h100000000,12'habc);
  read_line(35'h0800bffc0,35'h080000080,12'h135);
  if(source_accepts!=2 || target_accepts!=2 || target_beats!=16 ||
     target_retires!=2 || source_retires!=2) $fatal(1,"EXACT_PROTOCOL_TOTALS_REQUIRED");
  $display("FULLWRAPPER_ROM_PROTOCOL_PASS source_accepts=2 target_accepts=2 target_beats=16 target_retires=2 source_retires=2");
  $finish;
 end
 initial begin
  #10000; $fatal(1,"ROM_PROTOCOL_COMPLETION_REQUIRED deadline is failure");
 end
 `undef D
endmodule
