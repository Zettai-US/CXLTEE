`timescale 1ns/1ps

module tb_cxltee_rocket_security_island;
    logic clk = 1'b0;
    logic sys_rst_n = 1'b0;
    logic teardown_epoch;
    logic fw_quiesce_request;
    logic rocket_stop_new_axi;
    logic rocket_local_reset_request;
    logic private_scrub_request;
    logic restart_release_request;
    logic pre_reset_fault;
    logic post_reset_fault;
    logic fw_ack_valid, fw_ack_epoch;
    logic [1:0] axi_accept, axi_retire, mmio_accept, mmio_retire;
    logic [1:0] converter_accept, converter_retire;
    logic stage1_done, stage1_epoch, workspace_done, workspace_epoch;
    logic fabric_done, fabric_epoch;
    logic boot_reset_locked, zeroized_proof, runtime_reload_lock_rearmed;
    logic measured_locked_ready, measured_epoch;
    logic firmware_quiesced_ack, firmware_quiesced_ack_epoch;
    logic rocket_initial_drain_done, rocket_initial_drain_ack_epoch;
    logic rocket_local_reset_observed, rocket_local_reset_ack_epoch;
    logic sys_scrub_done, sys_scrub_ack_epoch;
    logic restart_locked_ready, restart_locked_ready_epoch;
    logic restart_drain_done, restart_drain_ack_epoch;
    logic rocket_local_rst_n, rocket_uncore_rst_n, rocket_debug_rst_n;
    logic rocket_debug_jtag_rst_n, rocket_accept_enable;
    logic restart_quarantine_active, runtime_reload_authorized;
    logic [31:0] boot_generation;
    logic boot_generation_exhausted;
    logic [7:0] obligation_count;
    logic ip2hdm_reset_n = 1'b1, cxl_rst_n_sync = 1'b1;
    logic secure_writer_rst_n_sync = 1'b1, ip2cafu_avmm_rstn = 1'b1;
    logic mc_ipresetn = 1'b1, emif_reset_n = 1'b1, emif_cal_reset_n = 1'b1;

    always #5 clk = ~clk;

    cxltee_rocket_security_island #(.OBLIGATION_WIDTH(8)) dut (.*);

    logic [34:0] quarantine_awaddr, quarantine_araddr;
    logic quarantine_aw_allowed, quarantine_ar_allowed;
    logic root_refresh_phase;
    cxltee_restart_mmio_filter u_restart_mmio_filter (
        .awaddr(quarantine_awaddr), .araddr(quarantine_araddr),
        .root_refresh_phase(root_refresh_phase),
        .aw_allowed(quarantine_aw_allowed),
        .ar_allowed(quarantine_ar_allowed)
    );

    task automatic tick(input int n = 1);
        repeat (n) @(posedge clk);
    endtask

    task automatic defaults;
        begin
            teardown_epoch = 0; fw_quiesce_request = 0;
            rocket_stop_new_axi = 0; rocket_local_reset_request = 0;
            private_scrub_request = 0; restart_release_request = 0;
            pre_reset_fault = 0; post_reset_fault = 0;
            fw_ack_valid = 0; fw_ack_epoch = 0;
            axi_accept = 0; axi_retire = 0; mmio_accept = 0; mmio_retire = 0;
            converter_accept = 0; converter_retire = 0;
            stage1_done = 0; stage1_epoch = 0;
            workspace_done = 0; workspace_epoch = 0;
            fabric_done = 0; fabric_epoch = 0;
            boot_reset_locked = 0; zeroized_proof = 0;
            runtime_reload_lock_rearmed = 0;
            measured_locked_ready = 0; measured_epoch = 0;
        end
    endtask

    task automatic reset_dut;
        begin
            defaults(); sys_rst_n = 0; tick(3); sys_rst_n = 1; tick(2);
        end
    endtask

    task automatic accept_obligation(input int which);
        begin
            @(negedge clk);
            case (which)
                0: axi_accept = 1;
                1: mmio_accept = 1;
                default: converter_accept = 1;
            endcase
            tick(); @(negedge clk);
            axi_accept = 0; mmio_accept = 0; converter_accept = 0;
        end
    endtask

    task automatic retire_obligation(input int which);
        begin
            @(negedge clk);
            case (which)
                0: axi_retire = 1;
                1: mmio_retire = 1;
                default: converter_retire = 1;
            endcase
            tick(); @(negedge clk);
            axi_retire = 0; mmio_retire = 0; converter_retire = 0;
        end
    endtask

    task automatic test_reset_waits_for_matching_firmware_ack;
        reset_dut(); teardown_epoch = 1; fw_quiesce_request = 1;
        rocket_stop_new_axi = 1; rocket_local_reset_request = 1;
        fw_ack_valid = 1; fw_ack_epoch = 0; tick(2);
        if (firmware_quiesced_ack || !rocket_local_rst_n)
            $fatal(1, "wrong-epoch firmware ack advanced reset");
        fw_ack_epoch = 1; tick();
        if (!firmware_quiesced_ack || firmware_quiesced_ack_epoch != 1)
            $fatal(1, "matching firmware ack was not captured");
        fw_quiesce_request = 0; fw_ack_valid = 0;
        tick();
        if (rocket_local_rst_n)
            $fatal(1, "matching firmware ack did not permit drained reset");
    endtask

    task automatic test_reset_waits_for_all_accepted_axi_and_mmio_obligations;
        reset_dut(); teardown_epoch = 1;
        accept_obligation(0); accept_obligation(1); accept_obligation(2);
        fw_quiesce_request = 1; fw_ack_valid = 1; fw_ack_epoch = 1; tick(2);
        rocket_stop_new_axi = 1; rocket_local_reset_request = 1; tick();
        if (!rocket_local_rst_n || rocket_initial_drain_done)
            $fatal(1, "reset asserted with live obligations");
        retire_obligation(0); retire_obligation(1);
        if (!rocket_local_rst_n) $fatal(1, "reset asserted before converter drain");
        retire_obligation(2); tick(); @(negedge clk);
        if (rocket_local_rst_n || !rocket_local_reset_observed)
            $fatal(1, "reset not accepted after complete drain");
    endtask

    task automatic test_fw_timeout_faults_pre_reset_and_never_asserts_local_reset;
        reset_dut(); pre_reset_fault = 1; rocket_local_reset_request = 1; tick(2);
        if (!rocket_local_rst_n || rocket_local_reset_observed)
            $fatal(1, "pre-reset firmware fault asserted local reset");
    endtask

    task automatic test_axi_drain_timeout_faults_pre_reset_and_preserves_obligations;
        logic [7:0] accepted_count;
        reset_dut(); accept_obligation(0); rocket_stop_new_axi = 1;
        accepted_count = obligation_count;
        pre_reset_fault = 1; tick(2);
        if (accepted_count == 0 || obligation_count != accepted_count)
            $fatal(1, "pre-reset drain fault changed obligation %0d -> %0d",
                   accepted_count, obligation_count);
        if (!rocket_local_rst_n)
            $fatal(1, "pre-reset drain fault reset Rocket");
        repeat (accepted_count) retire_obligation(0);
        tick();
        if (obligation_count != 0)
            $fatal(1, "fault blocked legal retirement count=%0d axi=%0d retire=%0d",
                   obligation_count, dut.axi_obligations, axi_retire);
    endtask

    task automatic test_no_cache_clean_or_writeback_request;
        reset_dut();
        if (dut.cache_clean_request !== 1'b0 || dut.cache_writeback_request !== 1'b0)
            $fatal(1, "island requested cache clean/writeback");
    endtask

    task automatic enter_reset_scrub;
        begin
            teardown_epoch = 1; fw_quiesce_request = 1;
            fw_ack_valid = 1; fw_ack_epoch = 1; tick(2);
            rocket_stop_new_axi = 1;
            rocket_local_reset_request = 1; private_scrub_request = 1; tick(2);
            if (rocket_local_rst_n) $fatal(1, "local reset not asserted");
        end
    endtask

    task automatic test_local_reset_holds_through_both_walkers;
        reset_dut(); enter_reset_scrub();
        stage1_done = 1; stage1_epoch = 1; fabric_done = 1; fabric_epoch = 1;
        boot_reset_locked = 1; zeroized_proof = 1;
        restart_release_request = 1; tick(2);
        if (rocket_local_rst_n) $fatal(1, "reset released before workspace walker");
        workspace_done = 1; workspace_epoch = 1; tick(2);
        if (!rocket_local_rst_n || boot_generation != 1)
            $fatal(1, "reset not released after complete epoch proof");
        if (!restart_quarantine_active)
            $fatal(1, "restart quarantine not active after reset release");
        if (!runtime_reload_authorized)
            $fatal(1, "current-epoch Runtime reload was not authorized");
        measured_locked_ready = 1; measured_epoch = 1; tick();
        if (restart_locked_ready)
            $fatal(1, "locked-ready accepted before Runtime RX re-lock");
        runtime_reload_lock_rearmed = 1; tick();
        if (!restart_locked_ready || restart_locked_ready_epoch != 1)
            $fatal(1, "measured locked-ready was not epoch-qualified");
        tick();
        if (runtime_reload_authorized)
            $fatal(1, "Runtime reload authorization survived locked-ready");
    endtask

    task automatic test_boundary_drop_preserves_quarantine_until_fresh_evidence;
        reset_dut();
        release_to_quarantine();
        private_scrub_request = 0;
        restart_release_request = 0;
        runtime_reload_lock_rearmed = 1;
        tick(2);
        if (!restart_quarantine_active || !runtime_reload_authorized ||
            restart_locked_ready)
            $fatal(1, "boundary request drop collapsed restart quarantine");
        measured_locked_ready = 1;
        measured_epoch = 1;
        tick();
        if (!restart_locked_ready)
            $fatal(1, "fresh evidence did not complete retained restart epoch");
    endtask

    task automatic test_boot_generation_wrap_fails_closed;
        reset_dut();
        dut.boot_generation = 32'hffff_ffff;
        enter_reset_scrub();
        stage1_done = 1; stage1_epoch = 1;
        workspace_done = 1; workspace_epoch = 1;
        fabric_done = 1; fabric_epoch = 1;
        boot_reset_locked = 1; zeroized_proof = 1;
        restart_release_request = 1;
        tick(2);
        if (boot_generation != 32'hffff_ffff || !boot_generation_exhausted ||
            rocket_local_rst_n || restart_quarantine_active ||
            runtime_reload_authorized)
            $fatal(1, "boot generation wrapped or reopened after exhaustion");
    endtask

    task automatic test_walker_timeout_faults_post_reset_and_holds_local_reset;
        reset_dut(); enter_reset_scrub(); post_reset_fault = 1;
        restart_release_request = 1; stage1_done = 1; workspace_done = 1;
        fabric_done = 1; stage1_epoch = 1; workspace_epoch = 1; fabric_epoch = 1;
        boot_reset_locked = 1; zeroized_proof = 1;
        runtime_reload_lock_rearmed = 1; tick(2);
        if (rocket_local_rst_n) $fatal(1, "post-reset walker fault released reset");
    endtask

    task automatic release_to_quarantine;
        begin
            enter_reset_scrub(); stage1_done = 1; stage1_epoch = 1;
            workspace_done = 1; workspace_epoch = 1;
            fabric_done = 1; fabric_epoch = 1; boot_reset_locked = 1;
            zeroized_proof = 1;
            restart_release_request = 1; tick(2);
            rocket_stop_new_axi = 0;
        end
    endtask

    task automatic test_restart_timeout_stops_and_drains_before_reset_reassertion;
        reset_dut(); release_to_quarantine(); accept_obligation(0);
        restart_release_request = 0; rocket_stop_new_axi = 1; tick();
        if (!rocket_local_rst_n)
            $fatal(1, "restart requiesce reset with live work");
        if (restart_drain_done)
            $fatal(1, "restart drain falsely done with count=%0d",
                   obligation_count);
        retire_obligation(0); tick(); post_reset_fault = 1; tick();
        if (rocket_local_rst_n) $fatal(1, "safe drained restart fault did not hold reset");
    endtask

    task automatic test_restart_requiesce_never_resets_with_live_obligations;
        test_restart_timeout_stops_and_drains_before_reset_reassertion();
    endtask

    task automatic test_restart_drain_timeout_faults_pre_reset_and_never_asserts_local_reset;
        reset_dut(); release_to_quarantine(); accept_obligation(1);
        restart_release_request = 0; rocket_stop_new_axi = 1; pre_reset_fault = 1;
        tick(2);
        if (!rocket_local_rst_n || obligation_count != 1)
            $fatal(1, "restart-drain fault reset Rocket or discarded work: reset_n=%0b obligations=%0d axi=%0d mmio=%0d converter=%0d accept=%0b",
                   rocket_local_rst_n, obligation_count,
                   dut.axi_obligations, dut.mmio_obligations,
                   dut.converter_obligations, mmio_accept);
    endtask

    task automatic test_local_reset_targets_only_uncore_debug_and_debug_jtag;
        reset_dut(); enter_reset_scrub();
        if (rocket_uncore_rst_n || rocket_debug_rst_n || rocket_debug_jtag_rst_n)
            $fatal(1, "one of three local reset targets escaped reset");
    endtask

    task automatic test_teardown_never_drives_pf0_cxl_hdm_mc_or_emif_reset_sentinels;
        reset_dut(); enter_reset_scrub(); post_reset_fault = 1; tick(2);
        if (!(ip2hdm_reset_n && cxl_rst_n_sync && secure_writer_rst_n_sync &&
              ip2cafu_avmm_rstn && mc_ipresetn && emif_reset_n && emif_cal_reset_n))
            $fatal(1, "island affected a preserved reset sentinel");
    endtask

    task automatic expect_quarantine_write(
        input logic [34:0] address, input logic expected, input string name);
        quarantine_awaddr = address; #1;
        if (quarantine_aw_allowed !== expected)
            $fatal(1, "quarantine write policy mismatch: %s", name);
    endtask

    task automatic expect_quarantine_read(
        input logic [34:0] address, input logic expected, input string name);
        quarantine_araddr = address; #1;
        if (quarantine_ar_allowed !== expected)
            $fatal(1, "quarantine read policy mismatch: %s", name);
    endtask

    task automatic test_restart_quarantine_mmio_is_precise;
        root_refresh_phase = 1'b0;
        // Boot progression/status and the public generation/status reads.
        expect_quarantine_write(35'h4_7fff_0084, 1, "boot command");
        expect_quarantine_read(35'h4_7fff_0080, 1, "boot state");
        expect_quarantine_read(35'h4_7fff_0088, 1, "boot status");
        expect_quarantine_read(35'h4_7fff_0090, 1, "teardown status");
        expect_quarantine_read(35'h4_7fff_0098, 1, "boot generation");
        // Exact Runtime evidence and IOPMP ranges.
        expect_quarantine_write(35'h4_7fff_0100, 1, "measurement word");
        expect_quarantine_write(35'h4_7fff_0134, 1, "evidence commit");
        expect_quarantine_write(35'h4_7fff_0180, 1, "IOPMP index");
        expect_quarantine_write(35'h4_7fff_019c, 1, "IOPMP command");
        // Only the five SDM mailbox registers, with operation direction.
        expect_quarantine_write(35'h4_7ffe_0000, 1, "SDM command data");
        expect_quarantine_write(35'h4_7ffe_0004, 1, "SDM command EOP");
        expect_quarantine_read(35'h4_7ffe_0008, 1, "SDM command space");
        expect_quarantine_read(35'h4_7ffe_0014, 1, "SDM response data");
        expect_quarantine_read(35'h4_7ffe_0018, 1, "SDM response fill");

        expect_quarantine_write(35'h4_7fff_0094, 0, "old Runtime ack");
        expect_quarantine_write(35'h4_7fff_0138, 0, "session candidate");
        expect_quarantine_write(35'h4_7fff_0140, 0, "session commit");
        expect_quarantine_write(35'h4_7fff_0200, 0, "key staging");
        expect_quarantine_write(35'h4_7fff_0220, 0, "key command");
        expect_quarantine_write(35'h4_7fff_0240, 0, "KDF staging");
        expect_quarantine_write(35'h4_7fff_0260, 0, "KDF command");
        expect_quarantine_write(35'h4_7fff_0300, 0, "root candidate");
        expect_quarantine_write(35'h4_7fff_0334, 0, "root commit");
        expect_quarantine_write(35'h4_7fff_0040, 0, "session staging");
        expect_quarantine_read(35'h4_7fff_0224, 0, "key status");
        expect_quarantine_read(35'h4_7fff_0264, 0, "KDF status");
        expect_quarantine_write(35'h4_7ffe_0008, 0, "SDM read-only register");
        expect_quarantine_read(35'h4_7ffe_0000, 0, "SDM write-only register");
        expect_quarantine_write(35'h4_7fff_1084, 0, "boot-page alias");
        expect_quarantine_read(35'h4_7ffe_1018, 0, "SDM-page alias");
        expect_quarantine_write(35'h0_7fff_0084, 0,
                                "low-bit-identical trust aperture alias");
        expect_quarantine_read(35'h5_7ffe_0018, 0,
                               "low-bit-identical SDM aperture alias");
        expect_quarantine_read(35'h4_7ffd_0000, 0, "unrelated MMIO");

        root_refresh_phase = 1'b1;
        expect_quarantine_write(35'h4_7fff_0300, 1,
                                "refresh measurement candidate");
        expect_quarantine_write(35'h4_7fff_0330, 1,
                                "refresh policy candidate");
        expect_quarantine_write(35'h4_7fff_0334, 1,
                                "refresh commit");
        expect_quarantine_write(35'h4_7fff_0338, 1,
                                "refresh generation");
        expect_quarantine_write(35'h4_7ffe_0000, 1,
                                "refresh SDM command data");
        expect_quarantine_read(35'h4_7ffe_0014, 1,
                               "refresh SDM response data");
        expect_quarantine_read(35'h4_7fff_0000, 1,
                               "refresh trust status");
        expect_quarantine_read(35'h4_7fff_0338, 0,
                               "raw root-page alias remains unreadable");
        expect_quarantine_write(35'h4_7fff_0100, 0,
                                "runtime evidence closed in refresh phase");
        expect_quarantine_write(35'h4_7fff_0180, 0,
                                "IOPMP closed in refresh phase");
        expect_quarantine_write(35'h4_7fff_0138, 0,
                                "session closed in refresh phase");
        expect_quarantine_write(35'h4_7fff_0200, 0,
                                "key staging closed in refresh phase");
        expect_quarantine_write(35'h4_7fff_0240, 0,
                                "KDF staging closed in refresh phase");
        $display("PASS: restart quarantine uses an exact address/operation allowlist");
    endtask

    initial begin
        test_reset_waits_for_matching_firmware_ack();
        test_reset_waits_for_all_accepted_axi_and_mmio_obligations();
        test_fw_timeout_faults_pre_reset_and_never_asserts_local_reset();
        test_axi_drain_timeout_faults_pre_reset_and_preserves_obligations();
        test_no_cache_clean_or_writeback_request();
        test_local_reset_holds_through_both_walkers();
        test_boundary_drop_preserves_quarantine_until_fresh_evidence();
        test_boot_generation_wrap_fails_closed();
        test_walker_timeout_faults_post_reset_and_holds_local_reset();
        test_restart_timeout_stops_and_drains_before_reset_reassertion();
        test_restart_requiesce_never_resets_with_live_obligations();
        test_restart_drain_timeout_faults_pre_reset_and_never_asserts_local_reset();
        test_local_reset_targets_only_uncore_debug_and_debug_jtag();
        test_teardown_never_drives_pf0_cxl_hdm_mc_or_emif_reset_sentinels();
        test_restart_quarantine_mmio_is_precise();
        $display("tb_cxltee_rocket_security_island: PASS");
        $finish;
    end
endmodule
