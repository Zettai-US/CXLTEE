`timescale 1ns/1ps

module tb_ghash_gf128_mul_pipe;

    logic clk = 1'b0;
    always #2 clk <= ~clk;

    logic rst_n;
    logic zeroize;
    logic start;
    logic ready;
    logic [127:0] x;
    logic [127:0] y;
    logic done;
    logic [127:0] result;

    ghash_gf128_mul_pipe dut (.*);

    int errors = 0;

    function automatic [127:0] gf_ref(
        input logic [127:0] x_in,
        input logic [127:0] y_in
    );
        logic [127:0] z, v;
        z = '0;
        v = y_in;
        for (int i = 0; i < 128; i++) begin
            if (x_in[127-i]) z ^= v;
            v = v[0] ? ((v >> 1) ^ 128'he1000000000000000000000000000000)
                     : (v >> 1);
        end
        return z;
    endfunction

    task automatic check(input string name, input logic condition);
        if (!condition) begin
            $display("FAIL: %s", name);
            errors++;
        end
    endtask

    task automatic wait_until_ready(input string name);
        int timeout;
        timeout = 0;
        while (!ready && timeout < 20) begin
            @(negedge clk);
            timeout++;
        end
        check(name, timeout < 20);
        if (timeout == 20)
            $fatal(1, "multiplier did not become ready");
    endtask

    task automatic run_case_from_negedge(
        input string name,
        input logic [127:0] x_value,
        input logic [127:0] y_value
    );
        logic [127:0] expected;
        expected = gf_ref(x_value, y_value);

        check($sformatf("%s starts from ready", name), ready);
        x = x_value;
        y = y_value;
        start = 1'b1;
        @(posedge clk);
        @(negedge clk);
        start = 1'b0;

        check($sformatf("%s marks the lane busy", name), !ready);
        check($sformatf("%s has no same-cycle completion", name), !done);
        for (int cycle = 1; cycle < 6; cycle++) begin
            @(posedge clk);
            @(negedge clk);
            check($sformatf("%s remains busy at cycle %0d", name, cycle),
                  !ready);
            check($sformatf("%s has no completion at cycle %0d", name,
                            cycle), !done);
        end

        @(posedge clk);
        @(negedge clk);
        check($sformatf("%s completes at cycle six", name), done);
        check($sformatf("%s is ready during completion", name), ready);
        check($sformatf("%s result matches the NIST reference", name),
              result == expected);

        @(posedge clk);
        @(negedge clk);
        check($sformatf("%s done is a one-cycle pulse", name), !done);
        check($sformatf("%s returns to ready", name), ready);
    endtask

    task automatic run_case(
        input string name,
        input logic [127:0] x_value,
        input logic [127:0] y_value
    );
        wait_until_ready($sformatf("%s becomes ready before launch", name));
        @(negedge clk);
        run_case_from_negedge(name, x_value, y_value);
    endtask

    task automatic cancel_at_offset(input int offset);
        logic [127:0] cancel_x;
        logic [127:0] cancel_y;
        cancel_x = 128'h0123456789abcdeffedcba9876543210 ^ 128'(offset);
        cancel_y = 128'hf0e1d2c3b4a5968778695a4b3c2d1e0f ^
                   (128'(offset) << 64);

        wait_until_ready($sformatf("zeroize offset %0d starts from ready",
                                   offset));
        @(negedge clk);
        x = cancel_x;
        y = cancel_y;
        start = 1'b1;
        @(posedge clk);
        @(negedge clk);
        start = 1'b0;

        repeat (offset) begin
            @(posedge clk);
            @(negedge clk);
            check($sformatf("zeroize offset %0d has no early done", offset),
                  !done);
        end

        zeroize = 1'b1;
        @(posedge clk);
        @(negedge clk);
        check($sformatf("zeroize offset %0d cancels done", offset), !done);
        check($sformatf("zeroize offset %0d clears result", offset),
              result == '0);
        check($sformatf("zeroize offset %0d blocks launch during scrub",
                        offset), !ready);
        zeroize = 1'b0;

        wait_until_ready(
            $sformatf("zeroize offset %0d completes local scrub", offset));
        @(negedge clk);
        run_case_from_negedge(
            $sformatf("fresh request after zeroize offset %0d", offset),
            cancel_y, cancel_x);
    endtask

    logic [127:0] lfsr_x;
    logic [127:0] lfsr_y;

    initial begin
        rst_n = 1'b0;
        zeroize = 1'b0;
        start = 1'b0;
        x = '0;
        y = '0;

        repeat (4) @(posedge clk);
        @(negedge clk);
        rst_n = 1'b1;
        repeat (2) @(posedge clk);
        @(negedge clk);
        check("reset leaves the lane ready", ready);
        check("reset suppresses done and clears result", !done && result == '0);

        run_case("zero", '0,
                 128'h0123456789abcdeffedcba9876543210);
        run_case("NIST field one", 128'h80000000000000000000000000000000,
                 128'h0123456789abcdeffedcba9876543210);
        run_case("least-significant one", 128'h00000000000000000000000000000001,
                 128'h0123456789abcdeffedcba9876543210);
        run_case("all ones", {128{1'b1}}, {128{1'b1}});
        run_case("alternating bits",
                 128'haaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa,
                 128'h55555555555555555555555555555555);

        lfsr_x = 128'h243f6a8885a308d313198a2e03707344;
        lfsr_y = 128'ha4093822299f31d0082efa98ec4e6c89;
        for (int pair = 0; pair < 64; pair++) begin
            run_case($sformatf("deterministic LFSR pair %0d", pair),
                     lfsr_x, lfsr_y);
            lfsr_x = {lfsr_x[126:0],
                      lfsr_x[127] ^ lfsr_x[125] ^ lfsr_x[100] ^ lfsr_x[98]};
            lfsr_y = {lfsr_y[0] ^ lfsr_y[1] ^ lfsr_y[2] ^ lfsr_y[7],
                      lfsr_y[127:1]};
        end

        for (int offset = 0; offset < 6; offset++)
            cancel_at_offset(offset);

        if (errors == 0) begin
            $display("ALL ghash_gf128_mul_pipe TESTS PASSED");
        end else begin
            $fatal(1, "%0d ghash_gf128_mul_pipe tests failed", errors);
        end
        $finish;
    end

endmodule
