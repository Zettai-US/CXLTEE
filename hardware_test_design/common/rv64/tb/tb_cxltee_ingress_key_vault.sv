`timescale 1ns/1ps

module tb_cxltee_ingress_key_vault;
    logic clk = 0;
    logic rst_n = 0;
    always #5 clk <= ~clk;

    logic install_valid;
    logic install_authorized;
    logic install_next;
    logic [255:0] install_key;
    logic install_accepted;
    logic rotate_valid;
    logic rotate_accepted;
    logic rotation_error;
    logic security_zeroize;
    logic scrub_request;
    logic scrub_epoch;
    logic scrub_done;
    logic scrub_ack_epoch;
    logic [255:0] active_key;
    logic active_valid;

    cxltee_ingress_key_vault dut (.*);

    task automatic check(input logic condition, input string name);
        if (!condition) begin
            $error("FAIL: %s", name);
            $fatal(1);
        end
        $display("PASS: %s", name);
    endtask

    task automatic install(input logic next_slot,
                           input logic [255:0] key);
        @(negedge clk);
        install_next = next_slot;
        install_key = key;
        install_valid = 1;
        @(negedge clk);
        install_valid = 0;
        install_key = '0;
    endtask

    initial begin
        install_valid = 0;
        install_authorized = 1;
        install_next = 0;
        install_key = 0;
        rotate_valid = 0;
        security_zeroize = 0;
        scrub_request = 0;
        scrub_epoch = 0;

        repeat (2) @(negedge clk);
        rst_n = 1;
        #1;
        check(scrub_done && scrub_ack_epoch == 0 &&
              !active_valid && active_key == 0,
              "reset starts ingress vault clean at epoch zero");

        install(0, 256'h11112222);
        install(1, 256'h33334444);
        @(negedge clk);
        rotate_valid = 1;
        @(negedge clk);
        rotate_valid = 0;
        @(negedge clk);
        rotate_valid = 1;
        @(negedge clk);
        rotate_valid = 0;
        install(1, 256'h55556666); // refill next after deliberately bad rotate
        #1;
        check(dut.active_key_q != 0 && dut.next_key_q != 0 &&
              active_valid && dut.next_valid_q && rotation_error,
              "all ingress key and slot metadata classes are preloaded");

        // Epoch mismatch alone closes acknowledgement; the local request is
        // deliberately withheld to model one lagging scrub client.
        scrub_epoch = 1;
        repeat (2) @(negedge clk);
        check(!scrub_done && scrub_ack_epoch == 0 && active_valid,
              "withheld ingress client blocks matching acknowledgement");
        scrub_request = 1;
        @(negedge clk);
        #1;
        check(scrub_done && scrub_ack_epoch == 1,
              "ingress vault acknowledges only the requested epoch");
        check(dut.active_key_q == 0 && dut.next_key_q == 0 &&
              !active_valid && !dut.next_valid_q && !rotation_error,
              "ingress ack follows exact key and metadata erasure");
        install_valid = 1;
        install_next = 0;
        install_key = 256'hdeadc0de;
        rotate_valid = 1;
        repeat (3) @(negedge clk);
        check(scrub_done && scrub_ack_epoch == 1 &&
              dut.active_key_q == 0 && dut.next_key_q == 0 &&
              !active_valid && !dut.next_valid_q && !rotation_error &&
              !install_accepted && !rotate_accepted,
              "held ingress scrub request fences commands and is idempotent");
        install_valid = 0;
        rotate_valid = 0;

        $display("ALL cxltee_ingress_key_vault TESTS PASSED");
        $finish;
    end
endmodule
