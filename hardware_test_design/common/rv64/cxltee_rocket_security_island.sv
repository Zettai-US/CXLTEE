`timescale 1ns/1ps

// Restart quarantine admits only the bounded MMIO operations needed by
// immutable Stage 0 and measured Stage 1.  Operation direction is part of the
// policy so write-only SDM command ports cannot be read and status ports cannot
// be written.  Session, key, KDF, and unrelated MMIO remain closed.
module cxltee_restart_mmio_filter (
    input  logic [34:0] awaddr,
    input  logic [34:0] araddr,
    input  logic        root_refresh_phase,
    output logic        aw_allowed,
    output logic        ar_allowed
);
    localparam logic [22:0] TRUST_PAGE = 23'h47fff0;
    localparam logic [22:0] SDM_PAGE   = 23'h47ffe0;

    function automatic logic trust_write_allowed(input logic [11:0] addr);
        if (root_refresh_phase)
            trust_write_allowed = addr == 12'h084 ||
                ((addr >= 12'h300 && addr <= 12'h338) &&
                 addr[1:0] == 2'b00);
        else
            trust_write_allowed = addr == 12'h084 ||
                ((addr >= 12'h100 && addr <= 12'h134) &&
                 addr[1:0] == 2'b00) ||
                ((addr >= 12'h180 && addr <= 12'h19c) &&
                 addr[1:0] == 2'b00);
    endfunction

    function automatic logic trust_read_allowed(input logic [11:0] addr);
        trust_read_allowed = addr == 12'h000 || addr == 12'h080 ||
                             addr == 12'h088 || addr == 12'h08c ||
                             addr == 12'h090 || addr == 12'h098;
    endfunction

    function automatic logic sdm_write_allowed(input logic [11:0] addr);
        sdm_write_allowed = addr == 12'h000 || addr == 12'h004;
    endfunction

    function automatic logic sdm_read_allowed(input logic [11:0] addr);
        sdm_read_allowed = addr == 12'h008 || addr == 12'h014 ||
                           addr == 12'h018;
    endfunction

    always_comb begin
        aw_allowed = ((awaddr[34:12] == TRUST_PAGE) &&
                      trust_write_allowed(awaddr[11:0])) ||
                     ((awaddr[34:12] == SDM_PAGE) &&
                      sdm_write_allowed(awaddr[11:0]));
        ar_allowed = ((araddr[34:12] == TRUST_PAGE) &&
                      trust_read_allowed(araddr[11:0])) ||
                     ((araddr[34:12] == SDM_PAGE) &&
                      sdm_read_allowed(araddr[11:0]));
    end
endmodule

// Retained system-domain guard for the locally reset Rocket/DigitalTop island.
// This block never drives a platform reset: rocket_local_rst_n fans out only
// to the generated uncore, debug, and debug-JTAG reset inputs.
module cxltee_rocket_security_island #(
    parameter int unsigned OBLIGATION_WIDTH = 8
) (
    input  logic clk,
    input  logic sys_rst_n,
    input  logic teardown_epoch,
    input  logic fw_quiesce_request,
    input  logic rocket_stop_new_axi,
    input  logic rocket_local_reset_request,
    input  logic private_scrub_request,
    input  logic restart_release_request,
    input  logic pre_reset_fault,
    input  logic post_reset_fault,

    input  logic fw_ack_valid,
    input  logic fw_ack_epoch,
    input  logic [1:0] axi_accept,
    input  logic [1:0] axi_retire,
    input  logic [1:0] mmio_accept,
    input  logic [1:0] mmio_retire,
    input  logic [1:0] converter_accept,
    input  logic [1:0] converter_retire,

    input  logic stage1_done,
    input  logic stage1_epoch,
    input  logic workspace_done,
    input  logic workspace_epoch,
    input  logic fabric_done,
    input  logic fabric_epoch,
    input  logic boot_reset_locked,
    input  logic zeroized_proof,
    input  logic runtime_reload_lock_rearmed,
    input  logic measured_locked_ready,
    input  logic measured_epoch,

    // Preserved-reset sentinels are observational inputs only.  Their values
    // are deliberately not used in any locally derived reset expression.
    input  logic ip2hdm_reset_n,
    input  logic cxl_rst_n_sync,
    input  logic secure_writer_rst_n_sync,
    input  logic ip2cafu_avmm_rstn,
    input  logic mc_ipresetn,
    input  logic emif_reset_n,
    input  logic emif_cal_reset_n,

    output logic firmware_quiesced_ack,
    output logic firmware_quiesced_ack_epoch,
    output logic rocket_initial_drain_done,
    output logic rocket_initial_drain_ack_epoch,
    output logic rocket_local_reset_observed,
    output logic rocket_local_reset_ack_epoch,
    output logic sys_scrub_done,
    output logic sys_scrub_ack_epoch,
    output logic restart_locked_ready,
    output logic restart_locked_ready_epoch,
    output logic restart_drain_done,
    output logic restart_drain_ack_epoch,

    output logic rocket_local_rst_n,
    output logic rocket_uncore_rst_n,
    output logic rocket_debug_rst_n,
    output logic rocket_debug_jtag_rst_n,
    output logic rocket_accept_enable,
    output logic restart_quarantine_active,
    output logic runtime_reload_authorized,
    output logic [31:0] boot_generation,
    output logic boot_generation_exhausted,
    output logic [OBLIGATION_WIDTH-1:0] obligation_count
);
    logic [OBLIGATION_WIDTH-1:0] axi_obligations;
    logic [OBLIGATION_WIDTH-1:0] mmio_obligations;
    logic [OBLIGATION_WIDTH-1:0] converter_obligations;
    logic local_reset_held;
    logic scrub_proof_latched;
    logic generation_advanced;
    logic reset_epoch_serviced;
    logic reset_epoch_serviced_value;

    // These constant-zero internal signals make the invalidate-without-
    // writeback contract directly observable without adding a command port.
    logic cache_clean_request;
    logic cache_writeback_request;
    assign cache_clean_request = 1'b0;
    assign cache_writeback_request = 1'b0;

    wire all_obligations_retired = (axi_obligations == '0) &&
                                   (mmio_obligations == '0) &&
                                   (converter_obligations == '0);
    wire matching_private_proof = stage1_done &&
                                  (stage1_epoch == teardown_epoch) &&
                                  workspace_done &&
                                  (workspace_epoch == teardown_epoch) &&
                                  fabric_done &&
                                  (fabric_epoch == teardown_epoch) &&
                                  boot_reset_locked && zeroized_proof;
    wire initial_reset_authorized = firmware_quiesced_ack &&
                                    (firmware_quiesced_ack_epoch ==
                                     teardown_epoch) &&
                                    (!reset_epoch_serviced ||
                                     reset_epoch_serviced_value !=
                                         teardown_epoch);
    wire restart_reset_authorized = generation_advanced &&
                                    !restart_release_request &&
                                    post_reset_fault &&
                                    restart_drain_done &&
                                    (restart_drain_ack_epoch ==
                                     teardown_epoch);

    assign obligation_count = axi_obligations + mmio_obligations +
                              converter_obligations;
    assign rocket_local_rst_n = sys_rst_n && !local_reset_held;
    assign rocket_uncore_rst_n = rocket_local_rst_n;
    assign rocket_debug_rst_n = rocket_local_rst_n;
    assign rocket_debug_jtag_rst_n = rocket_local_rst_n;
    assign rocket_accept_enable = sys_rst_n && rocket_local_rst_n &&
                                  !rocket_stop_new_axi &&
                                  !pre_reset_fault && !post_reset_fault;
    assign rocket_initial_drain_done = rocket_stop_new_axi &&
                                       all_obligations_retired;
    assign rocket_initial_drain_ack_epoch = teardown_epoch;
    assign restart_drain_done = rocket_stop_new_axi &&
                                !restart_release_request &&
                                all_obligations_retired;
    assign restart_drain_ack_epoch = teardown_epoch;
    assign rocket_local_reset_observed = local_reset_held;
    assign rocket_local_reset_ack_epoch = teardown_epoch;
    assign restart_quarantine_active = generation_advanced &&
                                       !local_reset_held &&
                                       !restart_locked_ready;
    assign runtime_reload_authorized = generation_advanced &&
                                       !restart_locked_ready;

    // Stop unused-input pruning from turning these sentinels into accidental
    // outputs in future edits.  They remain observation-only.
    wire preserved_resets_all_high = ip2hdm_reset_n && cxl_rst_n_sync &&
        secure_writer_rst_n_sync && ip2cafu_avmm_rstn && mc_ipresetn &&
        emif_reset_n && emif_cal_reset_n;
    /* verilator lint_off UNUSEDSIGNAL */
    wire preserved_resets_observation = preserved_resets_all_high;
    /* verilator lint_on UNUSEDSIGNAL */

    initial begin
        if (OBLIGATION_WIDTH < 2)
            $error("Rocket obligation counters need at least two bits");
    end

    always_ff @(posedge clk or negedge sys_rst_n) begin
        if (!sys_rst_n) begin
            axi_obligations <= '0;
            mmio_obligations <= '0;
            converter_obligations <= '0;
            firmware_quiesced_ack <= 1'b0;
            firmware_quiesced_ack_epoch <= 1'b0;
            local_reset_held <= 1'b0;
            scrub_proof_latched <= 1'b0;
            generation_advanced <= 1'b0;
            reset_epoch_serviced <= 1'b0;
            reset_epoch_serviced_value <= 1'b0;
            boot_generation <= 32'b0;
            boot_generation_exhausted <= 1'b0;
            sys_scrub_done <= 1'b0;
            sys_scrub_ack_epoch <= 1'b0;
            restart_locked_ready <= 1'b0;
            restart_locked_ready_epoch <= 1'b0;
        end else begin
            // Accepted work is counted only when admission is open.  Retire
            // remains live in every fault state so a fault cannot discard an
            // already accepted protocol obligation.
            if (rocket_accept_enable && (axi_accept != 0))
                axi_obligations <= axi_obligations +
                    OBLIGATION_WIDTH'(axi_accept) -
                    OBLIGATION_WIDTH'(axi_retire);
            else if (axi_retire != 0)
                axi_obligations <=
                    (axi_obligations >= OBLIGATION_WIDTH'(axi_retire)) ?
                    axi_obligations - OBLIGATION_WIDTH'(axi_retire) : '0;
            if (rocket_accept_enable && (mmio_accept != 0))
                mmio_obligations <= mmio_obligations +
                    OBLIGATION_WIDTH'(mmio_accept) -
                    OBLIGATION_WIDTH'(mmio_retire);
            else if (mmio_retire != 0)
                mmio_obligations <=
                    (mmio_obligations >= OBLIGATION_WIDTH'(mmio_retire)) ?
                    mmio_obligations - OBLIGATION_WIDTH'(mmio_retire) : '0;
            // Converter work may be emitted after the outer Rocket address
            // handshake has been closed, so it is always counted; it is not
            // a new core admission.
            if (converter_accept != 0)
                converter_obligations <= converter_obligations +
                    OBLIGATION_WIDTH'(converter_accept) -
                    OBLIGATION_WIDTH'(converter_retire);
            else if (converter_retire != 0)
                converter_obligations <=
                    (converter_obligations >=
                     OBLIGATION_WIDTH'(converter_retire)) ?
                    converter_obligations -
                    OBLIGATION_WIDTH'(converter_retire) : '0;

            if (fw_quiesce_request && fw_ack_valid &&
                (fw_ack_epoch == teardown_epoch)) begin
                firmware_quiesced_ack <= 1'b1;
                firmware_quiesced_ack_epoch <= teardown_epoch;
            end else if (fw_quiesce_request && firmware_quiesced_ack &&
                         (firmware_quiesced_ack_epoch != teardown_epoch)) begin
                // A retained acknowledgement is valid for exactly one
                // serialized teardown epoch.
                firmware_quiesced_ack <= 1'b0;
            end

            // A pre-reset (including restart-drain) fault can never create a
            // reset edge.  A post-reset fault may hold/reassert reset only
            // after the boundary has supplied the safe local-reset request.
            if (!local_reset_held && rocket_local_reset_request &&
                !pre_reset_fault && all_obligations_retired &&
                (initial_reset_authorized || restart_reset_authorized)) begin
                local_reset_held <= 1'b1;
                scrub_proof_latched <= 1'b0;
                generation_advanced <= 1'b0;
                sys_scrub_done <= 1'b0;
                restart_locked_ready <= 1'b0;
                if (initial_reset_authorized) begin
                    reset_epoch_serviced <= 1'b1;
                    reset_epoch_serviced_value <= teardown_epoch;
                end
            end

            if (local_reset_held && private_scrub_request &&
                matching_private_proof && !post_reset_fault &&
                !boot_generation_exhausted) begin
                scrub_proof_latched <= 1'b1;
                if (!generation_advanced) begin
                    if (boot_generation == 32'hffff_ffff) begin
                        boot_generation_exhausted <= 1'b1;
                        sys_scrub_done <= 1'b0;
                    end else begin
                        boot_generation <= boot_generation + 32'd1;
                        generation_advanced <= 1'b1;
                        sys_scrub_done <= 1'b1;
                        sys_scrub_ack_epoch <= teardown_epoch;
                    end
                end else begin
                    sys_scrub_done <= 1'b1;
                    sys_scrub_ack_epoch <= teardown_epoch;
                end
            end

            if (local_reset_held && restart_release_request &&
                scrub_proof_latched && generation_advanced &&
                !post_reset_fault)
                local_reset_held <= 1'b0;

            if (generation_advanced && measured_locked_ready &&
                runtime_reload_lock_rearmed &&
                (measured_epoch == teardown_epoch)) begin
                restart_locked_ready <= 1'b1;
                restart_locked_ready_epoch <= teardown_epoch;
            end
        end
    end
endmodule
