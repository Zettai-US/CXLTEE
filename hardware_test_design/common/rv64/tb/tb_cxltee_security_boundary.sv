`timescale 1ns/1ps

module tb_cxltee_security_boundary;
    logic clk = 0;
    logic rst_n = 0;
    logic boot_policy_rst_n = 0;
    always #5 clk <= ~clk;

    logic boot_mmio_wr_en;
    logic [7:0] boot_mmio_addr;
    logic [31:0] boot_mmio_wdata;
    logic [31:0] boot_mmio_rdata;
    logic root_of_trust_ready;
    logic runtime_measurement_valid, debug_policy_ok, attestation_authorized;
    logic session_ready, session_revoke, external_fatal_error;
    logic iopmp_cfg_write;
    logic [1:0] iopmp_cfg_index;
    logic iopmp_cfg_entry_enable;
    logic iopmp_cfg_allow_read, iopmp_cfg_allow_write;
    logic [63:0] iopmp_cfg_base, iopmp_cfg_limit;
    logic [15:0] iopmp_cfg_source_mask;
    logic iopmp_cfg_lock;
    logic key_install_valid, key_install_producer;
    logic key_install_direction, key_install_next;
    logic [255:0] key_install_data;
    logic key_install_accepted;
    logic key_rotate_valid, key_rotate_producer;
    logic key_rotate_direction, key_rotate_accepted;
    logic key_rotation_error;
    logic kdf_seed_valid, kdf_derive_valid, kdf_clear_error;
    logic [255:0] kdf_seed_data;
    logic kdf_seeded, kdf_busy, kdf_done, kdf_operation_error;
    logic kdf_seed_accepted, kdf_derive_accepted;
    logic [31:0] kdf_generation;
    logic crypto_direction;
    logic [255:0] active_key_to_crypto;
    logic active_key_valid;
    logic [255:0] active_tx_key, active_rx_key;
    logic active_tx_valid, active_rx_valid;
    logic [255:0] active_producer_key;
    logic active_producer_valid, gpu_keys_ready;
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
    logic scrub_request, scrub_epoch, scrub_done, scrub_ack_epoch;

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

    task automatic install_key(input logic producer, input logic direction,
                               input logic [255:0] key);
        @(negedge clk);
        key_install_producer = producer;
        key_install_direction = direction;
        key_install_next = 0;
        key_install_data = key;
        key_install_valid = 1;
        @(negedge clk);
        key_install_valid = 0;
        key_install_producer = 0;
        key_install_data = '0;
    endtask

    task automatic request_and_wait_for_grant(input logic is_write);
        @(negedge clk);
        req_valid = 1'b1;
        req_write = is_write;
        req_source = 4'd2;
        req_address = 64'h1000;
        req_length_bytes = 32'd64;
        #1;
        check(!request_grant && request_deny,
              "new request is denied while classification starts");
        @(posedge clk); #1;
        check(!request_grant && request_deny,
              "request capture edge does not grant early");
        @(negedge clk);
        req_valid = 1'b0;
        req_source = '1;
        req_address = '1;
        req_length_bytes = '0;
        @(posedge clk); #1;
        check(!request_grant && !request_deny,
              "registered delta stage does not grant early");
        @(posedge clk); #1;
        check(!request_grant && !request_deny,
              "registered end-address stage does not grant early");
        @(posedge clk); #1;
        check(request_grant && !request_deny,
              "boundary publishes grant only at N+3 decision");
    endtask

    task automatic check_request_decision_clears;
        @(posedge clk); #1;
        check(!request_grant && !request_deny,
              "boundary grant pulse clears after its decision cycle");
    endtask

    initial begin
        boot_mmio_wr_en = 0; boot_mmio_addr = 0; boot_mmio_wdata = 0;
        root_of_trust_ready = 1;
        runtime_measurement_valid = 0; debug_policy_ok = 0;
        attestation_authorized = 0; session_ready = 0; session_revoke = 0;
        external_fatal_error = 0;
        iopmp_cfg_write = 0; iopmp_cfg_index = 0;
        iopmp_cfg_entry_enable = 1; iopmp_cfg_base = 64'h1000;
        iopmp_cfg_allow_read = 1; iopmp_cfg_allow_write = 1;
        iopmp_cfg_limit = 64'h1fff; iopmp_cfg_source_mask = 16'h0004;
        iopmp_cfg_lock = 0;
        key_install_valid = 0; key_install_producer = 0;
        key_install_direction = 0;
        key_install_next = 0; key_install_data = '0;
        key_rotate_valid = 0; key_rotate_producer = 0;
        key_rotate_direction = 0;
        kdf_seed_valid = 0; kdf_seed_data = 0;
        kdf_derive_valid = 0; kdf_clear_error = 0;
        crypto_direction = 0;
        req_valid = 1; req_source = 2; req_address = 64'h1000;
        req_write = 0;
        req_length_bytes = 64;
        scrub_request = 0;
        scrub_epoch = 0;

        repeat (2) @(negedge clk);
        rst_n = 1;
        boot_policy_rst_n = 1;
        #1;
        check(policy_state == 0 && security_zeroize && request_deny,
              "reset holds keys and data path closed");
        boot_mmio_addr = 8'h80;
        #1;
        check(boot_mmio_rdata == 0 && policy_error == 0 &&
              !key_rotate_accepted,
              "reset status reports no hidden authority");
        req_valid = 0;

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

        install_key(0, 0, 256'haaaa);
        check(!key_install_accepted && !keys_ready,
              "key install before attestation is refused");

        attestation_authorized = 1;
        install_key(0, 0, 256'haaaa);
        install_key(0, 1, 256'hbbbb);
        check(gpu_keys_ready && !keys_ready &&
              active_key_to_crypto == 256'haaaa &&
              active_tx_valid && active_rx_valid &&
              active_tx_key == 256'haaaa && active_rx_key == 256'hbbbb,
              "GPU pair alone cannot satisfy cross-domain key readiness");
        install_key(1, 0, 256'hcccc);
        check(keys_ready && active_producer_valid &&
              active_producer_key == 256'hcccc,
              "producer/TD ingress key completes distinct key domains");
        session_ready = 1;
        repeat (2) @(negedge clk);
        #1;
        check(policy_state == 4 && bulk_data_enable,
              "complete evidence enters RUN");
        request_and_wait_for_grant(1'b1);
        check_request_decision_clears();
        request_and_wait_for_grant(1'b0);

        session_revoke = 1;
        #1;
        check(!request_grant && security_zeroize,
              "revocation immediately removes an active grant pulse");
        req_valid = 1;
        #1;
        check(request_deny,
              "revocation immediately denies a live request");
        req_valid = 0;
        @(posedge clk); #1;
        @(negedge clk);
        session_revoke = 0;
        #1;
        check(policy_state == 3 && !keys_ready && !active_key_valid,
              "revocation returns to policy lock and zeroizes keys");
        check(!active_tx_valid && !active_rx_valid &&
              !active_producer_valid && active_producer_key == '0 &&
              active_tx_key == '0 && active_rx_key == '0,
              "revocation zeroizes explicit TX and RX vault outputs");

        attestation_authorized = 1;
        install_key(0, 0, 256'h1111);
        install_key(0, 1, 256'h2222);
        install_key(1, 0, 256'h3333);
        check(keys_ready, "all three direct vault domains preload for scrub");

        scrub_epoch = 1;
        repeat (2) @(negedge clk);
        check(!scrub_done && scrub_ack_epoch == 0 && !request_grant &&
              !keys_ready && !gpu_keys_ready && !active_key_valid &&
              !active_tx_valid && !active_rx_valid &&
              !active_producer_valid && active_key_to_crypto == 0 &&
              active_tx_key == 0 && active_rx_key == 0 &&
              active_producer_key == 0 &&
              dut.u_key_vault.tx_active_key != 0 &&
              dut.u_key_vault.rx_active_key != 0 &&
              dut.u_ingress_key_vault.active_key_q != 0,
              "security-boundary epoch mismatch masks live keys before local scrub");
        force dut.u_cc_fabric_kdf.scrub_request = 1'b0;
        scrub_request = 1;
        repeat (5) @(negedge clk);
        check(dut.gpu_vault_scrub_done && dut.ingress_vault_scrub_done &&
              !scrub_done && scrub_ack_epoch == 0,
              "one withheld security client blocks aggregate ack");
        release dut.u_cc_fabric_kdf.scrub_request;
        repeat (5) @(negedge clk);
        check(scrub_done && scrub_ack_epoch == 1,
              "security aggregate acknowledges only all matching clients");
        check(!keys_ready && !active_tx_valid && !active_rx_valid &&
              !active_producer_valid &&
              dut.u_key_vault.tx_active_key == 0 &&
              dut.u_key_vault.rx_active_key == 0 &&
              dut.u_ingress_key_vault.active_key_q == 0 &&
              dut.u_cc_fabric_kdf.seed == 0,
              "security aggregate ack follows exact child erasure");
        repeat (3) @(negedge clk);
        check(scrub_done && scrub_ack_epoch == 1,
              "held security scrub request is idempotent");

        $display("ALL cxltee_security_boundary TESTS PASSED");
        $finish;
    end
endmodule
