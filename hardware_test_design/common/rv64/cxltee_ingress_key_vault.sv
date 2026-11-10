// Write-only producer/TD ingress key store. This key is deliberately separate
// from the NVIDIA H2D/D2H pair: it authenticates ciphertext entering the
// near-CXL TEE, while the GPU H2D key protects the translated output.
`timescale 1ns/1ps

module cxltee_ingress_key_vault (
    input  logic         clk,
    input  logic         rst_n,
    input  logic         install_valid,
    input  logic         install_authorized,
    input  logic         install_next,
    input  logic [255:0] install_key,
    output logic         install_accepted,
    input  logic         rotate_valid,
    output logic         rotate_accepted,
    output logic         rotation_error,
    input  logic         security_zeroize,
    input  logic         scrub_request,
    input  logic         scrub_epoch,
    output logic         scrub_done,
    output logic         scrub_ack_epoch,
    output logic [255:0] active_key,
    output logic         active_valid
);
    logic [255:0] active_key_q, next_key_q;
    logic next_valid_q;

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            active_key_q <= '0;
            next_key_q <= '0;
            active_valid <= 1'b0;
            next_valid_q <= 1'b0;
            install_accepted <= 1'b0;
            rotate_accepted <= 1'b0;
            rotation_error <= 1'b0;
            scrub_done <= 1'b1;
            scrub_ack_epoch <= 1'b0;
        end else begin
            install_accepted <= 1'b0;
            rotate_accepted <= 1'b0;
            if (scrub_epoch != scrub_ack_epoch) begin
                scrub_done <= 1'b0;
                if (scrub_request) begin
                    active_key_q <= '0;
                    next_key_q <= '0;
                    active_valid <= 1'b0;
                    next_valid_q <= 1'b0;
                    rotation_error <= 1'b0;
                    scrub_ack_epoch <= scrub_epoch;
                    scrub_done <= 1'b1;
                end
            end else if (scrub_request || security_zeroize) begin
                active_key_q <= '0;
                next_key_q <= '0;
                active_valid <= 1'b0;
                next_valid_q <= 1'b0;
                rotation_error <= 1'b0;
            end else if (rotate_valid) begin
                if (next_valid_q) begin
                    active_key_q <= next_key_q;
                    active_valid <= 1'b1;
                    next_key_q <= '0;
                    next_valid_q <= 1'b0;
                    rotate_accepted <= 1'b1;
                end else begin
                    rotation_error <= 1'b1;
                end
            end else if (install_valid && install_authorized) begin
                if (install_next) begin
                    next_key_q <= install_key;
                    next_valid_q <= 1'b1;
                end else begin
                    active_key_q <= install_key;
                    active_valid <= 1'b1;
                end
                install_accepted <= 1'b1;
            end
        end
    end

    assign active_key = active_valid ? active_key_q : '0;

`ifndef SYNTHESIS
    property accepted_install_is_authorized;
        @(posedge clk) install_accepted |-> $past(install_authorized);
    endproperty
    assert property (accepted_install_is_authorized);

    property zeroize_clears_ingress_key;
        @(posedge clk) security_zeroize |=> !active_valid && active_key == 0;
    endproperty
    assert property (zeroize_clears_ingress_key);

    assert property (@(posedge clk)
        $past(scrub_epoch != scrub_ack_epoch && scrub_request) |->
        scrub_done && scrub_ack_epoch == scrub_epoch &&
        active_key_q == 0 && next_key_q == 0 &&
        !active_valid && !next_valid_q && !rotation_error);
`endif
endmodule
