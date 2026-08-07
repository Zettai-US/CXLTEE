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

    task automatic request(
        input logic [3:0] source,
        input logic is_write,
        input logic [63:0] address,
        input logic [31:0] length
    );
        req_source = source;
        req_write = is_write;
        req_address = address;
        req_length_bytes = length;
        req_valid = 1;
        #1;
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
        request(4'd2, 1'b0, 64'h1000, 32'd64);
        check(!grant && deny, "reset-default policy denies requests");

        req_valid = 0;
        configure_entry(0, 1, 1, 1, 64'h1000, 64'h1fff, 16'h0004);
        bulk_data_enable = 1;
        keyed = 1;
        request(4'd2, 1'b0, 64'h1000, 32'd64);
        check(!grant && deny, "unlocked policy cannot grant");

        req_valid = 0;
        @(negedge clk); cfg_lock = 1;
        @(negedge clk); cfg_lock = 0;
        check(policy_locked && !config_error, "valid policy locks once");

        request(4'd2, 1'b0, 64'h1000, 32'd64);
        check(grant && !deny, "allowed source and range grant in RUN");
        request(4'd2, 1'b1, 64'h1000, 32'd64);
        check(grant && !deny, "write permission grants writes independently");
        request(4'd3, 1'b0, 64'h1000, 32'd64);
        check(!grant && deny, "wrong source denied");
        request(4'd2, 1'b0, 64'h0fff, 32'd1);
        check(!grant && deny, "address below range denied");
        request(4'd2, 1'b0, 64'h1ff0, 32'd32);
        check(!grant && deny, "request crossing range end denied");
        request(4'd2, 1'b0, 64'h1000, 32'd0);
        check(!grant && deny, "zero-length request denied");
        request(4'd2, 1'b0, 64'hfffffffffffffff0, 32'd32);
        check(!grant && deny, "address overflow denied");

        req_valid = 0;
        configure_entry(0, 1, 1, 1, 64'h3000, 64'h3fff, 16'h0008);
        request(4'd2, 1'b0, 64'h1000, 32'd64);
        check(grant, "post-lock configuration writes are ignored");

        bulk_data_enable = 0;
        #1;
        check(!grant && deny, "RUN loss revokes grant immediately");
        bulk_data_enable = 1;
        keyed = 0;
        #1;
        check(!grant && deny, "key loss revokes grant immediately");

        req_valid = 0;
        @(negedge clk); rst_n = 0;
        @(negedge clk); rst_n = 1;
        configure_entry(0, 1, 1, 0, 64'h4000, 64'h4fff, 16'h0002);
        @(negedge clk); cfg_lock = 1;
        @(negedge clk); cfg_lock = 0;
        bulk_data_enable = 1;
        keyed = 1;
        request(4'd1, 1'b0, 64'h4000, 32'd8);
        check(grant && !deny, "read-only entry grants reads");
        request(4'd1, 1'b1, 64'h4000, 32'd8);
        check(!grant && deny, "read-only entry denies writes");

        req_valid = 0;
        @(negedge clk); rst_n = 0;
        @(negedge clk); rst_n = 1;
        configure_entry(0, 1, 1, 1, 64'h5000, 64'h4fff, 16'h0001);
        @(negedge clk); cfg_lock = 1;
        @(negedge clk); cfg_lock = 0;
        bulk_data_enable = 1;
        keyed = 1;
        request(4'd0, 1'b0, 64'h5000, 32'd1);
        check(config_error && policy_locked && !grant && deny,
              "malformed entry locks into fail-closed error state");

        $display("ALL cxltee_iopmp TESTS PASSED");
        $finish;
    end
endmodule
