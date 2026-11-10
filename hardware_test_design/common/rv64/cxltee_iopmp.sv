// Lock-once admission filter for DMA/CXL-originated transactions. This module
// protects against bus masters; RISC-V PMP remains a separate hart-side gate.
`timescale 1ns/1ps

module cxltee_iopmp #(
    parameter integer ENTRY_COUNT = 4,
    parameter integer SOURCE_WIDTH = 4,
    parameter integer ENTRY_INDEX_WIDTH = $clog2(ENTRY_COUNT)
) (
    input  logic                            clk,
    input  logic                            rst_n,

    input  logic                            cfg_write,
    input  logic [ENTRY_INDEX_WIDTH-1:0]    cfg_index,
    input  logic                            cfg_entry_enable,
    input  logic                            cfg_allow_read,
    input  logic                            cfg_allow_write,
    input  logic [63:0]                     cfg_base,
    input  logic [63:0]                     cfg_limit,
    input  logic [(1<<SOURCE_WIDTH)-1:0]    cfg_source_mask,
    input  logic                            cfg_lock,
    output logic                            policy_locked,
    output logic                            config_error,

    input  logic                            bulk_data_enable,
    input  logic                            keyed,
    input  logic                            req_valid,
    input  logic                            req_write,
    input  logic [SOURCE_WIDTH-1:0]         req_source,
    input  logic [63:0]                     req_address,
    input  logic [31:0]                     req_length_bytes,
    output logic                            decision_valid,
    output logic                            grant,
    output logic                            deny
);
    localparam integer SOURCE_COUNT = 1 << SOURCE_WIDTH;

    logic [ENTRY_COUNT-1:0] entry_enable;
    logic [ENTRY_COUNT-1:0] entry_allow_read;
    logic [ENTRY_COUNT-1:0] entry_allow_write;
    logic [63:0] entry_base [ENTRY_COUNT];
    logic [63:0] entry_limit [ENTRY_COUNT];
    logic [SOURCE_COUNT-1:0] entry_source_mask [ENTRY_COUNT];
    logic lock_validation_error;
    logic req_valid_q;
    logic delta_valid_q;
    logic end_valid_q;
    logic [32:0] delta_q;
    logic delta_nonzero_q;
    logic delta_write_q;
    logic [SOURCE_WIDTH-1:0] delta_source_q;
    logic [63:0] delta_address_q;
    logic delta_locked_q;
    logic delta_config_ok_q;
    logic delta_bulk_q;
    logic delta_keyed_q;
    logic req_write_q;
    logic eval_write_q;
    logic [SOURCE_WIDTH-1:0] req_source_q;
    logic [SOURCE_WIDTH-1:0] eval_source_q;
    logic [63:0] req_address_q;
    logic [63:0] eval_address_q;
    logic [31:0] req_length_q;
    logic req_locked_q;
    logic eval_locked_q;
    logic req_config_ok_q;
    logic eval_config_ok_q;
    logic req_bulk_q;
    logic eval_bulk_q;
    logic req_keyed_q;
    logic eval_keyed_q;
    logic [64:0] eval_end_q;
    logic [ENTRY_COUNT-1:0] entry_match;

    always_comb begin
        lock_validation_error = 1'b0;
        for (int idx = 0; idx < ENTRY_COUNT; idx = idx + 1) begin
            if (entry_enable[idx] &&
                ((entry_base[idx] > entry_limit[idx]) ||
                 (entry_source_mask[idx] == '0) ||
                 (!entry_allow_read[idx] && !entry_allow_write[idx])))
                lock_validation_error = 1'b1;
        end
    end

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            policy_locked <= 1'b0;
            config_error <= 1'b0;
            entry_enable <= '0;
            entry_allow_read <= '0;
            entry_allow_write <= '0;
            for (int idx = 0; idx < ENTRY_COUNT; idx = idx + 1) begin
                entry_base[idx] <= '0;
                entry_limit[idx] <= '0;
                entry_source_mask[idx] <= '0;
            end
        end else begin
            if (cfg_write && !policy_locked && int'(cfg_index) < ENTRY_COUNT) begin
                entry_enable[cfg_index] <= cfg_entry_enable;
                entry_allow_read[cfg_index] <= cfg_allow_read;
                entry_allow_write[cfg_index] <= cfg_allow_write;
                entry_base[cfg_index] <= cfg_base;
                entry_limit[cfg_index] <= cfg_limit;
                entry_source_mask[cfg_index] <= cfg_source_mask;
            end
            if (cfg_lock && !policy_locked) begin
                policy_locked <= 1'b1;
                config_error <= lock_validation_error;
            end
        end
    end

    always_comb begin
        entry_match = '0;
        if (end_valid_q && eval_locked_q && eval_config_ok_q &&
            eval_bulk_q && eval_keyed_q && !eval_end_q[64]) begin
            for (int idx = 0; idx < ENTRY_COUNT; idx = idx + 1) begin
                entry_match[idx] = entry_enable[idx] &&
                    entry_source_mask[idx][eval_source_q] &&
                    (eval_write_q ? entry_allow_write[idx] :
                                    entry_allow_read[idx]) &&
                    eval_address_q >= entry_base[idx] &&
                    eval_end_q[63:0] <= entry_limit[idx];
            end
        end
    end

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            req_valid_q <= 1'b0;
            delta_valid_q <= 1'b0;
            end_valid_q <= 1'b0;
            delta_q <= '0;
            delta_nonzero_q <= 1'b0;
            delta_write_q <= 1'b0;
            delta_source_q <= '0;
            delta_address_q <= '0;
            delta_locked_q <= 1'b0;
            delta_config_ok_q <= 1'b0;
            delta_bulk_q <= 1'b0;
            delta_keyed_q <= 1'b0;
            decision_valid <= 1'b0;
            grant <= 1'b0;
            deny <= 1'b0;
            req_write_q <= 1'b0;
            req_source_q <= '0;
            req_address_q <= '0;
            req_length_q <= '0;
            req_locked_q <= 1'b0;
            req_config_ok_q <= 1'b0;
            req_bulk_q <= 1'b0;
            req_keyed_q <= 1'b0;
            eval_write_q <= 1'b0;
            eval_source_q <= '0;
            eval_address_q <= '0;
            eval_locked_q <= 1'b0;
            eval_config_ok_q <= 1'b0;
            eval_bulk_q <= 1'b0;
            eval_keyed_q <= 1'b0;
            eval_end_q <= '0;
        end else begin
            req_valid_q <= req_valid;
            delta_valid_q <= req_valid_q;
            end_valid_q <= delta_valid_q;
            decision_valid <= end_valid_q;
            grant <= end_valid_q && (|entry_match);
            deny <= end_valid_q && !(|entry_match);

            if (req_valid) begin
                req_write_q <= req_write;
                req_source_q <= req_source;
                req_address_q <= req_address;
                req_length_q <= req_length_bytes;
                req_locked_q <= policy_locked;
                req_config_ok_q <= !config_error;
                req_bulk_q <= bulk_data_enable;
                req_keyed_q <= keyed;
            end
            // N+1: subtract in its own unsigned stage, carrying the entire
            // original-edge authority snapshot alongside the request delta.
            if (req_valid_q) begin
                delta_q <= {1'b0, req_length_q} - 33'd1;
                delta_nonzero_q <= (req_length_q != 0);
                delta_write_q <= req_write_q;
                delta_source_q <= req_source_q;
                delta_address_q <= req_address_q;
                delta_locked_q <= req_locked_q;
                delta_config_ok_q <= req_config_ok_q;
                delta_bulk_q <= req_bulk_q;
                delta_keyed_q <= req_keyed_q;
            end
            // N+2: a single 65-bit add preserves carry beyond the address.
            // Zero length uses the existing overflow sentinel and denies.
            if (delta_valid_q) begin
                eval_write_q <= delta_write_q;
                eval_source_q <= delta_source_q;
                eval_address_q <= delta_address_q;
                eval_locked_q <= delta_locked_q;
                eval_config_ok_q <= delta_config_ok_q;
                eval_bulk_q <= delta_bulk_q;
                eval_keyed_q <= delta_keyed_q;
                if (!delta_nonzero_q)
                    eval_end_q <= {1'b1, 64'h0};
                else
                    eval_end_q <= {1'b0, delta_address_q} + {32'b0, delta_q};
            end
        end
    end

`ifndef SYNTHESIS
    // R34 advances on every clock. Registered outputs observed at this edge
    // correspond to the preceding edge's end-stage authority and entry match.
    // Reset aborts pending checks; these properties do not alter the pipeline.
    property grant_requires_complete_policy;
        @(posedge clk) disable iff (!rst_n) (decision_valid && grant) |->
                $past(end_valid_q && eval_locked_q && eval_config_ok_q &&
                      eval_bulk_q && eval_keyed_q && !eval_end_q[64] &&
                      (|entry_match));
    endproperty
    assert property (grant_requires_complete_policy);

    property decision_tracks_previous_edge;
        @(posedge clk) disable iff (!rst_n)
            1'b1 |=> (decision_valid == $past(end_valid_q));
    endproperty
    assert property (decision_tracks_previous_edge);

    property decision_outputs_are_one_hot;
        @(posedge clk) disable iff (!rst_n) decision_valid |-> (grant ^ deny);
    endproperty
    assert property (decision_outputs_are_one_hot);

    property outputs_clear_without_decision;
        @(posedge clk) disable iff (!rst_n) !decision_valid |-> (!grant && !deny);
    endproperty
    assert property (outputs_clear_without_decision);
`endif
endmodule
