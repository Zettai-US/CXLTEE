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
    output logic [11:0]  req_read_address,
    input  logic [63:0]  req_read_data,
    output logic         req_consume,

    output logic         resp_write,
    output logic [11:0]  resp_write_address,
    output logic [63:0]  resp_write_data,
    output logic [7:0]   resp_write_byteenable,
    output logic         resp_publish,
    output logic [11:0]  resp_publish_length,
    input  logic         resp_pending,
    input  logic         mailbox_error
);
    localparam logic [11:0] MESSAGE_LIMIT = 12'(MAX_MESSAGE_BYTES);
    localparam logic [11:0] RX_LEN = 12'hf00;
    localparam logic [11:0] RX_PENDING = 12'hf08;
    localparam logic [11:0] RX_CONSUME = 12'hf10;
    localparam logic [11:0] TX_LEN = 12'hf18;
    localparam logic [11:0] TX_SUBMIT = 12'hf20;
    localparam logic [11:0] STATUS = 12'hff0;

    logic [11:0] staged_tx_length;
    wire data_access = fw_address < MESSAGE_LIMIT;

    assign fw_waitrequest = 1'b0;
    assign req_read_address = fw_address;
    assign req_consume = fw_write && fw_address == RX_CONSUME &&
                         fw_byteenable[0] && fw_writedata[0];
    assign resp_write = fw_write && data_access;
    assign resp_write_address = fw_address;
    assign resp_write_data = fw_writedata;
    assign resp_write_byteenable = fw_byteenable;
    assign resp_publish = fw_write && fw_address == TX_SUBMIT &&
                          fw_byteenable[0] && fw_writedata[0];
    assign resp_publish_length = staged_tx_length;

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n)
            staged_tx_length <= '0;
        else if (fw_write && fw_address == TX_LEN)
            staged_tx_length <= fw_writedata[11:0];
        else if (resp_publish)
            staged_tx_length <= '0;
    end

    always_comb begin
        fw_readdata = 64'h0;
        fw_readdatavalid = fw_read;
        if (fw_read) begin
            if (data_access)
                fw_readdata = req_read_data;
            else if (fw_address == RX_LEN)
                fw_readdata = {52'h0, req_length};
            else if (fw_address == RX_PENDING)
                fw_readdata = {63'h0, req_pending};
            else if (fw_address == STATUS)
                fw_readdata = {61'h0, mailbox_error,
                               resp_pending, req_pending};
        end
    end
endmodule
