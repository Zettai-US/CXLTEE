`timescale 1ns/1ps

module tb_cxltee_training_ready_bridge;
    localparam int CHANNELS = 2;

    logic use_external_status;
    logic [CHANNELS-1:0][4:0] local_status;
    logic [CHANNELS-1:0][4:0] external_status;
    logic [CHANNELS-1:0][4:0] selected_status;

    cxltee_training_ready_bridge #(
        .CHANNELS(CHANNELS)
    ) dut (
        .use_external_status(use_external_status),
        .local_status(local_status),
        .external_status(external_status),
        .selected_status(selected_status)
    );

    task automatic check(input logic condition, input string name);
        if (!condition) begin
            $error("FAIL: %s", name);
            $fatal(1);
        end
        $display("PASS: %s", name);
    endtask

    initial begin
        local_status = {5'b10010, 5'b11110};
        external_status = {5'b00001, 5'b00000};
        use_external_status = 1'b0;
        #1;
        check(selected_status == local_status,
              "example topology uses wrapper-local status");

        use_external_status = 1'b1;
        #1;
        check(selected_status == external_status,
              "DRAM_DISABLE topology uses direct mc_top status bit-exactly");
        check(selected_status[0][4] == 1'b0 &&
              selected_status[1][0] == 1'b1,
              "bridge preserves not-ready and calibration-failure states");

        external_status = {5'b11110, 5'b11110};
        #1;
        check(selected_status == external_status,
              "bridge forwards real ready status without fabrication");

        $display("ALL cxltee_training_ready_bridge TESTS PASSED");
        $finish;
    end
endmodule
