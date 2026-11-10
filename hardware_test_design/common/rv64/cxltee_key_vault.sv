// Write-only-from-control-plane key store. Raw key material is exposed only on
// the dedicated crypto datapath output; there is deliberately no MMIO/readback
// interface. TX/RX each have active and next banks for atomic rotation.
`timescale 1ns/1ps

module cxltee_key_vault (
    input  logic         clk,
    input  logic         rst_n,

    input  logic         install_valid,
    input  logic         install_authorized,
    input  logic         install_direction,
    input  logic         install_next,
    input  logic [255:0] install_key,
    output logic         install_accepted,

    input  logic         rotate_valid,
    input  logic         rotate_direction,
    output logic         rotate_accepted,
    input  logic         rotate_pair_valid,
    output logic         rotate_pair_accepted,
    output logic         rotation_error,

    input  logic         security_zeroize,
    input  logic         scrub_request,
    input  logic         scrub_epoch,
    output logic         scrub_done,
    output logic         scrub_ack_epoch,

    input  logic         crypto_direction,
    output logic [255:0] active_key_to_crypto,
    output logic         active_key_valid,
    output logic [255:0] active_tx_key,
    output logic [255:0] active_rx_key,
    output logic         active_tx_valid,
    output logic         active_rx_valid,
    output logic         any_key_valid,
    output logic         both_active_valid
);
    logic [255:0] tx_active_key, tx_next_key;
    logic [255:0] rx_active_key, rx_next_key;
    logic tx_active_valid, tx_next_valid;
    logic rx_active_valid, rx_next_valid;

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            tx_active_key <= '0;
            tx_next_key <= '0;
            rx_active_key <= '0;
            rx_next_key <= '0;
            tx_active_valid <= 1'b0;
            tx_next_valid <= 1'b0;
            rx_active_valid <= 1'b0;
            rx_next_valid <= 1'b0;
            install_accepted <= 1'b0;
            rotate_accepted <= 1'b0;
            rotate_pair_accepted <= 1'b0;
            rotation_error <= 1'b0;
            scrub_done <= 1'b1;
            scrub_ack_epoch <= 1'b0;
        end else begin
            install_accepted <= 1'b0;
            rotate_accepted <= 1'b0;
            rotate_pair_accepted <= 1'b0;

            if (scrub_epoch != scrub_ack_epoch) begin
                scrub_done <= 1'b0;
                if (scrub_request) begin
                    tx_active_key <= '0;
                    tx_next_key <= '0;
                    rx_active_key <= '0;
                    rx_next_key <= '0;
                    tx_active_valid <= 1'b0;
                    tx_next_valid <= 1'b0;
                    rx_active_valid <= 1'b0;
                    rx_next_valid <= 1'b0;
                    rotation_error <= 1'b0;
                    scrub_ack_epoch <= scrub_epoch;
                    scrub_done <= 1'b1;
                end
            end else if (scrub_request || security_zeroize) begin
                tx_active_key <= '0;
                tx_next_key <= '0;
                rx_active_key <= '0;
                rx_next_key <= '0;
                tx_active_valid <= 1'b0;
                tx_next_valid <= 1'b0;
                rx_active_valid <= 1'b0;
                rx_next_valid <= 1'b0;
                rotation_error <= 1'b0;
            end else if (rotate_pair_valid) begin
                if (tx_next_valid && rx_next_valid) begin
                    tx_active_key <= tx_next_key;
                    rx_active_key <= rx_next_key;
                    tx_active_valid <= 1'b1;
                    rx_active_valid <= 1'b1;
                    tx_next_key <= '0;
                    rx_next_key <= '0;
                    tx_next_valid <= 1'b0;
                    rx_next_valid <= 1'b0;
                    rotate_pair_accepted <= 1'b1;
                end else begin
                    rotation_error <= 1'b1;
                end
            end else if (rotate_valid) begin
                if (!rotate_direction && tx_next_valid) begin
                    tx_active_key <= tx_next_key;
                    tx_active_valid <= 1'b1;
                    tx_next_key <= '0;
                    tx_next_valid <= 1'b0;
                    rotate_accepted <= 1'b1;
                end else if (rotate_direction && rx_next_valid) begin
                    rx_active_key <= rx_next_key;
                    rx_active_valid <= 1'b1;
                    rx_next_key <= '0;
                    rx_next_valid <= 1'b0;
                    rotate_accepted <= 1'b1;
                end else begin
                    rotation_error <= 1'b1;
                end
            end else if (install_valid && install_authorized) begin
                if (!install_direction && !install_next) begin
                    tx_active_key <= install_key;
                    tx_active_valid <= 1'b1;
                end else if (!install_direction && install_next) begin
                    tx_next_key <= install_key;
                    tx_next_valid <= 1'b1;
                end else if (install_direction && !install_next) begin
                    rx_active_key <= install_key;
                    rx_active_valid <= 1'b1;
                end else begin
                    rx_next_key <= install_key;
                    rx_next_valid <= 1'b1;
                end
                install_accepted <= 1'b1;
            end
        end
    end

    always_comb begin
        if (!crypto_direction) begin
            active_key_valid = tx_active_valid;
            active_key_to_crypto = tx_active_valid ? tx_active_key : '0;
        end else begin
            active_key_valid = rx_active_valid;
            active_key_to_crypto = rx_active_valid ? rx_active_key : '0;
        end
        active_tx_valid = tx_active_valid;
        active_rx_valid = rx_active_valid;
        active_tx_key = tx_active_valid ? tx_active_key : '0;
        active_rx_key = rx_active_valid ? rx_active_key : '0;
        any_key_valid = tx_active_valid || tx_next_valid ||
                        rx_active_valid || rx_next_valid;
        both_active_valid = tx_active_valid && rx_active_valid;
    end

`ifndef SYNTHESIS
    property accepted_install_is_authorized;
        @(posedge clk) install_accepted |-> $past(install_authorized);
    endproperty
    assert property (accepted_install_is_authorized);

    property zeroize_clears_all_slots;
        @(posedge clk) security_zeroize |=> !any_key_valid;
    endproperty
    assert property (zeroize_clears_all_slots);

    property scrub_ack_proves_exact_erasure;
        @(posedge clk) $past(scrub_epoch != scrub_ack_epoch &&
                            scrub_request) |->
            scrub_done && scrub_ack_epoch == scrub_epoch &&
            tx_active_key == 0 && tx_next_key == 0 &&
            rx_active_key == 0 && rx_next_key == 0 &&
            !tx_active_valid && !tx_next_valid &&
            !rx_active_valid && !rx_next_valid && !rotation_error;
    endproperty
    assert property (scrub_ack_proves_exact_erasure);

    property pair_rotation_is_atomic;
        @(posedge clk) rotate_pair_accepted |=>
            tx_active_valid && rx_active_valid &&
            !tx_next_valid && !rx_next_valid;
    endproperty
    assert property (pair_rotation_is_atomic);
`endif
endmodule
