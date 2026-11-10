`timescale 1ns/1ps

module ghash4_lookahead (
    input  logic         clk,
    input  logic         rst_n,
    input  logic         zeroize,
    input  logic         key_replace,
    input  logic         h_valid,
    output logic         h_ready,
    input  logic [127:0] h,
    output logic         powers_valid,
    input  logic         req_valid,
    output logic         req_ready,
    input  logic [127:0] y_in,
    input  logic [511:0] blocks,
    input  logic [2:0]   block_count,
    output logic         rsp_valid,
    input  logic         rsp_ready,
    output logic [127:0] y_out,
    output logic         fault
);

    typedef enum logic [3:0] {
        EMPTY,
        H2_START,
        H2_WAIT,
        H3_START,
        H3_WAIT,
        H4_START,
        H4_WAIT,
        READY,
        DATA_WAIT,
        RESPONSE
    } state_t;

    state_t state;

    logic [127:0] h_reg;
    logic [127:0] h2_reg;
    logic [127:0] h3_reg;
    logic [127:0] h4_reg;

    logic         powers_valid_reg;
    logic         rsp_valid_reg;
    logic         fault_reg;

    logic         h_accept;
    logic         req_accept;
    logic         legal_count;
    logic         data_start;
    logic         lane_zeroize;
    (* preserve, dont_merge,
       altera_attribute = "-name ADV_NETLIST_OPT_ALLOWED NEVER_ALLOW; -name DONT_MERGE_REGISTER ON; -name PRESERVE_REGISTER ON; -name MAX_FANOUT 96" *)
    logic [3:0] lane_zeroize_q;
    logic [3:0]   lane_start;
    logic [3:0]   lane_ready;
    logic [3:0]   lane_launch_ready;
    logic [3:0]   lane_done;
    logic [3:0]   data_lane_enable;
    logic [127:0] lane_x [0:3];
    logic [127:0] lane_y [0:3];
    logic [127:0] lane_result [0:3];
    logic [3:0] lane_start_q;
    logic [127:0] lane_x_q [0:3];
    logic [127:0] lane_y_q [0:3];

    logic [127:0] reduction01;
    logic [127:0] reduction23;

    assign powers_valid = rst_n && !zeroize && powers_valid_reg;
    assign rsp_valid = rst_n && !zeroize && rsp_valid_reg;
    assign fault = rst_n && !zeroize && fault_reg;

    assign h_ready = rst_n && !zeroize &&
                     (state != DATA_WAIT) && (state != RESPONSE);
    assign h_accept = h_valid && h_ready;

    assign legal_count = (block_count >= 3'd1) &&
                         (block_count <= 3'd4);
    // Deasserting ready when H is presented makes the H-priority rule an
    // unambiguous ready/valid handshake at the module boundary.
    assign lane_launch_ready = lane_ready & ~lane_zeroize_q;
    assign req_ready = rst_n && !zeroize && powers_valid &&
                       (state == READY) && !h_valid && (&lane_launch_ready);
    assign req_accept = req_valid && req_ready;
    assign data_start = req_accept && legal_count;

    // Loading a new H cancels any in-flight power-generation multiply before
    // the replacement H2_START state launches the new calculation.
    assign lane_zeroize = zeroize || key_replace || h_accept;

    // Give each multiplier a physically local cancellation source.  The raw
    // request still closes this module's public interfaces immediately; these
    // replicas only drive private lane state and are intentionally preserved.
    always_ff @(posedge clk) begin
        if (!rst_n)
            lane_zeroize_q <= '1;
        else
            lane_zeroize_q <= {4{lane_zeroize}};
    end

    always_comb begin
        lane_start = '0;
        for (int lane = 0; lane < 4; lane++) begin
            lane_x[lane] = '0;
            lane_y[lane] = '0;
        end

        unique case (state)
            H2_START: begin
                lane_start[0] = lane_launch_ready[0] && !h_valid;
                lane_x[0] = h_reg;
                lane_y[0] = h_reg;
            end
            H3_START: begin
                lane_start[0] = lane_launch_ready[0] && !h_valid;
                lane_x[0] = h2_reg;
                lane_y[0] = h_reg;
            end
            H4_START: begin
                lane_start[0] = lane_launch_ready[0] && !h_valid;
                lane_x[0] = h2_reg;
                lane_y[0] = h2_reg;
            end
            default: begin
            end
        endcase

        if (data_start) begin
            lane_start[0] = 1'b1;
            lane_x[0] = y_in ^ blocks[0*128 +: 128];
            unique case (block_count)
                3'd1: lane_y[0] = h_reg;
                3'd2: lane_y[0] = h2_reg;
                3'd3: lane_y[0] = h3_reg;
                default: lane_y[0] = h4_reg;
            endcase

            if (block_count >= 3'd2) begin
                lane_start[1] = 1'b1;
                lane_x[1] = blocks[1*128 +: 128];
                unique case (block_count)
                    3'd2: lane_y[1] = h_reg;
                    3'd3: lane_y[1] = h2_reg;
                    default: lane_y[1] = h3_reg;
                endcase
            end
            if (block_count >= 3'd3) begin
                lane_start[2] = 1'b1;
                lane_x[2] = blocks[2*128 +: 128];
                lane_y[2] = (block_count == 3'd3) ? h_reg : h2_reg;
            end
            if (block_count == 3'd4) begin
                lane_start[3] = 1'b1;
                lane_x[3] = blocks[3*128 +: 128];
                lane_y[3] = h_reg;
            end
        end
    end

    for (genvar lane = 0; lane < 4; lane++) begin : g_lane
        // A launch owns these operands until the next edge. The state
        // machine already enters a WAIT state on launch, so this extra
        // pipeline edge cannot admit a second operation into a busy lane.
        // Keep the wide request mux separate from the multiplier XOR tree.
        always_ff @(posedge clk) begin
            if (!rst_n || lane_zeroize || lane_zeroize_q[lane]) begin
                lane_start_q[lane] <= 1'b0;
                lane_x_q[lane] <= '0;
                lane_y_q[lane] <= '0;
            end else begin
                lane_start_q[lane] <= lane_start[lane];
                lane_x_q[lane] <= lane_start[lane] ? lane_x[lane] : '0;
                lane_y_q[lane] <= lane_start[lane] ? lane_y[lane] : '0;
            end
        end

        ghash_gf128_mul_pipe u_mul (
            .clk     (clk),
            .rst_n   (rst_n),
            .zeroize (lane_zeroize_q[lane]),
            .start   (lane_start_q[lane]),
            .ready   (lane_ready[lane]),
            .x       (lane_x_q[lane]),
            .y       (lane_y_q[lane]),
            .done    (lane_done[lane]),
            .result  (lane_result[lane])
        );
    end

    assign reduction01 =
                         (data_lane_enable[0] ? lane_result[0] : 128'b0) ^
                         (data_lane_enable[1] ? lane_result[1] : 128'b0);
    assign reduction23 =
        (data_lane_enable[2] ? lane_result[2] : 128'b0) ^
        (data_lane_enable[3] ? lane_result[3] : 128'b0);

    // Only small handshake/control state uses asynchronous reset assertion.
    /* verilator lint_off SYNCASYNCNET */
    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            state            <= EMPTY;
            powers_valid_reg <= 1'b0;
            rsp_valid_reg    <= 1'b0;
            fault_reg        <= 1'b0;
        end else if (zeroize || key_replace) begin
            state            <= EMPTY;
            powers_valid_reg <= 1'b0;
            rsp_valid_reg    <= 1'b0;
            fault_reg        <= 1'b0;
        end else begin
            if (h_accept) begin
                state            <= H2_START;
                powers_valid_reg <= 1'b0;
                rsp_valid_reg    <= 1'b0;
            end else begin
                unique case (state)
                    EMPTY: begin
                    end
                    H2_START: begin
                        if (lane_launch_ready[0])
                            state <= H2_WAIT;
                    end
                    H2_WAIT: begin
                        if (lane_done[0])
                            state <= H3_START;
                    end
                    H3_START: begin
                        if (lane_launch_ready[0])
                            state <= H3_WAIT;
                    end
                    H3_WAIT: begin
                        if (lane_done[0])
                            state <= H4_START;
                    end
                    H4_START: begin
                        if (lane_launch_ready[0])
                            state <= H4_WAIT;
                    end
                    H4_WAIT: begin
                        if (lane_done[0]) begin
                            state            <= READY;
                            powers_valid_reg <= 1'b1;
                        end
                    end
                    READY: begin
                        if (req_accept && legal_count)
                            state <= DATA_WAIT;
                    end
                    DATA_WAIT: begin
                        if (lane_done[0]) begin
                            state         <= RESPONSE;
                            rsp_valid_reg <= 1'b1;
                        end
                    end
                    RESPONSE: begin
                        if (rsp_valid_reg && rsp_ready) begin
                            state         <= READY;
                            rsp_valid_reg <= 1'b0;
                        end
                    end
                    default: begin
                        state            <= EMPTY;
                        powers_valid_reg <= 1'b0;
                        rsp_valid_reg    <= 1'b0;
                    end
                endcase
            end

            if (req_accept && !legal_count)
                fault_reg <= 1'b1;
        end
    end

    // H-derived arithmetic and output data clear synchronously so multiplier
    // and reduction registers remain eligible for retiming.
    always_ff @(posedge clk) begin
        if (!rst_n || zeroize || key_replace) begin
            h_reg            <= '0;
            h2_reg           <= '0;
            h3_reg           <= '0;
            h4_reg           <= '0;
            data_lane_enable <= '0;
            y_out            <= '0;
        end else begin
            if (h_accept) begin
                h_reg  <= h;
                h2_reg <= '0;
                h3_reg <= '0;
                h4_reg <= '0;
            end else begin
                if ((state == H2_WAIT) && lane_done[0])
                    h2_reg <= lane_result[0];
                if ((state == H3_WAIT) && lane_done[0])
                    h3_reg <= lane_result[0];
                if ((state == H4_WAIT) && lane_done[0])
                    h4_reg <= lane_result[0];
            end

            if (data_start) begin
                data_lane_enable[0] <= 1'b1;
                data_lane_enable[1] <= block_count >= 3'd2;
                data_lane_enable[2] <= block_count >= 3'd3;
                data_lane_enable[3] <= block_count == 3'd4;
            end
            if ((state == DATA_WAIT) && lane_done[0])
                y_out <= reduction01 ^ reduction23;
        end
    end
    /* verilator lint_on SYNCASYNCNET */

`ifndef SYNTHESIS
    property p_h_has_request_priority;
        @(posedge clk) disable iff (!rst_n || zeroize)
            (h_valid && h_ready) |-> !req_ready;
    endproperty
    assert property (p_h_has_request_priority)
        else $error("ghash4_lookahead accepted H and request together");

    property p_request_requires_powers;
        @(posedge clk) disable iff (!rst_n || zeroize)
            req_ready |-> powers_valid;
    endproperty
    assert property (p_request_requires_powers)
        else $error("ghash4_lookahead exposed req_ready without powers");

    property p_response_stable_while_stalled;
        @(posedge clk) disable iff (!rst_n || zeroize)
            (rsp_valid && !rsp_ready) |=>
                (rsp_valid && $stable(y_out));
    endproperty
    assert property (p_response_stable_while_stalled)
        else $error("ghash4_lookahead response changed while stalled");

    property p_enabled_lanes_complete_together;
        @(posedge clk) disable iff (!rst_n || zeroize)
            ((state == DATA_WAIT) && lane_done[0]) |->
                ((!data_lane_enable[1] || lane_done[1]) &&
                 (!data_lane_enable[2] || lane_done[2]) &&
                 (!data_lane_enable[3] || lane_done[3]));
    endproperty
    assert property (p_enabled_lanes_complete_together)
        else $error("ghash4_lookahead enabled lanes completed out of step");

    property p_zeroize_hides_public_state;
        @(posedge clk) disable iff (!rst_n)
            zeroize |->
                (!powers_valid && !rsp_valid && !req_ready && !h_ready &&
                 !fault);
    endproperty
    assert property (p_zeroize_hides_public_state)
        else $error("ghash4_lookahead exposed state during zeroize");
`endif

endmodule
