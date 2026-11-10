// Rocket-side 64-bit MMIO adapter for cxltee_attestation_mailbox.
// Reads consume the host-to-device (H2D) bank; writes fill the
// device-to-host (D2H) bank. The opaque transport does not parse SPDM.
`timescale 1ns/1ps

module cxltee_attestation_fw_mmio #(
    parameter integer MAX_MESSAGE_BYTES = 3840
) (
    input  logic         clk,
    input  logic         rst_n,
    input  logic [11:0]  fw_address,
    input  logic         fw_write,
    input  logic         fw_read,
    input  logic [63:0]  fw_writedata,
    input  logic [7:0]   fw_byteenable,
    output logic         fw_waitrequest,
    output logic [63:0]  fw_readdata,
    output logic         fw_readdatavalid,

    input  logic         req_pending,
    input  logic [11:0]  req_length,
    input  logic [15:0]  req_offset,
    input  logic [15:0]  req_total,
    input  logic [1:0]   req_flags,
    output logic [11:0]  req_read_address,
    input  logic [63:0]  req_read_data,
    output logic         req_consume,

    output logic         resp_write,
    output logic [11:0]  resp_write_address,
    output logic [63:0]  resp_write_data,
    output logic [7:0]   resp_write_byteenable,
    output logic         resp_publish,
    output logic [11:0]  resp_publish_length,
    output logic [15:0]  resp_publish_offset,
    output logic [15:0]  resp_publish_total,
    output logic [1:0]   resp_publish_flags,
    input  logic         resp_pending,
    input  logic         mailbox_error,

    input  logic         scrub_request,
    input  logic         scrub_epoch,
    output logic         scrub_done,
    output logic         scrub_ack_epoch
);
    localparam logic [11:0] MESSAGE_LIMIT = 12'(MAX_MESSAGE_BYTES);
    localparam logic [11:0] RX_LEN = 12'hf00;
    localparam logic [11:0] RX_PENDING = 12'hf08;
    localparam logic [11:0] RX_CONSUME = 12'hf10;
    localparam logic [11:0] TX_LEN = 12'hf18;
    localparam logic [11:0] TX_SUBMIT = 12'hf20;
    localparam logic [11:0] RX_OFFSET = 12'hf28;
    localparam logic [11:0] RX_TOTAL = 12'hf30;
    localparam logic [11:0] RX_FLAGS = 12'hf38;
    localparam logic [11:0] TX_OFFSET = 12'hf40;
    localparam logic [11:0] TX_TOTAL = 12'hf48;
    localparam logic [11:0] TX_FLAGS = 12'hf50;
    localparam logic [11:0] STATUS = 12'hff0;

    logic [11:0] staged_tx_length;
    logic [15:0] staged_tx_offset, staged_tx_total;
    logic [1:0] staged_tx_flags;
    wire data_access = fw_address < MESSAGE_LIMIT;
    wire scrub_pending = scrub_epoch != scrub_ack_epoch;
    wire local_open = !scrub_pending && !scrub_request;

    assign fw_waitrequest = 1'b0;
    assign req_read_address = local_open ? fw_address : 12'h0;
    assign req_consume = local_open && fw_write && fw_address == RX_CONSUME &&
                         fw_byteenable[0] && fw_writedata[0];
    assign resp_write = local_open && fw_write && data_access;
    assign resp_write_address = fw_address;
    assign resp_write_data = fw_writedata;
    assign resp_write_byteenable = fw_byteenable;
    assign resp_publish = local_open && fw_write && fw_address == TX_SUBMIT &&
                          fw_byteenable[0] && fw_writedata[0];
    assign resp_publish_length = staged_tx_length;
    assign resp_publish_offset = staged_tx_offset;
    assign resp_publish_total = staged_tx_total;
    assign resp_publish_flags = staged_tx_flags;

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            staged_tx_length <= '0;
            staged_tx_offset <= '0;
            staged_tx_total <= '0;
            staged_tx_flags <= '0;
            scrub_done <= 1'b1;
            scrub_ack_epoch <= 1'b0;
        end else if (scrub_pending) begin
            staged_tx_length <= '0;
            staged_tx_offset <= '0;
            staged_tx_total <= '0;
            staged_tx_flags <= '0;
            scrub_done <= 1'b0;
            if (scrub_request) begin
                scrub_ack_epoch <= scrub_epoch;
                scrub_done <= 1'b1;
            end
        end else if (scrub_request) begin
            staged_tx_length <= '0;
            staged_tx_offset <= '0;
            staged_tx_total <= '0;
            staged_tx_flags <= '0;
        end else begin
            if (fw_write && fw_address == TX_LEN)
                staged_tx_length <= fw_writedata[11:0];
            else if (fw_write && fw_address == TX_OFFSET)
                staged_tx_offset <= fw_writedata[15:0];
            else if (fw_write && fw_address == TX_TOTAL)
                staged_tx_total <= fw_writedata[15:0];
            else if (fw_write && fw_address == TX_FLAGS)
                staged_tx_flags <= fw_writedata[1:0];
            else if (resp_publish) begin
                staged_tx_length <= '0;
                staged_tx_offset <= '0;
                staged_tx_total <= '0;
                staged_tx_flags <= '0;
            end
        end
    end

    always_comb begin
        fw_readdata = 64'h0;
        fw_readdatavalid = fw_read;
        if (fw_read && local_open) begin
            if (data_access)
                fw_readdata = req_read_data;
            else if (fw_address == RX_LEN)
                fw_readdata = {52'h0, req_length};
            else if (fw_address == RX_PENDING)
                fw_readdata = {63'h0, req_pending};
            else if (fw_address == RX_OFFSET)
                fw_readdata = {48'h0, req_offset};
            else if (fw_address == RX_TOTAL)
                fw_readdata = {48'h0, req_total};
            else if (fw_address == RX_FLAGS)
                fw_readdata = {62'h0, req_flags};
            else if (fw_address == STATUS)
                fw_readdata = {61'h0, mailbox_error,
                               resp_pending, req_pending};
        end
    end


`ifndef SYNTHESIS
    // Simulation history is valid only after one active edge in this reset
    // epoch, including resets that assert between sampled clock edges.
    logic scrub_checker_active;
    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) scrub_checker_active <= 1'b0;
        else scrub_checker_active <= 1'b1;
    end
    assert property (@(posedge clk) disable iff (!rst_n)
        scrub_checker_active &&
        $past(scrub_request && scrub_epoch != scrub_ack_epoch) |->
        scrub_done && scrub_ack_epoch == scrub_epoch &&
        staged_tx_length == 0 && staged_tx_offset == 0 &&
        staged_tx_total == 0 && staged_tx_flags == 0 &&
        !resp_write && !resp_publish);
`endif
endmodule
