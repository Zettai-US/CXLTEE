// Diagnostic-only accepted-handshake cycle counts and public state.
// No JTAG source output is connected to the design. These are not timings,
// byte counts, authentication evidence, or admission controls.
module cxltee_native_public_probe (
    input logic clk, rst_n,
    input logic [7:0] event_cycles, flags,
    input logic [31:0] progress
);
    logic [7:0] events_q = '0;
    logic [7:0] counts [0:7] = '{default:0};
    logic [127:0] snapshot = '0;
    always_ff @(posedge clk) begin
        if (!rst_n) begin
            events_q <= 0;
            for (integer i=0;i<8;i=i+1) counts[i] <= 0;
            snapshot <= 0;
        end else begin
            events_q <= event_cycles;
            for (integer i=0;i<8;i=i+1)
                if(events_q[i] && counts[i]!=8'hff) counts[i] <= counts[i]+1'b1;
            snapshot <= {16'h4e44,8'h01,flags,progress,
                         counts[7],counts[6],counts[5],counts[4],
                         counts[3],counts[2],counts[1],counts[0]};
        end
    end
    altsource_probe #(.instance_id("NDAT"),.probe_width(128),.source_width(1),
        .source_initial_value("0"),.sld_auto_instance_index("YES"),
        .sync_source_clk("YES")) u_public_status (
        .probe(snapshot),.source(),.source_clk(clk),.source_ena(1'b1)
    );
endmodule
