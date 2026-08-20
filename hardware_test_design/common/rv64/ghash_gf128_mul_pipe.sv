`timescale 1ns/1ps

module ghash_gf128_mul_pipe (
    input  logic         clk,
    input  logic         rst_n,
    input  logic         zeroize,
    input  logic         start,
    output logic         ready,
    input  logic [127:0] x,
    input  logic [127:0] y,
    output logic         done,
    output logic [127:0] result
);

    logic [5:0] valid_pipe;
    logic       done_q;
    logic [127:0] result_q;

    logic [31:0] s0_a_lo  [0:2];
    logic [31:0] s0_a_hi  [0:2];
    logic [31:0] s0_a_xor [0:2];
    logic [31:0] s0_b_lo  [0:2];
    logic [31:0] s0_b_hi  [0:2];
    logic [31:0] s0_b_xor [0:2];

    logic [63:0] s1_z0 [0:2];
    logic [63:0] s1_z2 [0:2];
    logic [63:0] s1_z1 [0:2];

    logic [127:0] s2_product [0:2];
    logic [255:0] s3_product;
    logic [127:0] s4_fold;
    logic [6:0]   s4_overflow;

    // Replicate the cancellation request at the multiplier boundary.  Each
    // preserved register drives only one pipeline cluster, preventing a
    // single lifecycle net from spanning every arithmetic register.
    (* preserve, dont_merge,
       altera_attribute = "-name ADV_NETLIST_OPT_ALLOWED NEVER_ALLOW; -name DONT_MERGE_REGISTER ON; -name PRESERVE_REGISTER ON; -name MAX_FANOUT 16" *)
    logic       zeroize_control_q;
    (* preserve, dont_merge,
       altera_attribute = "-name ADV_NETLIST_OPT_ALLOWED NEVER_ALLOW; -name DONT_MERGE_REGISTER ON; -name PRESERVE_REGISTER ON; -name MAX_FANOUT 64" *)
    logic [5:0] zeroize_stage_q;

    always_ff @(posedge clk or negedge rst_n or posedge zeroize) begin : register_zeroize_branches
        if (!rst_n || zeroize) begin
            zeroize_control_q <= 1'b1;
            zeroize_stage_q   <= '1;
        end else begin
            zeroize_control_q <= 1'b0;
            zeroize_stage_q   <= '0;
        end
    end

    function automatic logic [127:0] reflect128(input logic [127:0] value);
        for (int bit_index = 0; bit_index < 128; bit_index++)
            reflect128[bit_index] = value[127-bit_index];
    endfunction

    function automatic logic [63:0] clmul32(
        input logic [31:0] a,
        input logic [31:0] b
    );
        logic [63:0] pp [0:31];
        logic [63:0] l1 [0:15];
        logic [63:0] l2 [0:7];
        logic [63:0] l3 [0:3];
        logic [63:0] l4 [0:1];

        for (int i = 0; i < 32; i++)
            pp[i] = b[i] ? ({32'b0, a} << i) : 64'b0;
        for (int i = 0; i < 16; i++)
            l1[i] = pp[2*i] ^ pp[2*i+1];
        for (int i = 0; i < 8; i++)
            l2[i] = l1[2*i] ^ l1[2*i+1];
        for (int i = 0; i < 4; i++)
            l3[i] = l2[2*i] ^ l2[2*i+1];
        for (int i = 0; i < 2; i++)
            l4[i] = l3[2*i] ^ l3[2*i+1];
        clmul32 = l4[0] ^ l4[1];
    endfunction

    // Raw zeroize closes the public interface immediately.  The registered
    // control branch keeps it closed until every local scrub branch has
    // observed the request; no launch can be acknowledged and then discarded.
    assign ready  = rst_n && !zeroize && !zeroize_control_q && !(|valid_pipe);
    assign done   = rst_n && !zeroize && !zeroize_control_q && done_q;
    assign result = (rst_n && !zeroize && !zeroize_control_q) ? result_q : '0;

    // rst_n intentionally resets valid/done asynchronously but arithmetic
    // pipeline data synchronously, avoiding async clears that inhibit retiming.
    /* verilator lint_off SYNCASYNCNET */
    // Only completion/control state has asynchronous reset assertion.
    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            valid_pipe <= '0;
            done_q     <= 1'b0;
        end else if (zeroize_control_q) begin
            valid_pipe <= '0;
            done_q     <= 1'b0;
        end else begin
            valid_pipe[5:1] <= valid_pipe[4:0];
            valid_pipe[0]   <= start && ready;
            done_q          <= valid_pipe[5];
        end
    end

    // Arithmetic registers are deliberately free of asynchronous clears.
    always_ff @(posedge clk) begin : arithmetic_pipeline
        logic [127:0] reflected_x;
        logic [127:0] reflected_y;
        logic [63:0]  outer_a [0:2];
        logic [63:0]  outer_b [0:2];
        logic [63:0]  middle64;
        logic [127:0] middle128;
        logic [134:0] low_term;
        logic [134:0] high_term;
        logic [134:0] high_x1;
        logic [134:0] high_x2;
        logic [134:0] high_x7;
        logic [134:0] first_fold;
        logic [127:0] overflow_term;
        logic [127:0] overflow_x1;
        logic [127:0] overflow_x2;
        logic [127:0] overflow_x7;
        logic [127:0] reduced_reflected;

        if (!rst_n || zeroize_stage_q[0]) begin
            for (int product_index = 0; product_index < 3;
                 product_index++) begin
                s0_a_lo[product_index]  <= '0;
                s0_a_hi[product_index]  <= '0;
                s0_a_xor[product_index] <= '0;
                s0_b_lo[product_index]  <= '0;
                s0_b_hi[product_index]  <= '0;
                s0_b_xor[product_index] <= '0;
            end
        end else begin
            // S0: reflect to little-endian polynomial coefficients and form
            // both levels of Karatsuba operands.
            if (start && ready) begin
                reflected_x = reflect128(x);
                reflected_y = reflect128(y);

                outer_a[0] = reflected_x[63:0];
                outer_a[1] = reflected_x[127:64];
                outer_a[2] = reflected_x[63:0] ^ reflected_x[127:64];
                outer_b[0] = reflected_y[63:0];
                outer_b[1] = reflected_y[127:64];
                outer_b[2] = reflected_y[63:0] ^ reflected_y[127:64];

                for (int product_index = 0; product_index < 3;
                     product_index++) begin
                    s0_a_lo[product_index] <= outer_a[product_index][31:0];
                    s0_a_hi[product_index] <= outer_a[product_index][63:32];
                    s0_a_xor[product_index] <=
                        outer_a[product_index][31:0] ^
                        outer_a[product_index][63:32];
                    s0_b_lo[product_index] <= outer_b[product_index][31:0];
                    s0_b_hi[product_index] <= outer_b[product_index][63:32];
                    s0_b_xor[product_index] <=
                        outer_b[product_index][31:0] ^
                        outer_b[product_index][63:32];
                end
            end
        end

        if (!rst_n || zeroize_stage_q[1]) begin
            for (int product_index = 0; product_index < 3;
                 product_index++) begin
                s1_z0[product_index] <= '0;
                s1_z2[product_index] <= '0;
                s1_z1[product_index] <= '0;
            end
        end else begin
            // S1: evaluate nine balanced carry-less 32x32 products.
            if (valid_pipe[0]) begin
                for (int product_index = 0; product_index < 3;
                     product_index++) begin
                    s1_z0[product_index] <=
                        clmul32(s0_a_lo[product_index],
                                s0_b_lo[product_index]);
                    s1_z2[product_index] <=
                        clmul32(s0_a_hi[product_index],
                                s0_b_hi[product_index]);
                    s1_z1[product_index] <=
                        clmul32(s0_a_xor[product_index],
                                s0_b_xor[product_index]);
                end
            end
        end

        if (!rst_n || zeroize_stage_q[2]) begin
            for (int product_index = 0; product_index < 3;
                 product_index++)
                s2_product[product_index] <= '0;
        end else begin
            // S2: assemble three 64x64 Karatsuba products.
            if (valid_pipe[1]) begin
                for (int product_index = 0; product_index < 3;
                     product_index++) begin
                    middle64 = s1_z0[product_index] ^
                               s1_z2[product_index] ^
                               s1_z1[product_index];
                    s2_product[product_index] <=
                        ({64'b0, s1_z0[product_index]} ^
                         {s1_z2[product_index], 64'b0}) ^
                        {32'b0, middle64, 32'b0};
                end
            end
        end

        if (!rst_n || zeroize_stage_q[3]) begin
            s3_product <= '0;
        end else begin
            // S3: assemble the 128x128 carry-less product.
            if (valid_pipe[2]) begin
                middle128 = s2_product[0] ^ s2_product[1] ^
                            s2_product[2];
                s3_product <=
                    ({128'b0, s2_product[0]} ^
                     {s2_product[1], 128'b0}) ^
                    {64'b0, middle128, 64'b0};
            end
        end

        if (!rst_n || zeroize_stage_q[4]) begin
            s4_fold     <= '0;
            s4_overflow <= '0;
        end else begin
            // S4: fold the upper half modulo x^128 + x^7 + x^2 + x + 1.
            if (valid_pipe[3]) begin
                low_term  = {7'b0, s3_product[127:0]};
                high_term = {7'b0, s3_product[255:128]};
                high_x1   = high_term << 1;
                high_x2   = high_term << 2;
                high_x7   = high_term << 7;
                first_fold = (low_term ^ high_term) ^
                             (high_x1 ^ high_x2) ^ high_x7;
                s4_fold     <= first_fold[127:0];
                s4_overflow <= first_fold[134:128];
            end
        end

        if (!rst_n || zeroize_stage_q[5]) begin
            result_q <= '0;
        end else begin
            // S5: fold the seven overflow coefficients, then return to the
            // NIST/GCM bit ordering.
            if (valid_pipe[4]) begin
                overflow_term = {121'b0, s4_overflow};
                overflow_x1   = overflow_term << 1;
                overflow_x2   = overflow_term << 2;
                overflow_x7   = overflow_term << 7;
                reduced_reflected = s4_fold ^
                    ((overflow_term ^ overflow_x1) ^
                     (overflow_x2 ^ overflow_x7));
                result_q <= reflect128(reduced_reflected);
            end
        end
    end
    /* verilator lint_on SYNCASYNCNET */

`ifndef SYNTHESIS
    property p_start_only_when_ready;
        @(posedge clk) disable iff (!rst_n || zeroize) start |-> ready;
    endproperty
    assert property (p_start_only_when_ready)
        else $error("ghash_gf128_mul_pipe start asserted while busy");
`endif

endmodule
