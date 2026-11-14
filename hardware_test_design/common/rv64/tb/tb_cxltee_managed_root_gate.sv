`timescale 1ns/1ps
module tb_cxltee_managed_root_gate;
  logic clk=0, rst_n=0;
  always #5 clk=~clk;
  logic commit=0, managed=0, auth=0, production=0, locked=0, refresh=0;
  logic [383:0] measurement=384'h1234;
  logic [31:0] generation=0, current_generation=0;
  wire ready[2], lost[2], mode[2], current[2];
  for(genvar i=0;i<2;i++) begin:g
    cxltee_sdm_root_gate #(.ALLOW_MANAGED_DEPLOYMENT(i==1)) dut(
      .clk(clk),.rst_n(rst_n),.sdm_evidence_valid(1'b0),
      .configuration_authenticated(1'b0),.production_lifecycle(1'b0),
      .debug_locked(1'b0),.configuration_measurement(384'b0),
      .stage1_evidence_commit(commit),.stage1_configuration_authenticated(auth),
      .stage1_production_lifecycle(production),.stage1_debug_locked(locked),
      .stage1_managed_deployment(managed),.stage1_configuration_measurement(measurement),
      .stage1_evidence_generation(generation),.current_boot_generation(current_generation),
      .root_refresh_authorized(refresh),.root_of_trust_ready(ready[i]),
      .root_lost(lost[i]),.root_refresh_current(current[i]),.managed_deployment_latched(mode[i]));
  end
  task tick; @(posedge clk); #1; endtask
  task reset;
    @(negedge clk); rst_n=0;commit=0;managed=0;auth=0;production=0;locked=0;
    refresh=0;generation=0;current_generation=0;measurement=384'h1234;
    tick(); @(negedge clk);rst_n=1;tick();
  endtask
  task publish;
    @(negedge clk);commit=1;tick();@(negedge clk);commit=0;tick();
  endtask
  task check(input bit condition,input string label_text);
    if(!condition)$fatal(1,"FAIL %s",label_text);
  endtask
  initial begin
    reset();managed=1;publish();
    check(!ready[0] && lost[0],"production image rejects managed evidence");
    check(ready[1] && mode[1] && current[1],"managed image records distinct authority");
    current_generation=1;tick();check(!current[1],"new generation needs refresh");
    generation=1;refresh=1;publish();check(current[1],"managed generation refresh");
    current_generation=2;generation=2;managed=0;auth=1;production=1;locked=1;publish();
    check(lost[1] && !ready[1],"refresh cannot change authority type");
    reset();managed=1;auth=1;production=1;locked=1;publish();
    check(lost[0] && lost[1],"mixed manufacturer and managed claims rejected");
    reset();managed=1;measurement=0;publish();
    check(lost[1],"empty managed measurement rejected");
    reset();managed=1;generation=1;current_generation=1;publish();
    check(lost[1],"initial admission requires generation zero");
    reset();auth=1;production=1;locked=1;publish();
    check(ready[0] && ready[1] && !mode[0] && !mode[1],"production path unchanged");
    $display("MANAGED_ROOT_GATE_PASS");$finish;
  end
endmodule
