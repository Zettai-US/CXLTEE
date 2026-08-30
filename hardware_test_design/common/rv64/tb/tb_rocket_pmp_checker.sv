`timescale 1ns/1ps

// Directly exercise the generated Rocket PMP checker in supervisor mode.
// The Rocket smoke test covers firmware entry and bus isolation; this test
// covers the permission result that blocks an access before it reaches AXI.
module tb_rocket_pmp_checker;
    logic [1:0] prv;
    logic [34:0] address;
    logic [1:0] size;
    logic allow_read, allow_write, allow_execute;

    logic pmp_lock [0:15];
    logic [1:0] pmp_address_mode [0:15];
    logic pmp_execute [0:15];
    logic pmp_write [0:15];
    logic pmp_read [0:15];
    logic [32:0] pmp_address [0:15];
    logic [34:0] pmp_mask [0:15];

    PMPChecker_s3 dut (
        .io_prv(prv),
        .io_pmp_0_cfg_l(pmp_lock[0]), .io_pmp_0_cfg_a(pmp_address_mode[0]),
        .io_pmp_0_cfg_x(pmp_execute[0]), .io_pmp_0_cfg_w(pmp_write[0]),
        .io_pmp_0_cfg_r(pmp_read[0]), .io_pmp_0_addr(pmp_address[0]),
        .io_pmp_0_mask(pmp_mask[0]),
        .io_pmp_1_cfg_l(pmp_lock[1]), .io_pmp_1_cfg_a(pmp_address_mode[1]),
        .io_pmp_1_cfg_x(pmp_execute[1]), .io_pmp_1_cfg_w(pmp_write[1]),
        .io_pmp_1_cfg_r(pmp_read[1]), .io_pmp_1_addr(pmp_address[1]),
        .io_pmp_1_mask(pmp_mask[1]),
        .io_pmp_2_cfg_l(pmp_lock[2]), .io_pmp_2_cfg_a(pmp_address_mode[2]),
        .io_pmp_2_cfg_x(pmp_execute[2]), .io_pmp_2_cfg_w(pmp_write[2]),
        .io_pmp_2_cfg_r(pmp_read[2]), .io_pmp_2_addr(pmp_address[2]),
        .io_pmp_2_mask(pmp_mask[2]),
        .io_pmp_3_cfg_l(pmp_lock[3]), .io_pmp_3_cfg_a(pmp_address_mode[3]),
        .io_pmp_3_cfg_x(pmp_execute[3]), .io_pmp_3_cfg_w(pmp_write[3]),
        .io_pmp_3_cfg_r(pmp_read[3]), .io_pmp_3_addr(pmp_address[3]),
        .io_pmp_3_mask(pmp_mask[3]),
        .io_pmp_4_cfg_l(pmp_lock[4]), .io_pmp_4_cfg_a(pmp_address_mode[4]),
        .io_pmp_4_cfg_x(pmp_execute[4]), .io_pmp_4_cfg_w(pmp_write[4]),
        .io_pmp_4_cfg_r(pmp_read[4]), .io_pmp_4_addr(pmp_address[4]),
        .io_pmp_4_mask(pmp_mask[4]),
        .io_pmp_5_cfg_l(pmp_lock[5]), .io_pmp_5_cfg_a(pmp_address_mode[5]),
        .io_pmp_5_cfg_x(pmp_execute[5]), .io_pmp_5_cfg_w(pmp_write[5]),
        .io_pmp_5_cfg_r(pmp_read[5]), .io_pmp_5_addr(pmp_address[5]),
        .io_pmp_5_mask(pmp_mask[5]),
        .io_pmp_6_cfg_l(pmp_lock[6]), .io_pmp_6_cfg_a(pmp_address_mode[6]),
        .io_pmp_6_cfg_x(pmp_execute[6]), .io_pmp_6_cfg_w(pmp_write[6]),
        .io_pmp_6_cfg_r(pmp_read[6]), .io_pmp_6_addr(pmp_address[6]),
        .io_pmp_6_mask(pmp_mask[6]),
        .io_pmp_7_cfg_l(pmp_lock[7]), .io_pmp_7_cfg_a(pmp_address_mode[7]),
        .io_pmp_7_cfg_x(pmp_execute[7]), .io_pmp_7_cfg_w(pmp_write[7]),
        .io_pmp_7_cfg_r(pmp_read[7]), .io_pmp_7_addr(pmp_address[7]),
        .io_pmp_7_mask(pmp_mask[7]),
        .io_pmp_8_cfg_l(pmp_lock[8]), .io_pmp_8_cfg_a(pmp_address_mode[8]),
        .io_pmp_8_cfg_x(pmp_execute[8]), .io_pmp_8_cfg_w(pmp_write[8]),
        .io_pmp_8_cfg_r(pmp_read[8]), .io_pmp_8_addr(pmp_address[8]),
        .io_pmp_8_mask(pmp_mask[8]),
        .io_pmp_9_cfg_l(pmp_lock[9]), .io_pmp_9_cfg_a(pmp_address_mode[9]),
        .io_pmp_9_cfg_x(pmp_execute[9]), .io_pmp_9_cfg_w(pmp_write[9]),
        .io_pmp_9_cfg_r(pmp_read[9]), .io_pmp_9_addr(pmp_address[9]),
        .io_pmp_9_mask(pmp_mask[9]),
        .io_pmp_10_cfg_l(pmp_lock[10]), .io_pmp_10_cfg_a(pmp_address_mode[10]),
        .io_pmp_10_cfg_x(pmp_execute[10]), .io_pmp_10_cfg_w(pmp_write[10]),
        .io_pmp_10_cfg_r(pmp_read[10]), .io_pmp_10_addr(pmp_address[10]),
        .io_pmp_10_mask(pmp_mask[10]),
        .io_pmp_11_cfg_l(pmp_lock[11]), .io_pmp_11_cfg_a(pmp_address_mode[11]),
        .io_pmp_11_cfg_x(pmp_execute[11]), .io_pmp_11_cfg_w(pmp_write[11]),
        .io_pmp_11_cfg_r(pmp_read[11]), .io_pmp_11_addr(pmp_address[11]),
        .io_pmp_11_mask(pmp_mask[11]),
        .io_pmp_12_cfg_l(pmp_lock[12]), .io_pmp_12_cfg_a(pmp_address_mode[12]),
        .io_pmp_12_cfg_x(pmp_execute[12]), .io_pmp_12_cfg_w(pmp_write[12]),
        .io_pmp_12_cfg_r(pmp_read[12]), .io_pmp_12_addr(pmp_address[12]),
        .io_pmp_12_mask(pmp_mask[12]),
        .io_pmp_13_cfg_l(pmp_lock[13]), .io_pmp_13_cfg_a(pmp_address_mode[13]),
        .io_pmp_13_cfg_x(pmp_execute[13]), .io_pmp_13_cfg_w(pmp_write[13]),
        .io_pmp_13_cfg_r(pmp_read[13]), .io_pmp_13_addr(pmp_address[13]),
        .io_pmp_13_mask(pmp_mask[13]),
        .io_pmp_14_cfg_l(pmp_lock[14]), .io_pmp_14_cfg_a(pmp_address_mode[14]),
        .io_pmp_14_cfg_x(pmp_execute[14]), .io_pmp_14_cfg_w(pmp_write[14]),
        .io_pmp_14_cfg_r(pmp_read[14]), .io_pmp_14_addr(pmp_address[14]),
        .io_pmp_14_mask(pmp_mask[14]),
        .io_pmp_15_cfg_l(pmp_lock[15]), .io_pmp_15_cfg_a(pmp_address_mode[15]),
        .io_pmp_15_cfg_x(pmp_execute[15]), .io_pmp_15_cfg_w(pmp_write[15]),
        .io_pmp_15_cfg_r(pmp_read[15]), .io_pmp_15_addr(pmp_address[15]),
        .io_pmp_15_mask(pmp_mask[15]),
        .io_addr(address), .io_size(size), .io_r(allow_read),
        .io_w(allow_write), .io_x(allow_execute)
    );

    task automatic expect_permissions(input logic expected_r,
                                      input logic expected_w,
                                      input logic expected_x,
                                      input string name);
        #1;
        if ({allow_read, allow_write, allow_execute} !==
            {expected_r, expected_w, expected_x})
            $fatal(1, "PMP %s: got %b%b%b", name,
                   allow_read, allow_write, allow_execute);
        $display("PMP PASS %s: %b%b%b", name,
                 allow_read, allow_write, allow_execute);
    endtask

    initial begin
        for (int i = 0; i < 16; i++) begin
            pmp_lock[i] = 1'b0;
            pmp_address_mode[i] = 2'b00;
            pmp_execute[i] = 1'b0;
            pmp_write[i] = 1'b0;
            pmp_read[i] = 1'b0;
            pmp_address[i] = '0;
            pmp_mask[i] = '0;
        end

        // TOR entries 0 and 1 define the private 4 MiB window.
        pmp_address_mode[0] = 2'b01;
        pmp_address[0] = 33'h2000_0000; // 0x8000_0000 >> 2
        pmp_address_mode[1] = 2'b01;
        pmp_read[1] = 1'b1;
        pmp_execute[1] = 1'b1;
        pmp_address[1] = 33'h2010_0000; // 0x8040_0000 >> 2
        prv = 2'b01;                    // supervisor mode
        size = 2'b11;                   // 8-byte access

        address = 35'h0_7000_0000;
        expect_permissions(1'b0, 1'b0, 1'b0, "below private window denied");

        address = 35'h0_8000_0000;
        expect_permissions(1'b1, 1'b0, 1'b1, "private read/execute");

        address = 35'h0_8040_0000;
        expect_permissions(1'b0, 1'b0, 1'b0, "upper boundary denied");

        address = 35'h0_9000_0000;
        expect_permissions(1'b0, 1'b0, 1'b0, "out-of-window denied");

        $display("rocket-pmp-checker: PASS");
        $finish;
    end
endmodule
