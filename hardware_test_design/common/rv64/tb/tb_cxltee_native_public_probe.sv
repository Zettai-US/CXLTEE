module altsource_probe #(
    parameter instance_id="", probe_width=128, source_width=1,
    source_initial_value="0", sld_auto_instance_index="YES", sync_source_clk="YES"
)(input logic [probe_width-1:0] probe, output wire [source_width-1:0] source,
  input logic source_clk, source_ena);
    // Deliberately hostile source value; the diagnostic has no source wiring.
    assign source='1;
endmodule

module tb_cxltee_native_public_probe;
    logic clk=0,rst_n=0;
    always #5 clk=~clk;
    logic [7:0] event_cycles=0,flags=8'ha5;
    logic [31:0] progress=32'h12345678;
    cxltee_native_public_probe dut(.*);
    task automatic tick; @(posedge clk); #1; endtask
    initial begin
        repeat(3)tick();rst_n=1;repeat(3)tick();
        if(dut.snapshot!={16'h4e44,8'h01,flags,progress,64'b0})$fatal(1,"initial public snapshot");
        @(negedge clk);event_cycles=1;tick();
        @(negedge clk);event_cycles=0;repeat(3)tick();
        if(dut.snapshot[63:0]!=1)$fatal(1,"event lost or counted more than once");
        @(negedge clk);event_cycles=8'hff;repeat(300)tick();
        @(negedge clk);event_cycles=0;repeat(3)tick();
        if(dut.snapshot[63:0]!=64'hffffffffffffffff)$fatal(1,"counters wrapped or missed events");
        @(negedge clk);rst_n=0;tick();
        if(dut.snapshot!=0)$fatal(1,"reset did not clear observations");
        rst_n=1;repeat(10)tick();
        if(dut.snapshot[63:0]!=0)$fatal(1,"reset retained pending event or JTAG source affected counters");
        $display("NATIVE_PUBLIC_PROBE_PASS bounded counts reset source-disconnected");$finish;
    end
endmodule
