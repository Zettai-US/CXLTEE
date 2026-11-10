`timescale 1ns/1ps

module tb_cxltee_teardown_status_cdc;
    logic src_clk = 1'b0;
    logic dst_clk = 1'b0;
    always #3 src_clk = ~src_clk;
    always #5 dst_clk = ~dst_clk;

    logic src_rst_n, dst_rst_n;
    logic src_status_update;
    logic src_active, src_clean, src_fault;
    logic [1:0] src_fault_phase;
    logic src_epoch;
    logic [5:0] src_cause;
    logic [63:0] src_count, src_last_cycles;
    logic src_busy;

    logic dst_ready, dst_status_update;
    logic dst_active, dst_clean, dst_fault;
    logic [1:0] dst_fault_phase;
    logic dst_epoch;
    logic [5:0] dst_cause;
    logic [63:0] dst_count, dst_last_cycles;

    logic [3:0] teardown_state_sentinel;
    logic scrub_ack_sentinel;

    cxltee_teardown_status_cdc dut (.*);

    localparam logic [139:0] SNAP_A = {
        1'b1, 1'b0, 1'b1, 2'b01, 1'b1, 6'b110101,
        64'h1111_2222_3333_4444, 64'haaaa_bbbb_cccc_dddd
    };
    localparam logic [139:0] SNAP_B = {
        1'b0, 1'b1, 1'b0, 2'b10, 1'b0, 6'b001010,
        64'hfedc_ba98_7654_3210, 64'h0123_4567_89ab_cdef
    };

    int errors = 0;
    int publish_count = 0;
    logic saw_b = 1'b0;

    wire [139:0] dst_bundle = {
        dst_active, dst_clean, dst_fault, dst_fault_phase, dst_epoch,
        dst_cause, dst_count, dst_last_cycles
    };

    task automatic check(input string name, input logic condition);
        if (condition) $display("PASS: %s", name);
        else begin $display("FAIL: %s", name); errors++; end
    endtask

    task automatic drive_snapshot(input logic [139:0] snapshot);
        {src_active, src_clean, src_fault, src_fault_phase, src_epoch,
         src_cause, src_count, src_last_cycles} = snapshot;
        @(negedge src_clk);
        src_status_update = 1'b1;
        @(posedge src_clk);
        @(negedge src_clk);
        src_status_update = 1'b0;
    endtask

    always_ff @(posedge dst_clk) begin
        if (!dst_rst_n) begin
            publish_count <= 0;
            saw_b <= 1'b0;
        end else if (dst_status_update) begin
            publish_count <= publish_count + 1;
            if (dst_bundle == SNAP_B) saw_b <= 1'b1;
            if ((dst_bundle != SNAP_A) && (dst_bundle != SNAP_B)) begin
                $display("FAIL: torn status snapshot 0x%0h", dst_bundle);
                errors++;
            end
        end
    end

    initial begin
        src_rst_n = 1'b0;
        dst_rst_n = 1'b0;
        src_status_update = 1'b0;
        src_active = 1'b0;
        src_clean = 1'b1;
        src_fault = 1'b0;
        src_fault_phase = 2'b00;
        src_epoch = 1'b0;
        src_cause = 6'b0;
        src_count = 64'b0;
        src_last_cycles = 64'b0;
        dst_ready = 1'b0;
        teardown_state_sentinel = 4'ha;
        scrub_ack_sentinel = 1'b1;

        repeat (4) @(posedge src_clk);
        src_rst_n = 1'b1;
        dst_rst_n = 1'b1;
        repeat (4) @(posedge dst_clk);
        check("reset publishes defined clean keyless status",
              dst_bundle == {1'b0, 1'b1, 1'b0, 2'b00, 1'b0,
                             6'b0, 64'b0, 64'b0});

        // Backpressure the PF1 publisher. A must remain atomic if observed;
        // B is the newest snapshot and may coalesce over A.
        drive_snapshot(SNAP_A);
        {src_active, src_clean, src_fault, src_fault_phase, src_epoch,
         src_cause, src_count, src_last_cycles} = ~SNAP_A;
        drive_snapshot(SNAP_B);
        repeat (5) @(posedge dst_clk);
        check("PF1 backpressure prevents publication", publish_count == 0);
        check("source reports held or coalesced status work", src_busy);

        dst_ready = 1'b1;
        begin
            int timeout = 0;
            while (!saw_b && timeout < 60) begin
                @(posedge dst_clk);
                timeout++;
            end
            check("newest coalesced status reaches PF1", saw_b);
        end
        check("status handshake cannot alter teardown state",
              teardown_state_sentinel == 4'ha);
        check("status handshake cannot alter scrub acknowledgement",
              scrub_ack_sentinel == 1'b1);

        // Simultaneous reset drops in-flight observational traffic and
        // returns the destination to the defined clean/keyless snapshot.
        dst_ready = 1'b0;
        drive_snapshot(SNAP_A);
        src_rst_n = 1'b0;
        dst_rst_n = 1'b0;
        repeat (2) @(posedge dst_clk);
        check("reset restores defined clean keyless status",
              dst_bundle == {1'b0, 1'b1, 1'b0, 2'b00, 1'b0,
                             6'b0, 64'b0, 64'b0});

        if (errors == 0) begin
            $display("ALL cxltee_teardown_status_cdc TESTS PASSED");
            $finish;
        end else begin
            $fatal(1, "%0d cxltee_teardown_status_cdc TESTS FAILED", errors);
        end
    end

    initial begin
        #20000;
        $fatal(1, "TIMEOUT");
    end
endmodule
