`timescale 1ns/1ps

module tb_cxltee_attestation_fw_mmio;
    logic clk = 0, rst_n = 0;
    always #5 clk <= ~clk;

    logic [11:0] fw_address;
    logic fw_write, fw_read;
    logic [63:0] fw_writedata;
    logic [7:0] fw_byteenable;
    logic fw_waitrequest;
    logic [63:0] fw_readdata;
    logic fw_readdatavalid;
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
    logic scrub_request, scrub_epoch, scrub_done, scrub_ack_epoch;

    cxltee_attestation_fw_mmio dut (.*);

    task automatic check(input logic condition, input string name);
        if (!condition) begin $error("FAIL: %s", name); $fatal(1); end
        $display("PASS: %s", name);
    endtask

    initial begin
        fw_address = 0; fw_write = 0; fw_read = 0;
        fw_writedata = 0; fw_byteenable = 8'hff;
        req_pending = 0; req_length = 0; req_offset = 0;
        req_total = 0; req_flags = 0; req_read_data = 0;
        resp_pending = 0; mailbox_error = 0;
        scrub_request = 0; scrub_epoch = 0;
        repeat (3) @(negedge clk); rst_n = 1;

        @(negedge clk); fw_address = 12'h000;
        fw_writedata = 64'h8877665544332211; fw_write = 1;
        #1;
        check(resp_write && resp_write_address == 0 &&
              resp_write_data == 64'h8877665544332211 &&
              resp_write_byteenable == 8'hff,
              "firmware data writes drive the D2H bank");
        @(negedge clk); fw_write = 0;

        @(negedge clk); fw_address = 12'hf18;
        fw_writedata = 8; fw_write = 1;
        @(negedge clk); fw_write = 0;
        @(negedge clk); fw_address = 12'hf40;
        fw_writedata = 64'd3840; fw_write = 1;
        @(negedge clk); fw_write = 0;
        @(negedge clk); fw_address = 12'hf48;
        fw_writedata = 64'd3848; fw_write = 1;
        @(negedge clk); fw_write = 0;
        @(negedge clk); fw_address = 12'hf50;
        fw_writedata = 64'd2; fw_write = 1;
        @(negedge clk); fw_write = 0;
        @(negedge clk); fw_address = 12'hf20;
        fw_writedata = 1; fw_write = 1; #1;
        check(resp_publish && resp_publish_length == 8 &&
              resp_publish_offset == 3840 && resp_publish_total == 3848 &&
              resp_publish_flags == 2'b10,
              "firmware submit publishes staged fragment metadata");
        @(negedge clk); fw_write = 0;

        req_pending = 1; req_length = 8; req_offset = 3840;
        req_total = 3848; req_flags = 2'b10;
        req_read_data = 64'h0807060504030201;
        fw_address = 0; fw_read = 1; #1;
        check(fw_readdatavalid && fw_readdata == 64'h0807060504030201 &&
              req_read_address == 0,
              "firmware reads the H2D response bank");
        fw_address = 12'hf00; #1;
        check(fw_readdata[11:0] == 8, "firmware reads H2D length");
        fw_address = 12'hf28; #1;
        check(fw_readdata[15:0] == 3840,
              "firmware reads H2D fragment offset");
        fw_address = 12'hf30; #1;
        check(fw_readdata[15:0] == 3848,
              "firmware reads H2D logical total");
        fw_address = 12'hf38; #1;
        check(fw_readdata[1:0] == 2'b10,
              "firmware reads H2D final-fragment flag");
        fw_address = 12'hff0; #1;
        check(fw_readdata[2:0] == 3'b001,
              "firmware status preserves direction bits");
        fw_read = 0;

        @(negedge clk); fw_address = 12'hf10;
        fw_writedata = 1; fw_write = 1; #1;
        check(req_consume, "firmware consume retires H2D ownership");
        @(negedge clk); fw_write = 0;

        @(negedge clk); fw_address = 12'hf18;
        fw_writedata = 64'h123; fw_write = 1;
        @(negedge clk); fw_write = 0;
        @(negedge clk); fw_address = 12'hf40;
        fw_writedata = 64'h4567; fw_write = 1;
        @(negedge clk); fw_write = 0;
        @(negedge clk); fw_address = 12'hf48;
        fw_writedata = 64'h5678; fw_write = 1;
        @(negedge clk); fw_write = 0;
        @(negedge clk); fw_address = 12'hf50;
        fw_writedata = 64'h3; fw_write = 1;
        @(negedge clk); fw_write = 0;
        #1;
        check(dut.staged_tx_length != 0 && dut.staged_tx_offset != 0 &&
              dut.staged_tx_total != 0 && dut.staged_tx_flags != 0,
              "firmware MMIO stages every response metadata holder");

        scrub_epoch = 1;
        repeat (2) @(negedge clk);
        check(!scrub_done && scrub_ack_epoch == 0,
              "withheld firmware-MMIO client blocks exact-epoch ack");
        scrub_request = 1;
        @(negedge clk); #1;
        check(scrub_done && scrub_ack_epoch == 1,
              "firmware MMIO acknowledges matching scrub epoch");
        check(dut.staged_tx_length == 0 && dut.staged_tx_offset == 0 &&
              dut.staged_tx_total == 0 && dut.staged_tx_flags == 0 &&
              !resp_write && !resp_publish,
              "firmware-MMIO ack follows exact staged and pulse erasure");
        repeat (3) @(negedge clk);
        check(scrub_done && scrub_ack_epoch == 1,
              "held firmware-MMIO scrub request is idempotent");

        check(!fw_waitrequest, "firmware adapter is single-cycle MMIO");
        $display("ALL cxltee_attestation_fw_mmio TESTS PASSED");
        $finish;
    end
endmodule
