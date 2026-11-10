`timescale 1ns/1ps

module tb_ghash4_lookahead;

    logic clk = 1'b0;
    always #2 clk <= ~clk;

    logic         rst_n;
    logic         zeroize;
    logic         key_replace;
    logic         h_valid;
    logic         h_ready;
    logic [127:0] h;
    logic         powers_valid;
    logic         req_valid;
    logic         req_ready;
    logic [127:0] y_in;
    logic [511:0] blocks;
    logic [2:0]   block_count;
    logic         rsp_valid;
    logic         rsp_ready;
    logic [127:0] y_out;
    logic         fault;

    ghash4_lookahead dut (.*);

    int errors = 0;
    int responses_consumed = 0;

    function automatic logic [127:0] gf_ref(
        input logic [127:0] x_in,
        input logic [127:0] y_in_value
    );
        logic [127:0] z, v;
        z = '0;
        v = y_in_value;
        for (int i = 0; i < 128; i++) begin
            if (x_in[127-i])
                z ^= v;
            v = v[0] ?
                ((v >> 1) ^ 128'he1000000000000000000000000000000) :
                (v >> 1);
        end
        return z;
    endfunction

    function automatic logic [127:0] sequential_ref(
        input logic [127:0] initial_y,
        input logic [127:0] h_value,
        input logic [511:0] block_values,
        input int count
    );
        logic [127:0] expected;
        expected = initial_y;
        for (int i = 0; i < count; i++)
            expected = gf_ref(expected ^ block_values[i*128 +: 128],
                              h_value);
        return expected;
    endfunction

    task automatic check(input string name, input logic condition);
        if (!condition) begin
            $display("FAIL: %s", name);
            errors++;
        end
    endtask

    always @(posedge clk) begin
        if (rst_n && !zeroize && rsp_valid && rsp_ready)
            responses_consumed <= responses_consumed + 1;
    end

    task automatic apply_zeroize(input string name);
        zeroize = 1'b1;
        @(posedge clk);
        @(negedge clk);
        check($sformatf("%s clears powers", name), !powers_valid);
        check($sformatf("%s clears response", name), !rsp_valid);
        check($sformatf("%s clears output", name), y_out == '0);
        check($sformatf("%s clears fault", name), !fault);
        zeroize = 1'b0;
    endtask

    task automatic load_h(input logic [127:0] h_value);
        int timeout;
        timeout = 0;
        while (!h_ready && timeout < 40) begin
            @(negedge clk);
            timeout++;
        end
        check("H input becomes ready", timeout < 40);
        if (timeout == 40)
            $fatal(1, "H input never became ready");

        h = h_value;
        h_valid = 1'b1;
        @(posedge clk);
        @(negedge clk);
        h_valid = 1'b0;
        check("new H invalidates powers", !powers_valid);
        check("requests are blocked while powers are absent", !req_ready);
    endtask

    task automatic wait_for_powers;
        int timeout;
        timeout = 0;
        while (!powers_valid && timeout < 50) begin
            check("req_ready remains blocked during power generation",
                  !req_ready);
            @(posedge clk);
            @(negedge clk);
            timeout++;
        end
        check("H powers become valid", timeout < 50);
        if (timeout == 50)
            $fatal(1, "H powers never became valid");
        check("request becomes ready with valid powers", req_ready);
    endtask

    task automatic run_request(
        input string name,
        input logic [127:0] initial_y,
        input logic [511:0] block_values,
        input int count,
        input int stall_cycles,
        input logic [127:0] h_value
    );
        logic [127:0] expected;
        logic [127:0] held_result;
        int timeout;
        int before_responses;

        expected = sequential_ref(initial_y, h_value, block_values, count);
        timeout = 0;
        while (!req_ready && timeout < 40) begin
            @(negedge clk);
            timeout++;
        end
        check($sformatf("%s request becomes ready", name), timeout < 40);
        if (timeout == 40)
            $fatal(1, "%s request never became ready", name);

        y_in = initial_y;
        blocks = block_values;
        block_count = count[2:0];
        req_valid = 1'b1;
        rsp_ready = 1'b0;
        before_responses = responses_consumed;
        @(posedge clk);
        @(negedge clk);
        req_valid = 1'b0;
        check($sformatf("%s blocks a second request", name), !req_ready);

        timeout = 0;
        while (!rsp_valid && timeout < 30) begin
            @(posedge clk);
            @(negedge clk);
            timeout++;
        end
        check($sformatf("%s produces a response", name), timeout < 30);
        if (timeout == 30)
            $fatal(1, "%s response timed out", name);
        check($sformatf("%s matches sequential NIST reference", name),
              y_out == expected);

        held_result = y_out;
        repeat (stall_cycles) begin
            @(posedge clk);
            @(negedge clk);
            check($sformatf("%s holds rsp_valid under backpressure", name),
                  rsp_valid);
            check($sformatf("%s holds y_out under backpressure", name),
                  y_out == held_result);
            check($sformatf("%s does not double-consume", name),
                  responses_consumed == before_responses);
        end

        rsp_ready = 1'b1;
        @(posedge clk);
        @(negedge clk);
        rsp_ready = 1'b0;
        check($sformatf("%s consumes exactly one response", name),
              responses_consumed == before_responses + 1);
        check($sformatf("%s drops rsp_valid after consumption", name),
              !rsp_valid);
        check($sformatf("%s preserves powers across data", name),
              powers_valid);
    endtask

    task automatic run_illegal(input int illegal_count);
        logic [127:0] prior_y;
        int before_responses;

        prior_y = y_out;
        before_responses = responses_consumed;
        while (!req_ready)
            @(negedge clk);
        y_in = 128'hfeedface0123456789abcdefdeadbeef;
        blocks = {4{128'h55aa55aa55aa55aa55aa55aa55aa55aa}};
        block_count = illegal_count[2:0];
        req_valid = 1'b1;
        @(posedge clk);
        @(negedge clk);
        req_valid = 1'b0;

        check($sformatf("illegal count %0d sets fault", illegal_count), fault);
        repeat (14) begin
            @(posedge clk);
            @(negedge clk);
            check($sformatf("illegal count %0d produces no response",
                            illegal_count), !rsp_valid);
            check($sformatf("illegal count %0d leaves y_out unchanged",
                            illegal_count), y_out == prior_y);
        end
        check($sformatf("illegal count %0d consumes no response",
                        illegal_count),
              responses_consumed == before_responses);
        check($sformatf("fault remains sticky after illegal count %0d",
                        illegal_count), fault);
    endtask

    task automatic zeroize_stalled_response(
        input logic [127:0] h_value,
        input logic [511:0] block_values
    );
        int timeout;
        int before_responses;

        while (!req_ready)
            @(negedge clk);
        y_in = 128'h6a09e667f3bcc908bb67ae8584caa73b;
        blocks = block_values;
        block_count = 3'd4;
        req_valid = 1'b1;
        rsp_ready = 1'b0;
        before_responses = responses_consumed;
        @(posedge clk);
        @(negedge clk);
        req_valid = 1'b0;

        timeout = 0;
        while (!rsp_valid && timeout < 30) begin
            @(posedge clk);
            @(negedge clk);
            timeout++;
        end
        check("stalled response exists before zeroize", rsp_valid);
        check("powers are visible before response zeroize", powers_valid);
        check("sticky fault is visible before response zeroize", fault);
        check("response state blocks request and H ready",
              !req_ready && !h_ready);

        // Assert in the middle of the low clock phase and sample before the
        // next rising edge. Admission/valid visibility must fail closed
        // combinationally even though H-derived data clears synchronously.
        zeroize = 1'b1;
        #1;
        check("zeroize immediately hides stalled response", !rsp_valid);
        check("zeroize immediately hides powers", !powers_valid);
        check("zeroize immediately blocks request ready", !req_ready);
        check("zeroize immediately blocks H ready", !h_ready);
        check("zeroize immediately hides fault", !fault);

        @(posedge clk);
        @(negedge clk);
        check("response zeroize clears output at the clock edge", y_out == '0);
        check("response zeroize consumes no response",
              responses_consumed == before_responses);
        zeroize = 1'b0;

        load_h(h_value);
        wait_for_powers();
        run_request("fresh request after stalled-response zeroize",
                    128'h510e527fade682d19b05688c2b3e6c1f,
                    block_values, 4, 0, h_value);
    endtask

    task automatic reload_power_stage(
        input string stage_name,
        input int cycles_to_stage_start,
        input int offset,
        input logic [127:0] old_h
    );
        logic [127:0] replacement_h;
        logic [511:0] reload_blocks;
        logic [127:0] initial_y;

        replacement_h = old_h ^
            ((128'(cycles_to_stage_start) << 64) +
             (128'(offset) + 128'd1));
        reload_blocks = {
            128'hcafebabedeadbeef0011223344556677,
            128'h89abcdef0123456776543210fedcba98,
            128'h0123456789abcdeffedcba9876543210,
            128'h0388dace60b6a392f328c2b971b2fe78
        };
        initial_y = 128'h3c6ef372fe94f82ba54ff53a5f1d36f1;

        apply_zeroize($sformatf("%s offset %0d reload setup",
                                stage_name, offset));
        load_h(old_h);
        repeat (cycles_to_stage_start + offset) begin
            @(posedge clk);
            @(negedge clk);
        end
        check($sformatf("%s offset %0d permits H reload",
                        stage_name, offset), h_ready);
        check($sformatf("%s offset %0d has no premature powers",
                        stage_name, offset), !powers_valid);
        load_h(replacement_h);

        // If the old multiply was not cancelled, H4 offset cases would make
        // the old powers visible during this replacement-generation window.
        repeat (12) begin
            @(posedge clk);
            @(negedge clk);
            check($sformatf("%s offset %0d hides cancelled old powers",
                            stage_name, offset), !powers_valid);
            check($sformatf("%s offset %0d blocks request after reload",
                            stage_name, offset), !req_ready);
        end
        wait_for_powers();
        check($sformatf("%s offset %0d old/new results are distinguishable",
                        stage_name, offset),
              sequential_ref(initial_y, old_h, reload_blocks, 4) !=
              sequential_ref(initial_y, replacement_h, reload_blocks, 4));
        run_request($sformatf("%s offset %0d replacement-H request",
                              stage_name, offset),
                    initial_y, reload_blocks, 4, 0, replacement_h);
    endtask

    task automatic cancel_power_stage(
        input string stage_name,
        input int cycles_to_stage_start,
        input int offset,
        input logic [127:0] h_value
    );
        logic [511:0] fresh_blocks;
        int before_responses;

        apply_zeroize($sformatf("%s offset %0d setup zeroize",
                                stage_name, offset));
        load_h(h_value);

        // Starts occur at fixed public-interface offsets: H2 one cycle after
        // H acceptance, then H3 and H4 eight cycles apart. Assert zeroize
        // after the selected launch edge plus offset pipeline cycles.
        repeat (cycles_to_stage_start + offset) begin
            @(posedge clk);
            @(negedge clk);
        end
        before_responses = responses_consumed;
        apply_zeroize($sformatf("%s offset %0d cancellation",
                                stage_name, offset));
        repeat (12) begin
            @(posedge clk);
            @(negedge clk);
            check($sformatf("%s offset %0d has no stale powers",
                            stage_name, offset), !powers_valid);
            check($sformatf("%s offset %0d has no stale response",
                            stage_name, offset), !rsp_valid);
        end
        check($sformatf("%s offset %0d consumes no stale response",
                        stage_name, offset),
              responses_consumed == before_responses);

        load_h(h_value ^ (128'(offset) + 128'(cycles_to_stage_start)));
        wait_for_powers();
        fresh_blocks = {
            128'h0, 128'h0, 128'h0,
            (128'h0123456789abcdeffedcba9876543210 ^ 128'(offset))
        };
        run_request($sformatf("fresh request after %s offset %0d",
                              stage_name, offset),
                    128'ha5a5a5a5a5a5a5a55a5a5a5a5a5a5a5a,
                    fresh_blocks, 1, 0,
                    h_value ^
                        (128'(offset) + 128'(cycles_to_stage_start)));
    endtask

    task automatic cancel_data(
        input int offset,
        input logic [127:0] h_value
    );
        logic [511:0] data_blocks;
        int before_responses;

        apply_zeroize($sformatf("data offset %0d setup zeroize", offset));
        load_h(h_value);
        wait_for_powers();
        data_blocks = {
            128'hcafebabedeadbeef0011223344556677,
            128'h89abcdef0123456776543210fedcba98,
            128'h0123456789abcdeffedcba9876543210,
            128'h0388dace60b6a392f328c2b971b2fe78
        };

        y_in = 128'h112233445566778899aabbccddeeff00;
        blocks = data_blocks;
        block_count = 3'd4;
        req_valid = 1'b1;
        rsp_ready = 1'b0;
        before_responses = responses_consumed;
        @(posedge clk);
        @(negedge clk);
        req_valid = 1'b0;
        repeat (offset) begin
            @(posedge clk);
            @(negedge clk);
            check($sformatf("data offset %0d has no early response", offset),
                  !rsp_valid);
        end
        apply_zeroize($sformatf("data offset %0d cancellation", offset));
        repeat (12) begin
            @(posedge clk);
            @(negedge clk);
            check($sformatf("data offset %0d has no stale response", offset),
                  !rsp_valid);
        end
        check($sformatf("data offset %0d consumes no response", offset),
              responses_consumed == before_responses);

        load_h(h_value ^ ((128'(offset) + 128'd1) << 64));
        wait_for_powers();
        run_request($sformatf("fresh request after data offset %0d", offset),
                    128'hffeeddccbbaa99887766554433221100,
                    data_blocks, 4, 0,
                    h_value ^ ((128'(offset) + 128'd1) << 64));
    endtask

    logic [127:0] active_h;
    logic [127:0] lfsr;
    logic [511:0] directed_blocks;
    logic [511:0] varied_blocks;

    initial begin
        rst_n = 1'b0;
        zeroize = 1'b0;
        key_replace = 1'b0;
        h_valid = 1'b0;
        h = '0;
        req_valid = 1'b0;
        y_in = '0;
        blocks = '0;
        block_count = '0;
        rsp_ready = 1'b0;

        repeat (4) @(posedge clk);
        @(negedge clk);
        rst_n = 1'b1;
        repeat (2) @(posedge clk);
        @(negedge clk);
        check("reset permits an H load", h_ready);
        check("reset blocks requests", !req_ready && !powers_valid);
        check("reset clears response, output, and fault",
              !rsp_valid && y_out == '0 && !fault);

        active_h = 128'h66e94bd4ef8a2c3b884cfa59ca342b2e;
        load_h(active_h);
        wait_for_powers();

        directed_blocks = {
            128'hcafebabefacedbaddecaf88800000002,
            128'h42831ec2217774244b7221b784d0d49c,
            128'h00000000000000000000000000000000,
            128'h0388dace60b6a392f328c2b971b2fe78
        };
        for (int count = 1; count <= 4; count++) begin
            run_request($sformatf("directed NIST-derived count %0d", count),
                        128'h00000000000000000000000000000000,
                        directed_blocks, count, (count == 4) ? 8 : 0,
                        active_h);
        end

        lfsr = 128'h243f6a8885a308d313198a2e03707344;
        for (int request_index = 0; request_index < 64; request_index++) begin
            varied_blocks[127:0] = lfsr;
            lfsr = {lfsr[126:0],
                    lfsr[127] ^ lfsr[125] ^ lfsr[100] ^ lfsr[98]};
            varied_blocks[255:128] = lfsr;
            lfsr = {lfsr[126:0],
                    lfsr[127] ^ lfsr[125] ^ lfsr[100] ^ lfsr[98]};
            varied_blocks[383:256] = lfsr;
            lfsr = {lfsr[126:0],
                    lfsr[127] ^ lfsr[125] ^ lfsr[100] ^ lfsr[98]};
            varied_blocks[511:384] = lfsr;
            run_request($sformatf("deterministic request %0d", request_index),
                        lfsr ^ 128'(request_index), varied_blocks,
                        (request_index % 4) + 1, 0, active_h);
            lfsr = {lfsr[126:0],
                    lfsr[127] ^ lfsr[125] ^ lfsr[100] ^ lfsr[98]};
        end

        run_illegal(0);
        run_illegal(5);
        run_illegal(6);
        run_illegal(7);

        // A valid H transfer wins over a simultaneous otherwise-ready
        // request. The request is retried only after the new powers exist.
        active_h = 128'hb83b533708bf535d0aa6e52980d53b78;
        while (!h_ready || !req_ready)
            @(negedge clk);
        h = active_h;
        h_valid = 1'b1;
        y_in = 128'h0102030405060708090a0b0c0d0e0f10;
        blocks = directed_blocks;
        block_count = 3'd4;
        req_valid = 1'b1;
        @(posedge clk);
        @(negedge clk);
        check("H has priority over simultaneous request", !req_ready);
        h_valid = 1'b0;
        req_valid = 1'b0;
        check("H reload invalidates old powers", !powers_valid);
        check("H reload does not clear sticky fault", fault);
        repeat (12) begin
            @(posedge clk);
            @(negedge clk);
            check("priority-lost request produces no response", !rsp_valid);
        end
        wait_for_powers();
        run_request("request after H reload", y_in, directed_blocks, 4, 0,
                    active_h);

        zeroize_stalled_response(active_h, directed_blocks);

        for (int offset = 0; offset < 6; offset++) begin
            reload_power_stage("H2", 1, offset, active_h);
            reload_power_stage("H3", 9, offset, active_h);
            reload_power_stage("H4", 17, offset, active_h);
            cancel_power_stage("H2", 1, offset, active_h);
            cancel_power_stage("H3", 9, offset, active_h);
            cancel_power_stage("H4", 17, offset, active_h);
            cancel_data(offset, active_h);
        end

        if (errors == 0)
            $display("ALL ghash4_lookahead TESTS PASSED");
        else
            $fatal(1, "%0d ghash4_lookahead tests failed", errors);
        $finish;
    end

endmodule
