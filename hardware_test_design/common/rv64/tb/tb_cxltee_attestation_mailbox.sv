`timescale 1ns/1ps

module tb_cxltee_attestation_mailbox;
    logic clk = 0, rst_n = 0;
    always #5 clk <= ~clk;
    logic control_plane_enable, security_clear;
    logic [11:0] avmm_address;
    logic avmm_write, avmm_read;
    logic [63:0] avmm_writedata;
    logic [7:0] avmm_byteenable;
    logic avmm_waitrequest;
    logic [63:0] avmm_readdata;
    logic avmm_readdatavalid;
    logic req_pending;
    logic [11:0] req_length;
    logic [15:0] req_offset, req_total;
    logic [1:0] req_flags;
    logic [11:0] req_read_address;
    logic [63:0] req_read_data;
    logic req_consume;
    logic resp_write;
    logic [11:0] resp_write_address;
    logic [63:0] resp_write_data;
    logic [7:0] resp_write_byteenable;
    logic resp_publish;
    logic [11:0] resp_publish_length;
    logic [15:0] resp_publish_offset, resp_publish_total;
    logic [1:0] resp_publish_flags;
    logic resp_pending;
    logic mailbox_error;

    cxltee_attestation_mailbox dut (.*);

    task automatic check(input logic condition, input string name);
        if (!condition) begin $error("FAIL: %s", name); $fatal(1); end
        $display("PASS: %s", name);
    endtask
    task automatic host_write(input logic [11:0] a, input logic [63:0] d,
                              input logic [7:0] be);
        @(negedge clk); avmm_address = a; avmm_writedata = d;
        avmm_byteenable = be; avmm_write = 1;
        do @(posedge clk); while (avmm_waitrequest);
        @(negedge clk); avmm_write = 0;
    endtask
    task automatic host_read(input logic [11:0] a, output logic [63:0] d);
        @(negedge clk); avmm_address = a; avmm_read = 1;
        do @(posedge clk); while (avmm_waitrequest);
        @(negedge clk); avmm_read = 0;
        do @(posedge clk); while (!avmm_readdatavalid);
        d = avmm_readdata;
    endtask

    initial begin
        control_plane_enable = 0; security_clear = 0;
        avmm_address = 0; avmm_write = 0; avmm_read = 0;
        avmm_writedata = 0; avmm_byteenable = 8'hff;
        req_read_address = 0; req_consume = 0;
        resp_write = 0; resp_write_address = 0; resp_write_data = 0;
        resp_write_byteenable = 8'hff; resp_publish = 0;
        resp_publish_length = 0; resp_publish_offset = 0;
        resp_publish_total = 0; resp_publish_flags = 0;
        repeat (3) @(negedge clk); rst_n = 1;

        host_write(12'h000, 64'hfeedfacecafebeef, 8'hff);
        host_write(12'hf00, 64'd8, 8'h0f);
        host_write(12'hf08, 64'd1, 8'h01);
        #1;
        check(!req_pending && !resp_pending,
              "disabled control plane cannot publish mailbox state");

        control_plane_enable = 1;
        repeat (482) @(posedge clk);

        host_write(12'h000, 64'hffffffff04030201, 8'h0f);
        host_write(12'hf00, 64'd8, 8'h0f);
        host_write(12'hf08, 64'd1, 8'h01);
        req_read_address = 0; #1;
        check(req_read_data == 64'h0000000004030201,
              "unwritten request bytes are logically zero");
        @(negedge clk); req_consume = 1;
        @(negedge clk); req_consume = 0;
        repeat (482) @(posedge clk);

        host_write(12'h000, 64'h0807060504030201, 8'hff);
        host_write(12'hf00, 64'd8, 8'h0f);
        host_write(12'hf08, 64'd1, 8'h01);
        #1;
        check(req_pending && req_length == 8 && !resp_pending,
              "host publishes one bounded request");
        check(req_offset == 0 && req_total == 8 && req_flags == 2'b11,
              "legacy single-frame request normalizes to FIRST|LAST");
        req_read_address = 0; #1;
        check(req_read_data == 64'h0807060504030201,
              "Rocket reads request payload directly from mailbox BRAM");
        avmm_address = 0; avmm_write = 1; #1;
        check(avmm_waitrequest,
              "host cannot overwrite request while Rocket owns it");
        avmm_write = 0;

        @(negedge clk); req_consume = 1;
        @(negedge clk); req_consume = 0;
        #1;
        check(!req_pending && req_read_data == 0,
              "Rocket consume clears ownership and request bytes");

        @(negedge clk);
        resp_write_address = 0;
        resp_write_data = 64'h8877665544332211;
        resp_write = 1;
        @(negedge clk); resp_write = 0;
        resp_publish_length = 8;
        resp_publish_offset = 3840;
        resp_publish_total = 3848;
        resp_publish_flags = 2'b10;
        resp_publish = 1;
        @(negedge clk); resp_publish = 0;
        #1;
        check(resp_pending && !mailbox_error,
              "Rocket publishes one bounded response");
        begin
            logic [63:0] value;
            host_read(12'h000, value);
            check(value == 64'h8877665544332211,
                  "host reads only published response bytes");
            host_read(12'hf10, value);
            check(value[11:0] == 8, "host reads response length");
            host_read(12'hf40, value);
            check(value[15:0] == 3840,
                  "host reads response fragment offset");
            host_read(12'hf48, value);
            check(value[15:0] == 3848,
                  "host reads response logical total");
            host_read(12'hf50, value);
            check(value[1:0] == 2'b10,
                  "host reads response final-fragment flag");
            host_read(12'hff0, value);
            check(value[1:0] == 2'b10, "status reports response ownership");
        end
        host_write(12'hf20, 1, 8'h01);
        #1;
        check(!resp_pending, "host consume retires response");
        begin
            logic [63:0] value;
            host_read(12'h000, value);
            check(value == 0, "response bytes zeroize after host consume");
        end

        host_write(12'hf00, 64'd3841, 8'h0f);
        host_write(12'hf08, 1, 8'h01);
        #1;
        check(mailbox_error && !req_pending,
              "oversized request fails without changing ownership");

        repeat (482) @(posedge clk);
        host_write(12'hf00, 64'd281, 8'h0f);
        host_write(12'hf28, 64'd3841, 8'h0f);
        host_write(12'hf30, 64'd4121, 8'h0f);
        host_write(12'hf38, 64'd2, 8'h01);
        host_write(12'hf08, 1, 8'h01);
        #1;
        check(mailbox_error && !req_pending,
              "noncontiguous fragment metadata fails closed");

        repeat (482) @(posedge clk);
        host_write(12'h000, 64'h0123456789abcdef, 8'hff);
        host_write(12'hf00, 8, 8'h0f);
        host_write(12'hf08, 1, 8'h01);
        #1;
        check(req_pending, "request is pending before security clear");
        security_clear = 1;
        @(posedge clk); #1;
        check(!req_pending && !resp_pending,
              "security clear purges ownership while policy remains enabled");
        security_clear = 0;

        control_plane_enable = 0;
        @(posedge clk); #1;
        check(!req_pending && !resp_pending,
              "policy revoke clears both ownership domains");

        $display("ALL cxltee_attestation_mailbox TESTS PASSED");
        $finish;
    end
endmodule
