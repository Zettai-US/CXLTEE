`timescale 1ns/1ps

module tb_cxltee_security_boundary;
    logic clk = 0;
    logic rst_n = 0;
    always #5 clk <= ~clk;

    logic boot_mmio_wr_en;
    logic [7:0] boot_mmio_addr;
    logic [31:0] boot_mmio_wdata;
    logic [31:0] boot_mmio_rdata;
    logic runtime_measurement_valid, debug_policy_ok, attestation_authorized;
    logic session_ready, session_revoke, external_fatal_error;
    logic iopmp_cfg_write;
    logic [1:0] iopmp_cfg_index;
    logic iopmp_cfg_entry_enable;
    logic iopmp_cfg_allow_read, iopmp_cfg_allow_write;
    logic [63:0] iopmp_cfg_base, iopmp_cfg_limit;
    logic [15:0] iopmp_cfg_source_mask;
    logic iopmp_cfg_lock;
    logic key_install_valid, key_install_direction, key_install_next;
    logic [255:0] key_install_data;
    logic key_install_accepted;
    logic key_rotate_valid, key_rotate_direction, key_rotate_accepted;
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

    cxltee_security_boundary dut (.*);

    task automatic check(input logic condition, input string name);
        if (!condition) begin $error("FAIL: %s", name); $fatal(1); end
        $display("PASS: %s", name);
    endtask

    task automatic command(input logic [7:0] value);
        @(negedge clk);
        boot_mmio_addr = 8'h84;
        boot_mmio_wdata = {24'h0, value};
        boot_mmio_wr_en = 1;
        @(negedge clk);
        boot_mmio_wr_en = 0;
        @(negedge clk);
    endtask

    task automatic install_key(input logic direction, input logic [255:0] key);
        @(negedge clk);
        key_install_direction = direction;
        key_install_next = 0;
        key_install_data = key;
        key_install_valid = 1;
        @(negedge clk);
        key_install_valid = 0;
        key_install_data = '0;
    endtask

    initial begin
        boot_mmio_wr_en = 0; boot_mmio_addr = 0; boot_mmio_wdata = 0;
        runtime_measurement_valid = 0; debug_policy_ok = 0;
        attestation_authorized = 0; session_ready = 0; session_revoke = 0;
        external_fatal_error = 0;
        iopmp_cfg_write = 0; iopmp_cfg_index = 0;
        iopmp_cfg_entry_enable = 1; iopmp_cfg_base = 64'h1000;
        iopmp_cfg_allow_read = 1; iopmp_cfg_allow_write = 1;
        iopmp_cfg_limit = 64'h1fff; iopmp_cfg_source_mask = 16'h0004;
        iopmp_cfg_lock = 0;
        key_install_valid = 0; key_install_direction = 0;
        key_install_next = 0; key_install_data = '0;
        key_rotate_valid = 0; key_rotate_direction = 0;
        crypto_direction = 0;
        req_valid = 1; req_source = 2; req_address = 64'h1000;
        req_write = 0;
        req_length_bytes = 64;

        repeat (2) @(negedge clk);
        rst_n = 1;
        #1;
        check(policy_state == 0 && security_zeroize && request_deny,
              "reset holds keys and data path closed");
        boot_mmio_addr = 8'h80;
        #1;
        check(boot_mmio_rdata == 0 && policy_error == 0 &&
              !key_rotate_accepted,
              "reset status reports no hidden authority");

        @(negedge clk); iopmp_cfg_write = 1;
        @(negedge clk); iopmp_cfg_write = 0; iopmp_cfg_lock = 1;
        @(negedge clk); iopmp_cfg_lock = 0;
        check(iopmp_locked, "Stage 1 locks IOPMP policy");

        command(8'h01);
        command(8'h02);
        runtime_measurement_valid = 1;
        debug_policy_ok = 1;
        command(8'h03);
        check(policy_state == 3 && control_plane_enable &&
              runtime_exec_enable && !bulk_data_enable,
              "verified runtime opens control plane only");

        install_key(0, 256'haaaa);
        check(!key_install_accepted && !keys_ready,
              "key install before attestation is refused");

        attestation_authorized = 1;
        install_key(0, 256'haaaa);
        install_key(1, 256'hbbbb);
        check(keys_ready && active_key_to_crypto == 256'haaaa,
              "attested session installs both active keys");
        session_ready = 1;
        repeat (2) @(negedge clk);
        #1;
        check(policy_state == 4 && bulk_data_enable,
              "complete evidence enters RUN");
        check(request_grant && !request_deny,
              "IOPMP grants only after complete trust chain");
        req_write = 1;
        #1;
        check(request_grant && !request_deny,
              "IOPMP grants configured write operation");

        session_revoke = 1;
        #1;
        check(!request_grant && request_deny && security_zeroize,
              "revocation combinationally closes data path");
        @(negedge clk);
        session_revoke = 0;
        #1;
        check(policy_state == 3 && !keys_ready && !active_key_valid,
              "revocation returns to policy lock and zeroizes keys");

        $display("ALL cxltee_security_boundary TESTS PASSED");
        $finish;
    end
endmodule
