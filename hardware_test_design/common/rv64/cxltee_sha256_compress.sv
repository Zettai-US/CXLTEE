// Iterative SHA-256 compression function. The caller supplies the chaining
// state and one complete 512-bit block in SHA byte order (first byte at bit
// 511). This block has no message parser or padding shortcuts.
`timescale 1ns/1ps

module cxltee_sha256_compress (
    input  logic         clk,
    input  logic         rst_n,
    input  logic         zeroize,
    input  logic         start,
    input  logic [255:0] initial_state,
    input  logic [511:0] block,
    output logic         ready,
    output logic         done,
    output logic [255:0] state_out
);
    logic [31:0] base [0:7];
    logic [31:0] w [0:63];
    logic [31:0] a, b, c, d, e, f, g, h;
    logic [6:0] round;
    logic busy;

    function automatic logic [31:0] rotr(
        input logic [31:0] x, input integer n);
        rotr = (x >> n) | (x << (32 - n));
    endfunction
    function automatic logic [31:0] big_sigma0(input logic [31:0] x);
        big_sigma0 = rotr(x, 2) ^ rotr(x, 13) ^ rotr(x, 22);
    endfunction
    function automatic logic [31:0] big_sigma1(input logic [31:0] x);
        big_sigma1 = rotr(x, 6) ^ rotr(x, 11) ^ rotr(x, 25);
    endfunction
    function automatic logic [31:0] small_sigma0(input logic [31:0] x);
        small_sigma0 = rotr(x, 7) ^ rotr(x, 18) ^ (x >> 3);
    endfunction
    function automatic logic [31:0] small_sigma1(input logic [31:0] x);
        small_sigma1 = rotr(x, 17) ^ rotr(x, 19) ^ (x >> 10);
    endfunction
    function automatic logic [31:0] choose(
        input logic [31:0] x, y, z);
        choose = (x & y) ^ (~x & z);
    endfunction
    function automatic logic [31:0] majority(
        input logic [31:0] x, y, z);
        majority = (x & y) ^ (x & z) ^ (y & z);
    endfunction
    function automatic logic [31:0] k(input logic [5:0] index);
        case (index)
            0: k=32'h428a2f98;  1: k=32'h71374491;
            2: k=32'hb5c0fbcf;  3: k=32'he9b5dba5;
            4: k=32'h3956c25b;  5: k=32'h59f111f1;
            6: k=32'h923f82a4;  7: k=32'hab1c5ed5;
            8: k=32'hd807aa98;  9: k=32'h12835b01;
            10:k=32'h243185be; 11:k=32'h550c7dc3;
            12:k=32'h72be5d74; 13:k=32'h80deb1fe;
            14:k=32'h9bdc06a7; 15:k=32'hc19bf174;
            16:k=32'he49b69c1; 17:k=32'hefbe4786;
            18:k=32'h0fc19dc6; 19:k=32'h240ca1cc;
            20:k=32'h2de92c6f; 21:k=32'h4a7484aa;
            22:k=32'h5cb0a9dc; 23:k=32'h76f988da;
            24:k=32'h983e5152; 25:k=32'ha831c66d;
            26:k=32'hb00327c8; 27:k=32'hbf597fc7;
            28:k=32'hc6e00bf3; 29:k=32'hd5a79147;
            30:k=32'h06ca6351; 31:k=32'h14292967;
            32:k=32'h27b70a85; 33:k=32'h2e1b2138;
            34:k=32'h4d2c6dfc; 35:k=32'h53380d13;
            36:k=32'h650a7354; 37:k=32'h766a0abb;
            38:k=32'h81c2c92e; 39:k=32'h92722c85;
            40:k=32'ha2bfe8a1; 41:k=32'ha81a664b;
            42:k=32'hc24b8b70; 43:k=32'hc76c51a3;
            44:k=32'hd192e819; 45:k=32'hd6990624;
            46:k=32'hf40e3585; 47:k=32'h106aa070;
            48:k=32'h19a4c116; 49:k=32'h1e376c08;
            50:k=32'h2748774c; 51:k=32'h34b0bcb5;
            52:k=32'h391c0cb3; 53:k=32'h4ed8aa4a;
            54:k=32'h5b9cca4f; 55:k=32'h682e6ff3;
            56:k=32'h748f82ee; 57:k=32'h78a5636f;
            58:k=32'h84c87814; 59:k=32'h8cc70208;
            60:k=32'h90befffa; 61:k=32'ha4506ceb;
            62:k=32'hbef9a3f7; default:k=32'hc67178f2;
        endcase
    endfunction

    always_ff @(posedge clk or negedge rst_n) begin : compress
        logic [31:0] wt, t1, t2;
        logic [31:0] na, nb, nc, nd, ne, nf, ng, nh;
        if (!rst_n) begin
            ready <= 1'b1;
            done <= 1'b0;
            state_out <= '0;
            round <= '0;
            busy <= 1'b0;
            a <= '0; b <= '0; c <= '0; d <= '0;
            e <= '0; f <= '0; g <= '0; h <= '0;
            for (int i = 0; i < 8; i++) base[i] <= '0;
            for (int i = 0; i < 64; i++) w[i] <= '0;
        end else if (zeroize) begin
            ready <= 1'b1;
            done <= 1'b0;
            state_out <= '0;
            round <= '0;
            busy <= 1'b0;
            a <= '0; b <= '0; c <= '0; d <= '0;
            e <= '0; f <= '0; g <= '0; h <= '0;
            for (int i = 0; i < 8; i++) base[i] <= '0;
            for (int i = 0; i < 64; i++) w[i] <= '0;
        end else begin
            done <= 1'b0;
            if (start && !busy) begin
                for (int i = 0; i < 8; i++)
                    base[i] <= initial_state[255-i*32 -: 32];
                for (int i = 0; i < 16; i++)
                    w[i] <= block[511-i*32 -: 32];
                for (int i = 16; i < 64; i++) w[i] <= '0;
                a <= initial_state[255 -: 32];
                b <= initial_state[223 -: 32];
                c <= initial_state[191 -: 32];
                d <= initial_state[159 -: 32];
                e <= initial_state[127 -: 32];
                f <= initial_state[95  -: 32];
                g <= initial_state[63  -: 32];
                h <= initial_state[31  -: 32];
                round <= 0;
                busy <= 1'b1;
                ready <= 1'b0;
                state_out <= '0;
            end else if (busy) begin
                if (round < 16)
                    wt = w[round[5:0]];
                else begin
                    wt = small_sigma1(w[round-2]) + w[round-7] +
                         small_sigma0(w[round-15]) + w[round-16];
                    w[round[5:0]] <= wt;
                end
                t1 = h + big_sigma1(e) + choose(e, f, g) +
                     k(round[5:0]) + wt;
                t2 = big_sigma0(a) + majority(a, b, c);
                na = t1 + t2;
                nb = a;
                nc = b;
                nd = c;
                ne = d + t1;
                nf = e;
                ng = f;
                nh = g;

                if (round == 63) begin
                    state_out <= {
                        base[0] + na, base[1] + nb,
                        base[2] + nc, base[3] + nd,
                        base[4] + ne, base[5] + nf,
                        base[6] + ng, base[7] + nh
                    };
                    busy <= 1'b0;
                    ready <= 1'b1;
                    done <= 1'b1;
                    round <= '0;
                    a <= '0; b <= '0; c <= '0; d <= '0;
                    e <= '0; f <= '0; g <= '0; h <= '0;
                    for (int i = 0; i < 8; i++) base[i] <= '0;
                    for (int i = 0; i < 64; i++) w[i] <= '0;
                end else begin
                    a <= na; b <= nb; c <= nc; d <= nd;
                    e <= ne; f <= nf; g <= ng; h <= nh;
                    round <= round + 1'b1;
                end
            end
        end
    end

`ifndef SYNTHESIS
    assert property (@(posedge clk) start |-> ready);
    assert property (@(posedge clk) zeroize |=> state_out == 0 && ready);
`endif
endmodule
