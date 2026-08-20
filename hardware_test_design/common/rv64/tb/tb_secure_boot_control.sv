`timescale 1ns/1ps

module tb_secure_boot_control;
    localparam logic [2:0] RESET_LOCKED   = 3'd0;
    localparam logic [2:0] STAGE1_RUNNING = 3'd1;
    localparam logic [2:0] RUNTIME_VERIFY = 3'd2;
    localparam logic [2:0] POLICY_LOCKED  = 3'd3;
    localparam logic [2:0] RUN            = 3'd4;
    localparam logic [2:0] FAIL_STOP      = 3'd5;

    localparam logic [7:0] BOOT_STATE   = 8'h80;
    localparam logic [7:0] BOOT_COMMAND = 8'h84;
    localparam logic [7:0] BOOT_STATUS  = 8'h88;
    localparam logic [7:0] BOOT_ERROR   = 8'h8c;

    logic clk = 1'b0;
    logic rst_n = 1'b0;
    logic mmio_wr_en = 1'b0;
    logic [7:0] mmio_addr = '0;
    logic [31:0] mmio_wdata = '0;
    logic [31:0] mmio_rdata;
    logic root_of_trust_ready = 1'b0;
    logic runtime_measurement_valid = 1'b0;
    logic iopmp_locked = 1'b0;
    logic debug_policy_ok = 1'b0;
    logic attestation_authorized = 1'b0;
    logic keys_valid = 1'b0;
    logic session_ready = 1'b0;
    logic session_revoke = 1'b0;
    logic fatal_security_error = 1'b0;
    logic [2:0] policy_state;
    logic [7:0] error_code;
    logic control_plane_enable;
    logic bulk_data_enable;
    logic runtime_exec_enable;
    logic zeroize;

    /* verilator lint_off BLKSEQ */
    always #5 clk = ~clk;
    /* verilator lint_on BLKSEQ */

    secure_boot_control dut (
        .clk(clk),
        .rst_n(rst_n),
        .mmio_wr_en(mmio_wr_en),
        .mmio_addr(mmio_addr),
        .mmio_wdata(mmio_wdata),
        .mmio_rdata(mmio_rdata),
        .root_of_trust_ready(root_of_trust_ready),
        .runtime_measurement_valid(runtime_measurement_valid),
        .iopmp_locked(iopmp_locked),
        .debug_policy_ok(debug_policy_ok),
        .attestation_authorized(attestation_authorized),
        .keys_valid(keys_valid),
        .session_ready(session_ready),
        .session_revoke(session_revoke),
        .fatal_security_error(fatal_security_error),
        .policy_state(policy_state),
        .error_code(error_code),
        .control_plane_enable(control_plane_enable),
        .bulk_data_enable(bulk_data_enable),
        .runtime_exec_enable(runtime_exec_enable),
        .zeroize(zeroize)
    );

    task automatic tick;
        @(posedge clk);
        #1;
    endtask

    task automatic reset_dut;
        rst_n = 1'b0;
        mmio_wr_en = 1'b0;
        mmio_addr = '0;
        mmio_wdata = '0;
        root_of_trust_ready = 1'b0;
        runtime_measurement_valid = 1'b0;
        iopmp_locked = 1'b0;
        debug_policy_ok = 1'b0;
        attestation_authorized = 1'b0;
        keys_valid = 1'b0;
        session_ready = 1'b0;
        session_revoke = 1'b0;
        fatal_security_error = 1'b0;
        repeat (2) tick();
        rst_n = 1'b1;
        tick();
    endtask

    task automatic mmio_write(input logic [7:0] address,
                              input logic [31:0] value);
        @(negedge clk);
        mmio_addr = address;
        mmio_wdata = value;
        mmio_wr_en = 1'b1;
        tick();
        @(negedge clk);
        mmio_wr_en = 1'b0;
        mmio_wdata = '0;
        tick();
    endtask

    task automatic mmio_read(input logic [7:0] address,
                             output logic [31:0] value);
        mmio_addr = address;
        #1;
        value = mmio_rdata;
    endtask

    task automatic expect_state(input logic [2:0] expected,
                                input string label_text);
        logic [31:0] value;
        mmio_read(BOOT_STATE, value);
        if (value !== {29'h0, expected} || policy_state !== expected)
            $fatal(1, "%s: CSR=%0d direct=%0d expected=%0d",
                   label_text, value[2:0], policy_state, expected);
        $display("PASS: %s", label_text);
    endtask

    initial begin
        logic [31:0] value;

        reset_dut();
        expect_state(RESET_LOCKED, "state CSR reports reset lock");
        mmio_read(BOOT_STATUS, value);
        if (value !== 32'h0000_0001)
            $fatal(1, "reset status mismatch: %08x", value);
        if (!zeroize || control_plane_enable || bulk_data_enable ||
            runtime_exec_enable)
            $fatal(1, "direct reset outputs disagree with status CSR");
        $display("PASS: reset status exposes zeroize only");

        mmio_write(BOOT_STATE, 32'hffff_ffff);
        expect_state(RESET_LOCKED, "state CSR ignores writes");
        mmio_write(BOOT_ERROR, 32'hffff_ffff);
        mmio_read(BOOT_ERROR, value);
        if (value != 32'h0 || error_code != 8'h0)
            $fatal(1, "error CSR was writable");
        $display("PASS: error CSR is read-only");

        mmio_write(BOOT_COMMAND, 32'h0000_0001);
        expect_state(STAGE1_RUNNING,
                     "Stage 1 starts while SDM evidence is still unqualified");
        mmio_read(BOOT_STATUS, value);
        if (value != 32'h0000_0001 || !zeroize ||
            control_plane_enable || bulk_data_enable || runtime_exec_enable)
            $fatal(1, "pre-attestation Stage 1 status mismatch: %08x", value);
        $display("PASS: Stage 1 can attest SDM while all admission stays closed");
        mmio_write(BOOT_COMMAND, 32'h0000_0002);
        expect_state(RUNTIME_VERIFY,
                     "BEGIN_VERIFY does not require a pre-existing root");

        reset_dut();
        mmio_write(BOOT_COMMAND, 32'h0000_0001);
        expect_state(STAGE1_RUNNING, "ENTER_STAGE1 crosses MMIO exactly once");
        mmio_write(BOOT_COMMAND, 32'h0000_0002);
        expect_state(RUNTIME_VERIFY, "BEGIN_VERIFY crosses MMIO exactly once");

        root_of_trust_ready = 1'b1;
        runtime_measurement_valid = 1'b1;
        iopmp_locked = 1'b1;
        debug_policy_ok = 1'b1;
        mmio_write(BOOT_COMMAND, 32'h0000_0003);
        expect_state(POLICY_LOCKED, "RUNTIME_VERIFIED crosses MMIO");
        mmio_read(BOOT_STATUS, value);
        if (value !== 32'h0000_0016)
            $fatal(1, "POLICY_LOCKED status mismatch: %08x", value);
        if (!control_plane_enable || bulk_data_enable ||
            !runtime_exec_enable || zeroize)
            $fatal(1, "direct policy-lock outputs disagree with status CSR");
        $display("PASS: policy lock exposes execute and control only");

        attestation_authorized = 1'b1;
        keys_valid = 1'b1;
        session_ready = 1'b1;
        tick();
        expect_state(RUN, "ready policy enters RUN");
        mmio_read(BOOT_STATUS, value);
        if (value !== 32'h0000_001e)
            $fatal(1, "RUN status mismatch: %08x", value);
        if (!control_plane_enable || !bulk_data_enable ||
            !runtime_exec_enable || zeroize)
            $fatal(1, "direct RUN outputs disagree with status CSR");
        $display("PASS: RUN status exposes bulk admission");

        root_of_trust_ready = 1'b0;
        #1;
        if (control_plane_enable || bulk_data_enable || runtime_exec_enable)
            $fatal(1, "SDM root loss did not remove admission immediately");
        tick();
        expect_state(FAIL_STOP, "SDM root loss is visible through MMIO state");

        reset_dut();
        mmio_write(BOOT_COMMAND, 32'h0000_0001);
        mmio_write(BOOT_COMMAND, 32'h0000_0002);
        root_of_trust_ready = 1'b1;
        runtime_measurement_valid = 1'b1;
        iopmp_locked = 1'b1;
        debug_policy_ok = 1'b1;
        mmio_write(BOOT_COMMAND, 32'h0000_0003);
        attestation_authorized = 1'b1;
        keys_valid = 1'b1;
        session_ready = 1'b1;
        tick();

        keys_valid = 1'b0;
        #1;
        mmio_read(BOOT_STATUS, value);
        if (value[3] || bulk_data_enable)
            $fatal(1, "bulk status remained set after key loss");
        tick();
        expect_state(POLICY_LOCKED, "key loss is visible through MMIO state");

        mmio_write(BOOT_COMMAND, 32'h0000_0055);
        expect_state(FAIL_STOP, "invalid post-verify command fails closed");
        mmio_read(BOOT_ERROR, value);
        if (value != 32'h1 || error_code != 8'h1 || !zeroize)
            $fatal(1, "wrong transition error: %08x", value);
        mmio_read(8'h90, value);
        if (value != 32'h0) $fatal(1, "unknown CSR did not read zero");
        $display("PASS: unknown CSR reads zero");

        $display("ALL secure_boot_control TESTS PASSED");
        $finish;
    end
endmodule
