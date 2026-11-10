// CXL secure-stream v1 record parser.
//
// Wire format, as 64-bit words in arrival order:
//
//   W0  [31:0]  magic = 0x43584c54
//       [39:32] version = 1
//       [47:40] header words = 8
//       [63:48] flags = 0
//   W1  session_id
//   W2  [31:0] epoch, [32] direction, [48:33] stream_id, [63:49] reserved
//   W3  sequence
//   W4  [31:0] payload length in bytes, [63:32] reserved
//   W5  nonce[63:0]
//   W6  [31:0] nonce[95:64], [63:32] reserved
//   W7  reserved
//   ... ciphertext, exactly payload length bytes
//   ... 128-bit GCM tag, low 64-bit word first
//
// V1 payloads are nonzero, bounded by MAX_PAYLOAD_BYTES, and 64-byte aligned
// to match the current 512-bit AES-GCM engine's accounting granularity.
// Any malformed header moves the parser into a fatal state. It accepts no more
// attacker-controlled input until clear_error explicitly restores alignment.

`timescale 1ns/1ps

module hdm_secure_record_parser #(
    parameter int MAX_PAYLOAD_BYTES = 4096
) (
    input  logic         clk,
    input  logic         rst_n,
    input  logic         zeroize,
    input  logic         clear_error,

    input  logic         in_valid,
    output logic         in_ready,
    input  logic [63:0]  in_data,

    output logic         record_valid,
    input  logic         record_ready,
    output logic [63:0]  record_session_id,
    output logic [31:0]  record_epoch,
    output logic         record_direction,
    output logic [15:0]  record_stream_id,
    output logic [63:0]  record_sequence,
    output logic [15:0]  record_length,
    output logic [95:0]  record_nonce,
    output logic [511:0] record_aad,

    output logic         cipher_valid,
    input  logic         cipher_ready,
    output logic [63:0]  cipher_data,
    output logic         cipher_last,

    output logic         tag_valid,
    input  logic         tag_ready,
    output logic [127:0] tag,

    output logic         fatal_error,
    // Fault-injection benches seed this holder hierarchically. Keep one live
    // simulator signal instead of a coroutine-local alias (Verilator 5.028).
    output logic [7:0]   error_status /* verilator public_flat_rw */
);

    localparam logic [31:0] RECORD_MAGIC = 32'h4358_4c54;
    localparam logic [7:0] RECORD_VERSION = 8'd1;
    localparam logic [7:0] HEADER_WORDS = 8'd8;

    initial begin
        if (MAX_PAYLOAD_BYTES < 64 || MAX_PAYLOAD_BYTES > 65535)
            $error("MAX_PAYLOAD_BYTES must be in [64, 65535]");
        if ((MAX_PAYLOAD_BYTES % 64) != 0)
            $error("MAX_PAYLOAD_BYTES must be 64-byte aligned");
    end

    typedef enum logic [2:0] {
        ST_HEADER,
        ST_METADATA,
        ST_CIPHERTEXT,
        ST_TAG_LOW,
        ST_TAG_HIGH,
        ST_TAG_OUTPUT,
        ST_FATAL
    } state_t;

    state_t state;
    logic [2:0] header_index;
    logic [63:0] header_word [0:7];
    logic [15:0] cipher_words_remaining;
    logic [127:0] captured_tag;

    wire in_fire = in_valid && in_ready;
    wire record_fire = record_valid && record_ready;
    wire cipher_fire = cipher_valid && cipher_ready;
    wire tag_fire = tag_valid && tag_ready;

    wire header_fields_valid =
        header_word[0][31:0] == RECORD_MAGIC &&
        header_word[0][39:32] == RECORD_VERSION &&
        header_word[0][47:40] == HEADER_WORDS &&
        header_word[0][63:48] == 16'h0000 &&
        header_word[2][63:49] == 15'h0000 &&
        header_word[4][63:32] == 32'h0000_0000 &&
        header_word[6][63:32] == 32'h0000_0000;

    wire length_valid =
        header_word[4][31:0] != 32'd0 &&
        header_word[4][31:0] <= 32'(MAX_PAYLOAD_BYTES) &&
        header_word[4][5:0] == 6'h00;

    assign in_ready =
        state == ST_HEADER ||
        (state == ST_CIPHERTEXT && cipher_ready) ||
        state == ST_TAG_LOW ||
        state == ST_TAG_HIGH;

    assign record_valid = state == ST_METADATA;
    assign record_session_id = header_word[1];
    assign record_epoch = header_word[2][31:0];
    assign record_direction = header_word[2][32];
    assign record_stream_id = header_word[2][48:33];
    assign record_sequence = header_word[3];
    assign record_length = header_word[4][15:0];
    assign record_nonce = {header_word[6][31:0], header_word[5]};
    assign record_aad = {
        header_word[7], header_word[6], header_word[5], header_word[4],
        header_word[3], header_word[2], header_word[1], header_word[0]
    };

    assign cipher_valid = state == ST_CIPHERTEXT && in_valid;
    assign cipher_data = in_data;
    assign cipher_last = state == ST_CIPHERTEXT &&
                         cipher_words_remaining == 16'd1;

    assign tag_valid = state == ST_TAG_OUTPUT;
    assign tag = captured_tag;
    assign fatal_error = state == ST_FATAL;

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            state <= ST_HEADER;
            header_index <= 3'd0;
            cipher_words_remaining <= 16'd0;
            captured_tag <= 128'h0;
            error_status <= 8'h0;
            for (int i = 0; i < 8; i++)
                header_word[i] <= 64'h0;
        end else if (zeroize || clear_error) begin
            state <= ST_HEADER;
            header_index <= 3'd0;
            cipher_words_remaining <= 16'd0;
            captured_tag <= 128'h0;
            error_status <= 8'h0;
            for (int i = 0; i < 8; i++)
                header_word[i] <= 64'h0;
        end else begin
            case (state)
                ST_HEADER: begin
                    if (in_fire) begin
                        header_word[header_index] <= in_data;
                        if (header_index == 3'd7) begin
                            header_index <= 3'd0;
                            if (!header_fields_valid || in_data != 64'h0 ||
                                !length_valid) begin
                                if (!header_fields_valid || in_data != 64'h0)
                                    error_status[0] <= 1'b1;
                                if (!length_valid)
                                    error_status[1] <= 1'b1;
                                state <= ST_FATAL;
                            end else begin
                                cipher_words_remaining <=
                                    16'(header_word[4][31:0] >> 3);
                                state <= ST_METADATA;
                            end
                        end else begin
                            header_index <= header_index + 3'd1;
                        end
                    end
                end

                ST_METADATA: begin
                    if (record_fire)
                        state <= ST_CIPHERTEXT;
                end

                ST_CIPHERTEXT: begin
                    if (cipher_fire) begin
                        if (cipher_words_remaining == 16'd1) begin
                            cipher_words_remaining <= 16'd0;
                            state <= ST_TAG_LOW;
                        end else begin
                            cipher_words_remaining <= cipher_words_remaining - 16'd1;
                        end
                    end
                end

                ST_TAG_LOW: begin
                    if (in_fire) begin
                        captured_tag[63:0] <= in_data;
                        state <= ST_TAG_HIGH;
                    end
                end

                ST_TAG_HIGH: begin
                    if (in_fire) begin
                        captured_tag[127:64] <= in_data;
                        state <= ST_TAG_OUTPUT;
                    end
                end

                ST_TAG_OUTPUT: begin
                    if (tag_fire) begin
                        captured_tag <= 128'h0;
                        state <= ST_HEADER;
                    end
                end

                ST_FATAL: begin
                    state <= ST_FATAL;
                end

                default: begin
                    error_status[2] <= 1'b1;
                    state <= ST_FATAL;
                end
            endcase
        end
    end

endmodule
