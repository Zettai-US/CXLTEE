// NVIDIA confidential-computing copy-engine forward ratchet. The export
// master key is accepted once through a write-only handoff; only directional
// key-install pulses and a non-secret generation counter leave this module.
`timescale 1ns/1ps

module cxltee_cc_fabric_kdf (
    input  logic         clk,
    input  logic         rst_n,
    input  logic         seed_valid,
    input  logic         derive_valid,
    input  logic         operation_authorized,
    input  logic         clear_error,
    input  logic         security_zeroize,
    input  logic         scrub_request,
    input  logic         scrub_epoch,
    output logic         scrub_done,
    output logic         scrub_ack_epoch,
    input  logic [255:0] export_master_key,
    output logic         seed_accepted,
    output logic         derive_accepted,
    output logic         seeded,
    output logic         busy,
    output logic         done,
    output logic         operation_error,
    output logic [31:0]  generation,
    output logic         key_install_valid,
    output logic         key_install_direction,
    output logic         key_install_next,
    output logic [255:0] key_install_data,
    input  logic         key_install_accepted,
    output logic         key_rotate_pair_valid,
    input  logic         key_rotate_pair_accepted
);
    typedef enum logic [4:0] {
        IDLE,
        SEED_START, SEED_WAIT,
        H2D_START, H2D_WAIT,
        D2H_START, D2H_WAIT,
        NEXT_START, NEXT_WAIT,
        INSTALL_H2D, WAIT_H2D_ACCEPT,
        INSTALL_D2H, WAIT_D2H_ACCEPT,
        ROTATE_PAIR, WAIT_ROTATE_ACCEPT,
        COMPLETE
    } state_t;
    state_t state;

    logic [255:0] emk_latched;
    logic [255:0] seed;
    logic [255:0] h2d_key, d2h_key;
    logic command_was_seed;
    logic hmac_start, hmac_ready, hmac_done;
    logic [255:0] hmac_key, hmac_digest;
    logic [1:0] hmac_label;
    logic internal_zeroize;
    wire scrub_pending = scrub_epoch != scrub_ack_epoch;
    wire scrub_fire = scrub_pending && scrub_request;

    assign internal_zeroize = security_zeroize ||
                              scrub_request ||
                              scrub_pending ||
                              (busy && !operation_authorized);

    cxltee_hmac_sha256_label u_hmac (
        .clk(clk), .rst_n(rst_n), .zeroize(internal_zeroize),
        .start(hmac_start), .prk(hmac_key),
        .label_select(hmac_label), .ready(hmac_ready),
        .done(hmac_done), .digest(hmac_digest)
    );

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            state <= IDLE;
            emk_latched <= '0;
            seed <= '0;
            h2d_key <= '0;
            d2h_key <= '0;
            command_was_seed <= 1'b0;
            seeded <= 1'b0;
            busy <= 1'b0;
            done <= 1'b0;
            operation_error <= 1'b0;
            generation <= '0;
            seed_accepted <= 1'b0;
            derive_accepted <= 1'b0;
            key_install_valid <= 1'b0;
            key_install_direction <= 1'b0;
            key_install_next <= 1'b0;
            key_install_data <= '0;
            key_rotate_pair_valid <= 1'b0;
            hmac_start <= 1'b0;
            hmac_key <= '0;
            hmac_label <= '0;
            scrub_done <= 1'b1;
            scrub_ack_epoch <= 1'b0;
        end else if (internal_zeroize) begin
            state <= IDLE;
            emk_latched <= '0;
            seed <= '0;
            h2d_key <= '0;
            d2h_key <= '0;
            command_was_seed <= 1'b0;
            seeded <= 1'b0;
            busy <= 1'b0;
            done <= 1'b0;
            operation_error <= (busy && !operation_authorized) &&
                               !scrub_pending;
            generation <= '0;
            seed_accepted <= 1'b0;
            derive_accepted <= 1'b0;
            key_install_valid <= 1'b0;
            key_install_direction <= 1'b0;
            key_install_next <= 1'b0;
            key_install_data <= '0;
            key_rotate_pair_valid <= 1'b0;
            hmac_start <= 1'b0;
            hmac_key <= '0;
            hmac_label <= '0;
            if (scrub_pending) begin
                scrub_done <= 1'b0;
                if (scrub_fire) begin
                    scrub_ack_epoch <= scrub_epoch;
                    scrub_done <= 1'b1;
                end
            end
        end else begin
            done <= 1'b0;
            seed_accepted <= 1'b0;
            derive_accepted <= 1'b0;
            key_install_valid <= 1'b0;
            key_rotate_pair_valid <= 1'b0;
            key_install_data <= '0;
            hmac_start <= 1'b0;
            if (clear_error) operation_error <= 1'b0;

            case (state)
                IDLE: begin
                    busy <= 1'b0;
                    if (seed_valid || derive_valid) begin
                        if (seed_valid && derive_valid) begin
                            operation_error <= 1'b1;
                        end else if (!operation_authorized) begin
                            operation_error <= 1'b1;
                        end else if (seed_valid) begin
                            if (seeded || export_master_key == 0) begin
                                operation_error <= 1'b1;
                            end else begin
                                emk_latched <= export_master_key;
                                command_was_seed <= 1'b1;
                                busy <= 1'b1;
                                state <= SEED_START;
                            end
                        end else if (!seeded || generation == 32'hffffffff) begin
                            operation_error <= 1'b1;
                        end else begin
                            command_was_seed <= 1'b0;
                            busy <= 1'b1;
                            state <= H2D_START;
                        end
                    end
                end
                SEED_START: if (hmac_ready) begin
                    hmac_key <= emk_latched;
                    hmac_label <= 2'd0;
                    hmac_start <= 1'b1;
                    state <= SEED_WAIT;
                end
                SEED_WAIT: if (hmac_done) begin
                    emk_latched <= '0;
                    hmac_key <= '0;
                    if (hmac_digest == 0) begin
                        seed <= '0;
                        operation_error <= 1'b1;
                        busy <= 1'b0;
                        state <= IDLE;
                    end else begin
                        seed <= hmac_digest;
                        seeded <= 1'b1;
                        state <= COMPLETE;
                    end
                end
                H2D_START: if (hmac_ready) begin
                    hmac_key <= seed;
                    hmac_label <= 2'd1;
                    hmac_start <= 1'b1;
                    state <= H2D_WAIT;
                end
                H2D_WAIT: if (hmac_done) begin
                    hmac_key <= '0;
                    if (hmac_digest == 0) begin
                        operation_error <= 1'b1;
                        busy <= 1'b0;
                        state <= IDLE;
                    end else begin
                        h2d_key <= hmac_digest;
                        state <= D2H_START;
                    end
                end
                D2H_START: if (hmac_ready) begin
                    hmac_key <= seed;
                    hmac_label <= 2'd2;
                    hmac_start <= 1'b1;
                    state <= D2H_WAIT;
                end
                D2H_WAIT: if (hmac_done) begin
                    hmac_key <= '0;
                    if (hmac_digest == 0) begin
                        h2d_key <= '0;
                        operation_error <= 1'b1;
                        busy <= 1'b0;
                        state <= IDLE;
                    end else begin
                        d2h_key <= hmac_digest;
                        state <= NEXT_START;
                    end
                end
                NEXT_START: if (hmac_ready) begin
                    hmac_key <= seed;
                    hmac_label <= 2'd3;
                    hmac_start <= 1'b1;
                    state <= NEXT_WAIT;
                end
                NEXT_WAIT: if (hmac_done) begin
                    hmac_key <= '0;
                    if (hmac_digest == 0) begin
                        h2d_key <= '0;
                        d2h_key <= '0;
                        operation_error <= 1'b1;
                        busy <= 1'b0;
                        state <= IDLE;
                    end else begin
                        seed <= hmac_digest;
                        state <= INSTALL_H2D;
                    end
                end
                INSTALL_H2D: begin
                    key_install_valid <= 1'b1;
                    key_install_direction <= 1'b0;
                    key_install_next <= (generation != 0);
                    key_install_data <= h2d_key;
                    state <= WAIT_H2D_ACCEPT;
                end
                WAIT_H2D_ACCEPT: if (key_install_accepted) begin
                    h2d_key <= '0;
                    state <= INSTALL_D2H;
                end
                INSTALL_D2H: begin
                    key_install_valid <= 1'b1;
                    key_install_direction <= 1'b1;
                    key_install_next <= (generation != 0);
                    key_install_data <= d2h_key;
                    state <= WAIT_D2H_ACCEPT;
                end
                WAIT_D2H_ACCEPT: if (key_install_accepted) begin
                    d2h_key <= '0;
                    if (generation == 0) begin
                        generation <= 1;
                        state <= COMPLETE;
                    end else begin
                        state <= ROTATE_PAIR;
                    end
                end
                ROTATE_PAIR: begin
                    key_rotate_pair_valid <= 1'b1;
                    state <= WAIT_ROTATE_ACCEPT;
                end
                WAIT_ROTATE_ACCEPT: if (key_rotate_pair_accepted) begin
                    generation <= generation + 1'b1;
                    state <= COMPLETE;
                end
                COMPLETE: begin
                    busy <= 1'b0;
                    done <= 1'b1;
                    if (command_was_seed)
                        seed_accepted <= 1'b1;
                    else
                        derive_accepted <= 1'b1;
                    state <= IDLE;
                end
                default: state <= IDLE;
            endcase
        end
    end

`ifndef SYNTHESIS
    assert property (@(posedge clk) key_install_valid |->
        operation_authorized && seeded && busy);
    assert property (@(posedge clk) security_zeroize |=>
        !seeded && generation == 0 && key_install_data == 0);
    assert property (@(posedge clk) derive_accepted |-> generation != 0);
    assert property (@(posedge clk) $past(scrub_fire) |->
        scrub_done && scrub_ack_epoch == scrub_epoch &&
        state == IDLE && emk_latched == 0 && seed == 0 &&
        h2d_key == 0 && d2h_key == 0 && !busy && !seeded &&
        generation == 0 && key_install_data == 0);
`endif
endmodule
