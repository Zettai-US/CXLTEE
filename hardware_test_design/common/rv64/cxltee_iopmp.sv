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
    logic range_match;
    logic [64:0] request_end_extended;
    logic lock_validation_error;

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
        request_end_extended = {1'b0, req_address};
        if (req_length_bytes != 0)
            request_end_extended = {1'b0, req_address} +
                                   {33'b0, req_length_bytes} - 65'd1;

        range_match = 1'b0;
        if (req_length_bytes != 0 && !request_end_extended[64]) begin
            for (int idx = 0; idx < ENTRY_COUNT; idx = idx + 1) begin
                if (entry_enable[idx] && entry_source_mask[idx][req_source] &&
                    (req_write ? entry_allow_write[idx] :
                                 entry_allow_read[idx]) &&
                    req_address >= entry_base[idx] &&
                    request_end_extended[63:0] <= entry_limit[idx])
                    range_match = 1'b1;
            end
        end

        grant = req_valid && policy_locked && !config_error &&
                bulk_data_enable && keyed && range_match;
        deny = req_valid && !grant;
    end

`ifndef SYNTHESIS
    property grant_requires_complete_policy;
        @(posedge clk) grant |-> (req_valid && policy_locked && !config_error &&
                                  bulk_data_enable && keyed && range_match);
    endproperty
    assert property (grant_requires_complete_policy);
`endif
endmodule
