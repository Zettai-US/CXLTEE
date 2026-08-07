// Stage 1-only trust-control CSR page. Secret staging words are write-only and
// erased immediately after the registered key handoff. All command outputs are
// one-cycle pulses, so downstream lock-once blocks own the durable state.
`timescale 1ns/1ps

module cxltee_stage1_mmio (
    input  logic         clk,
    input  logic         rst_n,
    input  logic         wr_en,
    input  logic         rd_en,
    input  logic [11:0]  addr,
    input  logic [31:0]  wdata,
    output logic [31:0]  rdata,

    output logic         measurement_commit,
    output logic [383:0] measurement_digest,
    output logic [31:0]  security_version,
    output logic         debug_commit,
    output logic         debug_allow,
    output logic         attestation_commit,
    output logic         attestation_allow,
    output logic [63:0]  attested_session_id,

    output logic         iopmp_cfg_write,
    output logic [1:0]   iopmp_cfg_index,
    output logic         iopmp_cfg_entry_enable,
    output logic         iopmp_cfg_allow_read,
    output logic         iopmp_cfg_allow_write,
    output logic [63:0]  iopmp_cfg_base,
    output logic [63:0]  iopmp_cfg_limit,
    output logic [15:0]  iopmp_cfg_source_mask,
    output logic         iopmp_cfg_lock,

    output logic         key_install_valid,
    output logic         key_install_direction,
    output logic         key_install_next,
    output logic [255:0] key_install_data,
    output logic         key_rotate_valid,
    output logic         key_rotate_direction,

    input  logic         runtime_measurement_valid,
    input  logic         debug_policy_ok,
    input  logic         attestation_authorized,
    input  logic         iopmp_locked,
    input  logic         evidence_error
);
    logic [31:0] measurement_words [0:11];
    logic [31:0] key_words [0:7];
    logic [31:0] attested_session_lo, attested_session_hi;
    logic [31:0] iopmp_base_lo, iopmp_base_hi;
    logic [31:0] iopmp_limit_lo, iopmp_limit_hi;

    always_comb begin
        measurement_digest = {
            measurement_words[11], measurement_words[10],
            measurement_words[9], measurement_words[8],
            measurement_words[7], measurement_words[6],
            measurement_words[5], measurement_words[4],
            measurement_words[3], measurement_words[2],
            measurement_words[1], measurement_words[0]
        };
        attested_session_id = {attested_session_hi, attested_session_lo};
        iopmp_cfg_base = {iopmp_base_hi, iopmp_base_lo};
        iopmp_cfg_limit = {iopmp_limit_hi, iopmp_limit_lo};

        rdata = 32'h0;
        if (rd_en && addr == 12'h000)
            rdata = {27'h0, evidence_error, iopmp_locked,
                     attestation_authorized, debug_policy_ok,
                     runtime_measurement_valid};
    end

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            measurement_commit <= 1'b0;
            security_version <= '0;
            debug_commit <= 1'b0;
            debug_allow <= 1'b0;
            attestation_commit <= 1'b0;
            attestation_allow <= 1'b0;
            attested_session_lo <= '0;
            attested_session_hi <= '0;
            iopmp_cfg_write <= 1'b0;
            iopmp_cfg_index <= '0;
            iopmp_cfg_entry_enable <= 1'b0;
            iopmp_cfg_allow_read <= 1'b0;
            iopmp_cfg_allow_write <= 1'b0;
            iopmp_base_lo <= '0;
            iopmp_base_hi <= '0;
            iopmp_limit_lo <= '0;
            iopmp_limit_hi <= '0;
            iopmp_cfg_source_mask <= '0;
            iopmp_cfg_lock <= 1'b0;
            key_install_valid <= 1'b0;
            key_install_direction <= 1'b0;
            key_install_next <= 1'b0;
            key_install_data <= '0;
            key_rotate_valid <= 1'b0;
            key_rotate_direction <= 1'b0;
            for (int i = 0; i < 12; i++)
                measurement_words[i] <= '0;
            for (int i = 0; i < 8; i++)
                key_words[i] <= '0;
        end else begin
            measurement_commit <= 1'b0;
            debug_commit <= 1'b0;
            attestation_commit <= 1'b0;
            iopmp_cfg_write <= 1'b0;
            iopmp_cfg_lock <= 1'b0;
            key_install_valid <= 1'b0;
            key_install_data <= '0;
            key_rotate_valid <= 1'b0;

            if (wr_en) begin
                if (addr >= 12'h100 && addr <= 12'h12c &&
                    addr[1:0] == 2'b00) begin
                    measurement_words[addr[5:2]] <= wdata;
                end else begin
                    case (addr)
                        12'h130: security_version <= wdata;
                        12'h134: begin
                            measurement_commit <= wdata[0];
                            debug_commit <= wdata[1];
                            debug_allow <= wdata[2];
                        end
                        12'h138: attested_session_lo <= wdata;
                        12'h13c: attested_session_hi <= wdata;
                        12'h140: begin
                            attestation_commit <= wdata[0];
                            attestation_allow <= wdata[1];
                        end
                        12'h180: iopmp_cfg_index <= wdata[1:0];
                        12'h184: begin
                            iopmp_cfg_entry_enable <= wdata[0];
                            iopmp_cfg_allow_read <= wdata[1];
                            iopmp_cfg_allow_write <= wdata[2];
                        end
                        12'h188: iopmp_base_lo <= wdata;
                        12'h18c: iopmp_base_hi <= wdata;
                        12'h190: iopmp_limit_lo <= wdata;
                        12'h194: iopmp_limit_hi <= wdata;
                        12'h198: iopmp_cfg_source_mask <= wdata[15:0];
                        12'h19c: begin
                            if (wdata[0])
                                iopmp_cfg_write <= 1'b1;
                            else if (wdata[1])
                                iopmp_cfg_lock <= 1'b1;
                        end
                        12'h220: begin
                            if (wdata[0]) begin
                                key_install_valid <= 1'b1;
                                key_install_direction <= wdata[1];
                                key_install_next <= wdata[2];
                                key_install_data <= {
                                    key_words[7], key_words[6],
                                    key_words[5], key_words[4],
                                    key_words[3], key_words[2],
                                    key_words[1], key_words[0]
                                };
                                for (int i = 0; i < 8; i++)
                                    key_words[i] <= '0;
                            end else if (wdata[8]) begin
                                key_rotate_valid <= 1'b1;
                                key_rotate_direction <= wdata[9];
                            end
                        end
                        default: begin
                            if (addr >= 12'h200 && addr <= 12'h21c &&
                                addr[1:0] == 2'b00)
                                key_words[addr[4:2]] <= wdata;
                        end
                    endcase
                end
            end
        end
    end

`ifndef SYNTHESIS
    property key_pulse_is_one_cycle;
        @(posedge clk) key_install_valid |=> !key_install_valid;
    endproperty
    assert property (key_pulse_is_one_cycle);
`endif
endmodule
