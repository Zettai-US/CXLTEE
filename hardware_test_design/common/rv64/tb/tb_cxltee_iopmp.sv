`timescale 1ns/1ps

module tb_cxltee_iopmp;
    logic clk = 0;
    logic rst_n = 0;
    always #5 clk <= ~clk;

    logic cfg_write;
    logic [1:0] cfg_index;
    logic cfg_entry_enable;
    logic cfg_allow_read, cfg_allow_write;
    logic [63:0] cfg_base;
    logic [63:0] cfg_limit;
    logic [15:0] cfg_source_mask;
    logic cfg_lock;
    logic policy_locked;
    logic config_error;
    logic bulk_data_enable;
    logic keyed;
    logic req_valid;
    logic req_write;
    logic [3:0] req_source;
    logic [63:0] req_address;
    logic [31:0] req_length_bytes;
    logic decision_valid;
    logic grant;
    logic deny;

    cxltee_iopmp #(.ENTRY_COUNT(4), .SOURCE_WIDTH(4)) dut (.*);

    task automatic check(input logic condition, input string name);
        if (!condition) begin
            $error("FAIL: %s", name);
            $fatal(1);
        end
        $display("PASS: %s", name);
    endtask

    task automatic configure_entry(
        input logic [1:0] index,
        input logic enabled,
        input logic allow_read,
        input logic allow_write,
        input logic [63:0] base,
        input logic [63:0] limit,
        input logic [15:0] sources
    );
        @(negedge clk);
        cfg_index = index;
        cfg_entry_enable = enabled;
        cfg_allow_read = allow_read;
        cfg_allow_write = allow_write;
        cfg_base = base;
        cfg_limit = limit;
        cfg_source_mask = sources;
        cfg_write = 1;
        @(negedge clk);
        cfg_write = 0;
    endtask

    task automatic request_and_wait(
        input logic [3:0] source,
        input logic is_write,
        input logic [63:0] address,
        input logic [31:0] length
    );
        @(negedge clk);
        req_source = source;
        req_write = is_write;
        req_address = address;
        req_length_bytes = length;
        req_valid = 1'b1;
        @(posedge clk); #1;
        check(!decision_valid && !grant && !deny,
              "decision is not combinational");
        @(negedge clk);
        req_valid = 1'b0;
        req_write = 1'b1;
        req_source = '1;
        req_address = '1;
        req_length_bytes = '0;
        @(posedge clk); #1;
        check(!decision_valid && !grant && !deny,
              "delta stage is registered");
        @(posedge clk); #1;
        check(!decision_valid && !grant && !deny,
              "IOPMP_DELTA_BOUNDARY_REQUIRED: N+2 end stage has no decision");
        @(posedge clk); #1;
        check(decision_valid, "decision arrives at fixed N+3 edge");
    endtask

    task automatic check_decision_clears;
        @(posedge clk); #1;
        check(!decision_valid && !grant && !deny,
              "decision outputs clear outside decision_valid");
    endtask

    task automatic reset_dut;
        @(negedge clk);
        req_valid = 1'b0;
        cfg_write = 1'b0;
        cfg_lock = 1'b0;
        rst_n = 1'b0;
        @(negedge clk);
        rst_n = 1'b1;
    endtask

    task automatic check_adjacent_request_alignment;
        @(negedge clk);
        req_valid = 1'b1;
        req_source = 4'd2;
        req_write = 1'b0;
        req_address = 64'h1000;
        req_length_bytes = 32'd64;
        @(posedge clk); #1;
        check(!decision_valid && !grant && !deny,
              "first adjacent request has no early decision");

        @(negedge clk);
        req_source = 4'd3;
        req_write = 1'b0;
        req_address = 64'h1800;
        req_length_bytes = 32'd64;
        @(posedge clk); #1;
        check(!decision_valid && !grant && !deny,
              "second adjacent request does not accelerate first decision");

        @(negedge clk);
        req_valid = 1'b0;
        req_source = '1;
        req_write = 1'b1;
        req_address = '1;
        req_length_bytes = '0;
        @(posedge clk); #1;
        check(!decision_valid && !grant && !deny,
              "adjacent requests retain N+2 arithmetic boundary");
        @(posedge clk); #1;
        check(decision_valid && grant && !deny,
              "first adjacent decision stays aligned with allowed request");
        @(posedge clk); #1;
        check(decision_valid && !grant && deny,
              "second adjacent decision stays aligned with denied request");
        check_decision_clears();
    endtask

    // Saturate the request interface while changing every metadata class.
    // The independent expected verdicts follow acceptance edge i by three edges.
    task automatic check_full_rate_alignment;
        for (int i = 0; i < 12; i++) begin
            @(negedge clk);
            req_valid = (i < 8);
            req_source = 4'd2;
            req_write = 1'b0;
            req_address = 64'h1000;
            req_length_bytes = 32'd1;
            bulk_data_enable = 1'b1;
            keyed = 1'b1;
            case (i)
                0: req_length_bytes = 32'd4096;
                1: req_source = 4'd3;
                2: begin
                    req_source = 4'd5;
                    req_write = 1'b1;
                    req_address = 64'hffff_ffff_0000_0001;
                    req_length_bytes = 32'hffff_ffff;
                end
                3: begin
                    req_source = 4'd4;
                    req_write = 1'b1;
                    req_address = 64'h1_0000_0000;
                    req_length_bytes = 32'hffff_ffff;
                end
                4: begin
                    req_source = 4'd5;
                    req_write = 1'b1;
                    req_address = 64'hffff_ffff_ffff_ffff;
                    req_length_bytes = 32'd0;
                end
                5: bulk_data_enable = 1'b0;
                6: keyed = 1'b0;
                7: begin
                    req_source = 4'd4;
                    req_address = 64'h1_0000_0000;
                    req_length_bytes = 32'hffff_ffff;
                end
                default: begin
                    req_source = '1;
                    req_write = 1'b1;
                    req_address = '1;
                    req_length_bytes = '0;
                end
            endcase
            @(posedge clk); #1;
            if (i >= 3 && i < 11) begin
                check(decision_valid && (grant ^ deny),
                      "full-rate requests each produce exactly one N+3 decision");
                check(grant == (i == 3 || i == 5 || i == 10),
                      "full-rate verdict follows original source/access/range/length/trust tuple");
            end else
                check(!decision_valid && !grant && !deny,
                      "full-rate stream has no early or extra decisions");
        end
    endtask

    // Change each authority predicate after the original request capture,
    // independently in both directions, while poisoning all live metadata.
    task automatic check_trust_snapshot(input logic bulk_at_capture,
                                        input logic keyed_at_capture,
                                        input logic bulk_after,
                                        input logic keyed_after);
        bulk_data_enable = bulk_at_capture;
        keyed = keyed_at_capture;
        fork
            begin
                request_and_wait(4'd2, 1'b0, 64'h1000, 32'd64);
                check((grant == (bulk_at_capture && keyed_at_capture)) &&
                      (deny == !(bulk_at_capture && keyed_at_capture)),
                      "original-edge bulk/keyed snapshot survives later trust change");
            end
            begin
                @(posedge req_valid);
                @(posedge clk); #1;
                bulk_data_enable = bulk_after;
                keyed = keyed_after;
            end
        join
        check_decision_clears();
    endtask

    task automatic check_reset_flush(input integer stage_age);
        @(negedge clk);
        req_valid = 1'b1;
        req_source = 4'd2;
        req_write = 1'b0;
        req_address = 64'h1000;
        req_length_bytes = 32'd64;
        @(posedge clk); #1;
        @(negedge clk); req_valid = 1'b0;
        repeat (stage_age) @(negedge clk);
        rst_n = 1'b0;
        #1;
        check(!decision_valid && !grant && !deny,
              "asynchronous reset clears pending decision outputs");
        @(negedge clk); rst_n = 1'b1;
        repeat (6) begin
            @(posedge clk); #1;
            check(!decision_valid && !grant && !deny,
                  "reset flushes every arithmetic pipeline valid without ghost decision");
        end
    endtask

    initial begin
        cfg_write = 0;
        cfg_index = 0;
        cfg_entry_enable = 0;
        cfg_allow_read = 0;
        cfg_allow_write = 0;
        cfg_base = 0;
        cfg_limit = 0;
        cfg_source_mask = 0;
        cfg_lock = 0;
        bulk_data_enable = 0;
        keyed = 0;
        req_valid = 0;
        req_write = 0;
        req_source = 0;
        req_address = 0;
        req_length_bytes = 0;

        repeat (2) @(negedge clk);
        rst_n = 1;
        request_and_wait(4'd2, 1'b0, 64'h1000, 32'd64);
        check(!grant && deny, "reset-default policy denies requests");
        check_decision_clears();

        configure_entry(0, 1, 1, 1, 64'h1000, 64'h1fff, 16'h0004);
        configure_entry(1, 1, 1, 0, 64'h1_0000_0000, 64'h1_ffff_ffff, 16'h0010);
        configure_entry(2, 1, 0, 1, 64'hffff_ffff_0000_0000,
                        64'hffff_ffff_ffff_ffff, 16'h0020);
        bulk_data_enable = 1;
        keyed = 1;
        request_and_wait(4'd2, 1'b0, 64'h1000, 32'd64);
        check(!grant && deny, "unlocked policy cannot grant");
        check_decision_clears();

        // Locking after capture cannot retroactively authorize an unlocked request.
        fork
            begin
                request_and_wait(4'd2, 1'b0, 64'h1000, 32'd64);
                check(!grant && deny, "original-edge unlocked snapshot remains denied after lock");
            end
            begin
                @(posedge req_valid);
                @(posedge clk); #1;
                cfg_lock = 1'b1;
                @(negedge clk);
                @(negedge clk); cfg_lock = 1'b0;
            end
        join
        check_decision_clears();
        check(policy_locked && !config_error, "valid policy locks once");

        request_and_wait(4'd2, 1'b0, 64'h1000, 32'd64);
        check(grant && !deny, "allowed source and range grant in RUN");
        check_decision_clears();
        request_and_wait(4'd2, 1'b1, 64'h1000, 32'd64);
        check(grant && !deny,
              "write permission grants writes independently");
        check_decision_clears();
        request_and_wait(4'd3, 1'b0, 64'h1000, 32'd64);
        check(!grant && deny, "wrong source denied");
        check_decision_clears();
        request_and_wait(4'd2, 1'b0, 64'h0fff, 32'd1);
        check(!grant && deny, "address below range denied");
        check_decision_clears();
        request_and_wait(4'd2, 1'b0, 64'h1ff0, 32'd32);
        check(!grant && deny, "request crossing range end denied");
        check_decision_clears();
        request_and_wait(4'd2, 1'b0, 64'h1000, 32'd0);
        check(!grant && deny, "zero-length request denied");
        check_decision_clears();
        request_and_wait(4'd2, 1'b0, 64'hffff_ffff_ffff_fff0, 32'd32);
        check(!grant && deny, "registered inclusive end overflow denies");
        check_decision_clears();

        request_and_wait(4'd2, 1'b0, 64'h1fff, 32'd1);
        check(grant && !deny, "one byte at inclusive upper limit grants");
        check_decision_clears();
        request_and_wait(4'd2, 1'b0, 64'h1000, 32'd4096);
        check(grant && !deny, "entire inclusive entry range grants");
        check_decision_clears();
        request_and_wait(4'd4, 1'b0, 64'h1_0000_0000, 32'hffff_ffff);
        check(grant && !deny, "maximum unsigned length remains representable and grants");
        check_decision_clears();
        request_and_wait(4'd4, 1'b1, 64'h1_0000_0000, 32'd1);
        check(!grant && deny, "large read-only entry independently denies write");
        check_decision_clears();
        request_and_wait(4'd5, 1'b1, 64'hffff_ffff_ffff_ffff, 32'd1);
        check(grant && !deny, "one byte at maximum address has no false overflow");
        check_decision_clears();
        request_and_wait(4'd5, 1'b1, 64'hffff_ffff_0000_0001, 32'hffff_ffff);
        check(grant && !deny, "maximum length ending at maximum address grants");
        check_decision_clears();
        request_and_wait(4'd5, 1'b1, 64'hffff_ffff_0000_0002, 32'hffff_ffff);
        check(!grant && deny, "maximum length carry above bit63 denies");
        check_decision_clears();
        request_and_wait(4'd5, 1'b1, 64'hffff_ffff_ffff_ffff, 32'd0);
        check(!grant && deny, "zero length at maximum address denies");
        check_decision_clears();
        request_and_wait(4'd5, 1'b0, 64'hffff_ffff_ffff_ffff, 32'd1);
        check(!grant && deny, "write-only entry independently denies read");
        check_decision_clears();
        check_trust_snapshot(1, 1, 0, 1);
        check_trust_snapshot(0, 1, 1, 1);
        check_trust_snapshot(1, 1, 1, 0);
        check_trust_snapshot(1, 0, 1, 1);
        bulk_data_enable = 1'b1;
        keyed = 1'b1;
        fork
            begin
                request_and_wait(4'd2, 1'b0, 64'h1000, 32'd64);
                check(grant && !deny,
                      "captured RUN/keyed request keeps its admission verdict");
            end
            begin
                @(posedge req_valid);
                @(posedge clk);
                #1;
                bulk_data_enable = 1'b0;
                keyed = 1'b0;
            end
        join
        check_decision_clears();

        request_and_wait(4'd2, 1'b0, 64'h1000, 32'd64);
        check(!grant && deny, "new request observes revoked runtime state");
        check_decision_clears();

        bulk_data_enable = 1'b1;
        keyed = 1'b1;
        check_adjacent_request_alignment();
        check_full_rate_alignment();

        configure_entry(0, 1, 1, 1, 64'h3000, 64'h3fff, 16'h0008);
        request_and_wait(4'd2, 1'b0, 64'h1000, 32'd64);
        check(grant && !deny, "post-lock configuration writes are ignored");
        check_decision_clears();

        reset_dut();
        configure_entry(0, 1, 1, 0, 64'h4000, 64'h4fff, 16'h0002);
        @(negedge clk); cfg_lock = 1;
        @(negedge clk); cfg_lock = 0;
        bulk_data_enable = 1;
        keyed = 1;
        request_and_wait(4'd1, 1'b0, 64'h4000, 32'd8);
        check(grant && !deny, "read-only entry grants reads");
        check_decision_clears();
        request_and_wait(4'd1, 1'b1, 64'h4000, 32'd8);
        check(!grant && deny, "read-only entry denies writes");
        check_decision_clears();

        reset_dut();
        configure_entry(0, 1, 1, 1, 64'h5000, 64'h4fff, 16'h0001);
        @(negedge clk); cfg_lock = 1;
        @(negedge clk); cfg_lock = 0;
        bulk_data_enable = 1;
        keyed = 1;
        request_and_wait(4'd0, 1'b0, 64'h5000, 32'd1);
        check(config_error && policy_locked && !grant && deny,
              "malformed entry locks into fail-closed error state");
        check_decision_clears();

        for (int age = 0; age < 3; age++) begin
            reset_dut();
            configure_entry(0, 1, 1, 1, 64'h1000, 64'h1fff, 16'h0004);
            @(negedge clk); cfg_lock = 1;
            @(negedge clk); cfg_lock = 0;
            bulk_data_enable = 1;
            keyed = 1;
            check_reset_flush(age);
        end

        $display("ALL cxltee_iopmp TESTS PASSED");
        $finish;
    end
endmodule
