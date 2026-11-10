// Opaque, bounded SPDM/attestation courier mailbox. This block provides
// transport ownership and zeroization only; it does not parse or authenticate
// SPDM. Place an avmm_cdc_bridge in front when the BAR and Rocket clocks differ.
`timescale 1ns/1ps

module cxltee_attestation_mailbox #(
    parameter integer MAX_MESSAGE_BYTES = 3840,
    parameter integer MAX_LOGICAL_MESSAGE_BYTES = 8192,
    parameter integer WORD_COUNT = MAX_MESSAGE_BYTES / 8
) (
    input  logic         clk,
    input  logic         rst_n,
    input  logic         control_plane_enable,
    input  logic         security_clear,
    input  logic [11:0]  avmm_address,
    input  logic         avmm_write,
    input  logic         avmm_read,
    input  logic [63:0]  avmm_writedata,
    input  logic [7:0]   avmm_byteenable,
    output logic         avmm_waitrequest,
    output logic [63:0]  avmm_readdata,
    output logic         avmm_readdatavalid,

    output logic         req_pending,
    output logic [11:0]  req_length,
    output logic [15:0]  req_offset,
    output logic [15:0]  req_total,
    output logic [1:0]   req_flags,
    input  logic [11:0]  req_read_address,
    output logic [63:0]  req_read_data,
    input  logic         req_consume,

    input  logic         resp_write,
    input  logic [11:0]  resp_write_address,
    input  logic [63:0]  resp_write_data,
    input  logic [7:0]   resp_write_byteenable,
    input  logic         resp_publish,
    input  logic [11:0]  resp_publish_length,
    input  logic [15:0]  resp_publish_offset,
    input  logic [15:0]  resp_publish_total,
    input  logic [1:0]   resp_publish_flags,
    output logic         resp_pending,
    output logic         mailbox_error,

    input  logic         scrub_request,
    input  logic         scrub_epoch,
    output logic         scrub_done,
    output logic         scrub_ack_epoch
);
    localparam logic [11:0] REQ_LEN = 12'hf00;
    localparam logic [11:0] REQ_SUBMIT = 12'hf08;
    localparam logic [11:0] RESP_LEN = 12'hf10;
    localparam logic [11:0] RESP_PENDING = 12'hf18;
    localparam logic [11:0] RESP_CONSUME = 12'hf20;
    localparam logic [11:0] REQ_OFFSET = 12'hf28;
    localparam logic [11:0] REQ_TOTAL = 12'hf30;
    localparam logic [11:0] REQ_FLAGS = 12'hf38;
    localparam logic [11:0] RESP_OFFSET = 12'hf40;
    localparam logic [11:0] RESP_TOTAL = 12'hf48;
    localparam logic [11:0] RESP_FLAGS = 12'hf50;
    localparam logic [11:0] STATUS = 12'hff0;
    localparam logic [11:0] MESSAGE_LIMIT = 12'(MAX_MESSAGE_BYTES);
    localparam logic [15:0] LOGICAL_MESSAGE_LIMIT =
        16'(MAX_LOGICAL_MESSAGE_BYTES);
    localparam logic [$clog2(WORD_COUNT)-1:0] LAST_WORD =
        $clog2(WORD_COUNT)'(WORD_COUNT-1);

    logic [63:0] request_ram [0:WORD_COUNT-1];
    logic [63:0] response_ram [0:WORD_COUNT-1];
    logic [7:0] request_valid [0:WORD_COUNT-1];
    logic [7:0] response_valid [0:WORD_COUNT-1];
    logic [11:0] staged_req_length;
    logic [11:0] response_length;
    logic [15:0] staged_req_offset, staged_req_total;
    logic [1:0] staged_req_flags;
    logic [15:0] response_offset, response_total;
    logic [1:0] response_flags;
    logic req_scrub_busy, resp_scrub_busy;
    logic [$clog2(WORD_COUNT)-1:0] req_scrub_index, resp_scrub_index;
    logic policy_was_enabled, clear_was_asserted, initial_scrub_done;
    logic recoverable_scrub_inflight;
    wire scrub_pending = scrub_epoch != scrub_ack_epoch;

    wire host_data_access = avmm_address < MESSAGE_LIMIT;
    wire host_req_write_blocked = req_pending || resp_pending || req_scrub_busy;
    wire legacy_req_metadata = staged_req_offset == 0 &&
                               staged_req_total == 0 &&
                               staged_req_flags == 0;
    wire [15:0] effective_req_total = legacy_req_metadata ?
                                      {4'h0, staged_req_length} :
                                      staged_req_total;
    wire [1:0] effective_req_flags = legacy_req_metadata ? 2'b11 :
                                      staged_req_flags;
    wire legacy_resp_metadata = resp_publish_offset == 0 &&
                                resp_publish_total == 0 &&
                                resp_publish_flags == 0;
    wire [15:0] effective_resp_total = legacy_resp_metadata ?
                                       {4'h0, resp_publish_length} :
                                       resp_publish_total;
    wire [1:0] effective_resp_flags = legacy_resp_metadata ? 2'b11 :
                                       resp_publish_flags;

    function automatic logic frame_metadata_valid(
        input logic [11:0] length,
        input logic [15:0] offset,
        input logic [15:0] total,
        input logic [1:0] flags
    );
        logic [16:0] frame_end;
        begin
            frame_end = {1'b0, offset} + {5'h0, length};
            frame_metadata_valid =
                length != 0 && length <= MESSAGE_LIMIT &&
                total != 0 && total <= LOGICAL_MESSAGE_LIMIT &&
                frame_end <= {1'b0, total} &&
                flags[0] == (offset == 0) &&
                flags[1] == (frame_end == {1'b0, total});
        end
    endfunction

    assign avmm_waitrequest = avmm_write &&
                              (scrub_pending || scrub_request ||
                               (host_data_access && host_req_write_blocked));

    always_comb begin
        req_read_data = 64'h0;
        if (control_plane_enable && !scrub_pending && !scrub_request &&
            req_pending &&
            req_read_address < req_length &&
            req_read_address < MESSAGE_LIMIT) begin
            for (int byte_index = 0; byte_index < 8; byte_index++)
                if (request_valid[req_read_address[11:3]][byte_index] &&
                    ({1'b0, req_read_address} + 13'(byte_index)) <
                    {1'b0, req_length})
                    req_read_data[byte_index*8 +: 8] =
                        request_ram[req_read_address[11:3]][byte_index*8 +: 8];
        end
    end

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            req_pending <= 1'b0;
            req_length <= '0;
            req_offset <= '0;
            req_total <= '0;
            req_flags <= '0;
            staged_req_length <= '0;
            staged_req_offset <= '0;
            staged_req_total <= '0;
            staged_req_flags <= '0;
            resp_pending <= 1'b0;
            response_length <= '0;
            response_offset <= '0;
            response_total <= '0;
            response_flags <= '0;
            mailbox_error <= 1'b0;
            req_scrub_busy <= 1'b0;
            resp_scrub_busy <= 1'b0;
            req_scrub_index <= '0;
            resp_scrub_index <= '0;
            policy_was_enabled <= 1'b0;
            clear_was_asserted <= 1'b0;
            initial_scrub_done <= 1'b0;
            recoverable_scrub_inflight <= 1'b0;
            scrub_done <= 1'b1;
            scrub_ack_epoch <= 1'b0;
        end else begin
            policy_was_enabled <= control_plane_enable;
            clear_was_asserted <= security_clear;
            if (req_scrub_busy) begin
                request_ram[req_scrub_index] <= 64'h0;
                request_valid[req_scrub_index] <= 8'h0;
                if (req_scrub_index == LAST_WORD) begin
                    req_scrub_busy <= 1'b0;
                    req_scrub_index <= '0;
                end else begin
                    req_scrub_index <= req_scrub_index + 1'b1;
                end
            end
            if (resp_scrub_busy) begin
                response_ram[resp_scrub_index] <= 64'h0;
                response_valid[resp_scrub_index] <= 8'h0;
                if (resp_scrub_index == LAST_WORD) begin
                    resp_scrub_busy <= 1'b0;
                    resp_scrub_index <= '0;
                end else begin
                    resp_scrub_index <= resp_scrub_index + 1'b1;
                end
            end

            if (scrub_pending) begin
                req_pending <= 1'b0;
                req_length <= '0;
                req_offset <= '0;
                req_total <= '0;
                req_flags <= '0;
                staged_req_length <= '0;
                staged_req_offset <= '0;
                staged_req_total <= '0;
                staged_req_flags <= '0;
                resp_pending <= 1'b0;
                response_length <= '0;
                response_offset <= '0;
                response_total <= '0;
                response_flags <= '0;
                mailbox_error <= 1'b0;
                scrub_done <= 1'b0;
                if (scrub_request && !recoverable_scrub_inflight) begin
                    req_scrub_busy <= 1'b1;
                    resp_scrub_busy <= 1'b1;
                    req_scrub_index <= '0;
                    resp_scrub_index <= '0;
                    recoverable_scrub_inflight <= 1'b1;
                end else if (recoverable_scrub_inflight &&
                             !req_scrub_busy && !resp_scrub_busy) begin
                    recoverable_scrub_inflight <= 1'b0;
                    scrub_ack_epoch <= scrub_epoch;
                    scrub_done <= 1'b1;
                end
            end else if (scrub_request) begin
                // Hold the acknowledged epoch closed and exactly keyless.
                req_pending <= 1'b0;
                req_length <= '0;
                req_offset <= '0;
                req_total <= '0;
                req_flags <= '0;
                staged_req_length <= '0;
                staged_req_offset <= '0;
                staged_req_total <= '0;
                staged_req_flags <= '0;
                resp_pending <= 1'b0;
                response_length <= '0;
                response_offset <= '0;
                response_total <= '0;
                response_flags <= '0;
                mailbox_error <= 1'b0;
            end else if (!control_plane_enable || security_clear) begin
                req_pending <= 1'b0;
                req_length <= '0;
                req_offset <= '0;
                req_total <= '0;
                req_flags <= '0;
                staged_req_length <= '0;
                staged_req_offset <= '0;
                staged_req_total <= '0;
                staged_req_flags <= '0;
                resp_pending <= 1'b0;
                response_length <= '0;
                response_offset <= '0;
                response_total <= '0;
                response_flags <= '0;
                if (policy_was_enabled || !initial_scrub_done ||
                    (security_clear && !clear_was_asserted)) begin
                    req_scrub_busy <= 1'b1;
                    resp_scrub_busy <= 1'b1;
                    req_scrub_index <= '0;
                    resp_scrub_index <= '0;
                    initial_scrub_done <= 1'b1;
                end
            end else if (avmm_write && !avmm_waitrequest) begin
                if (host_data_access) begin
                    for (int byte_index = 0; byte_index < 8; byte_index++)
                        if (avmm_byteenable[byte_index]) begin
                            request_ram[avmm_address[11:3]][byte_index*8 +: 8]
                                <= avmm_writedata[byte_index*8 +: 8];
                            request_valid[avmm_address[11:3]][byte_index]
                                <= 1'b1;
                        end
                end else if (avmm_address == REQ_LEN) begin
                    staged_req_length <= avmm_writedata[11:0];
                end else if (avmm_address == REQ_OFFSET) begin
                    staged_req_offset <= avmm_writedata[15:0];
                end else if (avmm_address == REQ_TOTAL) begin
                    staged_req_total <= avmm_writedata[15:0];
                end else if (avmm_address == REQ_FLAGS) begin
                    staged_req_flags <= avmm_writedata[1:0];
                end else if (avmm_address == REQ_SUBMIT &&
                             avmm_writedata[0]) begin
                    staged_req_length <= '0;
                    staged_req_offset <= '0;
                    staged_req_total <= '0;
                    staged_req_flags <= '0;
                    if (!frame_metadata_valid(staged_req_length,
                                              staged_req_offset,
                                              effective_req_total,
                                              effective_req_flags) ||
                        req_pending || resp_pending || req_scrub_busy) begin
                        mailbox_error <= 1'b1;
                    end else begin
                        req_pending <= 1'b1;
                        req_length <= staged_req_length;
                        req_offset <= staged_req_offset;
                        req_total <= effective_req_total;
                        req_flags <= effective_req_flags;
                    end
                end else if (avmm_address == RESP_CONSUME &&
                             avmm_writedata[0]) begin
                    if (!resp_pending) begin
                        mailbox_error <= 1'b1;
                    end else begin
                        resp_pending <= 1'b0;
                        response_length <= '0;
                        response_offset <= '0;
                        response_total <= '0;
                        response_flags <= '0;
                        resp_scrub_busy <= 1'b1;
                        resp_scrub_index <= '0;
                    end
                end
            end

            if (control_plane_enable && !scrub_pending && !scrub_request &&
                req_consume) begin
                if (!req_pending) begin
                    mailbox_error <= 1'b1;
                end else begin
                    req_pending <= 1'b0;
                    req_length <= '0;
                    req_offset <= '0;
                    req_total <= '0;
                    req_flags <= '0;
                    staged_req_length <= '0;
                    staged_req_offset <= '0;
                    staged_req_total <= '0;
                    staged_req_flags <= '0;
                    req_scrub_busy <= 1'b1;
                    req_scrub_index <= '0;
                end
            end

            if (control_plane_enable && !scrub_pending && !scrub_request &&
                resp_write) begin
                if (req_pending || resp_pending || resp_scrub_busy ||
                    resp_write_address >= MESSAGE_LIMIT) begin
                    mailbox_error <= 1'b1;
                end else begin
                    for (int byte_index = 0; byte_index < 8; byte_index++)
                        if (resp_write_byteenable[byte_index]) begin
                            response_ram[resp_write_address[11:3]][byte_index*8 +: 8]
                                <= resp_write_data[byte_index*8 +: 8];
                            response_valid[resp_write_address[11:3]][byte_index]
                                <= 1'b1;
                        end
                end
            end
            if (control_plane_enable && !scrub_pending && !scrub_request &&
                resp_publish) begin
                if (req_pending || resp_pending || resp_scrub_busy ||
                    !frame_metadata_valid(resp_publish_length,
                                          resp_publish_offset,
                                          effective_resp_total,
                                          effective_resp_flags)) begin
                    mailbox_error <= 1'b1;
                end else begin
                    resp_pending <= 1'b1;
                    response_length <= resp_publish_length;
                    response_offset <= resp_publish_offset;
                    response_total <= effective_resp_total;
                    response_flags <= effective_resp_flags;
                end
            end
        end
    end

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            avmm_readdata <= 64'h0;
            avmm_readdatavalid <= 1'b0;
        end else begin
            avmm_readdatavalid <= 1'b0;
            if (scrub_pending || scrub_request) begin
                avmm_readdata <= 64'h0;
            end else if (avmm_read && !avmm_waitrequest) begin
                avmm_readdata <= 64'h0;
                if (control_plane_enable && !scrub_pending &&
                    !scrub_request && host_data_access && resp_pending &&
                    avmm_address < response_length) begin
                    for (int byte_index = 0; byte_index < 8; byte_index++)
                        if (response_valid[avmm_address[11:3]][byte_index] &&
                            ({1'b0, avmm_address} + 13'(byte_index)) <
                            {1'b0, response_length})
                            avmm_readdata[byte_index*8 +: 8] <=
                                response_ram[avmm_address[11:3]][byte_index*8 +: 8];
                end else if (control_plane_enable && avmm_address == RESP_LEN) begin
                    avmm_readdata <= {52'h0, response_length};
                end else if (control_plane_enable && avmm_address == RESP_PENDING) begin
                    avmm_readdata <= {63'h0, resp_pending};
                end else if (control_plane_enable && avmm_address == RESP_OFFSET) begin
                    avmm_readdata <= {48'h0, response_offset};
                end else if (control_plane_enable && avmm_address == RESP_TOTAL) begin
                    avmm_readdata <= {48'h0, response_total};
                end else if (control_plane_enable && avmm_address == RESP_FLAGS) begin
                    avmm_readdata <= {62'h0, response_flags};
                end else if (control_plane_enable && avmm_address == STATUS) begin
                    avmm_readdata <= {61'h0, mailbox_error,
                                      resp_pending, req_pending};
                end
                avmm_readdatavalid <= 1'b1;
            end
        end
    end

`ifndef SYNTHESIS
    property exclusive_ownership;
        @(posedge clk) !(req_pending && resp_pending);
    endproperty
    assert property (exclusive_ownership);
`endif
endmodule
