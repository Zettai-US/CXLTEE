// Opaque, bounded SPDM/attestation courier mailbox. This block provides
// transport ownership and zeroization only; it does not parse or authenticate
// SPDM. Place an avmm_cdc_bridge in front when the BAR and Rocket clocks differ.
`timescale 1ns/1ps

module cxltee_attestation_mailbox #(
    parameter integer MAX_MESSAGE_BYTES = 3840,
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
    input  logic [11:0]  req_read_address,
    output logic [63:0]  req_read_data,
    input  logic         req_consume,

    input  logic         resp_write,
    input  logic [11:0]  resp_write_address,
    input  logic [63:0]  resp_write_data,
    input  logic [7:0]   resp_write_byteenable,
    input  logic         resp_publish,
    input  logic [11:0]  resp_publish_length,
    output logic         resp_pending,
    output logic         mailbox_error
);
    localparam logic [11:0] REQ_LEN = 12'hf00;
    localparam logic [11:0] REQ_SUBMIT = 12'hf08;
    localparam logic [11:0] RESP_LEN = 12'hf10;
    localparam logic [11:0] RESP_PENDING = 12'hf18;
    localparam logic [11:0] RESP_CONSUME = 12'hf20;
    localparam logic [11:0] STATUS = 12'hff0;
    localparam logic [11:0] MESSAGE_LIMIT = 12'(MAX_MESSAGE_BYTES);
    localparam logic [$clog2(WORD_COUNT)-1:0] LAST_WORD =
        $clog2(WORD_COUNT)'(WORD_COUNT-1);

    logic [63:0] request_ram [0:WORD_COUNT-1];
    logic [63:0] response_ram [0:WORD_COUNT-1];
    logic [7:0] request_valid [0:WORD_COUNT-1];
    logic [7:0] response_valid [0:WORD_COUNT-1];
    logic [11:0] staged_req_length;
    logic [11:0] response_length;
    logic req_scrub_busy, resp_scrub_busy;
    logic [$clog2(WORD_COUNT)-1:0] req_scrub_index, resp_scrub_index;
    logic policy_was_enabled, clear_was_asserted, initial_scrub_done;

    wire host_data_access = avmm_address < MESSAGE_LIMIT;
    wire host_req_write_blocked = req_pending || resp_pending || req_scrub_busy;

    assign avmm_waitrequest = avmm_write && host_data_access &&
                              host_req_write_blocked;

    always_comb begin
        req_read_data = 64'h0;
        if (control_plane_enable && req_pending &&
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
            staged_req_length <= '0;
            resp_pending <= 1'b0;
            response_length <= '0;
            mailbox_error <= 1'b0;
            req_scrub_busy <= 1'b0;
            resp_scrub_busy <= 1'b0;
            req_scrub_index <= '0;
            resp_scrub_index <= '0;
            policy_was_enabled <= 1'b0;
            clear_was_asserted <= 1'b0;
            initial_scrub_done <= 1'b0;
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

            if (!control_plane_enable || security_clear) begin
                req_pending <= 1'b0;
                req_length <= '0;
                staged_req_length <= '0;
                resp_pending <= 1'b0;
                response_length <= '0;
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
                end else if (avmm_address == REQ_SUBMIT &&
                             avmm_writedata[0]) begin
                    if (staged_req_length == 0 ||
                        staged_req_length > MESSAGE_LIMIT ||
                        req_pending || resp_pending || req_scrub_busy) begin
                        mailbox_error <= 1'b1;
                    end else begin
                        req_pending <= 1'b1;
                        req_length <= staged_req_length;
                    end
                end else if (avmm_address == RESP_CONSUME &&
                             avmm_writedata[0]) begin
                    if (!resp_pending) begin
                        mailbox_error <= 1'b1;
                    end else begin
                        resp_pending <= 1'b0;
                        response_length <= '0;
                        resp_scrub_busy <= 1'b1;
                        resp_scrub_index <= '0;
                    end
                end
            end

            if (control_plane_enable && req_consume) begin
                if (!req_pending) begin
                    mailbox_error <= 1'b1;
                end else begin
                    req_pending <= 1'b0;
                    req_length <= '0;
                    staged_req_length <= '0;
                    req_scrub_busy <= 1'b1;
                    req_scrub_index <= '0;
                end
            end

            if (control_plane_enable && resp_write) begin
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
            if (control_plane_enable && resp_publish) begin
                if (req_pending || resp_pending || resp_scrub_busy ||
                    resp_publish_length == 0 ||
                    resp_publish_length > MESSAGE_LIMIT) begin
                    mailbox_error <= 1'b1;
                end else begin
                    resp_pending <= 1'b1;
                    response_length <= resp_publish_length;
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
            if (avmm_read && !avmm_waitrequest) begin
                avmm_readdata <= 64'h0;
                if (control_plane_enable && host_data_access && resp_pending &&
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
