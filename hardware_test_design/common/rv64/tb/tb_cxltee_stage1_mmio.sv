`timescale 1ns/1ps

module tb_cxltee_stage1_mmio;
    logic clk = 0, rst_n = 0;
    always #5 clk <= ~clk;
    logic wr_en, rd_en;
    logic [11:0] addr;
    logic [31:0] wdata, rdata;
    logic measurement_commit, debug_commit, debug_allow;
    logic [383:0] measurement_digest;
    logic [31:0] security_version;
    logic attestation_commit, attestation_allow;
    logic [63:0] attested_session_id;
    logic iopmp_cfg_write, iopmp_cfg_entry_enable, iopmp_cfg_lock;
    logic iopmp_cfg_allow_read, iopmp_cfg_allow_write;
    logic [1:0] iopmp_cfg_index;
    logic [63:0] iopmp_cfg_base, iopmp_cfg_limit;
    logic [15:0] iopmp_cfg_source_mask;
    logic key_install_valid, key_install_direction, key_install_next;
    logic [255:0] key_install_data;
    logic key_rotate_valid, key_rotate_direction;
    logic runtime_measurement_valid = 1;
    logic debug_policy_ok = 1;
    logic attestation_authorized = 0;
    logic iopmp_locked = 0;
    logic evidence_error = 0;

    cxltee_stage1_mmio dut (.*);

    task automatic check(input logic condition, input string name);
        if (!condition) begin $error("FAIL: %s", name); $fatal(1); end
        $display("PASS: %s", name);
    endtask
    task automatic write32(input logic [11:0] a, input logic [31:0] d);
        @(negedge clk); addr = a; wdata = d; wr_en = 1;
        @(negedge clk); wr_en = 0;
    endtask

    initial begin
        wr_en = 0; rd_en = 0; addr = 0; wdata = 0;
        repeat (2) @(negedge clk); rst_n = 1;

        for (int i = 0; i < 12; i++)
            write32(12'h100 + 12'(i*4), 32'h1000 + 32'(i));
        write32(12'h130, 32'd9);
        write32(12'h134, 32'b111);
        #1;
        check(measurement_commit && debug_commit && debug_allow,
              "evidence commit pulses are decoded");
        check(measurement_digest[31:0] == 32'h1000 &&
              measurement_digest[383:352] == 32'h100b &&
              security_version == 9,
              "measurement staging preserves word order");
        @(negedge clk);
        check(!measurement_commit && !debug_commit,
              "evidence commit pulses self-clear");

        write32(12'h138, 32'h89abcdef);
        write32(12'h13c, 32'h01234567);
        write32(12'h140, 32'b11);
        #1;
        check(attestation_commit && attestation_allow &&
              attested_session_id == 64'h0123456789abcdef,
              "attestation commit binds staged session ID");

        write32(12'h180, 2);
        write32(12'h184, 7);
        write32(12'h188, 32'h76543210);
        write32(12'h18c, 32'hfedcba98);
        write32(12'h190, 32'h89abcdef);
        write32(12'h194, 32'h01234567);
        write32(12'h198, 32'h00000003);
        write32(12'h19c, 1);
        #1;
        check(iopmp_cfg_write && iopmp_cfg_index == 2 &&
              iopmp_cfg_entry_enable &&
              iopmp_cfg_allow_read && iopmp_cfg_allow_write &&
              iopmp_cfg_base == 64'hfedcba9876543210 &&
              iopmp_cfg_limit == 64'h0123456789abcdef &&
              iopmp_cfg_source_mask == 16'h0003,
              "IOPMP entry commit is atomic");
        write32(12'h19c, 2);
        #1; check(iopmp_cfg_lock, "IOPMP lock command is distinct");

        for (int i = 0; i < 8; i++)
            write32(12'h200 + 12'(i*4), 32'ha5a50000 + 32'(i));
        addr = 12'h200; rd_en = 1; #1;
        check(rdata == 0, "key staging has no readback");
        rd_en = 0;
        write32(12'h220, 32'b111);
        #1;
        check(key_install_valid && key_install_direction && key_install_next &&
              key_install_data[31:0] == 32'ha5a50000 &&
              key_install_data[255:224] == 32'ha5a50007,
              "write-only key install emits the complete key once");
        @(negedge clk);
        check(!key_install_valid && key_install_data == 0,
              "key handoff staging is erased after install");
        write32(12'h220, 32'h300);
        #1;
        check(key_rotate_valid && key_rotate_direction,
              "key rotation command carries direction only");

        addr = 12'h000; rd_en = 1; #1;
        check(rdata[0] && rdata[1] && !rdata[2] && !rdata[3] && !rdata[4],
              "status exposes policy bits without secrets");
        rd_en = 0;

        $display("ALL cxltee_stage1_mmio TESTS PASSED");
        $finish;
    end
endmodule
