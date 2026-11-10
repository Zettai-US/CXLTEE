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
    logic sdm_evidence_valid, configuration_authenticated;
    logic production_lifecycle, debug_locked;
    logic [383:0] configuration_measurement;
    logic [63:0] current_session_id;
    logic session_ready, session_revoke, external_fatal_error;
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
    logic [383:0] runtime_measurement_digest;
    logic [31:0] runtime_security_version;
    logic runtime_evidence_current, runtime_evidence_epoch;
    logic [63:0] authorized_session_id;
    logic root_of_trust_ready, sdm_evidence_seen, sdm_root_lost;
    logic [383:0] configuration_measurement_latched;
    logic root_refresh_authorized;
    logic [31:0] current_boot_generation;
    logic fresh_root_generation_valid;
    logic [31:0] fresh_root_generation;
    logic root_refresh_current, root_refresh_pending;
    logic iopmp_mirror_cfg_write;
    logic [1:0] iopmp_mirror_cfg_index;
    logic iopmp_mirror_entry_enable;
    logic iopmp_mirror_allow_read, iopmp_mirror_allow_write;
    logic [63:0] iopmp_mirror_base, iopmp_mirror_limit;
    logic [15:0] iopmp_mirror_source_mask;
    logic iopmp_mirror_lock;
    logic [11:0] attest_host_address, attest_fw_address;
    logic attest_host_write, attest_host_read;
    logic attest_fw_write, attest_fw_read;
    logic [63:0] attest_host_writedata, attest_host_readdata;
    logic [63:0] attest_fw_writedata, attest_fw_readdata;
    logic [7:0] attest_host_byteenable, attest_fw_byteenable;
    logic attest_host_waitrequest, attest_host_readdatavalid;
    logic attest_fw_waitrequest, attest_fw_readdatavalid;
    logic scrub_request, scrub_epoch;
    logic scrub_done, scrub_ack_epoch;
    logic teardown_reset_request, teardown_reset_epoch;
    logic teardown_reset_locked, teardown_reset_ack_epoch;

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
    task automatic trust_read(input logic [11:0] a,
                              output logic [31:0] d);
        trust_addr = a; trust_rd_en = 1; #1;
        d = trust_rdata;
        trust_rd_en = 0;
    endtask
    task automatic wait_kdf_completion(input logic expected_seed);
        logic [31:0] status;
        int cycles = 0;
        status = 0;
        while (!status[2] && cycles < 2000) begin
            @(negedge clk);
            trust_read(12'h264, status);
            cycles++;
        end
        check(status[2] && !status[3],
              "fabric KDF completes without a reported error");
        check(expected_seed ? status[4] : status[5],
              expected_seed ?
              "seed handoff completion is identified" :
              "derive completion is identified");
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

    task automatic request_and_wait(
        input logic [3:0] source,
        input logic is_write,
        input logic [63:0] address,
        input logic [31:0] length,
        input logic [3:0] mutated_source,
        input logic mutated_write,
        input logic [63:0] mutated_address,
        input logic [31:0] mutated_length,
        input logic expect_grant,
        input string verdict_name
    );
        @(negedge clk);
        req_source = source;
        req_write = is_write;
        req_address = address;
        req_length_bytes = length;
        req_valid = 1'b1;
        #1;
        check(!request_grant && request_deny,
              "pending trust-control request is immediately denied");
        @(posedge clk); #1;
        check(!request_grant && request_deny,
              "trust-control capture edge does not grant early");
        @(negedge clk);
        req_valid = 1'b0;
        req_source = mutated_source;
        req_write = mutated_write;
        req_address = mutated_address;
        req_length_bytes = mutated_length;
        @(posedge clk); #1;
        check(!request_grant && !request_deny &&
              !dut.u_boundary.iopmp_decision_valid,
              "trust-control delta stage is registered");
        @(posedge clk); #1;
        check(!request_grant && !request_deny &&
              !dut.u_boundary.iopmp_decision_valid,
              "trust-control end-address stage is registered");
        @(posedge clk); #1;
        check(dut.u_boundary.iopmp_decision_valid,
              "trust-control decision arrives at fixed N+3 edge");
        check(expect_grant ?
              (request_grant && !request_deny &&
               dut.u_boundary.iopmp_decision_grant) :
              (!request_grant && !request_deny &&
               dut.u_boundary.iopmp_decision_deny),
              verdict_name);
        @(posedge clk); #1;
        check(!request_grant && !request_deny &&
              !dut.u_boundary.iopmp_decision_valid,
              "trust-control decision pulse clears after one cycle");
    endtask

    initial begin
        boot_wr_en = 0; boot_addr = 0; boot_wdata = 0;
        trust_wr_en = 0; trust_rd_en = 0; trust_addr = 0; trust_wdata = 0;
        sdm_evidence_valid = 0; configuration_authenticated = 0;
        production_lifecycle = 0; debug_locked = 0;
        configuration_measurement = 0;
        root_refresh_authorized = 0;
        current_boot_generation = 0;
        current_session_id = 64'h1122334455667788;
        session_ready = 0; session_revoke = 0; external_fatal_error = 0;
        crypto_direction = 0;
        req_valid = 1; req_source = 2; req_address = 64'h1000;
        req_write = 0;
        req_length_bytes = 64;
        attest_host_address = 0; attest_host_write = 0; attest_host_read = 0;
        attest_host_writedata = 0; attest_host_byteenable = 8'hff;
        attest_fw_address = 0; attest_fw_write = 0; attest_fw_read = 0;
        attest_fw_writedata = 0; attest_fw_byteenable = 8'hff;
        scrub_request = 0; scrub_epoch = 0;
        teardown_reset_request = 0; teardown_reset_epoch = 0;
        repeat (2) @(negedge clk); rst_n = 1;
        #1;
        check(!request_grant && request_deny,
              "reset keeps a live trust-control request denied");
        req_valid = 0;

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
        check(policy_state == 2 && security_zeroize &&
              !control_plane_enable && !bulk_data_enable,
              "Stage 1 verifies evidence with keys zeroized and admission closed");

        for (int i = 0; i < 12; i++)
            trust_write(12'h300 + 12'(i*4), 32'hc001d00d);
        trust_write(12'h330, 32'h7);
        trust_write(12'h334, 32'h1);
        check(root_of_trust_ready && sdm_evidence_seen && !sdm_root_lost &&
              configuration_measurement_latched == {12{32'hc001d00d}},
              "Stage 1 SDM verification qualifies and binds the boot root");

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
        check(runtime_evidence_current && runtime_evidence_epoch == 0,
              "cold boot exports current Runtime evidence proof");

        current_boot_generation = 1;
        req_valid = 1;
        #1;
        check(root_of_trust_ready && root_refresh_pending &&
              !control_plane_enable && !bulk_data_enable &&
              !runtime_exec_enable && !request_grant && request_deny,
              "new generation stays closed while retained root boots Stage 1");
        req_valid = 0;
        root_refresh_authorized = 1;
        trust_write(12'h338, 32'd1);
        trust_write(12'h334, 32'h1);
        check(root_refresh_current && !root_refresh_pending &&
              fresh_root_generation_valid && fresh_root_generation == 1 &&
              control_plane_enable,
              "exact authorized refresh reopens only the current generation");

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

        for (int i = 0; i < 8; i++)
            trust_write(12'h240 + 12'(i*4),
                        32'h00010203 + 32'(i*32'h04040404));
        trust_write(12'h260, 1);
        wait_kdf_completion(1);
        trust_write(12'h260, 2);
        wait_kdf_completion(0);
        begin
            logic [31:0] generation;
            trust_read(12'h268, generation);
            check(generation == 1,
                  "first fabric-derived pair advances generation exactly once");
        end
        check(gpu_keys_ready && !keys_ready && !active_producer_valid,
              "GPU H2D/D2H derivation does not impersonate producer domain");
        for (int i = 0; i < 8; i++)
            trust_write(12'h200 + 12'(i*4),
                        32'hface0000 + 32'(i));
        trust_write(12'h220, 32'h9);
        check(active_producer_valid &&
              active_producer_key[255:224] == 32'hface0000 &&
              active_producer_key[31:0] == 32'hface0007 && keys_ready,
              "separate producer/TD key completes data-path key domains");
        session_ready = 1;
        repeat (2) @(negedge clk);
        check(policy_state == RUN && bulk_data_enable && keys_ready,
              "both keys and session readiness enter RUN");

        request_and_wait(4'd2, 1'b0, 64'h1000, 32'd64,
                         4'd3, 1'b1, 64'h1ff0, 32'd32, 1'b1,
                         "captured read grants despite live-input mutation");
        request_and_wait(4'd2, 1'b1, 64'h1100, 32'd16,
                         4'd3, 1'b0, 64'h0, 32'd0, 1'b1,
                         "RUN independently grants captured writes");
        request_and_wait(4'd3, 1'b0, 64'h1000, 32'd64,
                         4'd2, 1'b0, 64'h1000, 32'd64, 1'b0,
                         "captured wrong source remains denied in RUN");
        request_and_wait(4'd2, 1'b0, 64'h1ff0, 32'd32,
                         4'd2, 1'b0, 64'h1000, 32'd1, 1'b0,
                         "captured cross-boundary request remains denied");

        crypto_direction = 0; #1;
        check(active_key_valid && active_key_to_crypto ==
              256'he3f1fc594115791c7ad6176d02e696533329d4c7eb7fbad9a70882c246d8b794,
              "TX key exactly matches the independent NVIDIA-schedule vector");
        check(active_tx_valid && active_tx_key == active_key_to_crypto,
              "explicit TX vault output matches the selected TX key");
        crypto_direction = 1; #1;
        check(active_key_valid && active_key_to_crypto ==
              256'h6b7ac6d072e898c454c348459297ce32234b47cacdedf388267c20decc436456,
              "RX key exactly matches the independent NVIDIA-schedule vector");
        check(active_rx_valid && active_rx_key == active_key_to_crypto,
              "explicit RX vault output matches the selected RX key");

        host_mailbox_write(12'h000, 64'h0102030405060708);
        host_mailbox_write(12'hf00, 8);
        host_mailbox_write(12'hf08, 1);
        begin
            logic [63:0] value;
            fw_mailbox_read(12'hff0, value);
            check(value[0], "RUN may carry control traffic alongside bulk data");
        end

        force dut.u_attest_mailbox.scrub_epoch = 1'b0;
        req_valid = 1'b1;
        scrub_epoch = 1'b1;
        repeat (2) @(negedge clk);
        check(!scrub_done && scrub_ack_epoch == 1'b0 &&
              !request_grant && request_deny && !keys_ready &&
              !gpu_keys_ready && !active_key_valid &&
              !active_tx_valid && !active_rx_valid &&
              !active_producer_valid && active_key_to_crypto == 0 &&
              active_tx_key == 0 && active_rx_key == 0 &&
              active_producer_key == 0 &&
              dut.u_boundary.u_key_vault.tx_active_key != 0 &&
              dut.u_boundary.u_key_vault.rx_active_key != 0 &&
              dut.u_boundary.u_ingress_key_vault.active_key_q != 0,
              "trust aggregate epoch mismatch masks live keys before ack");
        scrub_request = 1'b1;
        repeat (20) @(negedge clk);
        check(dut.stage1_mmio_scrub_done && dut.evidence_scrub_done &&
              dut.attest_fw_scrub_done && dut.security_clients_scrub_done &&
              !scrub_done && scrub_ack_epoch == 1'b0,
              "withheld attestation mailbox blocks trust aggregate ack");
        release dut.u_attest_mailbox.scrub_epoch;
        repeat (500) @(negedge clk);
        check(scrub_done && scrub_ack_epoch == 1'b1,
              "trust aggregate acknowledges only all matching clients");
        check(!keys_ready && !active_tx_valid && !active_rx_valid &&
              !active_producer_valid && authorized_session_id == 0 &&
              dut.u_stage1_mmio.attested_session_lo == 0 &&
              dut.u_stage1_mmio.attested_session_hi == 0 &&
              dut.u_attest_mailbox.req_length == 0 &&
              dut.u_attest_mailbox.response_length == 0,
              "trust aggregate ack follows exact session-state erasure");
        check(runtime_measurement_digest[31:0] == 32'h5000 &&
              runtime_security_version == 11 && iopmp_locked &&
              configuration_measurement_latched == {12{32'hc001d00d}},
              "trust scrub preserves measurements, root, and locked IOPMP");
        check(!runtime_evidence_current,
              "retained Runtime evidence is not current after scrub");
        repeat (3) @(negedge clk);
        check(scrub_done && scrub_ack_epoch == 1'b1,
              "held trust scrub request is idempotent");
        scrub_request = 1'b0;

        @(negedge clk); req_valid = 1; session_revoke = 1; #1;
        check(!request_grant && request_deny && security_zeroize,
              "revocation immediately denies a live trust-control request");
        @(negedge clk); req_valid = 0; session_revoke = 0;
        repeat (2) @(negedge clk);
        check(!bulk_data_enable && !keys_ready && !active_key_valid &&
              !active_tx_valid && !active_rx_valid &&
              !active_producer_valid && active_producer_key == '0 &&
              active_tx_key == '0 && active_rx_key == '0 &&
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

        // A retained epoch-qualified request is the only local-reset path
        // permitted to return the boot policy to RESET_LOCKED.
        teardown_reset_request = 1'b1;
        repeat (3) @(negedge clk);
        check(policy_state == POLICY_LOCKED && !teardown_reset_locked,
              "same-epoch teardown request cannot reset live policy");
        teardown_reset_epoch = 1'b1;
        repeat (4) @(negedge clk);
        check(policy_state == 3'd0 && security_zeroize &&
              teardown_reset_locked && teardown_reset_ack_epoch == 1'b1,
              "new teardown epoch locally returns policy to RESET_LOCKED");
        teardown_reset_request = 1'b0;

        boot_command(8'h01);
        boot_command(8'h02);
        check(policy_state == 3'd2 && !runtime_evidence_current &&
              dut.runtime_measurement_valid && dut.debug_policy_ok,
              "restart reaches verify with retained but stale evidence");
        boot_command(8'h03);
        check(policy_state == 3'd5 && !runtime_exec_enable,
              "RUNTIME_VERIFIED cannot consume retained stale evidence");

        trust_write(12'h334, 32'h1);
        repeat (2) @(negedge clk);
        check(sdm_root_lost && policy_state == 3'd5 && security_zeroize,
              "a second root commit is sticky and fails the composed policy");

        $display("ALL cxltee_trust_control TESTS PASSED");
        $finish;
    end
endmodule
