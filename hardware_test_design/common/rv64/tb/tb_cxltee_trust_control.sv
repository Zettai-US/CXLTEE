`timescale 1ns/1ps

module tb_cxltee_trust_control;
    logic clk = 0, rst_n = 0;
    always #5 clk <= ~clk;
    logic boot_wr_en;
    logic [7:0] boot_addr;
    logic [31:0] boot_wdata, boot_rdata;
    logic trust_wr_en, trust_rd_en;
    logic [11:0] trust_addr;
    logic [31:0] trust_wdata, trust_rdata;
    logic [63:0] current_session_id;
    logic session_ready, session_revoke, external_fatal_error;
    logic crypto_direction;
    logic [255:0] active_key_to_crypto;
    logic active_key_valid;
    logic req_valid;
    logic req_write;
    logic [3:0] req_source;
    logic [63:0] req_address;
    logic [31:0] req_length_bytes;
    logic request_grant, request_deny;
    logic [2:0] policy_state;
    logic [7:0] policy_error;
    logic control_plane_enable, bulk_data_enable, runtime_exec_enable;
    logic security_zeroize, iopmp_locked, keys_ready;
    logic [383:0] runtime_measurement_digest;
    logic [31:0] runtime_security_version;
    logic [63:0] authorized_session_id;
    logic [11:0] attest_host_address, attest_fw_address;
    logic attest_host_write, attest_host_read;
    logic attest_fw_write, attest_fw_read;
    logic [63:0] attest_host_writedata, attest_host_readdata;
    logic [63:0] attest_fw_writedata, attest_fw_readdata;
    logic [7:0] attest_host_byteenable, attest_fw_byteenable;
    logic attest_host_waitrequest, attest_host_readdatavalid;
    logic attest_fw_waitrequest, attest_fw_readdatavalid;

    localparam logic [2:0] POLICY_LOCKED = 3'd3;
    localparam logic [2:0] RUN = 3'd4;

    cxltee_trust_control dut (.*);

    task automatic check(input logic condition, input string name);
        if (!condition) begin $error("FAIL: %s", name); $fatal(1); end
        $display("PASS: %s", name);
    endtask
    task automatic boot_command(input logic [7:0] command);
        @(negedge clk); boot_addr = 8'h84;
        boot_wdata = {24'h0, command}; boot_wr_en = 1;
        @(negedge clk); boot_wr_en = 0;
        repeat (2) @(negedge clk);
    endtask
    task automatic trust_write(input logic [11:0] a, input logic [31:0] d);
        @(negedge clk); trust_addr = a; trust_wdata = d; trust_wr_en = 1;
        @(negedge clk); trust_wr_en = 0;
        repeat (2) @(negedge clk);
    endtask
    task automatic install_key(input logic direction, input logic [31:0] seed);
        for (int i = 0; i < 8; i++)
            trust_write(12'h200 + 12'(i*4), seed + 32'(i));
        trust_write(12'h220, {29'h0, 1'b0, direction, 1'b1});
    endtask
    task automatic host_mailbox_write(input logic [11:0] a,
                                      input logic [63:0] d);
        @(negedge clk); attest_host_address = a;
        attest_host_writedata = d; attest_host_write = 1;
        do @(posedge clk); while (attest_host_waitrequest);
        @(negedge clk); attest_host_write = 0;
    endtask
    task automatic host_mailbox_read(input logic [11:0] a,
                                     output logic [63:0] d);
        @(negedge clk); attest_host_address = a; attest_host_read = 1;
        @(posedge clk); #1;
        d = attest_host_readdata;
        check(attest_host_readdatavalid, "host mailbox read completes");
        @(negedge clk); attest_host_read = 0;
    endtask
    task automatic fw_mailbox_write(input logic [11:0] a,
                                    input logic [63:0] d);
        @(negedge clk); attest_fw_address = a;
        attest_fw_writedata = d; attest_fw_write = 1;
        @(negedge clk); attest_fw_write = 0;
    endtask
    task automatic fw_mailbox_read(input logic [11:0] a,
                                   output logic [63:0] d);
        attest_fw_address = a; attest_fw_read = 1; #1;
        d = attest_fw_readdata;
        check(attest_fw_readdatavalid, "firmware mailbox read completes");
        attest_fw_read = 0;
    endtask

    initial begin
        boot_wr_en = 0; boot_addr = 0; boot_wdata = 0;
        trust_wr_en = 0; trust_rd_en = 0; trust_addr = 0; trust_wdata = 0;
        current_session_id = 64'h1122334455667788;
        session_ready = 0; session_revoke = 0; external_fatal_error = 0;
        crypto_direction = 0;
        req_valid = 0; req_source = 2; req_address = 64'h1000;
        req_write = 0;
        req_length_bytes = 64;
        attest_host_address = 0; attest_host_write = 0; attest_host_read = 0;
        attest_host_writedata = 0; attest_host_byteenable = 8'hff;
        attest_fw_address = 0; attest_fw_write = 0; attest_fw_read = 0;
        attest_fw_writedata = 0; attest_fw_byteenable = 8'hff;
        repeat (2) @(negedge clk); rst_n = 1;

        host_mailbox_write(12'h000, 64'hdeadbeefcafef00d);
        host_mailbox_write(12'hf00, 8);
        host_mailbox_write(12'hf08, 1);
        begin
            logic [63:0] value;
            fw_mailbox_read(12'hff0, value);
            check(value[1:0] == 0,
                  "RESET_LOCKED suppresses attestation courier ownership");
        end

        boot_command(8'h01);
        boot_command(8'h02);

        for (int i = 0; i < 12; i++)
            trust_write(12'h100 + 12'(i*4), 32'h5000 + 32'(i));
        trust_write(12'h130, 32'd11);
        trust_write(12'h134, 32'b111);

        trust_write(12'h180, 0);
        trust_write(12'h184, 7);
        trust_write(12'h188, 32'h00001000);
        trust_write(12'h18c, 0);
        trust_write(12'h190, 32'h00001fff);
        trust_write(12'h194, 0);
        trust_write(12'h198, 32'h00000004);
        trust_write(12'h19c, 1);
        trust_write(12'h19c, 2);
        check(iopmp_locked, "Stage 1 locks a valid IOPMP policy");

        boot_command(8'h03);
        check(policy_state == POLICY_LOCKED && control_plane_enable &&
              !bulk_data_enable,
              "verified boot reaches control-plane-only state");
        check(runtime_measurement_digest[31:0] == 32'h5000 &&
              runtime_security_version == 11,
              "policy retains measured runtime identity");

        repeat (482) @(posedge clk);
        host_mailbox_write(12'h000, 64'h0807060504030201);
        host_mailbox_write(12'hf00, 8);
        host_mailbox_write(12'hf08, 1);
        begin
            logic [63:0] value;
            fw_mailbox_read(12'hff0, value);
            check(value[0], "POLICY_LOCKED enables H2D control traffic");
            fw_mailbox_read(12'h000, value);
            check(value == 64'h0807060504030201,
                  "Rocket receives host-couriered opaque response bytes");
        end
        fw_mailbox_write(12'hf10, 1);
        fw_mailbox_write(12'h000, 64'h8877665544332211);
        fw_mailbox_write(12'hf18, 8);
        fw_mailbox_write(12'hf20, 1);
        begin
            logic [63:0] value;
            host_mailbox_read(12'hff0, value);
            check(value[1], "Rocket publishes D2H opaque request");
            host_mailbox_read(12'h000, value);
            check(value == 64'h8877665544332211,
                  "host courier reads Rocket request bytes");
        end
        host_mailbox_write(12'hf20, 1);

        trust_write(12'h138, 32'h55667788);
        trust_write(12'h13c, 32'h11223344);
        trust_write(12'h140, 3);
        check(authorized_session_id == current_session_id,
              "GPU authorization is bound to active session");

        install_key(0, 32'ha1000000);
        install_key(1, 32'hb2000000);
        session_ready = 1;
        repeat (2) @(negedge clk);
        check(policy_state == RUN && bulk_data_enable && keys_ready,
              "both keys and session readiness enter RUN");

        req_valid = 1; #1;
        check(request_grant && !request_deny,
              "RUN grants the configured source and range");
        req_write = 1; #1;
        check(request_grant && !request_deny,
              "RUN independently grants configured writes");
        req_write = 0;
        req_source = 3; #1;
        check(!request_grant && request_deny,
              "wrong source remains denied in RUN");
        req_source = 2; req_address = 64'h1ff0; req_length_bytes = 32; #1;
        check(!request_grant && request_deny,
              "cross-boundary request remains denied in RUN");
        req_valid = 0;

        crypto_direction = 0; #1;
        check(active_key_valid && active_key_to_crypto[31:0] == 32'ha1000000,
              "TX key is visible only on dedicated crypto output");
        crypto_direction = 1; #1;
        check(active_key_valid && active_key_to_crypto[31:0] == 32'hb2000000,
              "RX key is direction-isolated on crypto output");

        host_mailbox_write(12'h000, 64'h0102030405060708);
        host_mailbox_write(12'hf00, 8);
        host_mailbox_write(12'hf08, 1);
        begin
            logic [63:0] value;
            fw_mailbox_read(12'hff0, value);
            check(value[0], "RUN may carry control traffic alongside bulk data");
        end

        @(negedge clk); session_revoke = 1;
        @(negedge clk); session_revoke = 0;
        repeat (2) @(negedge clk);
        check(!bulk_data_enable && !keys_ready && !active_key_valid &&
              authorized_session_id == 0,
              "revoke removes admission, authorization, and keys");
        begin
            logic [63:0] value;
            fw_mailbox_read(12'hff0, value);
            check(value[1:0] == 0,
                  "revoke also removes attestation mailbox ownership");
            fw_mailbox_read(12'h000, value);
            check(value == 0, "revoke masks pending courier bytes immediately");
        end

        $display("ALL cxltee_trust_control TESTS PASSED");
        $finish;
    end
endmodule
