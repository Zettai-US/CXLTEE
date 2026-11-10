`timescale 1ns/1ps

module tb_cxltee_key_vault;
    logic clk = 0;
    logic rst_n = 0;
    always #5 clk <= ~clk;

    logic install_valid;
    logic install_authorized;
    logic install_direction;
    logic install_next;
    logic [255:0] install_key;
    logic install_accepted;
    logic rotate_valid;
    logic rotate_direction;
    logic rotate_accepted;
    logic rotate_pair_valid;
    logic rotate_pair_accepted;
    logic rotation_error;
    logic security_zeroize;
    logic scrub_request;
    logic scrub_epoch;
    logic scrub_done;
    logic scrub_ack_epoch;
    logic crypto_direction;
    logic [255:0] active_key_to_crypto;
    logic active_key_valid;
    logic [255:0] active_tx_key;
    logic [255:0] active_rx_key;
    logic active_tx_valid;
    logic active_rx_valid;
    logic any_key_valid;
    logic both_active_valid;

    localparam logic [255:0] TX_KEY_1 = 256'h1111;
    localparam logic [255:0] TX_KEY_2 = 256'h2222;
    localparam logic [255:0] RX_KEY_1 = 256'h3333;

    cxltee_key_vault dut (.*);

    task automatic check(input logic condition, input string name);
        if (!condition) begin
            $error("FAIL: %s", name);
            $fatal(1);
        end
        $display("PASS: %s", name);
    endtask

    task automatic install(
        input logic authorized,
        input logic direction,
        input logic next_slot,
        input logic [255:0] key
    );
        @(negedge clk);
        install_authorized = authorized;
        install_direction = direction;
        install_next = next_slot;
        install_key = key;
        install_valid = 1;
        @(negedge clk);
        install_valid = 0;
        install_key = '0;
    endtask

    task automatic rotate(input logic direction);
        @(negedge clk);
        rotate_direction = direction;
        rotate_valid = 1;
        @(negedge clk);
        rotate_valid = 0;
    endtask

    initial begin
        install_valid = 0;
        install_authorized = 0;
        install_direction = 0;
        install_next = 0;
        install_key = '0;
        rotate_valid = 0;
        rotate_direction = 0;
        rotate_pair_valid = 0;
        security_zeroize = 0;
        scrub_request = 0;
        scrub_epoch = 0;
        crypto_direction = 0;

        repeat (2) @(negedge clk);
        rst_n = 1;
        #1;
        check(!active_key_valid && !any_key_valid && active_key_to_crypto == '0,
              "reset zeroizes all key state");

        install(0, 0, 0, TX_KEY_1);
        #1;
        check(!active_key_valid && !any_key_valid,
              "unauthorized install is ignored");

        install(1, 0, 0, TX_KEY_1);
        #1;
        check(install_accepted && active_key_valid &&
              active_key_to_crypto == TX_KEY_1,
              "authorized TX active key installs");
        check(active_tx_valid && active_tx_key == TX_KEY_1 &&
              !active_rx_valid && active_rx_key == '0,
              "dedicated datapath outputs expose only valid active banks");

        install(1, 0, 1, TX_KEY_2);
        #1;
        check(active_key_to_crypto == TX_KEY_1,
              "installing next key does not change active key");
        rotate(0);
        #1;
        check(rotate_accepted && active_key_valid &&
              active_key_to_crypto == TX_KEY_2,
              "rotation atomically promotes TX next key");

        crypto_direction = 1;
        #1;
        check(!active_key_valid && active_key_to_crypto == '0,
              "RX direction remains isolated");
        install(1, 1, 0, RX_KEY_1);
        #1;
        check(active_key_valid && active_key_to_crypto == RX_KEY_1,
              "RX active key installs independently");
        check(active_tx_valid && active_tx_key == TX_KEY_2 &&
              active_rx_valid && active_rx_key == RX_KEY_1,
              "both dedicated datapath keys are available concurrently");
        check(both_active_valid, "both active directions satisfy key gate");

        install(1, 0, 1, 256'haaaa);
        install(1, 1, 1, 256'hbbbb);
        @(negedge clk); rotate_pair_valid = 1;
        @(negedge clk); rotate_pair_valid = 0;
        #1;
        check(rotate_pair_accepted && active_key_to_crypto == 256'hbbbb,
              "pair rotation promotes RX next key");
        crypto_direction = 0;
        #1;
        check(active_key_to_crypto == 256'haaaa,
              "pair rotation promotes TX at the same edge");
        crypto_direction = 1;

        rotate(1);
        #1;
        check(rotation_error && !rotate_accepted &&
              active_key_to_crypto == 256'hbbbb,
              "rotation without next key fails without changing active key");

        security_zeroize = 1;
        @(negedge clk);
        security_zeroize = 0;
        #1;
        check(!active_key_valid && !any_key_valid && active_key_to_crypto == '0,
              "security zeroize clears both directions and banks");
        check(!active_tx_valid && active_tx_key == '0 &&
              !active_rx_valid && active_rx_key == '0,
              "security zeroize clears dedicated datapath outputs");
        crypto_direction = 0;
        #1;
        check(!active_key_valid && active_key_to_crypto == '0,
              "zeroize also cleared inactive TX direction");

        install_authorized = 1;
        install_valid = 1;
        install_key = TX_KEY_1;
        security_zeroize = 1;
        @(negedge clk);
        install_valid = 0;
        security_zeroize = 0;
        #1;
        check(!any_key_valid, "zeroize dominates simultaneous install");

        // Recoverable teardown is epoch-qualified and must erase every bank,
        // its slot-valid metadata, and pending/error state before ack.
        security_zeroize = 0;
        install(1, 0, 0, 256'h11112222);
        install(1, 0, 1, 256'h33334444);
        install(1, 1, 0, 256'h55556666);
        install(1, 1, 1, 256'h77778888);
        rotate(0);
        rotate(0); // no next slot: preload the sticky error holder
        install(1, 0, 1, 256'h9999aaaa); // refill the consumed TX-next bank
        #1;
        check(dut.tx_active_key != 0 && dut.tx_next_key != 0 &&
              dut.rx_active_key != 0 && dut.rx_next_key != 0 &&
              dut.tx_active_valid && dut.tx_next_valid &&
              dut.rx_active_valid && dut.rx_next_valid && rotation_error,
              "all GPU-vault holder classes are nonzero before scrub");

        scrub_epoch = 1;
        repeat (2) @(negedge clk);
        check(!scrub_done && scrub_ack_epoch == 0 && any_key_valid,
              "epoch mismatch closes ack while local scrub is withheld");
        scrub_request = 1;
        @(negedge clk);
        #1;
        check(scrub_done && scrub_ack_epoch == 1,
              "GPU vault acknowledges the exact scrub epoch");
        check(dut.tx_active_key == 0 && dut.tx_next_key == 0 &&
              dut.rx_active_key == 0 && dut.rx_next_key == 0 &&
              !dut.tx_active_valid && !dut.tx_next_valid &&
              !dut.rx_active_valid && !dut.rx_next_valid &&
              !rotation_error && !any_key_valid &&
              active_tx_key == 0 && active_rx_key == 0,
              "GPU vault ack follows exact key and metadata erasure");
        // A level-held request is also a close fence.  Once this epoch has
        // acknowledged, hostile install/rotate traffic must not repopulate a
        // key holder before the requester releases the level.
        install_valid = 1;
        install_key = 256'hdeadc0de;
        install_direction = 0;
        install_next = 0;
        rotate_valid = 1;
        rotate_direction = 1;
        rotate_pair_valid = 1;
        repeat (3) @(negedge clk);
        check(scrub_done && scrub_ack_epoch == 1 &&
              dut.tx_active_key == 0 && dut.tx_next_key == 0 &&
              dut.rx_active_key == 0 && dut.rx_next_key == 0 &&
              !dut.tx_active_valid && !dut.tx_next_valid &&
              !dut.rx_active_valid && !dut.rx_next_valid &&
              !rotation_error && !install_accepted && !rotate_accepted &&
              !rotate_pair_accepted,
              "held scrub request fences commands and cannot acknowledge twice");
        install_valid = 0;
        rotate_valid = 0;
        rotate_pair_valid = 0;
        scrub_request = 0;

        $display("ALL cxltee_key_vault TESTS PASSED");
        $finish;
    end
endmodule
