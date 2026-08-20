// Fixed-shape HMAC-SHA256 used by the NVIDIA CC forward ratchet. It implements
// HKDF-Expand(PRK, label, 32), which is exactly one HMAC block:
// HMAC-SHA256(PRK, label || 0x01). The four accepted labels are constants and
// their NUL terminators are deliberately excluded.
`timescale 1ns/1ps

module cxltee_hmac_sha256_label (
    input  logic         clk,
    input  logic         rst_n,
    input  logic         zeroize,
    input  logic         start,
    input  logic [255:0] prk,
    input  logic [1:0]   label_select,
    output logic         ready,
    output logic         done,
    output logic [255:0] digest
);
    localparam logic [255:0] SHA256_INIT = {
        32'h6a09e667, 32'hbb67ae85, 32'h3c6ef372, 32'ha54ff53a,
        32'h510e527f, 32'h9b05688c, 32'h1f83d9ab, 32'h5be0cd19
    };

    typedef enum logic [3:0] {
        IDLE, INNER_PAD_START, INNER_PAD_WAIT,
        INNER_TAIL_START, INNER_TAIL_WAIT,
        OUTER_PAD_START, OUTER_PAD_WAIT,
        OUTER_TAIL_START, OUTER_TAIL_WAIT, COMPLETE
    } state_t;
    state_t state;

    logic [255:0] key_latched;
    logic [1:0] label_latched;
    logic [255:0] inner_digest;
    logic comp_start, comp_ready, comp_done;
    logic [255:0] comp_initial_state, comp_state_out;
    logic [511:0] comp_block;

    function automatic integer label_length(input logic [1:0] select);
        case (select)
            2'd0: label_length = 10; // ce_channel
            2'd1: label_length = 11; // update_key1
            2'd2: label_length = 11; // update_key2
            default: label_length = 15; // update_keyseeed [sic]
        endcase
    endfunction

    function automatic logic [7:0] label_byte(
        input logic [1:0] select, input integer index);
        begin
            label_byte = 8'h00;
            case (select)
                2'd0: case (index)
                    0:label_byte="c"; 1:label_byte="e"; 2:label_byte="_";
                    3:label_byte="c"; 4:label_byte="h"; 5:label_byte="a";
                    6:label_byte="n"; 7:label_byte="n"; 8:label_byte="e";
                    9:label_byte="l"; default:label_byte=0;
                endcase
                2'd1: case (index)
                    0:label_byte="u"; 1:label_byte="p"; 2:label_byte="d";
                    3:label_byte="a"; 4:label_byte="t"; 5:label_byte="e";
                    6:label_byte="_"; 7:label_byte="k"; 8:label_byte="e";
                    9:label_byte="y"; 10:label_byte="1"; default:label_byte=0;
                endcase
                2'd2: case (index)
                    0:label_byte="u"; 1:label_byte="p"; 2:label_byte="d";
                    3:label_byte="a"; 4:label_byte="t"; 5:label_byte="e";
                    6:label_byte="_"; 7:label_byte="k"; 8:label_byte="e";
                    9:label_byte="y"; 10:label_byte="2"; default:label_byte=0;
                endcase
                default: case (index)
                    0:label_byte="u"; 1:label_byte="p"; 2:label_byte="d";
                    3:label_byte="a"; 4:label_byte="t"; 5:label_byte="e";
                    6:label_byte="_"; 7:label_byte="k"; 8:label_byte="e";
                    9:label_byte="y"; 10:label_byte="s"; 11:label_byte="e";
                    12:label_byte="e"; 13:label_byte="e"; 14:label_byte="d";
                    default:label_byte=0;
                endcase
            endcase
        end
    endfunction

    function automatic logic [511:0] key_pad_block(
        input logic [255:0] key, input logic [7:0] pad);
        logic [511:0] value;
        logic [7:0] key_byte;
        begin
            value = '0;
            for (int i = 0; i < 64; i++) begin
                key_byte = (i < 32) ? key[255-i*8 -: 8] : 8'h00;
                value[511-i*8 -: 8] = key_byte ^ pad;
            end
            key_pad_block = value;
        end
    endfunction

    function automatic logic [511:0] inner_tail_block(
        input logic [1:0] select);
        logic [511:0] value;
        integer length;
        begin
            value = '0;
            length = label_length(select);
            for (int i = 0; i < 15; i++)
                if (i < length)
                    value[511-i*8 -: 8] = label_byte(select, i);
            value[511-length*8 -: 8] = 8'h01;
            value[511-(length+1)*8 -: 8] = 8'h80;
            value[63:0] = 64'd520 + (64'($unsigned(length)) << 3);
            inner_tail_block = value;
        end
    endfunction

    function automatic logic [511:0] outer_tail_block(
        input logic [255:0] inner_hash);
        logic [511:0] value;
        begin
            value = '0;
            value[511 -: 256] = inner_hash;
            value[255 -: 8] = 8'h80;
            value[63:0] = 64'd768;
            outer_tail_block = value;
        end
    endfunction

    cxltee_sha256_compress u_compress (
        .clk(clk), .rst_n(rst_n), .zeroize(zeroize),
        .start(comp_start), .initial_state(comp_initial_state),
        .block(comp_block), .ready(comp_ready), .done(comp_done),
        .state_out(comp_state_out)
    );

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            state <= IDLE;
            ready <= 1'b1;
            done <= 1'b0;
            digest <= '0;
            key_latched <= '0;
            label_latched <= '0;
            inner_digest <= '0;
            comp_start <= 1'b0;
            comp_initial_state <= '0;
            comp_block <= '0;
        end else if (zeroize) begin
            state <= IDLE;
            ready <= 1'b1;
            done <= 1'b0;
            digest <= '0;
            key_latched <= '0;
            label_latched <= '0;
            inner_digest <= '0;
            comp_start <= 1'b0;
            comp_initial_state <= '0;
            comp_block <= '0;
        end else begin
            done <= 1'b0;
            comp_start <= 1'b0;
            case (state)
                IDLE: if (start) begin
                    key_latched <= prk;
                    label_latched <= label_select;
                    digest <= '0;
                    ready <= 1'b0;
                    state <= INNER_PAD_START;
                end
                INNER_PAD_START: if (comp_ready) begin
                    comp_initial_state <= SHA256_INIT;
                    comp_block <= key_pad_block(key_latched, 8'h36);
                    comp_start <= 1'b1;
                    state <= INNER_PAD_WAIT;
                end
                INNER_PAD_WAIT: if (comp_done) begin
                    comp_initial_state <= comp_state_out;
                    state <= INNER_TAIL_START;
                end
                INNER_TAIL_START: if (comp_ready) begin
                    comp_block <= inner_tail_block(label_latched);
                    comp_start <= 1'b1;
                    state <= INNER_TAIL_WAIT;
                end
                INNER_TAIL_WAIT: if (comp_done) begin
                    inner_digest <= comp_state_out;
                    state <= OUTER_PAD_START;
                end
                OUTER_PAD_START: if (comp_ready) begin
                    comp_initial_state <= SHA256_INIT;
                    comp_block <= key_pad_block(key_latched, 8'h5c);
                    comp_start <= 1'b1;
                    state <= OUTER_PAD_WAIT;
                end
                OUTER_PAD_WAIT: if (comp_done) begin
                    comp_initial_state <= comp_state_out;
                    state <= OUTER_TAIL_START;
                end
                OUTER_TAIL_START: if (comp_ready) begin
                    comp_block <= outer_tail_block(inner_digest);
                    comp_start <= 1'b1;
                    state <= OUTER_TAIL_WAIT;
                end
                OUTER_TAIL_WAIT: if (comp_done) begin
                    digest <= comp_state_out;
                    key_latched <= '0;
                    label_latched <= '0;
                    inner_digest <= '0;
                    comp_initial_state <= '0;
                    comp_block <= '0;
                    state <= COMPLETE;
                end
                COMPLETE: begin
                    done <= 1'b1;
                    ready <= 1'b1;
                    state <= IDLE;
                end
                default: state <= IDLE;
            endcase
        end
    end

`ifndef SYNTHESIS
    assert property (@(posedge clk) start |-> ready);
    assert property (@(posedge clk) zeroize |=> digest == 0 && ready);
`endif
endmodule
